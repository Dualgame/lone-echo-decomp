#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "numerics/ctransf.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "containers/ccompactpool.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
namespace NRadGame {
int CR14OrientWithHandAroundAxisTouchTypeCS::InitOrientWithHandAroundAxisTouchTypeCI(SR14OrientWithHandAroundAxisTouchTypeCI &ci, const SR14OrientWithHandAroundAxisTouchTypeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    SActor actor(cd.lookup.actorid);
    ci.touchinteract.Find(gamespace, actor, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.cpp", 45, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14OrientWithHandAroundAxisTouchType", gamespace->ActorDisplayName(cd.lookup.actorid));
    CR14TouchInteractCS *tics = ci.touchinteract.compsys;
    tics->EnableDefaultUpdate(ci.touchinteract.Component(), 0, 0);
    tics->OverrideCanMoveObject(ci.touchinteract.Component(), 1);
    ci.axis = C3Vector::zero;
    ci.axis[cd.rotationaxis] = 1.0f;
    return 0;
}
}
}

namespace NRadEngine {
NRadGame::CR14OrientWithHandAroundAxisTouchTypeCS::CR14OrientWithHandAroundAxisTouchTypeCS(const CComponentSystemInit &init)
    : CComponentSystem(init), constraintid(0xffffffffffffffffull), datatable(0) {}
}

namespace NRadEngine { namespace NRadGame {
CR14OrientWithHandAroundAxisTouchTypeCS::~CR14OrientWithHandAroundAxisTouchTypeCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14OrientWithHandAroundAxisTouchTypeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14OrientWithHandAroundAxisTouchTypeCS::InitOrientWithHandAroundAxisTouchTypeCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14OrientWithHandAroundAxisTouchTypeCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14OrientWithHandAroundAxisTouchTypeCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
void NRadGame::CR14OrientWithHandAroundAxisTouchTypeCS::UpdateAfterPlayer()
{
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        NRadGame::SR14OrientWithHandAroundAxisTouchTypeCI &ci = components.entries[i];
        if (!ci.touchinteract.Valid())
            continue;

        const SCompactPoolHandle tichandle = ci.touchinteract.Component();
        NRadGame::CR14TouchInteractCS *tics = ci.touchinteract.compsys;

        if (!tics->components.Get(tichandle).flags.True(2))
            continue;

        const NRadGame::EArm arm =
            tics->components.Get(tichandle).heldbyarm[NRadGame::eLeftArm] == 0 ? NRadGame::eRightArm : NRadGame::eLeftArm;

        CTransfQS handtrans(tics->HandWorldTransform(tichandle, arm));
        ci.startrotationhandori = handtrans.R().Normalized();

        CLocalComponentHandle<CTransformCS> transform = tics->Transform(tichandle);
        CTransfQ trans = transform.compsys->ComputeLocalToWorldTransfQ(transform.Component());
        ci.startgrabori = trans.R();
    }
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14OrientWithHandAroundAxisTouchTypeCS::Constraint(SCompactPoolHandle handle, unsigned __int64, unsigned __int64, unsigned int prepass,
                                                         SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock,
                                                         SR14ConstraintUtils::SGrabConstraintState &constraintstate,
                                                         SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody)
{
    SR14OrientWithHandAroundAxisTouchTypeCI &ci = components.Get(handle);
    const EArm arm = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? eLeftArm : eRightArm;
    const unsigned int constraintcontested = SR14ConstraintUtils::SimpleContestedGrabTest(body, constraintstate.attachgraboffsetlocal[arm], ci.lastgrabbedpos[arm], 0.001f);
    playerdata.UpdateContested(arm, prepass, constraintcontested, gamespace);
    body.GoToDynamicFromFixed();
    unsigned int movehand = !prepass && constraintstate.canmoveplayer && (int)playerdata.anchor == (int)constraintstate.grabbingarm;
    unsigned int moveobject = !movehand && playerdata.handflags[constraintstate.grabbingarm].False(4);
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    if (movehand) {
        CTransfQ newhandtrans = CTransfQ::Combine(constraintstate.latestheldbodytohand[arm].Inverse(), body.Frame(0));
        handbody.Project(CTransfQ(newhandtrans.T(), playerdata.handori[constraintstate.grabbingarm], 1.0f));
        playerdata.UpdateContested(arm, prepass, 1, gamespace);
    } else if (moveobject) {
        CTransfQ targetworld = body.Frame(0);
        CQuaternion handorideltasincegrab = playerdata.handori[constraintstate.grabbingarm] * ci.startrotationhandori.UnitInverse();
        C3Vector constraintaxis = ci.axis * targetworld.R();
        C3Vector twistaxis = C3Vector(handorideltasincegrab.x, handorideltasincegrab.y, handorideltasincegrab.z).Dot(constraintaxis) * constraintaxis;
        CQuaternion twist(handorideltasincegrab.w, twistaxis.x, twistaxis.y, twistaxis.z);
        CQuaternion newori = twist * ci.startgrabori;
        CQuaternion oridelta = newori * targetworld.R().Conjugate();
        if (CMath::Abs(oridelta.w) < CMath::Cos(0.785398185f))
            newori = targetworld.R();
        targetworld.SetR(newori);
        body.Project(targetworld);
    }
    body.GoToFixedFromDynamic();
    ci.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[arm], 1);
}
}
}
