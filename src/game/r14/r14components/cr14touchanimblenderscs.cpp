#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/vr/cvr.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
SR14TouchAnimBlendersCI::SR14TouchAnimBlendersCI() : leftthumbupspring(0.0f), leftindexfingerspring(0.0f), lefthandtriggerspring(0.0f), leftthumbblend(nullptr), leftindexfingerblend(nullptr), lefthandtriggerblend(nullptr), rightthumbupspring(0.0f), rightindexfingerspring(0.0f), righthandtriggerspring(0.0f), rightthumbblend(nullptr), rightindexfingerblend(nullptr), righthandtriggerblend(nullptr), leftfacebuttonspring(0.0f), rightfacebuttonspring(0.0f), leftfacebuttonblend(nullptr), rightfacebuttonblend(nullptr), lefthandoverridespring(0.0f), righthandoverridespring(0.0f), lefthandoverrideblender(nullptr), righthandoverrideblender(nullptr), lefthandoverridecontextselectspring(0.0f), righthandoverridecontextselectspring(0.0f), lefthandoverridecontextselectblender(nullptr), righthandoverridecontextselectblender(nullptr), lefthandoverridenormalcontextspring(0.0f), righthandoverridenormalcontextspring(0.0f), lefthandoverridenormalcontextblender(nullptr), righthandoverridenormalcontextblender(nullptr), lefthandoverriderpscontextspring(0.0f), righthandoverriderpscontextspring(0.0f), lefthandoverriderpscontextblender(nullptr), righthandoverriderpscontextblender(nullptr) {
}
}}

