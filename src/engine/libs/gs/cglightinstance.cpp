#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "gs/cglightinstance.h"
#include "gs/cglight.h"
#include "numerics/cmath.h"
#include "logging/writelog.h"
#include "essentials/csymbol64.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "gs/cglightshaft.h"
#include "gs/cgairlight.h"
#include "numerics/c33matrix.h"
#include "numerics/c44matrix.h"
#include "gs/cgscenesetsdata.h"
#include "gs/cgrenderconfig.h"
#include "gs/lighttypes.h"
#include "essentials/cglobal.h"
#include "error/errormacros.h"
#include "engine/cengine.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderer.h"
#include "gs/cgshadowmappool.h"
#include "gs/compute/cgcomputelighting.h"
#include "gs/compute/cggpupsystemrenderer.h"
#include "numerics/csignaltransform.h"

namespace NRadEngine {
void CGLightInstance::SetupSpotShadowMatrix(const C44Matrix &scenetransf)
{
    const CQuaternion &orientation = light->Orientation();
    C44Matrix lview;
    orientation.ToRotationMatrix(lview);
    lview.Row3AsVec3() = originalpos;
    lview = lview * scenetransf;
    lview = lview.Inverse();
    C44Matrix proj;
    proj.Perspective(light->FoVY(), 1.0f, ShadowNearClip(), ShadowFarClip());
    shadowvp = lview * proj;
}
}

namespace NRadEngine {
void CGLightInstance::ComputeBoundingSphere()
{
    boundingsphere = light->BoundingSphere();
    if (light->params.lighttype == 1) {
        cone.t = light->params.pos;
        cone.d = light->params.direction;
        cone.h = light->params.attenuation.z;
        cone.r = cone.h * CMath::Tan(CMath::ArcCos(light->params.penumbra.y));
    }
}
}

namespace NRadEngine {
C44Matrix CGLightInstance::CreateScaleBiasMatrix(float bias, unsigned int flipy, float scale) {
    const float offsetx = 0.5f * scale;
    const float offsety = 0.5f * scale;
    const float scalex = 0.5f * scale;
    const float scaley = (flipy ? -0.5f : 0.5f) * scale;
    return C44Matrix(scalex, 0.0f, 0.0f, 0.0f, 0.0f, scaley, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, offsetx, offsety, -bias, 1.0f);
}
}

namespace NRadEngine {
CGLightInstance::CGLightInstance()
    : parentscene(0), light(0), lshaft(0), airlight(0), lighttransf(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f)),
      shadowmapidx(0xffffffff), flags(0), shadowstrength(0.0f), originalpos(0.0f), originaldir(0.0f),
      boundingsphere(C3Vector::zero, 0.0f), cone(C3Vector::zero, C3Vector::unitz, 0.0f, 0.0f),
      boundingspherews(C3Vector::zero, 0.0f), conews(C3Vector::zero, C3Vector::unitz, 0.0f, 0.0f),
      meshscale(1.0f), shadowresolution(1.0f), camfadeposa(0.0f), camfadeposb(0.0f), fademask(0), scenemask(0),
      intensitymultiplier(1.0f), baseprimarycolor(0.0f), dirlightidx(7), lastrenderedframe(0), fadevalue(0.0f), fadespeed(0.0f)
{
    flags.Set(0x40);
}
}

namespace NRadEngine {
CGLightInstance::~CGLightInstance() {}
}

namespace NRadEngine {
int CGLightInstance::Initialize(CAllocator &allocator, CGLight *light_)
{
    RAD_ASSERT(light_ != nullptr);
    RAD_ASSERT(light == nullptr);
    light = light_;
    const SSceneSetMask &smask = light->LightParams().scenemask;
    scenemask = smask.IsEnabled() ? &smask : nullptr;
    originalpos = light->Position();
    originaldir = light->Direction();
    shadowresolution = light->ShadowResolution();
    cachedpenumbra = -1.0f;
    cachedpenumbraacos = 0.0f;
    cachedpenumbratan = 0.0f;
    ComputeBoundingSphere();

    const unsigned int usinglshaft = light->UseLightShaft();
    light->SetLightShaftInitialized(usinglshaft);
    if (usinglshaft) {
        lshaft = RAD_NEW_IN_(allocator, CGLightShaft)();
        RAD_RETURN_ON_ERROR(lshaft->Initialize(*light));
        if (!light->Enabled())
            light->EnableLightShaft(0);
    }
    if (light->UseFog()) {
        airlight = RAD_NEW_IN_(allocator, CGAirLight)();
        RAD_RETURN_ON_ERROR(airlight->Initialize(*light));
    }
    baseprimarycolor = light->PrimaryColor();
    SetupIntensityQuantizer(light->LightParams().quantizer);
    return 0;
}
}

