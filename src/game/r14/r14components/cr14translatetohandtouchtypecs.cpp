#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14translatetohandtouchtypecs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/sr14constraintutils.h"

namespace NRadEngine {
namespace NRadGame {
int CR14TranslateToHandTouchTypeCS::InitTranslateToHandTouchTypeCI(SR14TranslateToHandTouchTypeCI &ci, const SR14TranslateToHandTouchTypeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    SActor actor(cd.lookup.actorid);
    ci.touchinteract.Find(gamespace, actor, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14translatetohandtouchtypecs.cpp", 44, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14TranslateToHandTouchType", gamespace->ActorDisplayName(cd.lookup.actorid));
    CR14TouchInteractCS *tics = ci.touchinteract.compsys;
    tics->EnableDefaultUpdate(ci.touchinteract.Component(), 0, 0);
    tics->OverrideCanMoveObject(ci.touchinteract.Component(), 1);
    return 0;
}
}
}

namespace NRadEngine {
NRadGame::CR14TranslateToHandTouchTypeCS::CR14TranslateToHandTouchTypeCS(const CComponentSystemInit &init)
    : CComponentSystem(init), constraintid(0xffffffffffffffffull), datatable(0) {}
}

namespace NRadEngine { namespace NRadGame {
CR14TranslateToHandTouchTypeCS::~CR14TranslateToHandTouchTypeCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14TranslateToHandTouchTypeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14TranslateToHandTouchTypeCS::InitTranslateToHandTouchTypeCI, 0);
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14TranslateToHandTouchTypeCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TranslateToHandTouchTypeCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TranslateToHandTouchTypeCS::Constraint(SCompactPoolHandle handle, unsigned __int64, unsigned __int64, unsigned int prepass,
                                                SR14ConstraintUtils::SPlayerData &playerdata, unsigned int shock,
                                                SR14ConstraintUtils::SGrabConstraintState &constraintstate,
                                                SR14ConstraintUtils::CBodyLock &body, SR14ConstraintUtils::CBodyLock &handbody)
{
    SR14TranslateToHandTouchTypeCI &ci = components.Get(handle);
    const EArm arm = constraintstate.grabbingarm == SR14ConstraintUtils::eGrabConstraintLeftOnly ? eLeftArm : eRightArm;
    const unsigned int constraintcontested = SR14ConstraintUtils::SimpleContestedGrabTest(body, constraintstate.attachgraboffsetlocal[arm], ci.lastgrabbedpos[arm], 0.001f);
    playerdata.UpdateContested(arm, prepass, constraintcontested, gamespace);
    body.GoToDynamicFromFixed();
    unsigned int movehand = !prepass && constraintstate.canmoveplayer && (int)playerdata.anchor == (int)constraintstate.grabbingarm;
    unsigned int moveobject = !movehand && playerdata.handflags[constraintstate.grabbingarm].False(4);
    if (shock)
        SR14ConstraintUtils::ShockPropagation(body, handbody, moveobject, movehand);
    if (movehand && constraintstate.canmoveplayer) {
        CTransfQ newhandtrans = CTransfQ::Combine(constraintstate.latestheldbodytohand[arm].Inverse(), body.Frame(0));
        handbody.Project(CTransfQ(newhandtrans.T(), playerdata.handori[constraintstate.grabbingarm], 1.0f));
        playerdata.UpdateContested(arm, prepass, 1, gamespace);
    } else if (moveobject) {
        CTransfQ handtrans = SR14ConstraintUtils::ApplyDeltaFromLatestToAttach(constraintstate.ghosthandxform[arm],
                                                                               constraintstate.attachhandtrans[arm].T(), constraintstate.latesthandtrans[arm].T());
        C3Vector attachgrabpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[arm], 0);
        C3Vector delta = handtrans.T() - attachgrabpos;
        CTransfQ targetworld = body.Frame(0);
        targetworld.SetT(targetworld.T() + delta);
        body.Project(targetworld);
    }
    body.GoToFixedFromDynamic();
    ci.lastgrabbedpos = SR14ConstraintUtils::WorldGrabbedPos(body, constraintstate.attachgraboffsetlocal[arm], 1);
}
}
}
