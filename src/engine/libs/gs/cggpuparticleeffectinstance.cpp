#include "gs/cggpuparticleeffectinstance.h"
#include "gs/compute/cggpupsystemrenderer.h"
#include "essentials/cmemory.h"
#include "error/errormacros.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "numerics/cmath.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/c44matrix.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/cgrenderuniformscontext.h"
#include "gs/data/sggpupsysdata.h"
#include "gs/cglevelcache.h"
#include "gs/cgpuparticleeffectresource.h"
#include "numerics/csphere.h"
#include "numerics/ctransf.h"
#include "essentials/cglobal.h"
#include "gs/cgmesh.h"
#include "resource/cresourceinstance.h"
#include "gs/cgtexture.h"
#include "runtime/cquantizerresource.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "gs/cgdynamicinstanceinstance.h"
#include "gs/cgirradiancevolumes.h"
#include "gs/cglightmaps.h"
#include "gs/cgmaterial.h"
#include "gs/cgreflectionprobes.h"
#include "gs/compute/cgautoexposurecs.h"
#include "numerics/crandom.h"
#include "resource/cresourceloader.h"
#include "threading/cthreaddata.h"

namespace NRadEngine {
inline const CQuantizer *GetQuantizerByIndex(unsigned int index, const CSimpleTable<CQuantizerInstance> &quantizers)
{
    return index == 0xffffffff ? nullptr : &quantizers[index].Quantizer();
}
}

namespace NRadEngine {
inline const CGTexture *GetTextureByIndex(unsigned int index, const CSimpleTable<CGTexture> &textures)
{
    return index == 0xffffffff ? nullptr : &textures[index];
}
}

namespace NRadEngine {
void ComputeParticleVelocity(SGGPUPSysEmitData &idata, CGGPUPSysAnimation &anim, const C3Vector &scale)
{
    idata.ivelocity = anim.initvel.GetValue();
    idata.ivelocity.dir.z += 1.1920929e-07f;
    idata.ivelocity.dir.Normalize();
    float mult = (idata.ivelocity.dir * scale).Mag();
    idata.ivelocity.speed *= mult;
    idata.ivelocity.speedvar *= mult;
    idata.ivelocity.anglevar.minangle *= 0.0174532924f;
    idata.ivelocity.anglevar.maxangle *= 0.0174532924f;
}
}

namespace NRadEngine {
const C33Matrix CreateLookAt(const C3Vector &dir) {
    C3Vector left = CMath::FuzzyCmpEQ(CMath::Abs(dir.y), 1.0f, 4.76837158e-07f) ? C3Vector::unitz : C3Vector::unity;
    C3Vector up = left.Cross(dir).Normalized();
    return C33Matrix(up, dir.Cross(up), dir);
}
}

namespace NRadEngine {
unsigned int ComputeWarmUp(SGGPUPSysEmitData &emit, float rate, float warmuptime) {
    emit.warmuptotal = (unsigned int)(rate * warmuptime);
    if (emit.warmuptotal == 0 || warmuptime < 0.033f) {
        emit.warmuptotal = 0;
        return 0;
    }
    float dt = CMath::Max(1.0f / rate, 0.033f);
    unsigned int steps = (unsigned int)(warmuptime / dt + 0.5f);
    if (steps > 16) {
        emit.warmupdelta = warmuptime / 16.0f;
        steps = 16;
    } else {
        emit.warmupdelta = dt;
    }
    emit.warmuptotal = steps * ((emit.warmuptotal - 1) / steps + 1);
    emit.warmupstepsize = emit.warmuptotal / steps;
    return 1;
}
}

