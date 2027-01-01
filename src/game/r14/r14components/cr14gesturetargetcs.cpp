#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14gesturetargetcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
namespace NRadGame {
int CR14GestureTargetCS::InitGestureTargetCI(SR14GestureTargetCI &ci, const SR14GestureTargetCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.transformhandle.Find(gamespace, compid.actor, compid.componentname);
    if (!ci.transformhandle.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14gesturetargetcs.cpp", 45, RAD_SYM("RAD:DATA ERROR"), "Could not find CTransformCS on '%s', with component '%s'  required by R14GestureTargetCS.", gamespace->ActorDisplayName(compid.actor), compid.componentname.String());
    CTransformCS *tcs = ci.transformhandle.ComponentSystem<CTransformCS>()->GetST();
    RAD_ASSERT(tcs != nullptr);
    unsigned int attached = 0;
    if (cd.jointname != kEmptySymbol) {
        CComponentHandle<CModelCS> modelhandle;
        modelhandle.Find(gamespace, compid.actor, kEmptySymbol);
        if (modelhandle.Valid()) {
            CModelCS *mcs = modelhandle.ComponentSystem<CModelCS>()->GetST();
            RAD_ASSERT(mcs != nullptr);
            unsigned int jointidx = mcs->JointIndex(modelhandle.Component(), cd.jointname);
            if (jointidx != 0xffffffff) {
                tcs->AttachToJoint(ci.transformhandle.Component(), modelhandle, cd.jointname, eAttachOffsetSnap, CTransfQ::identity, 1);
                attached = 1;
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to find a joint named '%s' on the model for actor '%s', when initializing R14GestureTarget.", cd.jointname.String(), gamespace->ActorDisplayName(compid.actor)); } while (0);
            }
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Could not find CModelCS on actor '%s' even though a joint name '%s' was specified for its R14GestureTarget.", gamespace->ActorDisplayName(compid.actor), cd.jointname.String()); } while (0);
        }
    }
    if (!attached) {
        CComponentHandle<CTransformCS> actortransformhandle;
        actortransformhandle.Find(gamespace, compid.actor, kEmptySymbol);
        if (!actortransformhandle.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14gesturetargetcs.cpp", 92, RAD_SYM("RAD:DATA ERROR"), "Could not find a valid CTransformCS on actor '%s'  which is required by R14GestureTargetCS.", gamespace->ActorDisplayName(compid.actor));
        tcs->AttachToTransform(ci.transformhandle.Component(), actortransformhandle, eAttachOffsetAuto, CTransfQ::identity, 1);
    }
    ci.dataidx = dataidx;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14GestureTargetCS::OnComponentRecycled(SCompactPoolHandle h) { components.Get(h).transformhandle.comp.generation++; }
}
}

namespace NRadEngine { namespace NRadGame {
CR14GestureTargetCS::CR14GestureTargetCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}}

namespace NRadEngine { namespace NRadGame {
CR14GestureTargetCS::~CR14GestureTargetCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14GestureTargetCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14GestureTargetCS::InitGestureTargetCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14GestureTargetCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
CFixedTable<CSymbol64, 3> CR14GestureTargetCS::AnyTargetLookingAtTransform(CTransfQ transform, float dot) const
{
    CFixedTable<CSymbol64, 3> targets;
    for (unsigned short idx = 0; idx < components.numenabled; ++idx) {
        const SR14GestureTargetCI &ci = components.entries[idx];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(idx);
        CTransfQ targettransform = ci.transformhandle.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.transformhandle.Component());
        C3Vector targetpos = targettransform.T();
        C3Vector targetforward = targettransform.R().LeftMultUnitZ();
        C3Vector transformpos = transform.T();
        C3Vector targettotransform = transformpos - targetpos;
        targettotransform.Normalize();
        float dotresult = C3Vector::Dot(targetforward, targettotransform);
        if (dotresult > dot && !targets.Full())
            targets.Grow(ActorNodeID(hcomp));
    }
    return targets;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CFixedTable<CSymbol64, 3> CR14GestureTargetCS::TransformLookingAtAnyTarget(CTransfQ transform, float dot) const
{
    CFixedTable<CSymbol64, 3> targets;
    for (unsigned short idx = 0; idx < components.numenabled; ++idx) {
        const SR14GestureTargetCI &ci = components.entries[idx];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(idx);
        CTransfQ targettransform = ci.transformhandle.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.transformhandle.Component());
        C3Vector targetpos = targettransform.T();
        C3Vector transformpos = transform.T();
        C3Vector transformforward = transform.R().LeftMultUnitZ();
        if ((targetpos - transformpos).Mag() > 6.0f)
            continue;
        C3Vector targettotransform = targetpos - transformpos;
        targettotransform.Normalize();
        float dotresult = C3Vector::Dot(transformforward, targettotransform);
        if (dotresult > dot && !targets.Full())
            targets.Grow(ActorNodeID(hcomp));
    }
    return targets;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14GestureTargetCS::TransformLookingAtAnyTarget(C3Vector position, C3Vector forward, float dot) const
{
    unsigned int looking = 0;
    for (unsigned __int64 idx = 0; idx < components.numenabled; ++idx) {
        const SR14GestureTargetCI &ci = components.entries[idx];
        CTransfQ targettransform = ci.transformhandle.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.transformhandle.Component());
        C3Vector targetpos = targettransform.T();
        C3Vector targettotransform = targetpos - position;
        targettotransform.Normalize();
        float dotresult = C3Vector::Dot(forward, targettotransform);
        if (dotresult > dot) {
            looking = 1;
            break;
        }
    }
    return looking;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14GestureTargetCS::DebugRender(CTransfQ) const {}
}}

namespace NRadEngine {
static C3Vector kRedColor(1.0f, 0.0f, 0.0f);
static C3Vector kOrangeColor(1.0f, 0.549019635f, 0.0f);
static C3Vector kGreenColor(0.0f, 1.0f, 0.0f);
static C3Vector kWhiteColor(1.0f, 1.0f, 1.0f);
}