namespace NRadEngine {
extern const float kThumbSmoothTime;
extern const float kIndexFingerSmoothTime;
extern const float kHandTriggerSmoothTime;
extern const float kFaceButtonSmoothTime;
extern const unsigned __int64 kEnableTouchThumbGesture;
extern const unsigned __int64 kEnableTouchPointGesture;
namespace NRadGame {
int CR14TouchAnimBlendersCS::InitR14TouchAnimBlendersCI(SR14TouchAnimBlendersCI &comp, const SR14TouchAnimBlendersCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    comp.dataidx = dataidx;
    comp.lefthandanim.Find(gamespace, compid.actor, data.lefthandmodelname);
    RAD_ASSERT(comp.lefthandanim.Valid());
    comp.leftthumbblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.leftthumbupspring);
    comp.leftindexfingerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.leftindexfingerspring);
    comp.lefthandtriggerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.lefthandtriggerspring);
    comp.rightthumbblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.rightthumbupspring);
    comp.rightindexfingerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.rightindexfingerspring);
    comp.righthandtriggerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.righthandtriggerspring);
    comp.leftfacebuttonblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.leftfacebuttonspring);
    comp.rightfacebuttonblend = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.rightfacebuttonspring);
    comp.lefthandoverrideblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.lefthandoverridespring);
    comp.righthandoverrideblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.righthandoverridespring);
    comp.lefthandoverridecontextselectblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.lefthandoverridecontextselectspring);
    comp.righthandoverridecontextselectblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.righthandoverridecontextselectspring);
    comp.lefthandoverridenormalcontextblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.lefthandoverridenormalcontextspring);
    comp.righthandoverridenormalcontextblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.righthandoverridenormalcontextspring);
    comp.lefthandoverriderpscontextblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.lefthandoverriderpscontextspring);
    comp.righthandoverriderpscontextblender = RAD_NEW_IN_(*mspace, CSpringBlend)(&comp.righthandoverriderpscontextspring);
    comp.leftthumbupspring.SetSmoothTime(kThumbSmoothTime);
    comp.leftindexfingerspring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.lefthandtriggerspring.SetSmoothTime(kHandTriggerSmoothTime);
    comp.rightthumbupspring.SetSmoothTime(kThumbSmoothTime);
    comp.rightindexfingerspring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.righthandtriggerspring.SetSmoothTime(kHandTriggerSmoothTime);
    comp.leftfacebuttonspring.SetSmoothTime(kFaceButtonSmoothTime);
    comp.rightfacebuttonspring.SetSmoothTime(kFaceButtonSmoothTime);
    comp.lefthandoverridespring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.righthandoverridespring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.lefthandoverridecontextselectspring.SetSmoothTime(0.0f);
    comp.righthandoverridecontextselectspring.SetSmoothTime(0.0f);
    comp.lefthandoverridenormalcontextspring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.righthandoverridenormalcontextspring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.lefthandoverriderpscontextspring.SetSmoothTime(kIndexFingerSmoothTime);
    comp.righthandoverriderpscontextspring.SetSmoothTime(kIndexFingerSmoothTime);
    if (comp.lefthandanim.Valid()) {
        CAnimationCS *acs = comp.lefthandanim.ComponentSystem<CAnimationCS>()->GetST();
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftHandTriggerBlend"), comp.lefthandtriggerblend);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftIndexFingerBlend"), comp.leftindexfingerblend);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftThumbBlend"), comp.leftthumbblend);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftFaceButtonBlend"), comp.leftfacebuttonblend);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftHandOverrideBlend"), comp.lefthandoverrideblender);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextSelectBlend"), comp.lefthandoverridecontextselectblender);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextNormalBlend"), comp.lefthandoverridenormalcontextblender);
        acs->RegisterBlender(comp.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextRPSBlend"), comp.lefthandoverriderpscontextblender);
    }
    comp.righthandanim.Find(gamespace, compid.actor, data.righthandmodelname);
    RAD_ASSERT(comp.righthandanim.Valid());
    if (comp.righthandanim.Valid()) {
        CAnimationCS *acs = comp.righthandanim.ComponentSystem<CAnimationCS>()->GetST();
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightHandTriggerBlend"), comp.righthandtriggerblend);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightIndexFingerBlend"), comp.rightindexfingerblend);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightThumbBlend"), comp.rightthumbblend);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightFaceButtonBlend"), comp.rightfacebuttonblend);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightHandOverrideBlend"), comp.righthandoverrideblender);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightHandOverrideContextSelectBlend"), comp.righthandoverridecontextselectblender);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightHandOverrideContextNormalBlend"), comp.righthandoverridenormalcontextblender);
        acs->RegisterBlender(comp.righthandanim.Component(), RAD_SYM("RightHandOverrideContextRPSBlend"), comp.righthandoverriderpscontextblender);
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {

CR14TouchAnimBlendersCS::CR14TouchAnimBlendersCS(const ::NRadEngine::CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(nullptr),
      prevlefthandtrigger(0.0f),
      prevrighthandtrigger(0.0f),
      leftthumbisup(0),
      leftindexisup(0),
      rightthumbisup(0),
      rightindexisup(0),
      lefthandoverrideblend(0.0f),
      righthandoverrideblend(0.0f),
      lefthandoverridecontextselectblend(-1.0f),
      righthandoverridecontextselectblend(-1.0f),
      lefthandoverridenormalcontextblend(0.0f),
      righthandoverridenormalcontextblend(0.0f),
      lefthandoverriderpscontextblend(0.0f),
      righthandoverriderpscontextblend(0.0f),
      manualmask(0) {}

}}