namespace NRadEngine {
void CGGPUPSystem::CalcMaxParticles()
{
    if (data->maxparticles)
    {
        maxparticles = data->maxparticles;
        effectiveparticles = maxparticles;
        return;
    }

    float maxpps = CMath::Max(data->animdata.particlespersec.baseval,
                             data->animdata.particlespersec.offsetval);
    maxpps = CMath::Max(maxpps + CMath::Abs(data->particlespersecvar), 0.0f);

    float maxsimburst = CMath::Max(data->burstamount + CMath::Abs(data->burstamountvar), 0.0f);
    float burstspan = CMath::Max(data->timebetweenburst - CMath::Abs(data->timebetweenburstvar), 0.0f);

    float maxparticlelife = CMath::Max(data->animdata.particlelife.baseval,
                                      data->animdata.particlelife.offsetval);
    maxparticlelife = CMath::Max(maxparticlelife + CMath::Abs(data->particlelifevar), 0.0f);
    maxparticlelife += 0.033333998f;

    if (!(maxpps > 0.0f) && !(maxsimburst > 0.0f))
    {
        maxparticles = 0;
        return;
    }

    float maxsimparticles = 0.0f;
    float mintimebetweenemission = 3.402823466e+38f;

    if (maxpps > 0.0f)
    {
        maxpps = CMath::Max(maxpps, 0.1f);
        maxsimparticles += maxpps * maxparticlelife;
        mintimebetweenemission = 1.0f / maxpps;
    }

    if (maxsimburst > 0.0f)
    {
        burstspan = CMath::Max(burstspan, 0.0166666675f);
        float burst = maxsimburst;
        if (maxparticlelife > burstspan)
            burst = maxsimburst * (maxparticlelife / burstspan);
        maxsimparticles += burst;
        mintimebetweenemission = CMath::Min(mintimebetweenemission, burstspan);
    }

    maxparticles = (unsigned int)CMath::Ceil(maxsimparticles);

    if (supersys)
    {
        maxparticles *= (unsigned int)CMath::Min((int)supersys->maxparticles, 1024);
        maxparticles += (unsigned int)CMath::Ceil(
            (maxpps * 0.0666666031f + maxsimburst) * (float)supersys->effectiveparticles);
    }

    effectiveparticles = maxparticles;
    if (maxparticlelife > mintimebetweenemission)
        effectiveparticles += 0x20;
}
}

namespace NRadEngine {
void CGGPUPSystem::ComputeParticleEmissionCount(float elapsed, float closestcamdist, float furthestcamdist)
{
    idata.numparticles = 0;
    idata.warmuptotal = 0;
    bursttimer -= elapsed;
    if (bursttimer <= 0.0f) {
        float burst = CMath::Abs(data->burstamount + ran.reals_() * data->burstamountvar);
        idata.emissionaccum += burst * parent->EmissionRateScale();
        bursttimer = data->timebetweenburst + ran.reals_() * data->timebetweenburstvar;
        burstcount = CMath::Max(burstcount - 1, -1);
        flags.Clear(4);
    }
    if (flags.True(4) || flags.False(2) || furthestcamdist < data->disabledistance.x || closestcamdist > data->disabledistance.y) {
        idata.emissionaccum = 0.0f;
        SetWarmedUp(0);
        return;
    }
    float meanrate = anim.particlespersec.GetValue();
    float rate = CMath::Abs(meanrate + ran.reals_() * data->particlespersecvar);
    float count = rate * elapsed;
    idata.emissionaccum += count * parent->EmissionRateScale();
    if (!supersys && flags.False(0x800) && data->warmuptime > 0.0f && flags.False(0x2000)) {
        float warmuprate = CMath::Abs(anim.particlespersec.GetValue()) * parent->EmissionRateScale();
        if (!ComputeWarmUp(idata, warmuprate, data->warmuptime))
            SetWarmedUp(1);
    }
    idata.emissionaccum = CMath::Max(idata.emissionaccum, 0.0f);
    idata.numparticles = (unsigned int)idata.emissionaccum;
    idata.emissionaccum -= (float)idata.numparticles;
    idata.numparticles += idata.warmuptotal;
}
}

namespace NRadEngine {
inline void CGGPUPSystem::UpdateAnimationCycle(float elapsed)
{
    animtime += elapsed;
    if (animtime >= data->animlength) {
        animtime = 0.0f;
        animloopcount = CMath::Max(animloopcount - 1, -1);
    }
}
}

