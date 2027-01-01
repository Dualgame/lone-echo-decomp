#include "game/r14/r14components/cr14inductiontouchinteractcs.h"
#include "components/ccomponentsystem.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "essentials/csymbol64.h"
#include "components/scomponentid.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kInductionGrabbedEvent = RAD_SYM("InductionGrabbed");
static const CSymbol64 kInductionReleasedEvent = RAD_SYM("InductionReleased");
static const CSymbol64 kInteractCompName = RAD_SYM("R14LinearConstraintTouchInteract");
}}

#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearConstraintTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitInductionTouchInteractCI {
public:
    ::NRadEngine::NRadGame::CR14InteractOutputCS * iocs;
    ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS * lctics;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitInductionTouchInteractCI) == 32, "sizeof NRadEngine::NRadGame::SInitInductionTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionTouchInteractCI, iocs) == 0, "offsetof NRadEngine::NRadGame::SInitInductionTouchInteractCI::iocs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionTouchInteractCI, lctics) == 8, "offsetof NRadEngine::NRadGame::SInitInductionTouchInteractCI::lctics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionTouchInteractCI, tics) == 16, "offsetof NRadEngine::NRadGame::SInitInductionTouchInteractCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitInductionTouchInteractCI, tcs) == 24, "offsetof NRadEngine::NRadGame::SInitInductionTouchInteractCI::tcs");
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine {
int NRadGame::SR14InductionTouchInteractCI::SaveLoad(CGameSaveStream& s, CComponentSystem&, SCompactPoolHandle)
{
    s.Copy(flags);
    s.Copy(slidespeedramp);
    s.Copy(lastoutput);
    s.Copy(prevpos);
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14InductionTouchInteractCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    SR14InductionTouchInteractCI &ci = components.Get(hcomponent);
    if (ci.flags.True(1))
    {
        SComponentID compid = components.Owner(hcomponent);
        gamespace->SendComponentEvent(kInductionReleasedEvent, compid.actor, compid.componentname);
    }
    ci.flags.Clear(1);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InductionTouchInteractCS::InitInductionTouchInteractCI(SR14InductionTouchInteractCI &ci, const SR14InductionTouchInteractCD::SResource &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *context)
{
    SInitInductionTouchInteractCI *init = (SInitInductionTouchInteractCI *)context;
    ci.dataidx = dataidx;
    ci.lastoutput = 0.0f;
    ci.flags = CFlagsT<unsigned int, 1>();
    ci.touchinteract = init->tics->Component(compid.actor, kEmptySymbol);
    if (!init->tics->IsComponentValid(ci.touchinteract))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductiontouchinteractcs.cpp", 90, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    init->tics->EnableDefaultUpdate(ci.touchinteract, 0, 1);
    init->tics->OverrideCanMoveObject(ci.touchinteract, 1);
    ci.interactoutput = init->iocs->Component(compid.actor, kInteractCompName);
    if (!init->iocs->IsComponentValid(ci.interactoutput))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductiontouchinteractcs.cpp", 99, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on actor %s", gamespace->ActorDisplayName(compid.actor));
    init->iocs->SetOutput(ci.interactoutput, 0.0f);
    ci.lincon = init->lctics->Component(compid.actor, kEmptySymbol);
    if (!init->iocs->IsComponentValid(ci.lincon))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductiontouchinteractcs.cpp", 107, RAD_SYM("RAD:DATA ERROR"), "Could not find R14LinearConstraintTouchInteract on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.transform = init->tcs->Component(compid.actor, kEmptySymbol);
    if (!init->tcs->IsComponentValid(ci.transform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14inductiontouchinteractcs.cpp", 113, RAD_SYM("RAD:DATA ERROR"), "Invalid transform component on actor %s", gamespace->ActorDisplayName(compid.actor));
    ci.initpos = init->tcs->LocalPosition(ci.transform);
    ci.prevpos = init->tcs->LocalPosition(ci.transform);
    CLocalComponentHandle<CPhysicsCS> phys;
    phys = init->tics->Physics(ci.touchinteract);
    phys.compsys->EnableIntegration(phys.Component(), 0);
    ci.slidespeedramp.SetInverseSpeed(1.0f / cd.initdatatable[dataidx].retractspeed);
    ci.slidespeedramp.SetGoal(0.0f);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InductionTouchInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14InductionTouchInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14InductionTouchInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    SInitInductionTouchInteractCI init;
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.iocs = gamespace->GetST()->FindComponentSystem<CR14InteractOutputCS>();
    init.lctics = gamespace->GetST()->FindComponentSystem<CR14LinearConstraintTouchInteractCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    return InitializeComponentsFromData(data, components, &CR14InductionTouchInteractCS::InitInductionTouchInteractCI, &init);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14InductionTouchInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14InductionTouchInteractCS::UpdateAfterPlayer()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14InteractOutputCS::MT *iocs = gamespace->FindComponentSystemMT<CR14InteractOutputCS>();
    CR14LinearConstraintTouchInteractCS::MT *lctics = gamespace->FindComponentSystemMT<CR14LinearConstraintTouchInteractCS>();
    float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0; i < components.numenabled; ++i)
    {
        SR14InductionTouchInteractCI &ci = components.entries[i];
        SComponentID compid = components.owners[i];
        unsigned int held = tics->Held(ci.touchinteract);
        if (held)
        {
            if (ci.flags.False(1))
            {
                ci.flags.Set(1);
                gamespace->SendComponentEvent(kInductionGrabbedEvent, compid.actor, compid.componentname);
            }
            float output = iocs->OutputValue(ci.interactoutput);
            C3Vector newpos = tcs->LocalPosition(ci.transform);
            ci.prevpos = newpos;
            ci.lastoutput = output;
        }
        else if (ci.flags.True(1))
        {
            ci.slidespeedramp.SetCurrent(ci.lastoutput);
            ci.flags.Clear(1);
            gamespace->SendComponentEvent(kInductionReleasedEvent, compid.actor, compid.componentname);
        }
        if (!held && ci.lastoutput > 0.0f)
        {
            ci.slidespeedramp.TimeStep(dt);
            float slidepos = CMath::Clamp<float>(ci.slidespeedramp.Current(), 0.0f, 1.0f);
            lctics->MoveToPos(ci.lincon, slidepos, 0);
            C3Vector newpos = tcs->LocalPosition(ci.transform);
            if (slidepos <= 0.0f)
                ci.lastoutput = 0.0f;
            ci.prevpos = newpos;
        }
    }
}
}
}