namespace NRadEngine { namespace NRadGame {
CR14TouchAnimBlendersCS::~CR14TouchAnimBlendersCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TouchAnimBlendersCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14TouchAnimBlendersCS::InitR14TouchAnimBlendersCI, 0));
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14TouchAnimBlendersCS::Shutdown()
{
    for (unsigned __int64 i = 0, iused = components.numitems; i < iused; ++i) {
        SR14TouchAnimBlendersCI &ci = components.entries[i];
        if (ci.lefthandanim.Valid()) {
            CAnimationCS *acs = ci.lefthandanim.ComponentSystem<CAnimationCS>()->GetST();
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftHandTriggerBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftIndexFingerBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftThumbBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftFaceButtonBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftHandOverrideBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextSelectBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextNormalBlend"));
            acs->UnregisterBlender(ci.lefthandanim.Component(), RAD_SYM("LeftHandOverrideContextRPSBlend"));
        }
        if (ci.righthandanim.Valid()) {
            CAnimationCS *acs = ci.righthandanim.ComponentSystem<CAnimationCS>()->GetST();
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightHandTriggerBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightIndexFingerBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightThumbBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightFaceButtonBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightHandOverrideBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightHandOverrideContextSelectBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightHandOverrideContextNormalBlend"));
            acs->UnregisterBlender(ci.righthandanim.Component(), RAD_SYM("RightHandOverrideContextRPSBlend"));
        }
        RAD_DELETE_IN_(*mspace, ci.leftthumbblend);
        RAD_DELETE_IN_(*mspace, ci.leftindexfingerblend);
        RAD_DELETE_IN_(*mspace, ci.lefthandtriggerblend);
        RAD_DELETE_IN_(*mspace, ci.leftfacebuttonblend);
        RAD_DELETE_IN_(*mspace, ci.rightthumbblend);
        RAD_DELETE_IN_(*mspace, ci.rightindexfingerblend);
        RAD_DELETE_IN_(*mspace, ci.righthandtriggerblend);
        RAD_DELETE_IN_(*mspace, ci.rightfacebuttonblend);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverrideblender);
        RAD_DELETE_IN_(*mspace, ci.righthandoverrideblender);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverridecontextselectblender);
        RAD_DELETE_IN_(*mspace, ci.righthandoverridecontextselectblender);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverridenormalcontextblender);
        RAD_DELETE_IN_(*mspace, ci.righthandoverridenormalcontextblender);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverriderpscontextblender);
        RAD_DELETE_IN_(*mspace, ci.righthandoverriderpscontextblender);
        ci.leftthumbblend = nullptr;
        ci.leftindexfingerblend = nullptr;
        ci.lefthandtriggerblend = nullptr;
        ci.leftfacebuttonblend = nullptr;
        ci.rightthumbblend = nullptr;
        ci.rightindexfingerblend = nullptr;
        ci.righthandtriggerblend = nullptr;
        ci.rightfacebuttonblend = nullptr;
        ci.lefthandoverrideblender = nullptr;
        ci.righthandoverrideblender = nullptr;
        ci.lefthandoverridecontextselectblender = nullptr;
        ci.righthandoverridecontextselectblender = nullptr;
        ci.lefthandoverridenormalcontextblender = nullptr;
        ci.righthandoverridenormalcontextblender = nullptr;
        ci.lefthandoverriderpscontextblender = nullptr;
        ci.righthandoverriderpscontextblender = nullptr;
    }
    components.Shutdown();
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TouchAnimBlendersCS::UpdateBlenders()
{
    float dt = GameSpaceClock()->TimeDelta();
    float soundthresholddt = 0.1f / dt;
    CComponentHandle<CR14PlayerNavCS> hplayer(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SActor player = hplayer.Valid() ? hplayer.ComponentSystem<CR14PlayerNavCS>()->PlayerActor(hplayer.Component()) : SActor();
    CncaGameSpace::MT *gs = nullptr;
    if (hplayer.Valid())
        gs = hplayer.GamespaceMT();
    if (!gs)
        gs = gamespace;
    unsigned int lttmanual = manualmask.True(1);
    unsigned int ovr = blendoverride.Active(0);
    float leftthumb = ovr ? blendoverride.overrides[0] : 1.0f;
    float leftthumbposblend = 1.0f;
    if (CVR::FaceButton4Gesture() > 9.5367431640625e-07f)
        leftthumbposblend = 0.0f;
    else if (CVR::FaceButton3Gesture() > 9.5367431640625e-07f)
        leftthumbposblend = -1.0f;
    if (CVR::LeftAnalogStickGestureThumbUp() > 9.5367431640625e-07f && kEnableTouchThumbGesture) {
        if (!ovr)
            leftthumb = 0.0f;
        if (!leftthumbisup && !lttmanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_thumb_left_up"), player, kEmptySymbol);
        leftthumbisup = 1;
    }
    if (leftthumbisup && leftthumb != 0.0f) {
        if (!lttmanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_thumb_left_down"), player, kEmptySymbol);
        leftthumbisup = 0;
    }
    unsigned int ltimanual = manualmask.True(2);
    ovr = blendoverride.Active(1);
    float leftindexfinger = ovr ? blendoverride.overrides[1] : CVR::LeftShoulderAnalog() * 0.64f + CVR::LeftShoulder2Analog() * 0.36f;
    if (CVR::LeftShoulder2Point() > 9.5367431640625e-07f && kEnableTouchPointGesture) {
        if (!ovr)
            leftindexfinger = -1.0f;
        if (!leftindexisup && !ltimanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_finger_left_up"), player, kEmptySymbol);
        leftindexisup = 1;
    }
    if (leftindexisup && leftindexfinger != -1.0f) {
        if (!ltimanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_finger_left_down"), player, kEmptySymbol);
        leftindexisup = 0;
    }
    ovr = blendoverride.Active(2);
    float lefthandtrigger = ovr ? blendoverride.overrides[2] : CVR::LeftShoulderAnalog();
    unsigned int rttmanual = manualmask.True(8);
    ovr = blendoverride.Active(3);
    float rightthumb = ovr ? blendoverride.overrides[3] : 1.0f;
    float rightthumbposblend = 1.0f;
    if (CVR::FaceButton2Gesture() > 9.5367431640625e-07f)
        rightthumbposblend = 0.0f;
    else if (CVR::FaceButton1Gesture() > 9.5367431640625e-07f)
        rightthumbposblend = -1.0f;
    if (CVR::RightAnalogStickGestureThumbUp() > 9.5367431640625e-07f && kEnableTouchThumbGesture) {
        if (!ovr)
            rightthumb = 0.0f;
        if (!rightthumbisup && !rttmanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_thumb_right_up"), player, kEmptySymbol);
        rightthumbisup = 1;
    }
    if (rightthumbisup && rightthumb != 0.0f) {
        if (!rttmanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_thumb_right_down"), player, kEmptySymbol);
        rightthumbisup = 0;
    }
    unsigned int rtimanual = manualmask.True(16);
    ovr = blendoverride.Active(4);
    float rightindexfinger = ovr ? blendoverride.overrides[4] : CVR::RightShoulderAnalog() * 0.64f + CVR::RightShoulder2Analog() * 0.36f;
    if (CVR::RightShoulder2Point() > 9.5367431640625e-07f && kEnableTouchPointGesture) {
        if (!ovr)
            rightindexfinger = -1.0f;
        if (!rightindexisup && !rtimanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_finger_right_up"), player, kEmptySymbol);
        rightindexisup = 1;
    }
    if (rightindexisup && rightindexfinger != -1.0f) {
        if (!rtimanual)
            gs->SendComponentEvent(RAD_SYM("event_sound_finger_right_down"), player, kEmptySymbol);
        rightindexisup = 0;
    }
    ovr = blendoverride.Active(5);
    float righthandtrigger = ovr ? blendoverride.overrides[4] : CVR::RightShoulderAnalog();
    float lefthanddelta = (lefthandtrigger - prevlefthandtrigger) / dt;
    float righthanddelta = (righthandtrigger - prevrighthandtrigger) / dt;
    if (!manualmask.True(4)) {
        if (lefthanddelta > soundthresholddt)
            gs->SendComponentEvent(RAD_SYM("event_sound_hand_close_left"), player, kEmptySymbol);
        if (lefthanddelta < -soundthresholddt)
            gs->SendComponentEvent(RAD_SYM("event_sound_hand_open_left"), player, kEmptySymbol);
    }
    if (!manualmask.True(32)) {
        if (righthanddelta > soundthresholddt)
            gs->SendComponentEvent(RAD_SYM("event_sound_hand_close_right"), player, kEmptySymbol);
        if (righthanddelta < -soundthresholddt)
            gs->SendComponentEvent(RAD_SYM("event_sound_hand_open_right"), player, kEmptySymbol);
    }
    prevlefthandtrigger = lefthandtrigger;
    prevrighthandtrigger = righthandtrigger;
    for (unsigned __int64 i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14TouchAnimBlendersCI &ci = components.entries[i];
        ci.leftthumbupspring.SetGoal(leftthumb);
        ci.leftindexfingerspring.SetGoal(leftindexfinger);
        ci.lefthandtriggerspring.SetGoal(lefthandtrigger);
        ci.leftfacebuttonspring.SetGoal(leftthumbposblend);
        ci.rightthumbupspring.SetGoal(rightthumb);
        ci.rightindexfingerspring.SetGoal(rightindexfinger);
        ci.righthandtriggerspring.SetGoal(righthandtrigger);
        ci.rightfacebuttonspring.SetGoal(rightthumbposblend);
        ci.lefthandoverridespring.SetGoal(lefthandoverrideblend);
        ci.righthandoverridespring.SetGoal(righthandoverrideblend);
        ci.lefthandoverridecontextselectspring.SetGoal(lefthandoverridecontextselectblend);
        ci.righthandoverridecontextselectspring.SetGoal(righthandoverridecontextselectblend);
        ci.lefthandoverridenormalcontextspring.SetGoal(lefthandoverridenormalcontextblend);
        ci.righthandoverridenormalcontextspring.SetGoal(righthandoverridenormalcontextblend);
        ci.lefthandoverriderpscontextspring.SetGoal(lefthandoverriderpscontextblend);
        ci.righthandoverriderpscontextspring.SetGoal(righthandoverriderpscontextblend);
        ci.leftthumbupspring.TimeStep(dt);
        ci.leftindexfingerspring.TimeStep(dt);
        ci.lefthandtriggerspring.TimeStep(dt);
        ci.leftfacebuttonspring.TimeStep(dt);
        ci.rightthumbupspring.TimeStep(dt);
        ci.rightindexfingerspring.TimeStep(dt);
        ci.righthandtriggerspring.TimeStep(dt);
        ci.rightfacebuttonspring.TimeStep(dt);
        ci.lefthandoverridespring.TimeStep(dt);
        ci.righthandoverridespring.TimeStep(dt);
        ci.lefthandoverridecontextselectspring.TimeStep(dt);
        ci.righthandoverridecontextselectspring.TimeStep(dt);
        ci.lefthandoverridenormalcontextspring.TimeStep(dt);
        ci.righthandoverridenormalcontextspring.TimeStep(dt);
        ci.lefthandoverriderpscontextspring.TimeStep(dt);
        ci.righthandoverriderpscontextspring.TimeStep(dt);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetLeftOverrideBlend(float val) { lefthandoverrideblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetRightOverrideBlend(float val) { righthandoverrideblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetLeftOverrideContextSelectBlend(float val) { lefthandoverridecontextselectblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetRightOverrideContextSelectBlend(float val) { righthandoverridecontextselectblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetLeftOverrideNormalContextBlend(float val) { lefthandoverridenormalcontextblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetRightOverrideNormalContextBlend(float val) { righthandoverridenormalcontextblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetLeftOverrideRPSContextBlend(float val) { lefthandoverriderpscontextblend = val; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14TouchAnimBlendersCS::SetRightOverrideRPSContextBlend(float val) { righthandoverriderpscontextblend = val; }
}}