namespace NRadEngine {
void CGGPUPSystem::Update(float elapsed, const CTransfQS &transform, unsigned int teleported, const C3Vector &leveltranslation, float closestcamdist,
                          float furthestcamdist)
{
    if (activetimer != 3.402823466e+38f)
        activetimer -= elapsed;
    if (flags.False(1)) {
        animloopcount = 0;
        burstcount = 0;
        idata.numparticles = 0;
        if (activetimer == 3.402823466e+38f)
            activetimer = 0.0f;
        active = activetimer > -0.13333334f;
        return;
    }
    CalcMaxParticles();
    ComputeParticleEmissionCount(elapsed, closestcamdist, furthestcamdist);
    UpdateAnimationCycle(elapsed);
    if (idata.numparticles) {
        float maxparticlelife = anim.particlelife.GetValue() + CMath::Abs(data->particlelifevar);
        if (activetimer == 3.402823466e+38f || activetimer < maxparticlelife)
            activetimer = maxparticlelife;
    }
    if (!burstcount || !animloopcount) {
        animloopcount = 0;
        burstcount = 0;
        flags.Clear(1);
    }
    idata.irradsampleoffs = data->irradsampleoffs * transform.Q();
    idata.sortpos = transform.T();
    C3Vector scale = transform.S();
    CQuaternion rot;
    C3Vector trans(0.0f);
    if (!IsLocalSpace()) {
        rot = transform.Q();
        trans = transform.T();
    }
    if (animtime >= 0.0f)
        anim.Update(elapsed, ran);
    ComputeParticleVelocity(idata, anim, scale);
    idata.particlescale = CMath::Max(scale.x, CMath::Max(scale.y, scale.z));
    C3Vector lastpos = teleported ? trans : idata.pos;
    idata.pos = trans;
    if (elapsed > 0.0f) {
        idata.lastpos = lastpos;
        if (!IsLocalSpace())
            idata.lastpos += leveltranslation;
        idata.lastbasisx = idata.basisx;
        idata.lastbasisz = idata.basisz;
        idata.lastemitoffs = idata.emitoffs;
        idata.emittervel = (lastpos - idata.pos) / elapsed;
    }
    C3Vector emitouterrad = anim.emitouterrad.GetValue() * scale;
    C3Vector emitinnerrad = anim.emitinnerrad.GetValue() * scale;
    C3Vector emitoffs = anim.emitoffs.GetValue() * scale;
    idata.basisz = C3Vector::unitz * rot;
    idata.basisx = C3Vector::unitx * rot;
    idata.emitoffs = emitoffs;
    idata.emitouterrad = C3Vector::Max(emitouterrad, emitinnerrad);
    idata.emitinnerrad = C3Vector::Min(emitouterrad, emitinnerrad);
    C3Vector emitterscale = parent->EmitterScale();
    idata.emitouterrad *= emitterscale;
    idata.emitinnerrad *= emitterscale;
    if (!supersys) {
        if (data->flags.True(0x10)) {
            C3Vector mid = (idata.lastpos + idata.pos) / 2.0f;
            C3Vector dir = idata.pos - mid;
            idata.emitoffs.z += -dir.Mag();
            idata.emitouterrad.z += dir.Mag();
            idata.emitinnerrad.z = 0.0f;
            if (dir.SquaredMag() != 0.0f) {
                C33Matrix m = CreateLookAt(dir.Normalized());
                idata.basisz = m.Row2();
                idata.basisx = m.Row0();
            }
        } else if (data->flags.True(8)) {
            C3Vector dir = idata.pos - idata.lastpos;
            dir.z += 1.1920929e-07f;
            C33Matrix m = CreateLookAt(dir.Normalized());
            idata.basisz = m.Row2();
            idata.basisx = m.Row0();
        }
    }
    if (teleported) {
        idata.lastpos = idata.pos;
        idata.lastbasisx = idata.basisx;
        idata.lastbasisz = idata.basisz;
        idata.lastemitoffs = idata.emitoffs;
    }
    active = burstcount > 0 || animloopcount > 0 || activetimer > -0.13333334f;
}
}

namespace NRadEngine {
inline void CGGPUPSystem::Render()
{
    CGlobal<CGAutoExposureCS> autoexposure(0);
    float intensity = anim.expsphereint.GetValue();
    float radius = anim.expsphererad.GetValue();
    autoexposure->AddExposureSphere(idata.pos, radius, intensity);
}
}

