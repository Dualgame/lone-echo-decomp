#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "script/nodes/cparticleeffectnode.h"
#include "nodes/clevel.h"
#include "nodes/cnode3d.h"
#include "presence/cpresence.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/nodes/cnode3d.h"
#include "numerics/ctransf.h"
#include "numerics/cquaternion.h"
#include "engine/libs/scene/cparticleeffectmanager.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"

namespace NRadEngine {
CTransfQS CalculateTransform(const SParticleEffectNodeData &data)
{
    const CQuaternion qx = CQuaternion::QFromAngleAxis(data.rotx * 0.0174532924f, C3Vector(1.0f, 0.0f, 0.0f));
    const CQuaternion qy = CQuaternion::QFromAngleAxis(data.roty * 0.0174532924f, C3Vector(0.0f, 1.0f, 0.0f));
    const CQuaternion qz = CQuaternion::QFromAngleAxis(data.rotz * 0.0174532924f, C3Vector(0.0f, 0.0f, 1.0f));
    CTransfQS transf(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    transf.SetT(C3Vector(data.offsetx, data.offsety, data.offsetz));
    transf.SetQ(qz * (qy * qx));
    transf.SetS(C3Vector(data.scalex, data.scaley, data.scalez));
    return transf;
}
}

namespace NRadEngine {

void FindPrimaryLevel(CNode3D *parent, CLevel *&level) {
    CPresence *child = parent->Children().Head();
    while (child) {
        if (child->IsA(RAD_SYM("CNode3D"), CLevel::Identity_())) {
            CLevel *clevel = static_cast<CLevel *>(child);
            if (clevel->IsPrimary()) {
                level = clevel;
                return;
            }
            if (level == 0 || (clevel->IsActive() && !level->IsActive())) {
                level = clevel;
            }
        }
        FindPrimaryLevel(static_cast<CNode3D *>(child), level);
        if (level != 0 && level->IsPrimary()) {
            return;
        }
        child = child->Next();
    }
}

}

namespace NRadEngine {
void CParticleEffectNode::UpdateParams(const SParticleEffectNodeData &data) {
    CGGPUParticleEffectInstance &inst = effect->ParticleEffect();
    inst.SetEmissionRateScale(data.emissionratescale);
    inst.SetParticleLifeScale(data.particlelifescale);
    inst.SetColorScale(C4Vector(data.colorscaler, data.colorscaleg, data.colorscaleb, data.alphascale));
    inst.SetSpawnColor(C4Vector(data.spawncolorr, data.spawncolorg, data.spawncolorb, data.spawnalpha));
    inst.SetEmitterScale(C3Vector(data.emissionvolscalex, data.emissionvolscaley, data.emissionvolscalez));
    inst.SetParticleScale(C3Vector(data.particlescalex, data.particlescaley, data.particlescalez));
    inst.SetForceScale(C3Vector(data.forcescalex, data.forcescaley, data.forcescalez));
    inst.SetViewportMask(data.viewportmask);
}
}

namespace NRadEngine {
CParticleEffectNode::CParticleEffectNode()
{
}
}
namespace NRadEngine {
void CParticleEffectNode::Enter(const SParticleEffectNodeData &data)
{
    CNode3D *attachnode = nullptr;
    if (data.actor != kEmptySymbol || data.attachment != kEmptySymbol)
        attachnode = Lookup<CNode3D>(data.actor, data.attachment);
    CTransfQS transform = CalculateTransform(data);
    if (attachnode && data.leavebehind) {
        CTransfQ parenttrans(C3Vector(0.0f), CQuaternion(), 1.0f);
        attachnode->ComputeLocalToWorld(parenttrans);
        attachnode = nullptr;
        if (data.ignoreattachrot)
            parenttrans.R().Identity();
        transform.Append(parenttrans);
    }
    if (!attachnode && data.origin == 1) {
        CLevel *level = nullptr;
        FindPrimaryLevel(CGlobal<CEngine>::Instance()->RootNode3D(), level);
        if (level) {
            CTransfQ leveltrans(C3Vector(0.0f), CQuaternion(), 1.0f);
            level->ComputeLocalToWorld(leveltrans);
            transform.Append(leveltrans.Inverse());
            attachnode = level;
        }
    }
    CGlobal<CParticleEffectManager> manager(nullptr);
    effect = manager->CreateEffect(data.asset, transform, attachnode, 1);
    if (!effect.Valid())
        return;
    effect->SetIgnoreParentRotation(data.ignoreattachrot);
    UpdateParams(data);
}
}

namespace NRadEngine {
void CParticleEffectNode::Exit(const SParticleEffectNodeData &data)
{
    if (effect.Valid())
        CGlobal<CParticleEffectManager>::Instance()->DestroyEffect(effect);
}
}

namespace NRadEngine {
unsigned int CParticleEffectNode::Update(const SParticleEffectNodeData &data)
{
    if (!effect.Valid())
        return 0;
    UpdateParams(data);
    if (!data.leavebehind) {
        const CTransfQS transf = CalculateTransform(data);
        effect->SetT(transf.T());
        effect->SetQ(transf.R());
        effect->SetS(transf.S());
    }
    CGGPUParticleEffectInstance &instance = effect->ParticleEffect();
    if (data.enableduration && instance.EffectTime() > data.duration) {
        if (data.killparticlesatend) {
            instance.KillParticles();
            return 0;
        }
        instance.SetVisible(0);
    }
    if (data.endwheninactive)
        return instance.HasActivity();
    return 1;
}
}
