#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kPitchBlender = RAD_SYM("blend_pitch");
static const CSymbol64 kYawBlender = RAD_SYM("blend_yaw");
static const CSymbol64 kSpeedBlender = RAD_SYM("blend_speed");
static const CSymbol64 kStemCollisionName = RAD_SYM("CLL_C1_Stem1");
static const CSymbol64 kCystEvents[] = {
    RAD_SYM("event_cyst_unpowered"),
    RAD_SYM("event_cyst_power_up"),
    RAD_SYM("event_cyst_power_down"),
    RAD_SYM("event_cyst_idle"),
    RAD_SYM("event_cyst_active"),
    RAD_SYM("event_cyst_agitated"),
    RAD_SYM("event_cyst_triggered"),
    RAD_SYM("event_cyst_exploding"),
    RAD_SYM("event_cyst_decaying"),
    RAD_SYM("event_cyst_resting"),
    RAD_SYM("event_cyst_regrow"),
};
}}

#include "engine/libs/components/canimationcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
static const float kCenteredPitch = 0.0f;
static const float kCenteredYaw = 0.5f;
}}
namespace NRadEngine { namespace NRadGame {
struct SUpdateContext {
public:
    float dt;
    ::NRadEngine::C3Vector playerlevelpos;
    ::NRadEngine::CAnimationCS::MT * animcs;
    ::NRadEngine::NRadGame::CR14PowerFieldSensorCS::MT * sensorcs;
    ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT * biosporespawnercs;
    ::NRadEngine::NRadGame::CR14PlayerNavCS::MT * playernavcs;
    ::NRadEngine::SCompactPoolHandle hplayernavpool;
    ::NRadEngine::CTransfQ worldtolevel;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SUpdateContext) == 88, "sizeof NRadEngine::NRadGame::SUpdateContext");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, dt) == 0, "offsetof NRadEngine::NRadGame::SUpdateContext::dt");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, playerlevelpos) == 4, "offsetof NRadEngine::NRadGame::SUpdateContext::playerlevelpos");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, animcs) == 16, "offsetof NRadEngine::NRadGame::SUpdateContext::animcs");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, sensorcs) == 24, "offsetof NRadEngine::NRadGame::SUpdateContext::sensorcs");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, biosporespawnercs) == 32, "offsetof NRadEngine::NRadGame::SUpdateContext::biosporespawnercs");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, playernavcs) == 40, "offsetof NRadEngine::NRadGame::SUpdateContext::playernavcs");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, hplayernavpool) == 48, "offsetof NRadEngine::NRadGame::SUpdateContext::hplayernavpool");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, worldtolevel) == 52, "offsetof NRadEngine::NRadGame::SUpdateContext::worldtolevel");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateContext, pad_) == 84, "offsetof NRadEngine::NRadGame::SUpdateContext::pad_");
#include "engine/libs/presence/cpresencereg.h"

#include "engine/libs/animation/clinearblend.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/events/ceventdb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/csphere.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/animation/canimtree.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/events/ceventdb_impl.h"

namespace NRadEngine {
extern const float kR14CystActiveRange;
extern const float kR14CystAgitatedRange;
extern const float kR14CystTriggerRange;
extern const float kR14CystTriggerDelay;
extern const float kR14CystRegenPeriod;
extern const float kR14CystMinProgressForTracking;
extern const float kR14CystMinProgressForTriggering;
extern const float kR14CystMaxActiveLean;
extern const float kR14CystDecayPeriod;
extern const float kR14CystExplodeRange;
extern const float kR14CystBlastApplyTime;
extern const float kR14CystBlastAccel;
extern const float kR14CystExplosiveDamge;
extern const float kR14CystBlendSmoothing;
extern const float kR14CystSpeedSmoothing;
extern const float kSpaceballsMaxVelocity;
extern const float kCystMaterialTransitionTime;
extern const float kCystMaterialAggressiveMin;
extern const float kCystMaterialAggressiveMax;
extern const unsigned __int64 kSpaceballsPlayAimAnim;
namespace NRadGame {
static const CSymbol64 kAnimStateNames[18] = {
    RAD_SYM("eAimAnim"),       RAD_SYM("eIdleAnim"),         RAD_SYM("eActiveAnim"), RAD_SYM("eAgitatedAnim"),
    RAD_SYM("eExplodingAnim"), RAD_SYM("eIdleExplodedAnim"), RAD_SYM("eRegrowAnim"),
};
}}