namespace NRadEngine {
int CGGPUPSystem::Load(CGGPUParticleEffectInstance &parent_, const SGGPUPSystemData &data_, const CSimpleTable<CQuantizerInstance> &qtzrs,
                       const CSimpleTable<CGTexture> &textures, const CSimpleTable<CGDynamicInstanceInstance> &instances,
                       const CGRenderUniformsContext *ructxt, unsigned int randseed, CGGPUPSystem *supersys_)
{
    parent = &parent_;
    data = &data_;
    supersys = supersys_;
    ran.SetSeed(randseed);
    anim.Init(data->animdata, qtzrs, data->animlength, ran);

    quantizers[eForceX] = GetQuantizerByIndex(data->force.qtzidx[0], qtzrs);
    quantizers[eForceY] = GetQuantizerByIndex(data->force.qtzidx[1], qtzrs);
    quantizers[eForceZ] = GetQuantizerByIndex(data->force.qtzidx[2], qtzrs);
    quantizers[eDrag] = GetQuantizerByIndex(data->drag.qtzidx, qtzrs);
    quantizers[eNoiseSpeed] = GetQuantizerByIndex(data->noisespeed.qtzidx, qtzrs);
    quantizers[eNoiseAmount] = GetQuantizerByIndex(data->noiseamt.qtzidx, qtzrs);
    quantizers[eColor] = GetQuantizerByIndex(data->colorqtzidx, qtzrs);
    quantizers[eAlpha] = GetQuantizerByIndex(data->alphaqtzidx, qtzrs);
    switch (ParticleType()) {
    case eBillboardSprites:
        quantizers[eSizeX] = GetQuantizerByIndex(data->billboard.size.qtzidx[0], qtzrs);
        quantizers[eSizeY] = GetQuantizerByIndex(data->billboard.size.qtzidx[1], qtzrs);
        quantizers[eScale] = GetQuantizerByIndex(data->billboard.scale.qtzidx, qtzrs);
        quantizers[eSpinDamp] = GetQuantizerByIndex(data->billboard.spindamp.qtzidx, qtzrs);
        quantizers[eTexScaleX] = GetQuantizerByIndex(data->billboard.texscale.qtzidx[0], qtzrs);
        quantizers[eTexScaleY] = GetQuantizerByIndex(data->billboard.texscale.qtzidx[1], qtzrs);
        quantizers[eTexOffsetX] = GetQuantizerByIndex(data->billboard.texoffs.qtzidx[0], qtzrs);
        quantizers[eTexOffsetY] = GetQuantizerByIndex(data->billboard.texoffs.qtzidx[1], qtzrs);
        quantizers[eTexRot] = GetQuantizerByIndex(data->billboard.texrot.qtzidx, qtzrs);
        quantizers[eFlowMapScaleX] = GetQuantizerByIndex(data->billboard.flowmapscale.qtzidx[0], qtzrs);
        quantizers[eFlowMapScaleY] = GetQuantizerByIndex(data->billboard.flowmapscale.qtzidx[1], qtzrs);
        quantizers[eFlowMapOffsetX] = GetQuantizerByIndex(data->billboard.flowmapoffs.qtzidx[0], qtzrs);
        quantizers[eFlowMapOffsetY] = GetQuantizerByIndex(data->billboard.flowmapoffs.qtzidx[1], qtzrs);
        quantizers[eFlowMapRot] = GetQuantizerByIndex(data->billboard.flowmaprot.qtzidx, qtzrs);
        quantizers[eFlipbookPlayback] = GetQuantizerByIndex(data->billboard.fbplaybkqtzidx, qtzrs);
        quantizers[eNormalIntensity] = GetQuantizerByIndex(data->billboard.normalintensity.qtzidx, qtzrs);
        quantizers[eSpecIntensity] = GetQuantizerByIndex(data->billboard.specintensity.qtzidx, qtzrs);
        quantizers[eEmissiveIntensity] = GetQuantizerByIndex(data->billboard.emissiveintensity.qtzidx, qtzrs);
        quantizers[eFlowMapIntensity] = GetQuantizerByIndex(data->billboard.flowmapintensity.qtzidx, qtzrs);
        diffusetexture = GetTextureByIndex(data->billboard.diffusetexidx, textures);
        normaltexture = GetTextureByIndex(data->billboard.normaltexidx, textures);
        speculartexture = GetTextureByIndex(data->billboard.spectexidx, textures);
        emissivetexture = GetTextureByIndex(data->billboard.emissivetexidx, textures);
        flowmaptexture = GetTextureByIndex(data->billboard.flowmaptexidx, textures);
        RAD_ASSERT(diffusetexture != nullptr || data->flags.False(1));
        break;
    case eMesh:
        quantizers[eMeshScale] = GetQuantizerByIndex(data->mesh.scale.qtzidx, qtzrs);
        quantizers[eMeshSpinDamp] = GetQuantizerByIndex(data->mesh.spindamp.qtzidx, qtzrs);
        quantizers[eMeshSeqPlayback] = GetQuantizerByIndex(data->mesh.seqplaybackqtzidx, qtzrs);
        break;
    case eRibbon:
        quantizers[eRibbonWidth] = GetQuantizerByIndex(data->ribbon.width.qtzidx, qtzrs);
        diffusetexture = GetTextureByIndex(data->ribbon.diffusetexidx, textures);
        break;
    }
    emittertexture = GetTextureByIndex(data->emittertexidx, textures);

    animtime = -CMath::Abs(data->animdelay);
    animloopcount = data->animloopcount;
    bursttimer = data->emitdelay;
    burstcount = data->burstcount;
    flags.SetTo(4, bursttimer > 0.0f);
    flags.SetTo(1, data->flags.True(1));
    active = flags.True(1);
    activetimer = active ? 3.402823466e+38f : -0.13333334f;

    const unsigned __int64 numinstances = data->mesh.nummeshes;
    if (ParticleType() == eMesh && numinstances > 0) {
        unsigned __int64 nummeshes = 0;
        for (unsigned __int64 i = 0; i < numinstances; ++i) {
            unsigned __int64 instidx = data->mesh.meshindices[i];
            const CGDynamicInstanceInstance &inst = instances[instidx];
            nummeshes += inst.Resource()->MeshListData().meshes.Used();
        }
        meshes.InitConstruct(nummeshes, 0, CMemoryContext::CurrentPtr());
        meshes.SetUsed(0);

        unsigned __int64 probeidx = 0;
        const SGProbeResources *defprobes = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
        const SGLightMapTextures *deflightmaps = CGLightMaps::GetDefaultLightMaps();
        meshtranspflags = 0;
        meshshadowflags = 0;
        for (unsigned __int64 i = 0; i < numinstances; ++i) {
            unsigned __int64 instidx = data->mesh.meshindices[i];
            const CGDynamicInstanceInstance &inst = instances[instidx];
            const CGLightMaps &lightmaps = inst.LightMaps();
            const SGLightMapTextures *lightmaptextures = lightmaps.LightMaps();
            const unsigned __int64 numlightmaps = lightmaps.NumLightMaps();
            const unsigned __int64 meshesininst = inst.Resource()->MeshListData().meshes.Used();
            for (unsigned __int64 j = 0; j < meshesininst; ++j) {
                meshes.Grow();
                CGMesh &mesh = meshes.GetLast();
                SGMeshInit meshinit;
                meshinit.dyninstlist = inst.Resource();
                meshinit.specprobes = defprobes;
                meshinit.bonecache = nullptr;
                meshinit.scenematerials = &inst.Materials();
                meshinit.shadersets = &inst.ShaderSets();
                meshinit.drawdataallocator = nullptr;
                meshinit.dirlightbuffer = nullptr;
                meshinit.meshidx = j;
                meshinit.enablepropedit = 0;
                meshinit.instanced = 1;
                meshinit.dynamicinstancing = 1;
                meshinit.sortbias = data->sortdepthbias;
                meshinit.transfcbuffer = &ructxt->TransformUniforms().ConstantBuffer();
                meshinit.irrcbuffer = &CGIrradianceVolumes::GetDefaultIrradianceCB();
                meshinit.reflcbuffer = &ructxt->ReflectionProbesUniforms().ConstantBuffer();
                RAD_RETURN_ON_ERROR(mesh.Initialize(meshinit));

                unsigned __int64 lmindex = mesh.LightMapIndex();
                if (lmindex < numlightmaps)
                    mesh.SetLightMap(&lightmaptextures[lmindex]);
                else
                    mesh.SetLightMap(deflightmaps);

                CTableXT<CGDrawDataSet> &drawdatasets = mesh.DrawDataSets();
                for (unsigned __int64 k = 0; k < drawdatasets.Used(); ++k) {
                    CGDrawDataSet &drawdataset = drawdatasets[k];
                    unsigned int t = CGMaterial::IsTransparentMaterialType(drawdataset.MaterialType());
                    unsigned int shadow = drawdataset.EnableShadow();
                    meshtranspflags.Set(t << instidx);
                    meshshadowflags.Set(shadow << instidx);
                }
            }
        }
    }
    CalcMaxParticles();
    return 0;
}
}

