#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/cncagamespace.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "vr/cvr.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "engine/libs/vr/cvr.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include <float.h>
#include "engine/libs/error/cerrordb.h"
#include "containers/ccompactpool.h"
#include "game/r14/r14components/cr14gesturetargetcs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftOverrideBlenderName = RAD_SYM("leftoverrideblender");
static const CSymbol64 kRightOverrideBlenderName = RAD_SYM("rightoverrideblender");
static const CSymbol64 kLeftHandBirdGestureAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
static const CSymbol64 kRightHandBirdGestureAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
static const CSymbol64 kLeftHandBirdGestureAnimName = RAD_SYM("hand_left_gesture_overrides");
static const CSymbol64 kRightHandBirdGestureAnimName = RAD_SYM("hand_right_gesture_overrides");
static const CSymbol64 rightoverridelayer = RAD_SYM("RightHandOverrideLayer");
static const CSymbol64 leftoverridelayer = RAD_SYM("LeftHandOverrideLayer");
static const CSymbol64 rightoverrideblender = RAD_SYM("RightHandOverrideBlend");
static const CSymbol64 leftoverrideblender = RAD_SYM("LeftHandOverrideBlend");
static const CSymbol64 kRPSMinigameStartedEvent = RAD_SYM("event_start_rps_minigame");
static const CSymbol64 kRPSMinigameEndedEvent = RAD_SYM("event_end_rps_minigame");
}}
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine {
namespace NRadGame {
CR14HandGestureOverrideCS::CR14HandGestureOverrideCS(const CComponentSystemInit &init)
    : CComponentSystem(init), handsclose(0), datatable(NULL)
{
}
}}

namespace NRadEngine { namespace NRadGame {
CR14HandGestureOverrideCS::~CR14HandGestureOverrideCS()
{
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HandGestureOverrideCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14HandGestureOverrideCS::InitHandGestureOverrideCI, nullptr));
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14handgestureoverridecs.cpp", 143, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize CR14HandGestureOverrideCS because player nav component was not found.");
    elapsedtimegesturing.GrowAll();
    elapsedtimegesturing[0] = 0.0f;
    elapsedtimegesturing[1] = 0.0f;
    mostrecentgesturetargets.GrowAll();
    mostrecentgesturetargets[0] = kEmptySymbol;
    mostrecentgesturetargets[1] = kEmptySymbol;
    mostrecentgesturetargets[2] = kEmptySymbol;
    righthandgesturing = 0;
    lefthandgesturing = 0;
    SetHandGestureOverrideContextToNormal();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HandGestureOverrideCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::ThumbUpState(EArm arm)
{
    if (arm == eLeftArm)
    {
        return ::NRadEngine::CVR::LeftAnalogStickGestureThumbUp() > 9.5367431640625e-07f;
    }
    else
    {
        return ::NRadEngine::CVR::RightAnalogStickGestureThumbUp() > 9.5367431640625e-07f;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::IndexPointingState(EArm arm)
{
    if (arm == eLeftArm)
    {
        return ::NRadEngine::CVR::LeftShoulder2Point() > 9.5367431640625e-07f;
    }
    else
    {
        return ::NRadEngine::CVR::RightShoulder2Point() > 9.5367431640625e-07f;
    }
}
}}

namespace NRadEngine {
unsigned int ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::IndexTriggerState(::NRadEngine::NRadGame::EArm arm)
{
    if (arm == ::NRadEngine::NRadGame::eLeftArm)
    {
        return ::NRadEngine::CVR::LeftShoulder2Digital() > 0.00000095367431640625f;
    }
    else
    {
        return ::NRadEngine::CVR::RightShoulder2Digital() > 0.00000095367431640625f;
    }
}
}