namespace NRadEngine {
namespace NRadGame {
SR14SpaceballCI::SR14SpaceballCI()
    : stateindex(0xffffffffffffffff), dataidx(0xffffffffffffffff), state(0), flags(0), hp(100.0f), timer(3.402823466e+38f), pitch(0.0f), yaw(0.5f), speed(0.0f),
      playerdistsqd(3.402823466e+38f), powerdistsqd(3.402823466e+38f), leveltf(), tfoffset(0.0f), animprogress(0.0f), mateffects(0.0f, 0.0f),
      activechannel(0xffffffffffffffff), aggressivechannel(0xffffffffffffffff), activestemchannel(0xffffffffffffffff),
      aggressivestemchannel(0xffffffffffffffff), pitchblender(0), yawblender(0), speedblender(0), yawspring(), pitchspring(), speedspring()
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
int SR14SpaceballCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle)
{
    s.Copy(hp);
    s.Copy(timer);
    s.Copy(pitch);
    s.Copy(yaw);
    s.Copy(speed);
    s.Copy(activity);
    s.Copy(flags);
    s.Copy(activechannel);
    s.Copy(aggressivechannel);
    s.Copy(activestemchannel);
    s.Copy(aggressivestemchannel);
    if (s.Loading()) {
        SetPowerChanged(1);
        CDeferredMethodMarker marker(&cs.__MethodQueue(), 0);
        for (unsigned __int64 i = 0; i < 18; ++i)
            animinfos[i].marker = marker;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SpaceballCS::InitSpaceballCI(SR14SpaceballCI &ci, const SR14SpaceballCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    ci.collisionstate = SR14SpaceballCI::eInvalidBulb;
    ci.SetDynamicEnabled(1);
    ci.SetStaticEnabled(1);
    ci.hself.Set(GetMT(), comphandle);
    ci.hmodel.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hxf.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hxf.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spaceballcs.cpp", 0xaf, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14SpaceballCS because it couldn't find the transform component");

    CBox actorbox = ci.hmodel.ComponentSystem<CModelCS>()->ActorBox(ci.hmodel.Component());
    ci.tfoffset = C3Vector::unity * (actorbox.Height() * 0.5f);
    ci.hradiation.Find(gamespace, cd.explosionradiation.actor.NodeID(), cd.explosionradiation.component);
    ci.hanimation.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hanimation.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spaceballcs.cpp", 0xbb, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14SpaceballCS because it couldn't find the animation component");

    ci.pitchblender = RAD_NEW_IN_(*mspace, CLinearBlend)(&ci.pitch);
    ci.yawblender = RAD_NEW_IN_(*mspace, CLinearBlend)(&ci.yaw);
    ci.speedblender = RAD_NEW_IN_(*mspace, CLinearBlend)(&ci.speed);
    ci.yaw = kCenteredYaw;
    ci.yawspring.Reset(kCenteredYaw);
    ci.yawspring.SetSmoothTime(kR14CystBlendSmoothing);
    ci.pitch = kCenteredPitch;
    ci.pitchspring.Reset(kCenteredPitch);
    ci.pitchspring.SetSmoothTime(kR14CystBlendSmoothing);
    ci.speed = 1.0f;
    ci.speedspring.Reset(1.0f);
    ci.speedspring.SetSmoothTime(kR14CystSpeedSmoothing);

    CAnimationCS *animationcs = ci.hanimation.ComponentSystem<CAnimationCS>()->GetST();
    animationcs->RegisterBlender(ci.hanimation.Component(), kPitchBlender, ci.pitchblender);
    animationcs->RegisterBlender(ci.hanimation.Component(), kYawBlender, ci.yawblender);
    animationcs->RegisterBlender(ci.hanimation.Component(), kSpeedBlender, ci.speedblender);

    CSymbol64 gsname = gamespace->LevelName();
    SPlayAnimSpec spec(kEmptySymbol);
    if (kSpaceballsPlayAimAnim) {
        spec.Init(kEmptySymbol, 0);
        cd.animspecs[2].FillSpec(spec);
        animationcs->PlayAnimation(ci.hanimation.Component(), spec, gsname, &ci.animinfos[2].target);
    }
    spec.Init(kEmptySymbol, 0);
    cd.animspecs[cd.defaultstate].FillSpec(spec);
    animationcs->PlayAnimation(ci.hanimation.Component(), spec, gsname, &ci.animinfos[cd.defaultstate].target);
    GenerateAnimators(ci, cd);

    ci.SetSwitched(1);
    ci.state = cd.defaultstate;
    ci.SetStateLocked(cd.StateLocked());
    ci.stateindex = statetable[ci.state].Used();
    statetable[ci.state].Grow(comphandle);
    ci.activity = 0.0f;
    ci.SetPowerChanged(1);

    ci.hsensor.Find(gamespace, SActor(cd.lookup.actorid), kEmptySymbol);
    if (!ci.hsensor.Valid())
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Spaceball '%s' could not find its own sensor!", gamespace->ActorDisplayName(cd.lookup.actorid));
        } while (0);
    ci.hbiosporespawner.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hbiosporespawner.Valid())
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Spaceball '%s' can't find R14BioSpore on this actor.", gamespace->ActorDisplayName(cd.lookup.actorid));
        } while (0);
    ci.hphysics.Find(gamespace, compid.actor, kEmptySymbol);
    SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SpaceballCS::SaveLoadInternal(CGameSaveStream &s)
{
    int err = SaveLoadComponentInstances(s, components);

    unsigned short numitems = components.numitems;
    s.Copy(numitems);
    for (unsigned short i = 0; i < numitems; ++i) {
        SComponentID compid = components.owners[i];
        if (compid.actor.genidx != 0xffff)
            compid.actor.genidx = 0;
        s.Copy(compid);
        SCompactPoolHandle hcomp = components.HandleFromOwner(compid);
        unsigned int state = s.Saving() ? components.entries[i].state : 0;
        s.Copy(state);
        if (s.Loading() && components.IsValidHandle(hcomp))
            SwitchState(hcomp, (ESpaceballState)state, 0);
    }

    unsigned __int64 eventcnt = eventbuffer.Used();
    s.Copy(eventcnt);
    if (s.Loading()) {
        eventbuffer.RemoveAll();
        for (unsigned __int64 i = 0; i < eventcnt; ++i) {
            SMeteredComponentEvent event;
            CSymbol64 name(0xffffffffffffffff);
            s.Copy(name);
            s.Copy(event);
            eventbuffer.InsertSorted(name, event);
        }
    } else {
        for (unsigned __int64 i = 0; i < eventcnt; ++i) {
            SMeteredComponentEvent event = eventbuffer.GetValue(i);
            CSymbol64 name = event.name;
            s.Copy(name);
            s.Copy(event);
        }
    }
    return err;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SpaceballCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateBlenders(float dt)
{
    for (unsigned __int64 compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14SpaceballCI &ci = components.entries[compidx];
        float yaw = 0.0f;
        float pitch = 0.0f;
        float speed = 1.0f;
        CR14PowerFieldSensorCS::MT *sensorcs = ci.hsensor.ComponentSystem<CR14PowerFieldSensorCS>();
        SCompactPoolHandle hsensor = ci.hsensor.Component();
        CTransfQ leveltolocal = ci.hxf.ComponentSystem<CTransformCS>()->ComputeLevelToLocalTransfQ(ci.hxf.Component());
        CComponentHandle<CR14PowerCS> &closestpower = sensorcs->ClosestDynamicObject(hsensor);
        C3Vector aimdir = sensorcs->ClosestDynamicObjectLevelPos(hsensor) * leveltolocal;
        const float mindistsqd = CMath::Min(closestpower.Valid() ? ci.powerdistsqd : 3.402823466e+38f, ci.playerdistsqd);
        const float agitatedsqd = kR14CystAgitatedRange * kR14CystAgitatedRange;
        const float triggersqd = kR14CystTriggerRange * kR14CystTriggerRange;
        if (!ci.ShouldAim()) {
            pitch = kCenteredPitch;
            yaw = kCenteredYaw;
            speed = 1.0f;
        } else {
            if (!closestpower.Valid()) {
                CTransfQ worldtolocal = ci.hxf.ComponentSystem<CTransformCS>()->ComputeWorldToLocalTransfQ(ci.hxf.Component());
                aimdir = hplayernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(hplayernav.Component()).T() * worldtolocal;
            }
            const C3Vector aimnormal = aimdir.Normalized();
            yaw = (aimnormal.Dot(C3Vector::unitx) + 1.0f) * 0.5f;
            pitch = -aimnormal.Dot(C3Vector::unitz);
            if (lasered == ci.dataidx) {
                speed = (1.0f - ci.hp / 100.0f) * 2.0f;
            } else {
                speed = CMath::Clamp(mindistsqd, 0.001f, agitatedsqd);
                speed = (speed - agitatedsqd) / (triggersqd - agitatedsqd);
            }
        }
        if (ci.state == eActive) {
            yaw = CMath::Clamp(yaw, 0.5f - kR14CystMaxActiveLean * 0.5f, 0.5f + kR14CystMaxActiveLean * 0.5f);
            pitch = CMath::Clamp(pitch, -kR14CystMaxActiveLean, kR14CystMaxActiveLean);
        }
        UpdateSprings(ci, dt, yaw, pitch, speed);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateUnpowered()
{
    for (__int64 i = toprocess[eUnpowered]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eUnpowered][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            PlayAnim(ci, 11);
            FireEvent(ci.hself.Component(), kCystEvents[eUnpowered]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        }
        SwitchState(statetable[eUnpowered][i], DetermineState(ci), 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdatePoweringUp()
{
    for (__int64 i = toprocess[ePoweringUp]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[ePoweringUp][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            if (ci.StateLocked())
                PlayAnim(ci, 15);
            else
                PlayAnim(ci, 9);
            FireEvent(ci.hself.Component(), kCystEvents[ePoweringUp]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
            continue;
        }
        ci.animprogress = 1.0f - ci.hanimation.ComponentSystem<CAnimationCS>()->GetLayerProgress(ci.hanimation.Component(), RAD_SYM("fullbody"));
        if (ci.animprogress > kR14CystMinProgressForTracking)
            ci.SetShouldAim(1);
        if (ci.activity == 0.0f) {
            SwitchState(statetable[ePoweringUp][i], ePoweringDown, 0);
        } else if (AnimAlmostFinished(ci, 9)) {
            SwitchToCollision(ci, SR14SpaceballCI::eStaticBulb);
            SwitchState(statetable[ePoweringUp][i], DetermineState(ci), 0);
        } else {
            ESpaceballState nextstate = ci.animprogress >= kR14CystMinProgressForTriggering ? DetermineState(ci) : (ESpaceballState)ci.state;
            if (nextstate >= eTriggered) {
                SwitchToCollision(ci, SR14SpaceballCI::eStaticBulb);
                SwitchState(statetable[ePoweringUp][i], eExploding, 0);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdatePoweringDown()
{
    for (__int64 i = toprocess[ePoweringDown]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[ePoweringDown][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            if (ci.StateLocked())
                PlayAnim(ci, 16);
            else
                PlayAnim(ci, 10);
            FireEvent(ci.hself.Component(), kCystEvents[ePoweringDown]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        } else if (ci.activity == 1.0f) {
            ci.animprogress = 1.0f - ci.hanimation.ComponentSystem<CAnimationCS>()->GetLayerProgress(ci.hanimation.Component(), RAD_SYM("fullbody"));
            SwitchState(statetable[ePoweringDown][i], ePoweringUp, 0);
        } else if (AnimAlmostFinished(ci, 10)) {
            SwitchState(statetable[ePoweringDown][i], eUnpowered, 0);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateIdle()
{
    for (__int64 i = toprocess[eIdle]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eIdle][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eStaticBulb);
            PlayAnim(ci, 3);
            FireEvent(ci.hself.Component(), kCystEvents[eIdle]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        }
        SwitchState(statetable[eIdle][i], DetermineState(ci), 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateActive()
{
    for (__int64 i = toprocess[eActive]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eActive][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eDynamicBulb);
            PlayAnim(ci, 4);
            FireEvent(ci.hself.Component(), kCystEvents[eActive]);
            ci.SetShouldAim(1);
            ci.SetSwitched(0);
        }
        SwitchState(statetable[eActive][i], DetermineState(ci), 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateAgitated()
{
    for (__int64 i = toprocess[eAgitated]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eAgitated][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eDynamicBulb);
            PlayAnim(ci, 5);
            FireEvent(ci.hself.Component(), kCystEvents[eAgitated]);
            ci.SetShouldAim(1);
            ci.SetSwitched(0);
        }
        SwitchState(statetable[eAgitated][i], DetermineState(ci), 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateTriggered()
{
    for (__int64 i = toprocess[eTriggered]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eTriggered][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eDynamicBulb);
            ci.timer = kR14CystTriggerDelay;
            ci.speed = 2.0f;
            PlayAnim(ci, 5);
            FireEvent(ci.hself.Component(), kCystEvents[eTriggered]);
            ci.SetShouldAim(1);
            ci.SetSwitched(0);
        }
        ci.timer -= context->dt;
        if (ci.timer < 0.0f)
            SwitchState(statetable[eTriggered][i], eExploding, 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateExploding()
{
    for (__int64 i = toprocess[eExploding]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eExploding][i]);
        const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (ci.Switched()) {
            if (ci.StateLocked())
                PlayAnim(ci, 13);
            else
                PlayAnim(ci, 6);
            FireEvent(ci.hself.Component(), kCystEvents[eExploding]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
            ci.timer = kR14CystDecayPeriod;
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            if (ci.hradiation.Valid() && (!ci.PoppedFromLaser() || cd.laserradiatesonpop))
                ci.hradiation.ComponentSystem<CR14RadiationCS>()->DeferredEnableComponent(ci.hradiation.Component(), eEnableComponent);

            C3Vector toplayer = context->playerlevelpos - ci.leveltf.T();
            unsigned int playernear = ci.playerdistsqd < kR14CystExplodeRange * kR14CystExplodeRange;
            unsigned int powernear = ci.powerdistsqd < kR14CystExplodeRange * kR14CystExplodeRange;
            if (ci.PlayerTriggered()) {
                EmitOnCystPoppedByPlayer(ci.hself.Component());
                const SMeteredComponentEvent &event = cd.eventcystpoppedbyplayer;
                if (eventbuffer.FindKey(event.name) == -1 && !eventbuffer.Full()) {
                    eventbuffer.InsertSorted(event.name, event);
                    gamespace->SendComponentEventGlobal(event);
                }
            } else if (ci.PoppedFromLaser()) {
                EmitOnCystPoppedByLaser(ci.hself.Component());
            } else {
                EmitOnCystPoppedByObject(ci.hself.Component());
                const SMeteredComponentEvent &event = cd.eventcystpoppedbyobject;
                if (eventbuffer.FindKey(event.name) == -1 && !eventbuffer.Full()) {
                    eventbuffer.InsertSorted(event.name, event);
                    gamespace->SendComponentEventGlobal(event);
                }
            }

            if (playernear && (!ci.PoppedFromLaser() || cd.laserpushesonpop)) {
                const float distsqd = CMath::Max(1.0f, ci.playerdistsqd);
                C3Vector velocity = toplayer.Normalized() * kSpaceballsMaxVelocity / distsqd;
                context->playernavcs->DeferredAddExternalForce(context->hplayernavpool, SActor(), velocity, velocity.Mag(), kR14CystBlastAccel, kR14CystBlastApplyTime);
                for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
                    CPhBody *body = context->playernavcs->GetBodyHandIsHoldingOnto(context->hplayernavpool, (EArm)armidx);
                    if (body == nullptr)
                        context->playernavcs->DeferredForceReleaseHeldObject(context->hplayernavpool, (EArm)armidx, 0);
                    CComponentHandle<CPhysicsCS> hbodyphysics = CPhysicsCS::ComponentFromBody(body);
                    CComponentHandle<CR14TouchInteractCS> hbodytouch;
                    hbodytouch.Find(hbodyphysics, kEmptySymbol);
                    if (!hbodytouch.Valid() || !hbodytouch.ComponentSystem<CR14TouchInteractCS>()->CanPlayerCarryObject(hbodytouch.Component()))
                        context->playernavcs->DeferredForceReleaseHeldObject(context->hplayernavpool, (EArm)armidx, 0);
                }
                EmitOnCystPushedPlayer(ci.hself.Component());
                const SMeteredComponentEvent &event = cd.eventcystpushedplayer;
                if (eventbuffer.FindKey(event.name) == -1 && !eventbuffer.Full()) {
                    eventbuffer.InsertSorted(event.name, event);
                    gamespace->SendComponentEventGlobal(event);
                }
                CComponentHandle<CR14RadiationShieldsCS> hplayershields;
                hplayershields.Find(hplayernav, kEmptySymbol);
                if (hplayershields.Valid())
                    hplayershields.ComponentSystem<CR14RadiationShieldsCS>()->DeferredIrradiateSUs(hplayershields.Component(), kR14CystExplosiveDamge, gamespace->LevelName(), eDTCyst);
            }

            if (playernear || powernear) {
                SPhApplyForceData forcedata;
                CSphere damagesphere(ci.leveltf.T() * context->worldtolevel.Inverse(), 0.0f);
                forcedata.from = damagesphere;
                damagesphere.r = 5.0f;
                forcedata.to = damagesphere;
                forcedata.fstrength = kSpaceballsMaxVelocity;
                forcedata.fdecay = 1.0f;
                forcedata.felapseds = 0.1f;
                forcedata.flags.SetTo(0x1cb, 1);
                CPhZone *zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
                zone->ApplyForce(forcedata, CPhTarget(kEmptySymbol, 0xffffffff, 0xffffffff, 0));
            }

            if (ci.hbiosporespawner.Valid() && (!ci.PoppedFromLaser() || cd.laseremitssporesonpop))
                context->biosporespawnercs->DeferredRestartSpawner(ci.hbiosporespawner.Component());
        }
        if (AnimAlmostFinished(ci, 6))
            SwitchState(statetable[eExploding][i], eDecaying, 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateDecaying()
{
    for (__int64 i = toprocess[eDecaying]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eDecaying][i]);
        const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            PlayAnim(ci, 7);
            FireEvent(ci.hself.Component(), kCystEvents[eDecaying]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        }
        if (Energized(ci)) {
            ci.timer -= context->dt;
            if (ci.timer < 0.0f) {
                if (ci.hradiation.Valid())
                    ci.hradiation.ComponentSystem<CR14RadiationCS>()->DeferredDisableComponent(ci.hradiation.Component(), (EComponentEnableCategory)1);
                ci.timer = ci.PoppedFromLaser() ? cd.laserrespawntime : kR14CystRegenPeriod;
                SwitchState(statetable[eDecaying][i], eResting, 0);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateResting()
{
    for (__int64 i = toprocess[eResting]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eResting][i]);
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            PlayAnim(ci, 7);
            FireEvent(ci.hself.Component(), kCystEvents[eResting]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        }
        if (!Energized(ci))
            continue;
        ci.timer -= context->dt;
        if (ci.timer < 0.0f)
            SwitchState(statetable[eResting][i], eRegenerating, 0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::UpdateRegenerating()
{
    for (__int64 i = toprocess[eRegenerating]; i >= 0; --i) {
        SR14SpaceballCI &ci = components.Get(statetable[eRegenerating][i]);
        const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (ci.Switched()) {
            SwitchToCollision(ci, SR14SpaceballCI::eNoBulb);
            if (ci.StateLocked())
                PlayAnim(ci, 14);
            else
                PlayAnim(ci, 8);
            FireEvent(ci.hself.Component(), kCystEvents[eRegenerating]);
            ci.SetShouldAim(0);
            ci.SetSwitched(0);
        }
        if (!Energized(ci))
            continue;
        if (AnimAlmostFinished(ci, 8)) {
            SwitchToCollision(ci, SR14SpaceballCI::eDynamicBulb);
            SwitchState(statetable[eRegenerating][i], eIdle, 0);
            EmitOnCystRegrow(ci.hself.Component());
            const SMeteredComponentEvent &event = cd.eventcystregrow;
            if (eventbuffer.FindKey(event.name) == -1 && !eventbuffer.Full()) {
                eventbuffer.InsertSorted(event.name, event);
                gamespace->SendComponentEventGlobal(event);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::PlayAnim(SR14SpaceballCI &ci, unsigned __int64 animidx)
{
    const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
    SPlayAnimSpec spec(kEmptySymbol);
    cd.animspecs[animidx].FillSpec(spec);
    if (animidx == 9 || animidx == 10) {
        spec.startprogress = ci.animprogress;
        spec.transitionparms.udurationin = 1000000;
        spec.transitionparms.smoothin = 0.3f;
        spec.transitionparms.blendcurvep = 1.0f;
        spec.transitionparms.blendcurves = 0.5f;
    }
    CAnimationCS::MT *acs = ci.hanimation.ComponentSystem<CAnimationCS>();
    acs->DeferredPlayAnimation(ci.hanimation.Component(), spec, gamespace->LevelName(), &ci.animinfos[animidx].target);
    ci.animinfos[animidx].marker = acs->DeferredMethodMarker();
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SpaceballCS::AnimAlmostFinished(SR14SpaceballCI &ci, unsigned __int64 animidx)
{
    if (ci.animinfos[animidx].marker.Ready()) {
        CAnimTreeTarget &target = ci.animinfos[animidx].target;
        if (!target.Valid() || target->Root()->GetProgress() > 0.95f)
            return 1;
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::FireEvent(SCompactPoolHandle handle, CSymbol64 event)
{
    const SR14SpaceballCI &ci = components.Get(handle);
    const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
    gamespace->SendComponentEvent(event, ComponentOwner(handle), cd.lookup.name);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::SwitchToCollision(SR14SpaceballCI &ci, SR14SpaceballCI::ER14BulbCollision collision) const
{
    if (ci.collisionstate == collision)
        return;
    const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (!ci.hphysics.Valid())
        return;
    CPhysicsCS::SEnableCollisionOpts enableopts(0);
    enableopts.enable = 1;
    enableopts.allbodies = 0;
    CPhysicsCS::SEnableCollisionOpts disableopts = enableopts;
    disableopts.enable = 0;
    CPhysicsCS::MT *physcs = ci.hphysics.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle hphyspool = ci.hphysics.Component();
    switch (collision) {
    case SR14SpaceballCI::eNoBulb:
        if (ci.DynamicEnabled())
            physcs->DeferredEnableCollision(hphyspool, disableopts, cd.dynamiccollisionname);
        if (ci.StaticEnabled())
            physcs->DeferredEnableCollision(hphyspool, disableopts, cd.staticcollisionname);
        ci.SetDynamicEnabled(0);
        ci.SetStaticEnabled(0);
        break;
    case SR14SpaceballCI::eStaticBulb:
        if (ci.DynamicEnabled())
            physcs->DeferredEnableCollision(hphyspool, disableopts, cd.dynamiccollisionname);
        if (!ci.StaticEnabled())
            physcs->DeferredEnableCollision(hphyspool, enableopts, cd.staticcollisionname);
        ci.SetDynamicEnabled(0);
        ci.SetStaticEnabled(1);
        break;
    case SR14SpaceballCI::eDynamicBulb:
        if (!ci.DynamicEnabled())
            physcs->DeferredEnableCollision(hphyspool, enableopts, cd.dynamiccollisionname);
        if (ci.StaticEnabled())
            physcs->DeferredEnableCollision(hphyspool, disableopts, cd.staticcollisionname);
        ci.SetDynamicEnabled(1);
        ci.SetStaticEnabled(0);
        break;
    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid collision type in CR14SpaceballCS::SwitchToCollision()"); } while (0);
        return;
    }
    ci.collisionstate = collision;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SpaceballCS::EventCB(const SComponentEvent &evt)
{
    CSymbol64 activate = CR14PowerFieldSensorCS::kSensorEvents[0];
    CSymbol64 deactivate = CR14PowerFieldSensorCS::kSensorEvents[1];
    if (evt.name == activate || evt.name == deactivate) {
        for (unsigned int compidx = 0; compidx < components.numenabled; ++compidx) {
            SR14SpaceballCI &ci = components.entries[compidx];
            const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
            if (evt.nodeid == gamespace->ActorNodeID(cd.lookup.actorid)) {
                ci.activity = evt.name == activate ? 1.0f : 0.0f;
                ci.SetPowerChanged(1);
                return 0;
            }
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::GenerateAnimators(SR14SpaceballCI &ci, const SR14SpaceballCD::SProperties &cd)
{
    CAnimationCS *acs = ci.hanimation.ComponentSystem<CAnimationCS>()->GetST();
    SCompactPoolHandle hanimpool = ci.hanimation.Component();
    ci.activechannel = acs->GenerateRealAnimator(hanimpool, cd.activelayeralias, CAnimController::eReplace, 0.0f, 0.0f, 1);
    ci.aggressivechannel = acs->GenerateRealAnimator(hanimpool, cd.aggressivelayeralias, CAnimController::eReplace, 0.0f, 0.0f, 1);
    ci.activestemchannel = acs->GenerateRealAnimator(hanimpool, cd.activestemlayeralias, CAnimController::eReplace, 0.0f, 0.0f, 1);
    ci.aggressivestemchannel = acs->GenerateRealAnimator(hanimpool, cd.aggressivestemlayeralias, CAnimController::eReplace, 0.0f, 0.0f, 1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14SpaceballCS::CR14SpaceballCS(const CComponentSystemInit &i)
    : CComponentSystem(i), heventcb(0xffffffffffffffff), context(nullptr), lasered(0xffffffffffffffff)
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SpaceballCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());

    context = RAD_NEW(SUpdateContext)();
    for (unsigned __int64 i = 0; i < eStateCount; ++i) {
        statetable[i].Reserve(datatable->Used());
        statetable[i].SetExpansion(0);
        toprocess[i] = 0;
    }

    const unsigned __int64 numanimators = 4;
    realanimatordata.Setup(CMemParmsT<unsigned __int64>(datatable->Used() * numanimators, 0, CMemoryContext::CurrentPtr()));

    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spaceballcs.cpp", 0x38f, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14SpaceballCS because it couldn't find the player navigation component on the player actor");

    context->animcs = gamespace->FindComponentSystemMT<CAnimationCS>();
    context->biosporespawnercs = gamespace->FindComponentSystemMT<CR14BioSporeSpawnerCS>();
    context->playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    context->hplayernavpool = hplayernav.Component();
    context->sensorcs = gamespace->FindComponentSystemMT<CR14PowerFieldSensorCS>();
    if (context->sensorcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spaceballcs.cpp", 0x399, RAD_SYM("RAD:DATA ERROR"), "R14Spaceball can't find R14PowerFieldSensor in level '%s'. Have the cysts been refreshed?", gamespace->LevelNameStr());

    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14SpaceballCS::InitSpaceballCI, 0));

    eventbuffer.Setup(CMemParmsT<unsigned __int64>(64, 0, CMemoryContext::CurrentPtr()));
    heventcb = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14SpaceballCS, &CR14SpaceballCS::EventCB>(this, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SpaceballCS::Shutdown()
{
    if (heventcb != 0xffffffffffffffff) {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(heventcb);
        heventcb = 0xffffffffffffffff;
    }
    eventbuffer.RemoveAll();
    for (unsigned __int64 i = 0; i < eStateCount; ++i)
        statetable[i].SetUsed(0, 0);
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14SpaceballCI &ci = components.entries[i];
        CAnimationCS::MT *animcs = ci.hanimation.ComponentSystem<CAnimationCS>();
        SCompactPoolHandle hanimpool = ci.hanimation.Component();
        animcs->TerminateRealAnimator(hanimpool, ci.activechannel, 0);
        animcs->TerminateRealAnimator(hanimpool, ci.aggressivechannel, 0);
        animcs->TerminateRealAnimator(hanimpool, ci.activestemchannel, 0);
        animcs->TerminateRealAnimator(hanimpool, ci.aggressivestemchannel, 0);
        {
            CAllocator *previous = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(mspace);
            mspace->Free(CMemory::Destruct(ci.pitchblender));
            CMemoryContext::SetCurrent(previous);
        }
        {
            CAllocator *previous = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(mspace);
            mspace->Free(CMemory::Destruct(ci.yawblender));
            CMemoryContext::SetCurrent(previous);
        }
        {
            CAllocator *previous = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(mspace);
            mspace->Free(CMemory::Destruct(ci.speedblender));
            CMemoryContext::SetCurrent(previous);
        }
        ci.pitchblender = 0;
        ci.yawblender = 0;
        ci.speedblender = 0;
    }
    components.Shutdown();
    datatable = 0;
    if (context) {
        CAllocator *previous = &CMemoryContext::Current();
        CMemoryContext::SetCurrent(&CMemoryContext::Current());
        CMemoryContext::Current().Free(CMemory::Destruct(context));
        CMemoryContext::SetCurrent(previous);
        context = 0;
    }
    lasered = 0xffffffffffffffff;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SpaceballCS::Update()
{
    context->dt = GameSpaceClock()->TimeDelta();
    for (unsigned __int64 i = eventbuffer.Used() - 1; i != 0xffffffffffffffff; --i) {
        SMeteredComponentEvent &event = eventbuffer.GetValue(i);
        event.timeout -= context->dt;
        if (event.timeout <= 0.0f)
            eventbuffer.Remove(i, 1);
    }

    if (components.numenabled == 0)
        return;
    if (!hplayernav.Valid())
        return;

    float aggressionrangeinv = 1.0f / (kCystMaterialAggressiveMin - kCystMaterialAggressiveMax);
    float materialtranstimeinv = 1.0f / kCystMaterialTransitionTime;
    context->worldtolevel = CTransfQ::identity;
    gamespace->ComputeWorldToLevel(context->worldtolevel);
    context->playerlevelpos = context->playernavcs->FinalTransform(context->hplayernavpool).T() * context->worldtolevel;

    realanimatordata.RemoveAll();
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14SpaceballCI &ci = components.entries[i];
        const SR14SpaceballCD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.hp = lasered == ci.dataidx && ci.state >= eIdle && ci.state < eExploding ? CMath::Max(0.0f, ci.hp - cd.laserdamagerate * context->dt) : CMath::Min(100.0f, ci.hp + cd.laserhealrate * context->dt);
        ci.leveltf = ci.hxf.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(ci.hxf.Component());
        ci.leveltf.OffsetT(-(ci.tfoffset * ci.leveltf.R()));

        SCompactPoolHandle hsensor = ci.hsensor.Component();
        const float distsqd = (context->playerlevelpos - ci.leveltf.T()).SquaredMag();
        ci.playerdistsqd = distsqd;
        ci.powerdistsqd = context->sensorcs->ClosestDynamicObjectDistSqd(hsensor);
        CR14PowerFieldSensorCS *sensorcs = context->sensorcs;
        ci.SetCanTrigger(sensorcs->CanTrigger(hsensor));
        float dist = CMath::Sqrt(CMath::Min(ci.playerdistsqd, ci.powerdistsqd));

        SCompactPoolHandle hanimpool = ci.hanimation.Component();
        if (ci.PowerChanged()) {
            if (ci.activity == 1.0f) {
                ci.mateffects.x = CMath::Saturate(context->dt * materialtranstimeinv + ci.mateffects.x);
                if (CMath::FuzzyCmpEQ(ci.mateffects.x, 1.0f, 4.76837158e-07f))
                    ci.SetPowerChanged(0);
            } else {
                ci.mateffects.x = CMath::Saturate(ci.mateffects.x - context->dt * materialtranstimeinv);
                if (CMath::FuzzyCmpEQ(ci.mateffects.x, 0.0f, 4.76837158e-07f))
                    ci.SetPowerChanged(0);
            }
            SRealAnimatorUpdate update = { ci.activechannel, hanimpool, ci.mateffects.x, 1.0f };
            realanimatordata.Grow(update);
            update.handle = ci.activestemchannel;
            realanimatordata.Grow(update);
        }

        ci.mateffects.y = CMath::Clamp(dist, kCystMaterialAggressiveMin, kCystMaterialAggressiveMax);
        ci.mateffects.y = (ci.mateffects.y - kCystMaterialAggressiveMax) * aggressionrangeinv;
        ci.mateffects.y = CMath::Clamp(ci.mateffects.y, 0.0f, ci.mateffects.x);
        SRealAnimatorUpdate update = { ci.aggressivechannel, hanimpool, ci.mateffects.y, 1.0f };
        realanimatordata.Grow(update);
        update.handle = ci.aggressivestemchannel;
        realanimatordata.Grow(update);
    }
    context->animcs->UpdateRealAnimators(&realanimatordata);

    for (unsigned __int64 i = 0; i < eStateCount; ++i)
        toprocess[i] = statetable[i].Used() - 1;

    UpdateUnpowered();
    UpdatePoweringUp();
    UpdatePoweringDown();
    UpdateIdle();
    UpdateActive();
    UpdateAgitated();
    UpdateTriggered();
    UpdateExploding();
    UpdateDecaying();
    UpdateResting();
    UpdateRegenerating();
    UpdateBlenders(context->dt);
    lasered = 0xffffffffffffffff;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14SpaceballCS::ESpaceballState CR14SpaceballCS::DetermineState(SR14SpaceballCI &ci) const
{
    if (ci.StateLocked())
        return (ESpaceballState)ci.state;
    ESpaceballState nextstate;
    ci.animprogress = 0.0f;
    const float &powerdistsqd = ci.powerdistsqd;
    const float &playerdistsqd = ci.playerdistsqd;
    float mindistsqd = CMath::Min(powerdistsqd, playerdistsqd);
    if (ci.state < eExploding && ci.hp <= 0.0f) {
        nextstate = eExploding;
        ci.SetPoppedFromLaser(1);
    } else if (ci.state == eUnpowered) {
        if (Energized(ci))
            nextstate = ePoweringUp;
        else
            return (ESpaceballState)ci.state;
    } else if (!Energized(ci)) {
        nextstate = ePoweringDown;
    } else if (ci.CanTrigger() && mindistsqd < kR14CystTriggerRange * kR14CystTriggerRange) {
        nextstate = eTriggered;
        ci.SetPlayerTriggered(playerdistsqd < powerdistsqd ? 1 : 0);
        ci.SetPoppedFromLaser(0);
    } else if (mindistsqd < kR14CystAgitatedRange * kR14CystAgitatedRange || lasered == ci.dataidx) {
        nextstate = eAgitated;
    } else if (mindistsqd < kR14CystActiveRange * kR14CystActiveRange) {
        nextstate = eActive;
    } else {
        nextstate = eIdle;
    }
    return nextstate;
}
}
}

namespace NRadEngine {
namespace NRadGame {
SR14DangerUtils::ER14BioDanger CR14SpaceballCS::QueryDanger(const SMeshHit &hit)
{
    CPhBody *phbody = hit.phhitresult.phtarget.ResolveBody();
    if (phbody && phbody->Context() && phbody->BodyData().name == kStemCollisionName && phbody->Context()->IsType<CPhysicsCS>()) {
        const CPhysicsCS::MT *physcs = static_cast<const CPhysicsCS::MT *>(phbody->Context());
        SActor actor = physcs->ComponentOwner(SCompactPoolHandle((unsigned int)phbody->IntContext()));
        const CR14SpaceballCS::MT *spaceballcs = physcs->GameSpaceMT()->FindComponentSystemMT<CR14SpaceballCS>();
        if (spaceballcs) {
            SCompactPoolHandle hcystpool = spaceballcs->Component(actor, kEmptySymbol);
            if (spaceballcs->IsComponentValid(hcystpool))
                return spaceballcs->Energized(hcystpool) ? SR14DangerUtils::eBDActiveCyst : SR14DangerUtils::eBDInactiveCyst;
        }
    }
    return SR14DangerUtils::eBDNoDanger;
}
}
}
