#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14impulsetohandtouchtypecs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphjoint.h"
#include "game/r14/r14utils/sr14constraintutils.h"

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHandTouchTypeCS::InitImpulseToHandTouchTypeCI(SR14ImpulseToHandTouchTypeCI &ci, const SR14ImpulseToHandTouchTypeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    SActor actor(cd.lookup.actorid);
    ci.touchinteract.Find(gamespace, actor, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14impulsetohandtouchtypecs.cpp", 43, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14ImpulseToHandTouchType", gamespace->ActorDisplayName(cd.lookup.actorid));
    ci.touchinteract.compsys->EnableDefaultUpdate(ci.touchinteract.Component(), 0, 0);
    return 0;
}
}
}

namespace NRadEngine {
NRadGame::CR14ImpulseToHandTouchTypeCS::CR14ImpulseToHandTouchTypeCS(const CComponentSystemInit &init)
    : CComponentSystem(init), constraintid(0xffffffffffffffffull), datatable(0) {}
}

namespace NRadEngine { namespace NRadGame {
CR14ImpulseToHandTouchTypeCS::~CR14ImpulseToHandTouchTypeCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHandTouchTypeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14ImpulseToHandTouchTypeCS::InitImpulseToHandTouchTypeCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHandTouchTypeCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ImpulseToHandTouchTypeCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ImpulseToHandTouchTypeCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14ImpulseToHandTouchTypeCS::Constraint(SCompactPoolHandle handle, unsigned __int64 iter, unsigned __int64 itercount, unsigned int prepass, SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock, SR14ConstraintUtils::SGrabConstraintState &constraintstate, SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody)
{
    SR14ImpulseToHandTouchTypeCI &ci = components.Get(handle);
    const SR14ImpulseToHandTouchTypeCD::SProperties &cd = (*datatable)[ci.dataidx];
    EArm arm = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? eLeftArm : eRightArm;
    unsigned int contested = SR14ConstraintUtils::SimpleContestedGrabTest(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), C3Vector(ci.lastgrabbedpos[arm]), 0.001f);
    playerdata.UpdateContested(arm, prepass, contested, gamespace);
    body.GoToDynamicFromFixed();
    unsigned int movehand = !prepass && constraintstate.canmoveplayer && (int)playerdata.anchor == (int)constraintstate.grabbingarm;
    unsigned int moveobject = !movehand && constraintstate.canmoveobject && playerdata.handflags[constraintstate.grabbingarm].False(4);
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    if (movehand && constraintstate.canmoveplayer) {
        CTransfQ newhandtrans = CTransfQ::Combine(constraintstate.latestheldbodytohand[arm].Inverse(), body.Frame(0));
        if (cd.flags.False(4))
            newhandtrans = CTransfQ::Combine(constraintstate.attachheldbodytohand[arm].Inverse(), body.Frame(0));
        handbody.Project(CTransfQ(newhandtrans.T(), playerdata.handori[constraintstate.grabbingarm]));
        playerdata.UpdateContested(arm, prepass, 1, gamespace);
    } else if (moveobject && constraintstate.canmoveobject) {
        CTransfQ handtrans(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (cd.flags.False(2)) {
            handtrans = SR14ConstraintUtils::ApplyDeltaFromLatestToAttach(constraintstate.ghosthandxform[arm], CTransfQ(constraintstate.attachhandtrans[arm].T()), CTransfQ(constraintstate.latesthandtrans[arm].T()));
        } else {
            handtrans = CTransfQ(constraintstate.attachhandtrans[arm].T() + (constraintstate.ghosthandxform[arm].T() - (constraintstate.attachhandtrans[arm].T() + constraintstate.latestattachtohandworld[arm])), constraintstate.ghosthandxform[arm].R());
        }
        if (cd.flags.False(4))
            handtrans = constraintstate.ghosthandxform[arm];
        C3Vector attachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), 0);
        C3Vector offset = handtrans.T() - attachgrabpos;
        C3Vector closingimpulse = SR14ConstraintUtils::ClosingImpulse(attachgrabpos, offset, body);
        CPhJoint::SResolutionJoint joint;
        joint.canmove = 1;
        joint.world = body.Frame(0);
        SR14ConstraintUtils::SetupResolutionJoint(joint, body);
        joint.ApplyImpulse(attachgrabpos, closingimpulse);
        body.Project(joint.world);
    }
    body.GoToFixedFromDynamic();
    ci.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, CTransfQ(constraintstate.attachgraboffsetlocal[arm]), 1);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ImpulseToHandTouchTypeCS::EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
void CR14ImpulseToHandTouchTypeCS::DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
}}