namespace NRadEngine {
int CGLightInstance::Shutdown(CAllocator &allocator)
{
    ShutdownIntensityQuantizer();

    if (lshaft) {
        int erval = lshaft->Shutdown();
        if (erval)
            return erval;

        CAllocator *previous = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&allocator);
        allocator.Free(CMemory::Destruct(lshaft));
        CMemoryContext::SetCurrent(previous);
        lshaft = nullptr;
    }

    if (airlight) {
        airlight->Shutdown();

        CAllocator *previous = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&allocator);
        allocator.Free(CMemory::Destruct(airlight));
        CMemoryContext::SetCurrent(previous);
        airlight = nullptr;
    }

    light = nullptr;
    return 0;
}
}

namespace NRadEngine {
void CGLightInstance::UpdateBounds(const C44Matrix &scenetransf, const C33Matrix &scenerot, const CActiveSceneSets *activesets)
{
    CFlagsT<unsigned int, 1> options = light->params.options;
    unsigned int enabled = options.True(0x100);
    if (enabled && activesets && scenemask && flags.False(0x100, 0))
        enabled = activesets->IsActiveInViewports(*scenemask, 0xffffffff);

    unsigned int shadow = !options.True(1) && options.True(2);
    unsigned int novolumetrics = !CGRenderConfig::EnableVolumetrics();
    if (shadow && novolumetrics) {
        if (lshaft || airlight)
            enabled = 0;
    }

    unsigned int quality = light->params.qualitylevel;
    if (!(quality & CGRenderConfig::LightQualityLevel()))
        enabled = 0;

    flags.SetTo(4, enabled, 0);

    if (enabled) {
        boundingspherews.c = boundingsphere.c * scenetransf;
        boundingspherews.r = boundingsphere.r;
        if (light->params.lighttype == 1) {
            conews = cone;
            conews.t = cone.t * scenetransf;
            conews.d = cone.d * scenerot;
        }
    }
}
}

