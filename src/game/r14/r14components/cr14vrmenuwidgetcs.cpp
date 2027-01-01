#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
#include "input/cinputdevice.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/script/cscriptinstance.h"
#include "os/thread/csysthread_win_xb1.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/events/ceventdb.h"
#include <float.h>
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14menuplayercs.h"

namespace NRadEngine {
namespace NRadGame {

void CR14VRMenuWidgetCS::BindInput()
{
    CGlobal<CInputDeviceSet> inputdevices(0);
    input.SetDevice(&inputdevices->gamepads[0], 0);
    input.actions.RemoveAll();
    unsigned __int64 mcidx = input.AddDevice(&inputdevices->MotionController(0));
    input.Bind(0, 0x18, 0);
    input.Bind(0, 0, mcidx);
    input.Bind(0, 0xb, mcidx);
    input.Bind(0, 0xd, mcidx);
    input.Bind(1, 2, mcidx);
    input.Bind(1, 0xa, mcidx);
    input.Bind(1, 0xc, mcidx);
    input.Bind(4, 0x18, 0);
    input.Bind(4, 0, mcidx);
    input.Bind(4, 0x19, 0);
    input.Bind(4, 1, mcidx);
    input.Bind(4, 0x1a, 0);
    input.Bind(4, 2, mcidx);
    input.Bind(4, 0x1b, 0);
    input.Bind(4, 3, mcidx);
}

}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14VRMenuWidgetCS::EventCB(const SComponentEvent &event) {
    for (unsigned __int64 i = 0; i < 14; ++i) {
        if (event.name == kEventNames[i]) {
            CSysThread::AtomicUpdateVariable64(&pendingevent, pendingevent, i);
            RegisterExclusiveUpdate<CR14VRMenuWidgetCS>(&CR14VRMenuWidgetCS::UpdateExclusive, static_cast<EExclusiveUpdatePriority>(0));
            break;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14VRMenuWidgetCS::OnEnabledBeforeComponents() { input.Refresh(0x3e8); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14VRMenuWidgetCS::OnDisabledAfterComponents() {
    if (components.IsValidHandle(activewidget)) {
        SR14VRMenuWidgetCI &ci = components.Get(activewidget);
        CSymbol64 eventname = (*datatable)[ci.dataidx].stoplookevent;
        if (eventname != kEmptySymbol) {
            SComponentID owner = components.Owner(activewidget);
            gamespace->SendComponentEvent(eventname, owner.actor, owner.componentname);
        }
    }
    activewidget.Invalidate();
}
}}

namespace NRadEngine { namespace NRadGame {
CR14VRMenuWidgetCS::CR14VRMenuWidgetCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      kEventNames{RAD_SYM("MenuNewGame"), RAD_SYM("MenuMissionSelect"), RAD_SYM("MenuMissionSelectEnd"), RAD_SYM("MenuContinue"), RAD_SYM("MenuSave"), RAD_SYM("MenuLoad"), RAD_SYM("MenuLoadEnd"), RAD_SYM("MenuQuit"), RAD_SYM("MenuQuitToMain"), RAD_SYM("MenuResume"), RAD_SYM("MenuCalibrate"), RAD_SYM("CompleteCalibration"), RAD_SYM("Multiplayer"), RAD_SYM("MultiplayerTutorial")},
      components(),
      activewidget(),
      pausetimer(0.0f),
      input(&CGlobal<CInputDeviceSet>::Instance()->gamepads[0]) {
    datatable = nullptr;
    eventcbhandle = 0xffffffffffffffffULL;
    pendingevent = kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14VRMenuWidgetCS::~CR14VRMenuWidgetCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14VRMenuWidgetCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14VRMenuWidgetCS::InitVRMenuWidgetCI, 0));
    BindInput();
    eventcbhandle = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14VRMenuWidgetCS, &CR14VRMenuWidgetCS::EventCB>(this, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14VRMenuWidgetCS::Shutdown() {
    if (eventcbhandle != (unsigned __int64)-1) {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventcbhandle);
        eventcbhandle = (unsigned __int64)-1;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { extern const float kR14PauseDelay; }

namespace NRadEngine { namespace NRadGame {
void CR14VRMenuWidgetCS::OnEnabledAfterComponents() { pausetimer = kR14PauseDelay; }
} }
namespace NRadEngine {
extern const float kR14MenuMinRayDist;
extern const float kR14MenuMaxRayDist;
namespace NRadGame {
void CR14VRMenuWidgetCS::Update()
{
    if (CGlobal<CR14Game>(0)->IsForcePaused())
        return;
    CR14MenuPlayerCS::MT *menuplayercs = gamespace->FindComponentSystemMT<CR14MenuPlayerCS>();
    if (!menuplayercs) {
        CncaGameSpace::MT *parentgs = gamespace->ParentMT();
        menuplayercs = parentgs ? parentgs->FindComponentSystemMT<CR14MenuPlayerCS>() : nullptr;
    }
    unsigned int userighthand = menuplayercs ? menuplayercs->UseRightHand() : 1;
    CRay ray = menuplayercs ? menuplayercs->MenuRay() : CRay(C3Vector::zero, C3Vector::unitz);
    float mindist = FLT_MAX;
    SCompactPoolHandle prevactivewidget = activewidget;
    activewidget.Invalidate();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        C3Vector norm(0.0f);
        float dist;
        const COBB &box = (*datatable)[components.entries[i].dataidx].box;
        if (IntersectsOBBRay(box, ray, dist, norm) && dist < mindist) {
            mindist = dist;
            activewidget = components.HandleFromCompactIndex(i);
        }
    }
    if (mindist <= kR14MenuMaxRayDist) {
        CTable<CR14MenuPlayerCS::MT *> scs(CMemParmsT<unsigned __int64>(1, 0, CThreadData<CStackAllocator, 0>::Instance()));
        gamespace->GlobalFindComponentSystemMT<CR14MenuPlayerCS>(&scs);
        if (scs.Used() == 1)
            scs[0]->SetMenuRayLength(CMath::Clamp<float>(mindist, kR14MenuMinRayDist, kR14MenuMaxRayDist));
    }
    if (activewidget != prevactivewidget) {
        if (components.IsValidHandle(prevactivewidget)) {
            CSymbol64 evt = (*datatable)[components.Get(prevactivewidget).dataidx].stoplookevent;
            if (evt != kEmptySymbol) {
                SComponentID owner = components.Owner(prevactivewidget);
                gamespace->SendComponentEvent(evt, owner.actor, owner.componentname);
            }
        }
        if (components.IsValidHandle(activewidget)) {
            CSymbol64 evt = (*datatable)[components.Get(activewidget).dataidx].startlookevent;
            if (evt != kEmptySymbol) {
                SComponentID owner = components.Owner(activewidget);
                gamespace->SendComponentEvent(evt, owner.actor, owner.componentname);
            }
        }
    }
    pausetimer = CMath::Clamp<float>(pausetimer - GlobalClock()->TimeDelta(), 0.0f, FLT_MAX);
    if (0.0f < pausetimer)
        return;
    input.Refresh(1000);
    CR14Game::MT &game = *static_cast<CR14Game *>(static_cast<CncaGame *>(gamespace->GameMT()))->GetMT();
    if (game.GameMode() == CR14Game::eBootGameMode && input.Released(4)) {
        if (components.IsValidHandle(activewidget)) {
            CSymbol64 evt = (*datatable)[components.Get(activewidget).dataidx].activateevent;
            if (evt != kEmptySymbol) {
                SComponentID owner = components.Owner(activewidget);
                gamespace->SendComponentEvent(evt, owner.actor, owner.componentname);
                return;
            }
        }
    }
    unsigned int activehandinputpressed = userighthand ? input.Released(0) : input.Released(1);
    if (activehandinputpressed) {
        if (components.IsValidHandle(activewidget)) {
            CSymbol64 evt = (*datatable)[components.Get(activewidget).dataidx].activateevent;
            if (evt != kEmptySymbol) {
                SComponentID owner = components.Owner(activewidget);
                gamespace->SendComponentEvent(evt, owner.actor, owner.componentname);
            }
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14VRMenuWidgetCS::UpdateExclusive() {
    CR14Game *game = static_cast<CR14Game *>(gamespace->GetST()->Game());
    const __int64 event = pendingevent;
    if (event == 0)
        game->NewGame();
    else if (event == 3)
        game->ContinueGame();
    else if (event == 7)
        CGlobal<CEngine>::Instance()->SetShouldExit(1);
    else if (event == 8)
        game->QuitToMain();
    else if (event == 9)
        game->RequestUnpause();
    else if (event == 12)
        OutputError(game->BeginMultiplayer(), NWriteLog::eError);
    else if (event == 13)
        game->BeginMultiplayerTutorial();
    pendingevent = -1;
}
}}