namespace NRadEngine {
unsigned int ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::TriggerState(::NRadEngine::NRadGame::EArm arm)
{
    if (arm == 0)
    {
        return ::NRadEngine::CVR::LeftShoulderDigital() > 9.5367431640625e-07f;
    }
    else
    {
        return ::NRadEngine::CVR::RightShoulderDigital() > 9.5367431640625e-07f;
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::RockGesture(EArm arm)
{
    if (HandGestureOverrideContext() != 0.0f || IsHandGrabbing(arm))
        return 0;
    if (0)
        return !ThumbUpState(arm) && !IndexPointingState(arm) && TriggerState(arm);
    if (0)
        return !ThumbUpState(arm) && !IndexPointingState(arm);
    if (0)
        return TriggerState(arm) && IndexTriggerState(arm);
    if (0 != 1)
        return TriggerState(arm) && IndexTriggerState(arm);
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::PaperGesture(EArm arm)
{
    if (HandGestureOverrideContext() != 0.0f || IsHandGrabbing(arm))
        return 0;
    if (0)
        return ThumbUpState(arm) && IndexPointingState(arm) && !TriggerState(arm);
    if (0)
        return ThumbUpState(arm) && IndexPointingState(arm);
    if (0)
        return ThumbUpState(arm) && !IndexTriggerState(arm) && !TriggerState(arm);
    if (0 != 1)
        return ThumbUpState(arm) && !IndexTriggerState(arm) && !TriggerState(arm);
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::ScissorsGesture(EArm arm)
{
    if (HandGestureOverrideContext() != 0.0f || IsHandGrabbing(arm))
        return 0;
    if (0)
        return !ThumbUpState(arm) && IndexPointingState(arm) && !TriggerState(arm);
    if (0)
        return !ThumbUpState(arm) && IndexPointingState(arm);
    if (0)
        return !IndexTriggerState(arm);
    if (0 != 1)
        return !ThumbUpState(arm) && !IndexTriggerState(arm) && !TriggerState(arm);
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::BirdGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return IndexTriggerState(arm) && !TriggerState(arm);
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::PeaceGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return !ThumbUpState(arm) && IndexPointingState(arm) && !TriggerState(arm);
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::WaveGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return !TriggerState(arm);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::FistGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return !ThumbUpState(arm) && !IndexPointingState(arm) && TriggerState(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::ThumbsUpGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return ThumbUpState(arm) && !IndexPointingState(arm) && TriggerState(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::PointingGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return !ThumbUpState(arm) && IndexPointingState(arm) && TriggerState(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::FingerGunGesture(EArm arm)
{
    if (HandGestureOverrideContext() != -1.0f || IsHandGrabbing(arm))
        return 0;
    return ThumbUpState(arm) && IndexPointingState(arm) && TriggerState(arm);
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::IsHandGrabbing(EArm arm)
{
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    return playernavcs->IsHoldingAnyObject(hplayernav.Component(), arm);
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::IsAnyHandGesturingInput(EArm arm)
{
    return RockGesture(arm) || PaperGesture(arm) || ScissorsGesture(arm) || BirdGesture(arm) || WaveGesture(arm) || FistGesture(arm) || ThumbsUpGesture(arm) || PointingGesture(arm) || FingerGunGesture(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14HandGestureOverrideCS::EGestureInputState CR14HandGestureOverrideCS::GestureInputState(EArm arm) {
    if (PeaceGesture(arm))
        return ePeace;
    else if (BirdGesture(arm))
        return eBird;
    else if (WaveGesture(arm))
        return eWave;
    else if (FistGesture(arm))
        return eFist;
    else if (ThumbsUpGesture(arm))
        return eThumbsup;
    else if (PointingGesture(arm))
        return ePointing;
    else if (FingerGunGesture(arm))
        return eGun;
    return eNone;
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::PlayerAndActorLookingAtEachOther()
{
    mostrecentgesturetargets[0] = kEmptySymbol;
    mostrecentgesturetargets[1] = kEmptySymbol;
    mostrecentgesturetargets[2] = kEmptySymbol;
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    CTransfQ playertransform(playernavcs->FinalTransform(playernavch.Component()));
    CTable<CR14GestureTargetCS::MT *> gesturetargets(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
    gamespace->GlobalFindComponentSystemMT<CR14GestureTargetCS>(&gesturetargets);
    CFixedTable<CSymbol64, 3> targetslookingatxform;
    CFixedTable<CSymbol64, 3> xformslookingattarget;
    for (unsigned __int64 idx = 0; idx < gesturetargets.Used(); ++idx)
    {
        if ((__int64)mostrecentgesturetargets[2] != (__int64)kEmptySymbol)
            break;
        targetslookingatxform = gesturetargets[idx]->AnyTargetLookingAtTransform(playertransform, 0.5f);
        if (targetslookingatxform.Empty())
            continue;
        xformslookingattarget = gesturetargets[idx]->TransformLookingAtAnyTarget(playertransform, 0.9f);
        if (xformslookingattarget.Empty())
            continue;
        for (unsigned __int64 attargetidx = 0; attargetidx < targetslookingatxform.Used(); ++attargetidx)
        {
            for (unsigned __int64 lookingatidx = 0; lookingatidx < xformslookingattarget.Used(); ++lookingatidx)
            {
                if (targetslookingatxform[attargetidx] == xformslookingattarget[lookingatidx])
                {
                    if (mostrecentgesturetargets[0] == kEmptySymbol)
                        mostrecentgesturetargets[0] = targetslookingatxform[attargetidx];
                    else if (mostrecentgesturetargets[1] == kEmptySymbol)
                        mostrecentgesturetargets[1] = targetslookingatxform[attargetidx];
                    else
                        mostrecentgesturetargets[2] = targetslookingatxform[attargetidx];
                }
            }
        }
    }
    if ((__int64)mostrecentgesturetargets[0] != (__int64)kEmptySymbol)
        return 1;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandPalmFacingActor(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle comp = playernavch.Component();
    CTransfQ handtransform(playernavcs->FinalHandTransform(comp, arm, 1));
    C3Vector palmdir = playernavcs->HandPalmDirWorld(playernavch.Component(), arm);
    CTable<CR14GestureTargetCS::MT *> gesturetargets(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
    gamespace->GlobalFindComponentSystemMT<CR14GestureTargetCS>(&gesturetargets);
    for (unsigned __int64 idx = 0; idx < gesturetargets.Used(); ++idx)
    {
        if (gesturetargets[idx]->TransformLookingAtAnyTarget(handtransform.T(), palmdir, 0.7f))
            return 1;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandPalmFacingAwayFromActor(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle comp = playernavch.Component();
    CTransfQ handtransform(playernavcs->FinalHandTransform(comp, arm, 1));
    C3Vector palmdir = playernavcs->HandPalmDirWorld(playernavch.Component(), arm);
    CTable<CR14GestureTargetCS::MT *> gesturetargets(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
    gamespace->GlobalFindComponentSystemMT<CR14GestureTargetCS>(&gesturetargets);
    for (unsigned __int64 idx = 0; idx < gesturetargets.Used(); ++idx)
    {
        if (gesturetargets[idx]->TransformLookingAtAnyTarget(handtransform.T(), -palmdir, 0.0f))
            return 1;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandFingersPointingAtActor(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle comp = playernavch.Component();
    CTransfQ handtransform(playernavcs->FinalHandTransform(comp, arm, 1));
    C3Vector fingerdir = playernavcs->HandFingerDirWorld(playernavch.Component(), arm);
    CTable<CR14GestureTargetCS::MT *> gesturetargets(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
    gamespace->GlobalFindComponentSystemMT<CR14GestureTargetCS>(&gesturetargets);
    for (unsigned __int64 idx = 0; idx < gesturetargets.Used(); ++idx)
    {
        if (gesturetargets[idx]->TransformLookingAtAnyTarget(handtransform.T(), fingerdir, 0.9f))
            return 1;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandThumbPointingUp(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    CTransfQS cameratransform = playernavcs->FinalTransform(hplayernav.Component());
    C3Vector handworlddir = playernavcs->HandThumbDirWorld(hplayernav.Component(), arm);
    C3Vector headworldup = cameratransform.R().LeftMultUnitY();
    float dotresult = C3Vector::Dot(handworlddir, headworldup);
    return dotresult > 0.7f;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandFingersPointingUp(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    CTransfQS cameratransform = playernavcs->FinalTransform(hplayernav.Component());
    C3Vector handworlddir = playernavcs->HandFingerDirWorld(hplayernav.Component(), arm);
    C3Vector headworldup = cameratransform.R().LeftMultUnitY();
    float dotresult = C3Vector::Dot(handworlddir, headworldup);
    return dotresult > 0.7f;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::HandThumbPointingDown(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    CTransfQS cameratransform = playernavcs->FinalTransform(hplayernav.Component());
    C3Vector handworlddir = playernavcs->HandThumbDirWorld(hplayernav.Component(), arm);
    C3Vector headworldup = cameratransform.R().LeftMultUnitY();
    float dotresult = C3Vector::Dot(handworlddir, headworldup);
    return dotresult < -0.7f;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::ToolActive()
{
    CComponentHandle<CR14ScanningToolCS> scancomp;
    scancomp.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!scancomp.Valid())
        return 0;
    const CR14ScanningToolCS::MT *tacs = scancomp.ComponentSystem<CR14ScanningToolCS>();
    CComponentHandle<CR14CutterToolCS> cutcomp;
    cutcomp.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!cutcomp.Valid())
        return 0;
    const CR14CutterToolCS::MT *cutcs = cutcomp.ComponentSystem<CR14CutterToolCS>();
    return tacs->Active(scancomp.Component()) || cutcs->Active(cutcomp.Component());
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HandGestureOverrideCS::StowTools()
{
    SendEvent(RAD_SYM("StowTools"));
}
}}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::DisableToolButtons()
{
    SendEvent(RAD_SYM("DisableButtons"), CR14Utils::kActorIDPlayer);
}
}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EnableToolButtons()
{
    SendEvent(RAD_SYM("EnableButtons"), CR14Utils::kActorIDPlayer);
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandGestureOverrideCS::ActorIsTargetedByGesture(CSymbol64 actorname) {
    for (unsigned __int64 idx = 0; idx < 3; ++idx) {
        if (actorname == mostrecentgesturetargets[idx])
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine {
unsigned int ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::ValidHandOrientationForGesture(::NRadEngine::NRadGame::EArm arm, ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState gesturestate)
{
    switch (gesturestate)
    {
    case ePeace:
        return HandFingersPointingUp(arm);
        break;
    case eBird:
        return HandPalmFacingAwayFromActor(arm);
        break;
    case eWave:
        return HandPalmFacingActor(arm) && HandFingersPointingUp(arm);
        break;
    case eFist:
    case eGun:
        return HandFingersPointingAtActor(arm);
        break;
    case eThumbsup:
        if (HandThumbPointingUp(arm))
        {
            return 1;
        }
        else if (HandThumbPointingDown(arm))
        {
            if (arm == ::NRadEngine::NRadGame::eRightArm)
            {
                currentrightinputstate = eThumbsdown;
            }
            else
            {
                currentleftinputstate = eThumbsdown;
            }
            return 1;
        }
        else
        {
            return 0;
        }
        break;
    case eThumbsdown:
        return HandThumbPointingDown(arm);
        break;
    case ePointing:
        return HandFingersPointingAtActor(arm);
        break;
    default:
        return 0;
    }
}
}

namespace NRadEngine {
namespace NRadGame {
float CR14HandGestureOverrideCS::HandPeaceBlenderValue(EArm arm)
{
    CComponentHandle<CR14PlayerNavCS> playernavch;
    playernavch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernavch.Valid())
    {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HandGestureOverrideCS failed to find actor with CR14PlayerNavCS"); } while (0);
        return 0.0f;
    }
    CR14PlayerNavCS::MT *playernavcs = playernavch.ComponentSystem<CR14PlayerNavCS>();
    C3Vector palmworlddir = playernavcs->HandPalmDirWorld(hplayernav.Component(), arm);
    palmworlddir.Normalize();
    C3Vector headforward = playernavcs->FinalTransform(hplayernav.Component()).R().LeftMultUnitZ();
    C3Vector headup = playernavcs->FinalTransform(hplayernav.Component()).R().LeftMultUnitY();
    C3Vector palmprojectedtoup = C3Vector::ProjectionOnPlane(palmworlddir, headup);
    palmprojectedtoup.Normalize();
    float dotresult = palmprojectedtoup.Dot(headforward);
    dotresult = CMath::Abs(dotresult);
    return dotresult;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HandGestureOverrideCS::RespondToGestureInputState(EGestureInputState gesturestate, EArm arm)
{
    elapsedtimegesturing[arm] += GameSpaceClock()->TimeDelta();
    if (elapsedtimegesturing[arm] >= 0.0f)
    {
        switch (gesturestate)
        {
        case ePeace:
            if (HandPeaceBlenderValue(arm) > 0.9f)
            {
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_peace_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_peace_right"));
            }
            break;
        case eWave:
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_wave_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_wave_right"));
            break;
        case eGun:
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_gun_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_gun_right"));
            break;
        case eThumbsup:
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_thumbsup_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_thumbsup_right"));
            break;
        case eThumbsdown:
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_thumbsdown_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_thumbsdown_right"));
            break;
        case ePointing:
            if (arm == eLeftArm)
                SendEvent(RAD_SYM("event_liv_detected_point_left"));
            else
                SendEvent(RAD_SYM("event_liv_detected_point_right"));
            break;
        case eFist:
        case eBird:
            break;
        default:
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to handle gesture due to invalid gesture input state."); } while (0);
            break;
        }
        elapsedtimegesturing[arm] = 0.0f;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HandGestureOverrideCS::SetHandGestureOverrideContextToNormal()
{
    CComponentHandle<CR14TouchAnimBlendersCS> blenders(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14TouchAnimBlendersCS::MT *tabcs = blenders.ComponentSystem<CR14TouchAnimBlendersCS>();
    tabcs->DeferredSetLeftOverrideContextSelectBlend(-1.0f);
    tabcs->DeferredSetRightOverrideContextSelectBlend(-1.0f);
    EnableToolButtons();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandGestureOverrideCS::SetHandGestureOverrideContextToRoshambo()
{
    CComponentHandle<CR14TouchAnimBlendersCS> blenders(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14TouchAnimBlendersCS::MT *tabcs = blenders.ComponentSystem<CR14TouchAnimBlendersCS>();
    tabcs->DeferredSetLeftOverrideContextSelectBlend(0.0f);
    tabcs->DeferredSetRightOverrideContextSelectBlend(0.0f);
    StowTools();
    DisableToolButtons();
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14HandGestureOverrideCS::HandGestureOverrideContext()
{
    CComponentHandle<CR14TouchAnimBlendersCS> blenders(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14TouchAnimBlendersCS::MT *tabcs = blenders.ComponentSystem<CR14TouchAnimBlendersCS>();
    const SCompactPoolHandle comp = blenders.Component();
    const float left = tabcs->LeftOverrideContextSelectBlend(comp);
    const float right = tabcs->RightOverrideContextSelectBlend(comp);
    if (left != right) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Left and right hand override context select blender values don't match  in CR14HandGestureOverrideCS."); } while (0);
        return FLT_MIN;
    }
    return left;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableDebugHandsDraw;
namespace NRadGame {
void CR14HandGestureOverrideCS::Update()
{
    CComponentHandle<CR14TouchAnimBlendersCS> tabch(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14TouchAnimBlendersCS::MT *tabcs = tabch.ComponentSystem<CR14TouchAnimBlendersCS>();
    unsigned int playerandactorfacing = PlayerAndActorLookingAtEachOther();
    float leftblendvalue = 0.0f;
    float rightblendvalue = 0.0f;
    if (HandGestureOverrideContext() == -1.0f)
    {
        unsigned int lefthandpalmup = HandPalmFacingAwayFromActor(eLeftArm);
        unsigned int righthandpalmup = HandPalmFacingAwayFromActor(eRightArm);
        if (playerandactorfacing && !ToolActive())
        {
            unsigned int allowflipthebird = 0;
            CR14Game::MT *r14game = gamespace->GameMT<CR14Game>();
            if (r14game)
                r14game->SettingValue(RAD_SYM("game"), RAD_SYM("profanegestures"), allowflipthebird);
            if (0)
            {
                if (BirdGesture(eLeftArm) && lefthandpalmup)
                {
                    if (ThumbUpState(eLeftArm))
                        tabcs->DeferredSetLeftOverrideNormalContextBlend(0.0f);
                    else
                        tabcs->DeferredSetLeftOverrideNormalContextBlend(-1.0f);
                    leftblendvalue = HandBirdBlenderValue(eLeftArm);
                }
                if (BirdGesture(eRightArm) && righthandpalmup)
                {
                    if (ThumbUpState(eRightArm))
                        tabcs->DeferredSetRightOverrideNormalContextBlend(0.0f);
                    else
                        tabcs->DeferredSetRightOverrideNormalContextBlend(-1.0f);
                    rightblendvalue = HandBirdBlenderValue(eRightArm);
                }
            }
            if (0 != 1)
            {
                if (PeaceGesture(eLeftArm) && ValidHandOrientationForGesture(eLeftArm, ePeace))
                {
                    tabcs->DeferredSetLeftOverrideNormalContextBlend(1.0f);
                    leftblendvalue = HandPeaceBlenderValue(eLeftArm);
                }
                if (PeaceGesture(eRightArm) && ValidHandOrientationForGesture(eRightArm, ePeace))
                {
                    tabcs->DeferredSetRightOverrideNormalContextBlend(1.0f);
                    rightblendvalue = HandPeaceBlenderValue(eRightArm);
                }
            }
        }
        tabcs->DeferredSetLeftOverrideBlend(leftblendvalue);
        tabcs->DeferredSetRightOverrideBlend(rightblendvalue);
        if (0 != 1)
        {
            currentrightinputstate = eNone;
            currentleftinputstate = eNone;
            righthandgesturing = 0;
            lefthandgesturing = 0;
            currentrightinputstate = GestureInputState(eRightArm);
            currentleftinputstate = GestureInputState(eLeftArm);
            if (PlayerAndActorLookingAtEachOther() && !ToolActive())
            {
                if (!IsHandGrabbing(eRightArm) && currentrightinputstate != eNone && ValidHandOrientationForGesture(eRightArm, currentrightinputstate))
                {
                    RespondToGestureInputState(currentrightinputstate, eRightArm);
                    righthandgesturing = 1;
                }
                if (!righthandgesturing && !IsHandGrabbing(eLeftArm) && currentleftinputstate != eNone && ValidHandOrientationForGesture(eLeftArm, currentleftinputstate))
                {
                    RespondToGestureInputState(currentleftinputstate, eLeftArm);
                    lefthandgesturing = 1;
                }
            }
            if (!righthandgesturing)
                elapsedtimegesturing[eRightArm] = 0.0f;
            if (!lefthandgesturing)
                elapsedtimegesturing[eLeftArm] = 0.0f;
            if (!righthandgesturing && !lefthandgesturing)
                SendEvent(RAD_SYM("event_liv_detected_no_gestures"));
        }
    }
    else if (HandGestureOverrideContext() == 0.0f)
    {
        if (0 != 1)
        {
            if (RockGesture(eLeftArm))
            {
                tabcs->DeferredSetLeftOverrideRPSContextBlend(-1.0f);
                leftblendvalue = 1.0f;
            }
            if (RockGesture(eRightArm))
            {
                tabcs->DeferredSetRightOverrideRPSContextBlend(-1.0f);
                rightblendvalue = 1.0f;
            }
            if (ScissorsGesture(eLeftArm))
            {
                tabcs->DeferredSetLeftOverrideRPSContextBlend(1.0f);
                leftblendvalue = 1.0f;
            }
            if (ScissorsGesture(eRightArm))
            {
                tabcs->DeferredSetRightOverrideRPSContextBlend(1.0f);
                rightblendvalue = 1.0f;
            }
            if (PaperGesture(eLeftArm))
            {
                tabcs->DeferredSetLeftOverrideRPSContextBlend(0.0f);
                leftblendvalue = 1.0f;
            }
            if (PaperGesture(eRightArm))
            {
                tabcs->DeferredSetRightOverrideRPSContextBlend(0.0f);
                rightblendvalue = 1.0f;
            }
        }
    }
    tabcs->DeferredSetLeftOverrideBlend(leftblendvalue);
    tabcs->DeferredSetRightOverrideBlend(rightblendvalue);

    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle plrcomponent = hplayernav.Component();
    unsigned int righthandpalmup = HandFingersPointingAtActor(eRightArm);
    unsigned int lefthandpalmup = HandFingersPointingAtActor(eLeftArm);
    EArm basehand = righthandpalmup && !lefthandpalmup ? eLeftArm : eRightArm;
    EArm fisthand = righthandpalmup && !lefthandpalmup ? eRightArm : eLeftArm;
    if (righthandpalmup && lefthandpalmup)
    {
        C3Vector lefthandpos = playernavcs->HandPosWorld(plrcomponent, eLeftArm);
        C3Vector righthandpos = playernavcs->HandPosWorld(plrcomponent, eRightArm);
        CTransfQS headtransform = playernavcs->FinalTransform(plrcomponent);
        C3Vector headpos = headtransform.T();
        C3Vector headforward = headtransform.R().LeftMultUnitZ();
        C3Vector headtolefthand = lefthandpos - headpos;
        C3Vector headtorighthand = righthandpos - headpos;
        headtolefthand = C3Vector::ProjectionOnPlane(headtolefthand, headforward);
        headtorighthand = C3Vector::ProjectionOnPlane(headtorighthand, headforward);
        float lefthanddistance = headtolefthand.Mag();
        float righthanddistance = headtorighthand.Mag();
        basehand = righthanddistance > lefthanddistance ? eLeftArm : eRightArm;
        fisthand = righthanddistance > lefthanddistance ? eRightArm : eLeftArm;
    }
    float distancebetweenhands = (playernavcs->HandPosWorld(plrcomponent, eLeftArm) - playernavcs->HandPosWorld(plrcomponent, eRightArm)).Mag();
    C3Vector avgrockhandvel = playernavcs->HandVelWorld(plrcomponent, basehand, 0.0111f, 0);
    float shoothandspeed = avgrockhandvel.Mag();
    C3Vector handmovedir = avgrockhandvel.Normalized();
    C3Vector otherhandpalmdir = playernavcs->HandPalmDirWorld(plrcomponent, fisthand);
    float handdirdotresult = handmovedir.Dot(otherhandpalmdir);
    if (handsclose)
    {
        if (distancebetweenhands > 0.2f)
        {
            handsclose = 0;
            if (handdirdotresult > 0.3f && shoothandspeed > 0.0f)
                SendEvent(RAD_SYM("event_hands_far"));
        }
    }
    else if (distancebetweenhands < 0.15f)
    {
        handsclose = 1;
        if (handdirdotresult < -0.3f && shoothandspeed > 0.0f)
            SendEvent(RAD_SYM("event_hands_close"));
    }
    if (kEnableDebugHandsDraw)
    {
        CTransfQ lefthandxform(playernavcs->FinalLeftHandTransform(plrcomponent, 1));
        CTransfQ righthandxform(playernavcs->FinalRightHandTransform(plrcomponent, 1));
        CTable<CR14GestureTargetCS::MT *> gesturetargets(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
        gamespace->GlobalFindComponentSystemMT<CR14GestureTargetCS>(&gesturetargets);
        for (unsigned __int64 idx = 0; idx < gesturetargets.Used(); ++idx)
        {
            gesturetargets[idx]->DebugRender(lefthandxform);
            gesturetargets[idx]->DebugRender(righthandxform);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
static C3Vector kRedColor(1.0f, 0.0f, 0.0f);
static C3Vector kOrangeColor(1.0f, 0.549019635f, 0.0f);
static C3Vector kGreenColor(0.0f, 1.0f, 0.0f);
static C3Vector kWhiteColor(1.0f, 1.0f, 1.0f);
}}