namespace NRadEngine {
void CGLightInstance::Update(const C44Matrix &scenetransf, const C3Vector &campos, unsigned int skipshadows)
{
    fademask = 0;
    if (!light->Enabled())
        return;
    if (flags.False(4))
        return;

    const SGLightParams::SFadeParams &fadeparams = light->FadeParams();
    if (light->Type() == eSpotLight) {
        const float offsetstart = light->LightOffsetStart();
        const C3Vector originws = conews.t + light->LightOffsetStart() * conews.d;
        const C3Vector centerws = conews.t + conews.d * CMath::Max(conews.h, 0.0f) * 0.5f + offsetstart * conews.d;
        if (fadeparams.fadetype == 0) {
            camfadeposa = originws;
            camfadeposb = centerws;
        } else if (fadeparams.fadetype == 1) {
            camfadeposb = originws;
            camfadeposa = camfadeposb;
            camfadeposb.y += 9.99999975e-05f;
        }
        float throttledistsq = light->ShadowThrottleDistance();
        throttledistsq *= throttledistsq;
        flags.SetTo(0x80, (centerws - campos).SquaredMag() >= throttledistsq);
    } else {
        camfadeposb = boundingspherews.c;
        camfadeposa = camfadeposb;
        camfadeposb.y += 9.99999975e-05f;
    }

    unsigned int enabled = 1;
    if (CMath::FuzzyCmpLE(intensitymultiplier, 0.0f, 1.1920929e-07f))
        enabled = 0;
    if (light->Type() != eDirectionalLight) {
        const CGlobal<CGRenderer> renderer(0);
        const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
        for (unsigned int i = 0; i < numviewports; ++i) {
            const unsigned int vpbit = 1 << i;
            const C3Vector &vpcampos = renderer->GetViewInv(i, eRenderViewMono).Row3AsVec3();
            if (CalcCameraDistanceFade(vpcampos) > 0.0f)
                fademask |= vpbit;
        }
        if (fademask == 0)
            enabled = 0;
    }
    flags.SetTo(4, enabled);
    if (!enabled)
        return;

    shadowmapidx = 0xffffffff;
    shadowstrength = 0.0f;
    CalculateWorldTransform(lighttransf);
    C33Matrix lightrot(false);
    lightrot = (C33Matrix)lighttransf.R();
    lightrot *= scenetransf;
    lighttransf.R() = CQuaternion::QFromRotationMatrix(lightrot);
    lighttransf.T() *= scenetransf;
    SGLightParams &updatedparams = light->LightParams();
    updatedparams.pos = lighttransf.T();
    updatedparams.direction = lightrot.Row2().Normalized();

    unsigned int disableshadows = skipshadows;
    if (!(light->ShadowQualityLevel() & CGRenderConfig::LightQualityLevel()))
        disableshadows = 1;
    if ((light->ShadowCaster() || light->UseLightShaft()) && !skipshadows) {
        CGlobal<CGShadowMapPool> shadowpool(0);
        if (light->Type() == eSpotLight) {
            const float fadestart = light->ShadowFadeStart();
            const float fadeend = light->ShadowFadeEnd();
            const float radius = light->OuterRadius();
            const C3Vector lightcenter = light->Position() + light->Direction() * radius * 0.5f;
            const float distance = (lightcenter - campos).Mag();
            if (light->ShadowCaster())
                shadowstrength = 1.0f - CMath::Saturate((distance - fadestart) / (fadeend - fadestart));
            const float resolutionscale = 0.5f + shadowstrength * 0.5f;
            shadowresolution = resolutionscale * light->ShadowResolution();
            if (shadowstrength > 0.0f || light->UseLightShaft())
                SetupSpotShadowMatrix(scenetransf);
            if (disableshadows)
                shadowstrength = 0.0f;
            const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
            if (numviewports > 1 && !CGRenderConfig::EnableSplitscreenSpotlightShadows())
                shadowstrength = 0.0f;
            if (shadowstrength > 0.0f && !shadowpool->AddShadowLight(*this))
                shadowstrength = 0.0f;
        } else if (light->Type() == eDirectionalLight && light->PrimaryDirLight() && !light->BakedShadows()) {
            shadowresolution = light->ShadowResolution();
            shadowstrength = 1.0f;
            if (disableshadows || !shadowpool->AddCascadeLight(*this))
                shadowstrength = 0.0f;
        } else {
            shadowstrength = 0.0f;
        }
    }
    if (light->Type() == eDirectionalLight && !skipshadows && light->PrimaryDirLight()) {
        CGlobal<CGComputeLighting> clighting(0);
        clighting->AddPotentialDirLight(*this);
    }
    light->SetPrimaryColor(baseprimarycolor * intensitymultiplier);
}
}

namespace NRadEngine {
void CGLightInstance::Update(float elapsed) {
    intensitymultiplier = 1.0f;
    UpdateLightParams(elapsed);
}
}

namespace NRadEngine {
void CGLightInstance::UpdateLightParams(float elapsedms)
{
    if (light->UseLightShaft() && lshaft)
        lshaft->Update(elapsedms);

    unsigned int paused = 0;
    CEngine *inst = CGlobal<CEngine>::Instance();
    if (inst && inst->IsPaused(CEngine::ePauseSimulation))
        paused = 1;
    if (intensityq.Loaded() && !paused) {
        CSignalTransform &s = light->LightParams().s;
        s.Update(elapsedms);
        intensitymultiplier *= intensityq[s.Value()];
    }
    if (flags.True(0x100)) {
        fadevalue += fadespeed * elapsedms;
        if ((fadespeed > 0.0f && fadevalue > 1.0) || (fadespeed < 0.0f && fadevalue < 0.0f)) {
            fadevalue = 1.0f;
            fadespeed = 0.0f;
            flags.Clear(0x100);
        }
        intensitymultiplier *= fadevalue;
    }
}
}

