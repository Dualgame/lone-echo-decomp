#include "engine/libs/components/cparticlecs.h"
#include "components/cparticlecs.h"
#include "nodes/cgpuparticlesystemnode.h"
#include "components/ccomponentsystem.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "components/cmodelcs.h"
#include "scene/cparticleeffectmanager.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace  {
struct SInitParticleCI {
public:
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::CModelCS * mcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitParticleCI) == 16, "sizeof NRadEngine::SInitParticleCI");
static_assert(offsetof(::NRadEngine::SInitParticleCI, tcs) == 0, "offsetof NRadEngine::SInitParticleCI::tcs");
static_assert(offsetof(::NRadEngine::SInitParticleCI, mcs) == 8, "offsetof NRadEngine::SInitParticleCI::mcs");

#include "game/cgamesavestream.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
int SParticleCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle)
{
    float emissionratescale = 1.0f;
    float particlelifescale = 1.0f;
    float colorscaler = 1.0f;
    float colorscaleg = 1.0f;
    float colorscaleb = 1.0f;
    float alphascale = 1.0f;
    C3Vector emitterscale(1.0f, 1.0f, 1.0f);
    C3Vector particlescale(1.0f, 1.0f, 1.0f);
    C3Vector forcescale(1.0f, 1.0f, 1.0f);
    float localforcescale = 1.0f;
    if (effect.Valid()) {
        const CGGPUParticleEffectInstance &inst = effect.Get()->ParticleEffect();
        emissionratescale = inst.EmissionRateScale();
        particlelifescale = inst.ParticleLifeScale();
        colorscaler = inst.ColorScale().x;
        colorscaleg = inst.ColorScale().y;
        colorscaleb = inst.ColorScale().z;
        alphascale = inst.ColorScale().w;
        emitterscale = inst.EmitterScale();
        particlescale = inst.ParticleScale();
        forcescale = inst.ForceScale();
        localforcescale = inst.LocalForceScale();
    }
    s.Copy(emissionratescale);
    s.Copy(particlelifescale);
    s.Copy(colorscaler);
    s.Copy(colorscaleg);
    s.Copy(colorscaleb);
    s.Copy(alphascale);
    s.Copy(emitterscale);
    s.Copy(particlescale);
    s.Copy(forcescale);
    s.Copy(localforcescale);
    if (s.Loading() && effect.Valid()) {
        CGGPUParticleEffectInstance &inst = effect.Get()->ParticleEffect();
        inst.SetEmissionRateScale(emissionratescale);
        inst.SetParticleLifeScale(particlelifescale);
        inst.SetColorScale(C4Vector(colorscaler, colorscaleg, colorscaleb, alphascale));
        inst.SetEmitterScale(emitterscale);
        inst.SetParticleScale(particlescale);
        inst.SetForceScale(forcescale);
        inst.SetLocalForceScale(localforcescale);
    }
    return 0;
}
}

