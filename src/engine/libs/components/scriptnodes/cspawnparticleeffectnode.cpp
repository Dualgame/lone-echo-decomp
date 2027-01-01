#include "engine/libs/components/scriptnodes/cspawnparticleeffectnode.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "components/scriptnodes/cspawnparticleeffectnode.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "components/cmodelcs.h"
#include "nodes/cnode3d.h"
#include "scene/cparticleeffectmanager.h"
#include "runtime/data/csimpleshapes.h"
#include "components/cactorlodcs.h"
#include "essentials/cglobal.h"
#include "game/cgamespaceselect.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
static CTransfQS CalculateTransform(const SSpawnParticleEffectNodeData &data)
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
CTransfQ CSpawnParticleEffectNode::ComputeAttachmentTransfQ(const SSpawnParticleEffectNodeData &data) {
    CTransfQ xf = CTransfQ::identity;
    if (hmodel.Valid()) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        if (attachmentidx == (unsigned __int64)-1)
            xf = mcs->ComputeLocalToWorldTransfQ(hmodel.Component());
        else if (data.isrefpoint)
            xf = mcs->ComputeRefPointToWorldTransfQ(hmodel.Component(), attachmentidx);
        else
            xf = mcs->ComputeJointToWorldTransfQ(hmodel.Component(), (unsigned int)attachmentidx);
    } else {
        CTransformCS::MT *tcs = htransf.ComponentSystem<CTransformCS>();
        xf = tcs->ComputeLocalToWorldTransfQ(htransf.Component());
    }
    if (data.ignoreattachrot)
        xf.R().Identity();
    return xf;
}
}

namespace NRadEngine {
void CSpawnParticleEffectNode::UpdateParams(const SSpawnParticleEffectNodeData & data)
{
    CGGPUParticleEffectInstance & inst = effect->ParticleEffect();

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
CSpawnParticleEffectNode::CSpawnParticleEffectNode() : effect(0), attachmentidx((unsigned __int64)-1) {}
}

namespace NRadEngine {
void CSpawnParticleEffectNode::Enter(const SSpawnParticleEffectNodeData &data) {
    CGameSpaceSelect as_(GameSpaceMT(kEmptySymbol));
    CDefaultResourceTableSelect dfts_;
    CTransfQS transform = CalculateTransform(data);
    attachmentidx = (unsigned __int64)-1;
    ComponentHandle(hmodel, data.actor, data.model);
    if (!hmodel.Valid()) {
        if ((__int64)data.model != (__int64)kEmptySymbol || (__int64)data.attachment != (__int64)kEmptySymbol) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SpawnParticleEffect can't find actor or model ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tModel:            %s\n",
                                    context->script->name.String(), context->currentnode, data.actor.String(), data.model.String());
            } while (0);
        }
        ComponentHandle(htransf, data.actor, kEmptySymbol);
        if (!htransf.Valid() && (__int64)data.actor != (__int64)kEmptySymbol) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SpawnParticleEffect can't find actor or transform ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n",
                                    context->script->name.String(), context->currentnode, data.actor.String());
            } while (0);
        }
    } else if ((__int64)data.attachment != (__int64)kEmptySymbol) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        if (data.isrefpoint) {
            attachmentidx = mcs->RefPointIndex(hmodel.Component(), data.attachment);
            if (attachmentidx == (unsigned __int64)-1) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SpawnParticleEffect can't find refpt on actor ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tComponent:        %s\n\tRefpoint:         %s\n",
                                        context->script->name.String(), context->currentnode, data.actor.String(), data.model.String(), data.attachment.String());
                } while (0);
            }
        } else {
            attachmentidx = mcs->JointIndex(hmodel.Component(), data.attachment);
            if (attachmentidx == (unsigned int)-1) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ SpawnParticleEffect can't find joint on actor ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tComponent:        %s\n\tJoint:            %s\n",
                                        context->script->name.String(), context->currentnode, data.actor.String(), data.model.String(), data.attachment.String());
                } while (0);
                attachmentidx = (unsigned __int64)-1;
            }
        }
    }
    unsigned int attach = htransf.Valid() || hmodel.Valid();
    if (attach && data.leavebehind) {
        transform.Append(ComputeAttachmentTransfQ(data));
        hmodel.Invalidate();
        htransf.Invalidate();
        attach = 0;
    }
    CGlobal<CParticleEffectManager> effectmanager(nullptr);
    effect = effectmanager->CreateEffect(data.asset, transform, nullptr, attach == 0);
    if (!effect.Valid())
        return;
    effect->SetIgnoreParentRotation(data.ignoreattachrot);
    if (htransf.Valid()) {
        CTransformCS::MT *tcs = htransf.ComponentSystem<CTransformCS>();
        tcs->DeferredAttach(htransf.Component(), effect.Get());
    } else if (hmodel.Valid()) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        if (attachmentidx == (unsigned __int64)-1) {
            mcs->DeferredAttachToModel(effect.Get(), hmodel.Component());
        } else if (data.isrefpoint) {
            const CTransformData *refpoint = mcs->RefPoint(hmodel.Component(), attachmentidx);
            if (refpoint->parent == kEmptySymbol) {
                mcs->DeferredAttachToModel(effect.Get(), hmodel.Component());
            } else {
                mcs->DeferredAttachToJoint(effect.Get(), hmodel.Component(), mcs->JointIndex(hmodel.Component(), refpoint->parent));
            }
        } else {
            mcs->DeferredAttachToJoint(effect.Get(), hmodel.Component(), (unsigned int)attachmentidx);
        }
    }
    UpdateParams(data);
}
}

namespace NRadEngine {
void CSpawnParticleEffectNode::Exit(const SSpawnParticleEffectNodeData &data)
{
    if (!effect.Valid())
        return;

    if (hmodel.Valid() && attachmentidx != (unsigned __int64)-1) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        if (data.isrefpoint) {
            const CTransformData *refpoint = mcs->RefPoint(hmodel.Component(), attachmentidx);
            if (refpoint->parent != kEmptySymbol) {
                CNode3D *node = effect.node;
                mcs->DeferredDetachFromJoint(node, hmodel.Component());
            }
        } else {
            CNode3D *node = effect.node;
            mcs->DeferredDetachFromJoint(node, hmodel.Component());
        }
    }

    CGlobal<CParticleEffectManager> effectmanager(0);
    effectmanager->DestroyEffect(effect);
}
}

namespace NRadEngine {
unsigned int CSpawnParticleEffectNode::Update(const SSpawnParticleEffectNodeData &data)
{
    if (!effect.Valid())
        return 0;

    UpdateParams(data);
    if (!data.leavebehind) {
        CTransfQS trans = CalculateTransform(data);
        if (data.isrefpoint && attachmentidx != (unsigned __int64)-1 && hmodel.Valid()) {
            CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
            const CTransformData *refpoint = mcs->RefPoint(hmodel.Component(), attachmentidx);
            if (refpoint)
                trans.Append(refpoint->trans);
        }
        effect->SetT(trans.T());
        effect->SetQ(trans.Q());
        effect->SetS(trans.S());
    }

    CGGPUParticleEffectInstance &inst = effect->ParticleEffect();
    if (data.enableduration && inst.EffectTime() > data.duration) {
        if (data.killparticlesatend) {
            inst.KillParticles();
            return 0;
        }
        inst.SetVisible(0);
    }
    if (data.endwheninactive)
        return inst.HasActivity();
    return 1;
}
}