namespace NRadEngine {
void CGLightInstance::CalculateWorldTransform(CTransfQS &worldtransf)
{
    worldtransf.T() = originalpos;
    worldtransf.R() = light->Orientation();
    if (light->Type() == ePointLight) {
        const float radius = light->Attenuation().z;
        worldtransf.S() = C3Vector(radius);
    } else if (light->Type() == eSpotLight) {
        const float scalez = light->Attenuation().z;
        if (CMath::FuzzyCmpNE(light->OuterPenumbra(), cachedpenumbra, 1.1920929e-07f)) {
            cachedpenumbra = light->OuterPenumbra();
            cachedpenumbraacos = CMath::ArcCos(cachedpenumbra);
            cachedpenumbratan = CMath::Tan(cachedpenumbraacos);
        }
        const float scalexy = cachedpenumbratan * scalez;
        worldtransf.S() = C3Vector(scalexy, scalexy, scalez);
    } else if (light->Type() == eDirectionalLight) {
        worldtransf.S() = C3Vector(1.0f);
    }
}
}

namespace NRadEngine {
void CGLightInstance::Render(CGRenderer &renderer, CGRenderCollector &rendercollector, SGForwardLight *dirlightbuffer, unsigned int iscurrentprimarylight, unsigned int vpmask, unsigned int skip)
{
    unsigned int enabled = CurrentlyEnabled();
    if (enabled && light->Type() != eDirectionalLight) {
        vpmask &= fademask;
        enabled &= vpmask ? 1 : 0;
    }
    if (skip || !enabled) {
        shadowstrength = 0.0f;
        return;
    }
    if (shadowstrength > 0.0f && shadowmapidx == 0xffffffff)
        shadowstrength = 0.0f;

    CGlobal<CGComputeLighting> clighting(0);
    if (light->DiffuseEnabled() || light->SpecularEnabled()) {
        if (light->Type() != eDirectionalLight || light->ParticleOnly()) {
            clighting->AddLight(*this, vpmask);
        } else if (dirlightbuffer && (dirlightidx < 7 || dirlightidx == 0xffffffff)) {
            const unsigned int idx = dirlightidx == 0xffffffff ? 0 : dirlightidx;
            dirlightbuffer[idx].SetFromLight(this, 1.0f);
            if (iscurrentprimarylight)
                clighting->AddLight(*this, vpmask);
        }
    }

    const unsigned int enablevolumetrics = CGRenderConfig::EnableVolumetrics();
    if (light->UseLightShaft() && lshaft && enablevolumetrics) {
        const float shadowscale = shadowresolution;
        C44Matrix worldtransf;
        lighttransf.ToMatrix(worldtransf);
        lshaft->Render(renderer, rendercollector, camfadeposa, camfadeposb, shadowstrength, shadowmapidx, shadowvp, shadowscale, worldtransf, vpmask);
    }
    if (light->UseFog() && airlight && enablevolumetrics) {
        C44Matrix worldtransf;
        lighttransf.ToMatrix(worldtransf);
        airlight->Render(renderer, rendercollector, worldtransf, vpmask);
    }
    if (light->UseNonUniformFog()) {
        CGlobal<CGGPUPSystemRenderer> psysrenderer(0);
        psysrenderer->AddLight(this);
    }
    flags.Set(2);
}
}

namespace NRadEngine {
void CGLightInstance::SetupIntensityQuantizer(CSymbol64 q)
{
    RAD_ASSERT(light != 0);
    SGLightParams & params = light->LightParams();
    params.s.Reset();
    if ((!intensityq.Loaded() || q != params.quantizer) && q != kEmptySymbol) {
        ShutdownIntensityQuantizer();
        OutputError(intensityq.LoadAndInit(q, 1), static_cast<NWriteLog::ELogLevel>(8));
        params.quantizer = q;
    }
}
}

namespace NRadEngine {
void CGLightInstance::ShutdownIntensityQuantizer()
{
    if (intensityq.Loaded()) {
        RAD_ASSERT(light != 0);
        if (intensityq.Resource() != 0) {
            OutputError(intensityq.UnloadAndShutdown(), static_cast<NWriteLog::ELogLevel>(8));
        }
        light->LightParams().quantizer = kEmptySymbol;
        light->SetPrimaryColor(baseprimarycolor);
    }
}
}

namespace NRadEngine {
C44Matrix CGLightInstance::SpotlightShadowMatrix() const {
    C44Matrix texscalebiasmat = CreateScaleBiasMatrix(0.0f, 1, shadowresolution);
    return shadowvp * texscalebiasmat;
}
}