namespace NRadEngine {
int CGGPUPSystem::Unload()
{
    for (unsigned __int64 i = 0; i < meshes.Used(); ++i) {
        CGMesh &mesh = meshes[i];
        RAD_RETURN_ON_ERROR(mesh.Shutdown());
        CMemory::Destruct(&mesh);
    }
    meshes.Reset(0);
    return 0;
}
}

namespace NRadEngine {
void CGGPUPSystem::Reset()
{
    idata.numparticles = 0;
    idata.emissionaccum = 0.0f;
    anim.Reset(ran);
    animtime = -CMath::Abs(data->animdelay);
    animloopcount = data->animloopcount;
    bursttimer = data->emitdelay;
    burstcount = data->burstcount;
    flags.SetFlags(2);
    flags.SetTo(4, bursttimer > 0.0f);
    flags.SetTo(1, data->flags.True(1));
    active = flags.True(1);
    activetimer = active ? 3.402823466e+38f : -0.13333334f;
}
}

namespace NRadEngine {
int CGGPUParticleEffectInstance::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    RAD_ASSERT(!Loaded());
    RAD_RETURN_ON_ERROR(LoadResource<CGPUParticleEffectResource>(assetid, 0));
    const CGGPUParticleEffectData &effectdata = EffectData();

    const unsigned __int64 numqtz = effectdata.QuantizerIDs().Used();
    qtzinstances.InitConstruct(numqtz, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < numqtz; ++i) {
        CQuantizerInstance &q = qtzinstances[i];
        RAD_RETURN_ON_ERROR(q.Load(effectdata.QuantizerIDs()[i], 1));
    }