namespace NRadEngine {
int CParticleCS::InitParticleCI(SParticleCI &ci, const SParticleCD::SProperties &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *userdata)
{
    SInitParticleCI *init = static_cast<SInitParticleCI *>(userdata);
    if (cd.assetname == kEmptySymbol)
        return 0;
    ci.dataidx = dataidx;
    CTransfQS transform;
    CQuaternion qx = CQuaternion::QFromAngleAxis(cd.rotx * 0.0174532924f, C3Vector(1.0f, 0.0f, 0.0f));
    CQuaternion qy = CQuaternion::QFromAngleAxis(cd.roty * 0.0174532924f, C3Vector(0.0f, 1.0f, 0.0f));
    CQuaternion qz = CQuaternion::QFromAngleAxis(cd.rotz * 0.0174532924f, C3Vector(0.0f, 0.0f, 1.0f));
    transform.SetT(C3Vector(cd.offsetx, cd.offsety, cd.offsetz));
    transform.SetQ(qz * (qy * qx));
    transform.SetS(C3Vector(cd.scalex, cd.scaley, cd.scalez));
    CGlobal<CParticleEffectManager> effectmanager(0);
    ci.effect = effectmanager->CreateEffect(cd.assetname, transform, nullptr, 0);
    if (!ci.effect.Valid())
        return 0;
    SCompactPoolHandle hmodel;
    if (init->mcs)
        hmodel = init->mcs->Component(compid.actor, cd.model);
    if (init->mcs && init->mcs->IsComponentValid(hmodel)) {
        if (cd.attachment != kEmptySymbol) {
            if (cd.isrefpoint) {
                const unsigned __int64 refptidx = init->mcs->RefPointIndex(hmodel, cd.attachment);
                if (refptidx != 0xffffffffffffffff)
                    init->mcs->AttachToRefPoint(ci.effect.Get(), hmodel, refptidx, 0);
                else
                    init->mcs->AttachToModel(ci.effect.Get(), hmodel);
            } else {
                const unsigned int jointidx = init->mcs->JointIndex(hmodel, cd.attachment);
                if (jointidx != 0xffffffff)
                    init->mcs->AttachToJoint(ci.effect.Get(), hmodel, jointidx);
                else
                    init->mcs->AttachToModel(ci.effect.Get(), hmodel);
            }
        } else {
            init->mcs->AttachToModel(ci.effect.Get(), hmodel);
        }
    } else {
        SCompactPoolHandle tranf = init->tcs->Component(compid.actor, kEmptySymbol);
        init->tcs->Attach(tranf, ci.effect.Get());
    }
    ci.effect->SetIgnoreParentRotation(cd.ignoreattachrot);
    CGGPUParticleEffectInstance &inst = ci.effect->ParticleEffect();
    inst.SetEmissionRateScale(cd.emissionratescale);
    inst.SetParticleLifeScale(cd.particlelifescale);
    inst.SetColorScale(C4Vector(cd.colorscaler, cd.colorscaleg, cd.colorscaleb, cd.alphascale));
    inst.SetEmitterScale(C3Vector(cd.emissionvolscalex, cd.emissionvolscaley, cd.emissionvolscalez));
    inst.SetParticleScale(C3Vector(cd.particlescalex, cd.particlescaley, cd.particlescalez));
    inst.SetForceScale(C3Vector(cd.forcescalex, cd.forcescaley, cd.forcescalez));
    inst.SetLocalForceScale(cd.localforcescale);
    inst.SetVisible(0);
    return 0;
}
}

namespace NRadEngine {
int CParticleCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CParticleCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
void CParticleCS::OnComponentEnabled(SCompactPoolHandle h)
{
    auto* node = components.Get(h).effect.node;
    if (node)
        node->particleeffect.SetVisible(1);
}
}

namespace NRadEngine {
void CParticleCS::OnComponentDisabled(SCompactPoolHandle h)
{
    auto* node = components.Get(h).effect.node;
    if (node)
        node->particleeffect.SetVisible(0);
}
}

namespace NRadEngine {
CParticleCS::CParticleCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}

namespace NRadEngine {
CParticleCS::~CParticleCS() {}
}

namespace NRadEngine {
int CParticleCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    SInitParticleCI compinit;
    compinit.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit.tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cparticlecs.cpp", 225,
                                          RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CParticleCS::Initialize");
    compinit.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();

    return InitializeComponentsFromData(datatable, components, &CParticleCS::InitParticleCI, &compinit);
}
}

namespace NRadEngine {
int CParticleCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CParticleEffectNodeHandle &effect = components.entries[i].effect;
        if (effect.node)
            CGlobal<CParticleEffectManager>::Instance()->DestroyEffect(effect);
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CParticleCS::SetEmissionRateScale(SCompactPoolHandle handle, float v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetEmissionRateScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetParticleLifeScale(SCompactPoolHandle handle, float v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetParticleLifeScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetColorScale(SCompactPoolHandle handle, C4Vector v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetColorScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetAlphaScale(SCompactPoolHandle handle, float alpha)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid()) {
        C4Vector color = effect->ParticleEffect().ColorScale();
        color.w = alpha;
        effect->ParticleEffect().SetColorScale(color);
    }
}
}

namespace NRadEngine {
void CParticleCS::SetEmitterScale(SCompactPoolHandle handle, C3Vector v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetEmitterScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetParticleScale(SCompactPoolHandle handle, C3Vector v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetParticleScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetForceScale(SCompactPoolHandle handle, C3Vector v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetForceScale(v);
}
}

namespace NRadEngine {
void CParticleCS::SetLocalForceScale(SCompactPoolHandle handle, float v)
{
    CParticleEffectNodeHandle &effect = components.Get(handle).effect;
    if (effect.Valid())
        effect->ParticleEffect().SetLocalForceScale(v);
}
}