    const unsigned __int64 numtex = effectdata.TextureIDs().Used();
    texinstances.InitConstruct(numtex, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < numtex; ++i) {
        CGTexture &t = texinstances[i];
        RAD_RETURN_ON_ERROR(t.Load(effectdata.TextureIDs()[i], 1));
    }

    const unsigned __int64 numinstances = effectdata.InstanceIDs().Used();
    instdata.InitConstruct(numinstances, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < numinstances; ++i) {
        CGDynamicInstanceInstance &inst = instdata[i];
        inst.SetMaxTexStreamingSamples(2);
        RAD_RETURN_ON_ERROR(inst.LoadAndInit(effectdata.InstanceIDs()[i], 0));
    }

    if (numinstances > 0) {
        ructxt = RAD_NEW(CGRenderUniformsContext)();
        ructxt->Initialize(1);
    }

    const unsigned __int64 scount = EffectData().Systems().Used();
    psystems.InitConstruct(scount, 0, CMemoryContext::CurrentPtr());
    psystems.SetUsed(scount);
    CThreadData<CRandom, 0> grand;
    RAD_ASSERT(grand.Instance() != nullptr);
    for (unsigned __int64 i = 0; i < scount; ++i) {
        const SGGPUPSystemData &data = EffectData().Systems()[i];
        CGGPUPSystem *supersys = nullptr;
        if (data.supersystem != 0xffffffff) {
            RAD_ASSERT(data.supersystem != i);
            supersys = &psystems[data.supersystem];
        }
        RAD_RETURN_ON_ERROR(psystems[i].Load(*this, data, qtzinstances, texinstances, instdata, ructxt, grand->uint32_(), supersys));
    }
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CGGPUParticleEffectInstance::Unload(unsigned int recursiveunload)
{
    RAD_ASSERT(Loaded());
    for (unsigned __int64 i = 0; i < psystems.Used(); ++i)
        RAD_RETURN_ON_ERROR(psystems[i].Unload());
    psystems.Reset(0);
    for (unsigned __int64 i = 0; i < qtzinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(qtzinstances[i].Unload(1));
    qtzinstances.Reset(0);
    for (unsigned __int64 i = 0; i < texinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(texinstances[i].Unload(1));
    texinstances.Reset(0);
    if (ructxt) {
        ructxt->Shutdown();
        RAD_DELETE(ructxt);
        ructxt = nullptr;
    }
    for (unsigned __int64 i = 0; i < instdata.Used(); ++i)
        RAD_RETURN_ON_ERROR(instdata[i].UnloadAndShutdown());
    instdata.Reset(0);
    return CResourceInstance::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CGGPUParticleEffectInstance::Initialize()
{
    speed = 1.0f;
    time = 0.0f;
    for (unsigned __int64 i = 0; i < qtzinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(qtzinstances[i].Initialize());
    for (unsigned __int64 i = 0; i < texinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(texinstances[i].Initialize());
    RAD_RETURN_ON_ERROR(CResourceInstance::Initialize());
    Reset(0);
    return 0;
}
}

namespace NRadEngine {
int CGGPUParticleEffectInstance::Shutdown()
{
    if (renderer) {
        for (unsigned __int64 i = 0; i < psystems.Used(); ++i) {
            renderer->RemovePSystem(psystems[i]);
            psystems[i].SetConstantsID(0xffffffffffffffff);
        }
        renderer = 0;
    }
    for (unsigned __int64 i = 0; i < qtzinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(qtzinstances[i].Shutdown());
    for (unsigned __int64 i = 0; i < texinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(texinstances[i].Shutdown());
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::Reset(unsigned int kill)
{
    speed = 1.0f;
    time = 0.0f;
    emissionratescale = 1.0f;
    particlelifescale = 1.0f;
    spawncolor = C4Vector(1.0f);
    colorscale = C4Vector(1.0f);
    emitterscale = C3Vector(1.0f);
    forcescale = C3Vector(1.0f);
    localforcescale = 1.0f;
    for (auto& system : psystems)
        system.Reset();
    if (kill)
        KillParticles();
    SetTeleported(1);
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::Render()
{
    if (Enabled() && QualityEnabled()) {
        for (unsigned __int64 i = 0; i < psystems.Used(); ++i)
            psystems[i].Render();
        for (auto &inst : instdata) {
            inst.TextureStreaming().ResetSamplePositions();
            inst.TextureStreaming().AddSamplePosition(C3Vector(0.1f, 0.0f, 0.0f), CSphere(C3Vector(0.0f), 1.0f));
        }
    }
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::Update(float elapsed, const CTransfQS &transform_)
{
    if (!QualityEnabled())
        return;
    prevtransform = transform;
    transform = transform_;
    CGlobal<CGRenderer> grenderer(0);
    RAD_ASSERT(grenderer.Valid());
    const C3Vector pos = EffectData().VisibilityBox().offset * transform;
    float closestcam = 3.402823466e+38f;
    float furthestcam = 0.0f;
    for (unsigned __int64 i = 0; i < CGRenderConfig::NumActiveViewports(); ++i) {
        const C3Vector campos = grenderer->GetViewInv(i, eRenderViewMono).Row3AsVec3();
        float camdist2 = (campos - pos).SquaredMag();
        closestcam = CMath::Min(closestcam, camdist2);
        furthestcam = CMath::Max(furthestcam, camdist2);
    }
    closestcam = CMath::Sqrt(closestcam);
    furthestcam = CMath::Sqrt(furthestcam);
    C3Vector leveltrans(0.0f);
    if (renderer)
        leveltrans = renderer->ParticleOffset();
    for (auto &system : psystems)
        system.Update(elapsed * speed, transform, teleported, leveltrans, closestcam, furthestcam);
    time += elapsed;
    SetTeleported(0);
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::PostUpdate()
{
    if (!QualityEnabled())
        return;
    CGlobal<CGGPUPSystemRenderer> psysrenderer(0);
    RAD_ASSERT(psysrenderer.Instance() != nullptr);
    RAD_ASSERT(renderer == nullptr || renderer == psysrenderer);
    renderer = psysrenderer;
    for (auto &system : psystems)
        if (system.HasActivity() && system.HasEmitted())
            renderer->AddPSystem(system);
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::SetVisible(unsigned int visible)
{
    for (unsigned __int64 i = 0; i < psystems.Used(); ++i)
        psystems[i].SetVisible(visible);
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::KillParticles()
{
    if (renderer) {
        for (unsigned __int64 i = 0; i < psystems.Used(); i++)
            renderer->KillParticles(psystems[i]);
    }
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::QueryIrradiance()
{
    if (!QualityEnabled())
        return;
    if (!InstanceData().Used())
        return;
    CGlobal<CGLevelCache> levelcache(0);
    const SGGPUParticleVisBox &visbox = EffectData().VisibilityBox();
    const C3Vector pos = visbox.offset * transform;
    SGIrradianceQuery qry;
    qry.Reset();
    levelcache->QueryIrradiance(pos, qry, 0xffffffff);
    for (unsigned __int64 i = 0; i < psystems.Used(); ++i) {
        const CSimpleTable<CGMesh> &meshes = psystems[i].Meshes();
        for (unsigned __int64 j = 0; j < meshes.Used(); ++j) {
            CGMesh &mesh = meshes[j];
            mesh.SetIrradiance(qry);
        }
    }
}
}

namespace NRadEngine {
unsigned int CGGPUParticleEffectInstance::NeedsReflectionProbes() const
{
    if (instdata.Used() > 0)
        return 1;
    for (unsigned __int64 i = 0; i < psystems.Used(); i++) {
        const CGGPUPSystem &system = psystems[i];
        const CGGPUPSystem::EParticleType type = system.ParticleType();
        if ((type == CGGPUPSystem::eBillboardSprites || type == CGGPUPSystem::eRibbon) && system.SpecularTexture())
            return 1;
        else if (system.ParticleType() == CGGPUPSystem::eMesh)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
C3Vector operator*(const C3Vector &, const CTransfQS &);

void CGGPUParticleEffectInstance::ApplyReflectionProbes()
{
    if (!(qualitylevels & CGRenderConfig::ParticleQualityLevel()))
        return;

    reflprobes = nullptr;
    reflprobeidx = -1;

    if (!NeedsReflectionProbes())
        return;

    const SGGPUParticleVisBox & visbox = *static_cast<const CGPUParticleEffectResource *>(resource)->data.visbox;
    CSphere sphere(visbox.offset * transform, visbox.size.Mag());

    CGlobal<CGLevelCache> levelcache(0);
    reflprobes = levelcache->GetReflectionProbe(sphere, 0, reflprobeidx, 0xffffffff);

    for (unsigned __int64 i = 0; i < psystems.Used(); ++i)
    {
        CGGPUPSystem & psystem = psystems[i];
        for (unsigned __int64 j = 0; j < psystem.meshes.Used(); ++j)
            psystem.meshes[j].SetReflectionProbeMap(reflprobes, 0);
    }
}
}

namespace NRadEngine {
void CGGPUParticleEffectInstance::AddRenderUniformsContext(::NRadEngine::CGRenderer &renderer) const
{
    if (ructxt && (qualitylevels & ::NRadEngine::CGRenderConfig::ParticleQualityLevel()))
    {
        ::NRadEngine::C44Matrix transf;
        transf.a0 = transf.b1 = transf.c2 = transf.d3 = 1.0f;
        transf.a1 = transf.a2 = transf.a3 = transf.b0 = transf.b2 = transf.b3
                  = transf.c0 = transf.c1 = transf.c3 = transf.d0 = transf.d1 = transf.d2 = 0.0f;
        ructxt->SetWorldTransform(transf, transf, 0xffffffff);
        renderer.AddRenderUniformsContext(ructxt);
    }
}
}

namespace NRadEngine {
inline unsigned int CGGPUParticleEffectInstance::QualityEnabled() const { return (qualitylevels & CGRenderConfig::ParticleQualityLevel()) ? 1 : 0; }
}

namespace NRadEngine {
const float CGGPUPSystem::kTimeUntilInactive = 0.13333334f;
}
