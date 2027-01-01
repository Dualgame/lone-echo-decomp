#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "containers/ccompactpool.h"
#include "simulation/cclock.h"
#include "components/ccomponentsystem.h"
#include "components/canimationcs.h"
#include "components/ctransformcs.h"
#include "engine/libs/simulation/cclock.h"
#include "components/cphysicscs.h"
#include "components/cmodelcs.h"
#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include <float.h>
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cqueue.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
extern const unsigned __int64 kEnablePlayerExtrapolation;
extern const unsigned __int64 kEnablePlayerPhysicsTimeOffset;
static const unsigned __int64 kEnableProjectiveVelBlending = 1;
extern const unsigned __int64 kNetPhysicsObjectHistorySize;
extern const unsigned __int64 kR14EnableRemotePlayerExtrap;
extern const unsigned __int64 kR14NetRayCastForPlayerCollision;
extern const float kDiscPosessionTimeOffsetScale;
extern const float kExtrapBlendOutCollisionTimeMax;
extern const float kExtrapBlendOutCollisionTimeMin;
static const float kHostileFreeFloatingTimeOffsetMax = 0.2f;
static const float kHostileFreeFloatingTimeOffsetMin = -0.04444f;
static const float kHostileHoldingLevelTimeOffsetMax = -0.04444f;
static const float kHostileHoldingLevelTimeOffsetMin = -0.04444f;
static const float kHostileHoldingPlayerTimeOffsetMax = 0.2f;
static const float kHostileHoldingPlayerTimeOffsetMin = 0.0f;
extern const float kIndexFingerSmoothTime;
extern const float kNetPlayerMaxPredictTime;
extern const float kPlayerPhysicsDebugTimeOffset;
extern const float kSocialFreeFloatingTimeOffsetMax;
extern const float kSocialFreeFloatingTimeOffsetMin;
extern const float kSocialHoldingLevelTimeOffsetMax;
extern const float kSocialHoldingLevelTimeOffsetMin;
extern const float kSocialHoldingPlayerTimeOffsetMax;
extern const float kSocialHoldingPlayerTimeOffsetMin;
static const float kTeammateFreeFloatingTimeOffsetMax = 0.2f;
static const float kTeammateFreeFloatingTimeOffsetMin = -0.04444f;
static const float kTeammateHoldingLevelTimeOffsetMax = -0.04444f;
static const float kTeammateHoldingLevelTimeOffsetMin = -0.04444f;
static const float kTeammateHoldingPlayerTimeOffsetMax = 0.2f;
static const float kTeammateHoldingPlayerTimeOffsetMin = 0.0f;
extern const float kThumbSmoothTime;
extern const float kTimeOffsetDistMax;
extern const float kTimeOffsetDistMin;
extern const float kTimeOffsetFloatingBlendSpeed;
extern const float kTimeOffsetHoldingOnBlendSpeed;
static const float kTimeOffsetPredictionExtra = 0.03333f;
extern const float kTimeOffsetVelMax;
extern const float kTimeOffsetVelMin;
extern const unsigned __int64 kEnableProjectiveBlending;
extern const unsigned __int64 kR14DoFastProjectiveVelBlend;
extern const unsigned __int64 kR14ExtrapUsingHeldPlayerVel;
extern const float kDefaultProjectiveBlendTime;
extern const float kFastProjectiveVelBlendTime;
extern const float kFreeFloatingTimeOffsetMax;
extern const float kFreeFloatingTimeOffsetMin;
extern const float kHoldingLevelTimeOffsetMax;
extern const float kHoldingLevelTimeOffsetMin;
extern const float kHoldingPlayerTimeOffsetMax;
extern const float kHoldingPlayerTimeOffsetMin;
extern const float kRemotePlayerTimeBaseOffset;
extern const float kRemotePosBlendFreeFloating;
extern const float kRemotePosBlendHoldingLevel;
extern const float kRemotePosBlendHoldingPlayer;
}

namespace NRadEngine { namespace NRadGame {
void SR14NetPlayerStateMsg::Send(CR14NetGameMT &net, unsigned __int64 dst) { net.Broadcast(*this, SPeer::kAllPeers, dst); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14RemotePlayerCS::InitRemotePlayerCI(SR14RemotePlayerCI &ci, const SR14RemotePlayerCD::SProperties &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    ci.hph = physics->Component(compid.actor, kEmptySymbol);
    if (!ci.hph.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x6c, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaPhysics");
    ci.hxf = xf->Component(compid.actor, kEmptySymbol);
    if (!ci.hxf.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x70, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaTransform");
    ci.hmodel = model->Component(compid.actor, kEmptySymbol);
    if (!ci.hmodel.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x74, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaModel");
    ci.hbody = body->Component(compid.actor, kEmptySymbol);
    if (!ci.hbody.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x78, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires R14Body");
    ci.hnetph = netphysics->Component(compid.actor, kEmptySymbol);
    if (!ci.hnetph.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x7c, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires R14NetPhysics");
    ci.dataidx = uint16_(dataidx);
    ci.userid = SR14NetUserId::kInvalid;
    ci.distancetofrisbee = FLT_MAX;
    ci.posessesfrisbee = 0;
    CAnimationCS::MT *animcs = gamespace->FindComponentSystemMT<CAnimationCS>();
    ci.lefthandanim = animcs->Component(compid.actor, kEmptySymbol);
    ci.leftthumbupspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.leftindexfingerspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.lefthandtriggerspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.leftfacebuttonspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.lefthandoverridespring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.lefthandoverrideselectspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.leftthumbblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.leftthumbupspring);
    ci.leftindexfingerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.leftindexfingerspring);
    ci.lefthandtriggerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.lefthandtriggerspring);
    ci.leftfacebuttonblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.leftfacebuttonspring);
    ci.lefthandoverrideblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.lefthandoverridespring);
    ci.lefthandoverrideselectblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.lefthandoverrideselectspring);
    ci.rightthumbupspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.rightindexfingerspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.righthandtriggerspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.rightfacebuttonspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.righthandoverridespring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.righthandoverrideselectspring = RAD_NEW_IN_(*mspace, CSpring<float>);
    ci.rightthumbblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.rightthumbupspring);
    ci.rightindexfingerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.rightindexfingerspring);
    ci.righthandtriggerblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.righthandtriggerspring);
    ci.rightfacebuttonblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.rightfacebuttonspring);
    ci.righthandoverrideblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.righthandoverridespring);
    ci.righthandoverrideselectblend = RAD_NEW_IN_(*mspace, CSpringBlend)(ci.righthandoverrideselectspring);
    ci.leftthumbupspring->SetSmoothTime(kThumbSmoothTime);
    ci.leftindexfingerspring->SetSmoothTime(kIndexFingerSmoothTime);
    ci.rightthumbupspring->SetSmoothTime(kThumbSmoothTime);
    ci.rightindexfingerspring->SetSmoothTime(kIndexFingerSmoothTime);
    CAnimationCS *animst = animcs->GetST();
    if (animcs->IsComponentValid(ci.lefthandanim)) {
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftHandTriggerBlend"), ci.lefthandtriggerblend);
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftIndexFingerBlend"), ci.leftindexfingerblend);
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftThumbBlend"), ci.leftthumbblend);
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftFaceButtonBlend"), ci.leftfacebuttonblend);
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftHandOverrideBlend"), ci.lefthandoverrideblend);
        animst->RegisterBlender(ci.lefthandanim, RAD_SYM("LeftHandOverrideContextNormalBlend"), ci.lefthandoverrideblend);
    }
    ci.righthandanim = animcs->Component(compid.actor, kEmptySymbol);
    if (animcs->IsComponentValid(ci.righthandanim)) {
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightHandTriggerBlend"), ci.righthandtriggerblend);
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightIndexFingerBlend"), ci.rightindexfingerblend);
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightThumbBlend"), ci.rightthumbblend);
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightFaceButtonBlend"), ci.rightfacebuttonblend);
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightHandOverrideBlend"), ci.righthandoverrideblend);
        animst->RegisterBlender(ci.righthandanim, RAD_SYM("RightHandOverrideContextNormalBlend"), ci.righthandoverrideblend);
    }
    body->DeferredPlayIdle(ci.hbody);
    ci.statehistory = RAD_NEW(CLinkedList<SR14NetPlayerHistoryState>);
    ci.historysize = 0;
    ci.localtimestamp = 0;
    ci.remotetimestamp = 0;
    ci.lastrecvtime = 0;
    ci.lastsendtime = 0;
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (netphysics && netphysics->IsComponentValid(ci.hnetph) && kEnablePlayerExtrapolation && !net.IsServer()) {
        netphysics->DeferredSetPredictStepCB(ci.hnetph, CCallback<SR14NetPhysicsPredictStep &, void>::Create<CR14RemotePlayerCS, &CR14RemotePlayerCS::PredictFutureState>(this));
        if (kEnableProjectiveBlending)
            netphysics->DeferredEnableProjectiveBlending(ci.hnetph, 1);
        netphysics->DeferredSetMaxPredictTime(ci.hnetph, kNetPlayerMaxPredictTime);
    }
    ci.paused = 0;
    ci.gotfirstupdate = 0;
    return 0;
}
}}
namespace NRadEngine {
 extern const unsigned __int64 kEnablePlayerExtrapolationOri;}
namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::PredictFutureState(SR14NetPhysicsPredictStep &predictStep) {
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SCompactPoolHandle hcomp = Component(net.UserActor(SR14NetUserId(predictStep.in.index, predictStep.in.genidx)).actor, kEmptySymbol);
    SR14RemotePlayerCI &ci = components.Get(hcomp);
    C3Vector predictionvel = predictStep.in.v;
    if (kR14ExtrapUsingHeldPlayerVel) {
        unsigned int holdingontolocal = 0;
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
            if (ci.playerstate.holdingontouserid[armidx] == net.UserId()) {
                holdingontolocal = 1;
                break;
            }
        }
        if (holdingontolocal) {
            predictionvel = navcs->Velocity(navhandle);
            if (navcs->AttachedToStaticCollision(navhandle))
                predictionvel = navcs->ReferenceVelocity(navhandle);
        }
    }
    predictStep.out = predictStep.in;
    predictStep.out.com = predictStep.in.com + predictionvel * predictStep.extraptime;
    if (kEnablePlayerExtrapolationOri) {
        const CQuaternion spin = 0.5f * CQuaternion(0.0f, predictStep.in.w.x, predictStep.in.w.y, predictStep.in.w.z) * predictStep.in.ori;
        predictStep.out.ori = CQuaternion(predictStep.in.ori + spin * predictStep.extraptime);
        predictStep.out.ori.Normalize();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::OnComponentDisabled(::NRadEngine::SCompactPoolHandle hcomp)
{
    ::NRadEngine::NRadGame::SR14RemotePlayerCI &ci = components.Get(hcomp);
    while (ci.statehistory->Head())
    {
        ::NRadEngine::NRadGame::SR14NetPlayerHistoryState *state = ci.statehistory->Head();
        state->Remove();
        ::NRadEngine::CLinkedList<::NRadEngine::NRadGame::SR14NetPlayerHistoryState> &list = freehistorylist;
        state->Remove();
        state->root = &list;
        if (list.tail)
            list.tail->next = state;
        state->previous = list.tail;
        list.tail = state;
        if (!list.head)
            list.head = state;
        --ci.historysize;
    }
}
} }

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::OnComponentRecycled(SCompactPoolHandle hcomp) {
    SR14RemotePlayerCI &ci = components.Get(hcomp);
    ci.hph.generation++;
    ci.hxf.generation++;
    ci.hmodel.generation++;
    ci.hbody.generation++;
    ci.lefthandanim.generation++;
    ci.righthandanim.generation++;
    ci.hnetph.generation++;
    ci.gotfirstupdate = 0;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnablePlayerHandsTimeOffset;
extern const unsigned __int64 kEnableSyncedPeerTime;
extern const float kPlayerHandsDebugTimeOffset;
}

namespace NRadEngine { namespace NRadGame {
SR14NetPlayerHistoryState *CR14RemotePlayerCS::AddHistoryState(SR14RemotePlayerCI &ci)
{
    if (!freehistorylist.Head())
        return nullptr;
    SR14NetPlayerHistoryState *newstate = freehistorylist.Head();
    newstate->Remove();
    ++ci.historysize;
    return newstate;
}

void CR14RemotePlayerCS::RemoveHistoryState(SR14RemotePlayerCI &ci, SR14NetPlayerHistoryState *state)
{
    state->Remove();
    freehistorylist.InsertAtEnd(state);
    --ci.historysize;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::InterpolateState(const SR14NetPlayerHistoryState &tail, unsigned __int64 targettime, SR14NetPlayerHistoryState &out)
{
    const SR14NetPlayerHistoryState *prev = tail.Previous();
    const SR14NetPlayerHistoryState *curr = &tail;
    if (targettime >= tail.sendtime) {
        out = tail;
        return;
    }
    while (prev && curr && prev->Previous() && prev->sendtime >= targettime) {
        curr = prev;
        prev = curr->Previous();
    }
    if (!prev) {
        out = *curr;
        return;
    }
    if (prev->sendtime >= targettime) {
        out = *prev;
        return;
    }
    const float t = (float)(targettime - prev->sendtime) / (float)(curr->sendtime - prev->sendtime);
    out = *prev;
    out.ori = CQuaternion::Slerp(t, prev->ori, curr->ori);
    out.ori.Normalize();
    out.rhandtrans.R() = CQuaternion::Slerp(t, prev->rhandtrans.R(), curr->rhandtrans.R());
    out.rhandtrans.R().Normalize();
    out.lhandtrans.R() = CQuaternion::Slerp(t, prev->lhandtrans.R(), curr->lhandtrans.R());
    out.lhandtrans.R().Normalize();
    out.rhandtrans.T() = CMath::Lerp(t, prev->rhandtrans.T(), curr->rhandtrans.T());
    out.lhandtrans.T() = CMath::Lerp(t, prev->lhandtrans.T(), curr->lhandtrans.T());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::PlayerStateCB(const SMsg<SR14NetPlayerStateMsg> &rec)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    RAD_ASSERT(components.numenabled <= net.NumRemoteUsers());
    if (net.IsServer() && net.IsGhost(rec->userid))
        return;
    if (!net.IsGhost(rec->userid)) {
        for (unsigned short i = components.numenabled; i < components.numitems; ++i) {
            SR14RemotePlayerCI &ci = components.entries[i];
            SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
            if (ci.userid != SR14NetUserId::kInvalid && ci.userid == rec->userid) {
                gamespace->DeferredEnableActor(ComponentOwner(hcomp));
                break;
            }
        }
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        if (ci.userid != rec->userid)
            continue;
        if (ci.statehistory->Tail() && rec->sendtime < ci.statehistory->Tail()->sendtime)
            continue;
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        SR14NetPlayerState &playerstate = ci.playerstate;
        playerstate = rec->playerstate;
        ci.lastrecvtime = net.FrameTimeStampMicroSeconds();
        ci.lastsendtime = rec->sendtime;
        ci.leftthumbupspring->SetGoal(playerstate.leftthumbup ? 0.0f : 1.0f);
        ci.leftindexfingerspring->SetGoal(playerstate.leftindexfingerpoint ? -1.0f : (float)playerstate.lefthandtriggerblend);
        ci.lefthandtriggerspring->SetGoal(playerstate.lefthandtriggerblend);
        ci.leftfacebuttonspring->SetGoal(1.0f);
        ci.lefthandoverridespring->SetGoal(0.0f);
        ci.lefthandoverrideselectspring->SetGoal(1.0f);
        ci.rightthumbupspring->SetGoal(playerstate.rightthumbup ? 0.0f : 1.0f);
        ci.rightindexfingerspring->SetGoal(playerstate.rightindexfingerpoint ? -1.0f : (float)playerstate.righthandtriggerblend);
        ci.righthandtriggerspring->SetGoal(playerstate.righthandtriggerblend);
        ci.rightfacebuttonspring->SetGoal(1.0f);
        ci.righthandoverridespring->SetGoal(0.0f);
        ci.righthandoverrideselectspring->SetGoal(1.0f);
        unsigned int smooth = 1;
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
            if (playerstate.holdingontouserid[armidx] == net.UserId()) {
                smooth = 0;
                break;
            }
        }
        netphysics->GetST()->EnableSmoothing(ci.hnetph, smooth && !kEnablePlayerPhysicsTimeOffset);
        if (kEnablePlayerHandsTimeOffset && !net.IsServer()) {
            if (!ci.statehistory->Tail() || ci.localtimestamp == 0) {
                ci.remotetimestamp = rec->sendtime;
                ci.localtimestamp = net.FrameTimeStampMicroSeconds();
            }
            if (ci.historysize >= kNetPhysicsObjectHistorySize)
                RemoveHistoryState(ci, ci.statehistory->Head());
            SR14NetPlayerHistoryState *newstate = AddHistoryState(ci);
            if (newstate) {
                ci.statehistory->InsertAtEnd(newstate);
                newstate->sendtime = rec->sendtime;
                newstate->ori = rec->playerstate.ori;
                newstate->lhandtrans.T() = rec->playerstate.lefthandoffset;
                newstate->lhandtrans.R() = rec->playerstate.lefthandori;
                newstate->rhandtrans.T() = rec->playerstate.righthandoffset;
                newstate->rhandtrans.R() = rec->playerstate.righthandori;
            }
            if (kR14NetRayCastForPlayerCollision && ci.statehistory->Tail()) {
                float collisiontime = (float)rec->playerstate.collisiontime * (kNetPlayerMaxPredictTime / 255.0f);
                netphysics->DeferredSetMaxPredictTime(ci.hnetph, collisiontime);
            }
            if (kEnablePlayerPhysicsTimeOffset && !net.IsServer() && ci.statehistory->Tail()) {
                float timeoffset = 0.0f;
                float timeoffsetblendspeed = 1.0f;
                float posblenddur = kDefaultProjectiveBlendTime;
                float velblenddur = kDefaultProjectiveBlendTime;
                CalculateTimeOffset(hcomp, timeoffset, timeoffsetblendspeed, posblenddur, velblenddur);
                netphysics->GetST()->SetTimeOffsetGoal(ci.hnetph, timeoffset);
                netphysics->GetST()->SetTimeOffsetBlendSpeed(ci.hnetph, timeoffsetblendspeed);
                netphysics->GetST()->EnableTimeOffset(ci.hnetph, 1);
                netphysics->GetST()->SetProjectiveBlendTime(ci.hnetph, posblenddur, velblenddur);
            }
        }
        if (net.IsServer())
            net.Broadcast(*rec, SPeer::kAllPeers, rec.sender, rec.dst);
        break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::PlayerPausedCB(const SMsg<SR14NetPlayerPausedMsg> &rec)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (net.IsServer())
        net.Broadcast(rec.item, SPeer::kAllPeers, CBroadcaster::kReliable);
    RAD_ASSERT(components.numenabled <= net.NumRemoteUsers());
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        if (ci.userid != rec->userid)
            continue;
        netphysics->DeferredSetPaused(ci.hnetph, rec->paused);
        ci.paused = rec->paused;
    }
    if (net.IsServer()) {
        CMemParmsT<unsigned __int64> mparms(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
        CTable<CR14NetPhysicsCS::MT *> pcs(mparms);
        gamespace->GlobalFindComponentSystemMT<CR14NetPhysicsCS>(&pcs);
        for (unsigned __int64 compsysidx = 0, used = pcs.Used(); compsysidx < used; ++compsysidx) {
            CR14NetPhysicsCS::MT *netcs = pcs[compsysidx];
            if (netcs)
                netcs->DeferredClearOwnership(rec->userid);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::ComputeDistanceToFrisbee(unsigned short entryidx)
{
    SR14RemotePlayerCI &ci = components.entries[entryidx];
    SCompactPoolHandle hcomp = components.HandleFromCompactIndex(entryidx);
    CMemParmsT<unsigned __int64> mparms(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14FrisbeeCS::MT *> fcs(mparms);
    gamespace->GlobalFindComponentSystemMT<CR14FrisbeeCS>(&fcs);
    ci.distancetofrisbee = FLT_MAX;
    ci.posessesfrisbee = 0;
    for (unsigned __int64 fcompsysidx = 0, used = fcs.Used(); fcompsysidx < used; ++fcompsysidx) {
        CR14FrisbeeCS::MT *frisbeecs = fcs[fcompsysidx];
        unsigned short numfrisbees = frisbeecs->NumEnabledComps();
        for (unsigned short i = 0; i < numfrisbees; ++i) {
            SCompactPoolHandle hdisccomp = frisbeecs->HandleFromCompactIndex(i);
            CTransfQ xf = frisbeecs->Transform(hdisccomp);
            float disttofrisbee = (xf.T() - Position(hcomp)).Mag();
            if (disttofrisbee < ci.distancetofrisbee)
                ci.distancetofrisbee = disttofrisbee;
            if (!ci.posessesfrisbee && ci.userid == frisbeecs->Owner(hdisccomp)) {
                C3Vector netpos = netphysics->LastRecievedPosition(ci.hnetph);
                float timesincelastheld = frisbeecs->TimeSinceLastHeldRemote(hdisccomp);
                const float kPosessionDist = 4.0f;
                const float kPosessionTime = 4.0f;
                if ((netpos - xf.T()).SquaredMag() < CMath::Square(kPosessionDist) && timesincelastheld < kPosessionTime)
                    ci.posessesfrisbee = 1;
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::SetRefVelBasedOnHeldPlayer(EArm arm)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    CThreadData<CStackAllocator, 0> stkalloc;
    CQueue<SCompactPoolHandle> rpqueue(CMemParmsT<unsigned __int64>(net.NumRemoteUsers(), 0, stkalloc));
    CSet<SCompactPoolHandle, CTable> rpvisited(CMemParmsT<unsigned __int64>(net.NumRemoteUsers(), 0, stkalloc));
    SCompactPoolHandle heldremote = HeldRemotePlayer(arm);
    if (!IsComponentValid(heldremote))
        return;
    rpqueue.Push(heldremote);
    C3Vector refvel = C3Vector::zero;
    unsigned int refvelfound = 0;
    SCompactPoolHandle hcomp;
    while (rpqueue.Pop(hcomp)) {
        if (rpvisited.Contains(hcomp))
            continue;
        rpvisited.Add(hcomp);
        const SR14RemotePlayerCI &ci = components.Get(hcomp);
        refvel = netphysics->LastAppliedVelocity(ci.hnetph);
        refvelfound = 1;
        for (unsigned __int64 remotearmidx = 0; remotearmidx < 2; ++remotearmidx) {
            SR14NetUserId helduserid = HoldingOnto(hcomp, (EArm)remotearmidx);
            if (helduserid == SR14NetUserId::kInvalid || helduserid == net.UserId())
                continue;
            SCompactPoolHandle nextremoteplayer = HandleFromUserId(helduserid);
            if (!IsComponentValid(nextremoteplayer))
                continue;
            rpqueue.Push(nextremoteplayer);
        }
    }
    if (refvelfound)
        navcs->DeferredOverrideRefVelocity(navhandle, arm, refvel);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::CalculateTimeOffset(SCompactPoolHandle hcomp, float &timeoffsetout, float &offsetblendspeedout, float &posblenddurout, float &velblenddurout)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14RemotePlayerCI &ci = components.Get(hcomp);
    unsigned int holdingontolocal = 0;
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
        if (ci.playerstate.holdingontouserid[armidx] == net.UserId()) {
            holdingontolocal = 1;
            break;
        }
    }
    if (!kR14EnableRemotePlayerExtrap) {
        timeoffsetout = holdingontolocal ? 0.0f : kPlayerPhysicsDebugTimeOffset;
        offsetblendspeedout = 1.0f;
        posblenddurout = kDefaultProjectiveBlendTime;
        velblenddurout = kDefaultProjectiveBlendTime;
        return;
    }
    const unsigned int social = net.MatchType() == RAD_SYM("social");
    const unsigned int mainloop = net.Symbol(RAD_SYM("game_state")) == RAD_SYM("main_loop_update");
    float floatingOffsetMin = 0.0f;
    float holdingLevelOffsetMin = 0.0f;
    float holdingPlayerOffsetMin = 0.0f;
    float floatingOffsetMax = 0.0f;
    float holdingLevelOffsetMax = 0.0f;
    float holdingPlayerOffsetMax = 0.0f;
    if (social || !mainloop) {
        floatingOffsetMin = kSocialFreeFloatingTimeOffsetMin;
        holdingLevelOffsetMin = kSocialHoldingLevelTimeOffsetMin;
        holdingPlayerOffsetMin = kSocialHoldingPlayerTimeOffsetMin;
        floatingOffsetMax = kSocialFreeFloatingTimeOffsetMax;
        holdingLevelOffsetMax = kSocialHoldingLevelTimeOffsetMax;
        holdingPlayerOffsetMax = kSocialHoldingPlayerTimeOffsetMax;
    } else {
        floatingOffsetMin = kFreeFloatingTimeOffsetMin;
        holdingLevelOffsetMin = kHoldingLevelTimeOffsetMin;
        holdingPlayerOffsetMin = kHoldingPlayerTimeOffsetMin;
        floatingOffsetMax = kFreeFloatingTimeOffsetMax;
        holdingLevelOffsetMax = kHoldingLevelTimeOffsetMax;
        holdingPlayerOffsetMax = kHoldingPlayerTimeOffsetMax;
    }
    float minextrap = 0.0f;
    float maxextrap = 0.0f;
    float timeoffsetblendspeed = 1.0f;
    float posblenddur = kDefaultProjectiveBlendTime;
    if (holdingontolocal) {
        minextrap = holdingPlayerOffsetMin;
        maxextrap = holdingPlayerOffsetMax;
        timeoffsetblendspeed = kTimeOffsetHoldingOnBlendSpeed;
        posblenddur = kRemotePosBlendHoldingPlayer;
    } else if (ci.playerstate.lattached || ci.playerstate.rattached) {
        minextrap = holdingLevelOffsetMin;
        maxextrap = holdingLevelOffsetMax;
        timeoffsetblendspeed = kTimeOffsetHoldingOnBlendSpeed;
        posblenddur = kRemotePosBlendHoldingLevel;
    } else {
        minextrap = floatingOffsetMin;
        maxextrap = floatingOffsetMax;
        timeoffsetblendspeed = kTimeOffsetFloatingBlendSpeed;
        posblenddur = kRemotePosBlendFreeFloating;
    }
    const C3Vector netpos = netphysics->LastRecievedPosition(ci.hnetph);
    const float dist = (navcs->FinalTransform(navhandle).T() - netpos).Mag();
    float distpct = 1.0f;
    if (kTimeOffsetDistMax > kTimeOffsetDistMin) {
        distpct = CMath::Clamp((dist - kTimeOffsetDistMin) / (kTimeOffsetDistMax - kTimeOffsetDistMin), 0.0f, 1.0f);
        distpct = 1.0f - distpct;
    }
    const C3Vector netvel = netphysics->LastRecievedVelocity(ci.hnetph);
    float velpct = 1.0f;
    if (kTimeOffsetVelMax > FLT_EPSILON && kTimeOffsetVelMax > kTimeOffsetVelMin)
        velpct = CMath::Clamp((netvel.Mag() - kTimeOffsetVelMin) / (kTimeOffsetVelMax - kTimeOffsetVelMin), 0.0f, 1.0f);
    float discposessionpct = 1.0f;
    if (ci.posessesfrisbee && kDiscPosessionTimeOffsetScale < 1.0f - 4.0f * FLT_EPSILON) {
        discposessionpct = kDiscPosessionTimeOffsetScale;
        if (ci.playerstate.lattached || ci.playerstate.rattached)
            timeoffsetblendspeed = 1.0f;
        else
            timeoffsetblendspeed = 0.15f;
    }
    const float finalpct = distpct * velpct * discposessionpct;
    float extrapamount = CMath::Lerp(finalpct, minextrap, maxextrap);
    if (kExtrapBlendOutCollisionTimeMax > 4.0f * FLT_EPSILON && kR14NetRayCastForPlayerCollision && ci.statehistory->Tail() && netvel.SquaredMag() > 1.90734863e-06f) {
        float collisiontime = (float)ci.playerstate.collisiontime * (kNetPlayerMaxPredictTime / 255.0f);
        unsigned __int64 remotetime = net.PeerTime(ci.userid);
        unsigned __int64 deadreckontime = 0;
        if (remotetime > ci.lastsendtime)
            deadreckontime = remotetime - ci.lastsendtime;
        collisiontime -= (float)deadreckontime * 1e-6f;
        collisiontime = CMath::Max(0.0f, collisiontime);
        float blend = CMath::Clamp((collisiontime - kExtrapBlendOutCollisionTimeMin) / (kExtrapBlendOutCollisionTimeMax - kExtrapBlendOutCollisionTimeMin), 0.0f, 1.0f);
        collisiontime = blend * collisiontime;
        extrapamount = CMath::Min(collisiontime, extrapamount);
    }
    float predictoffset = net.PredictionOffset();
    extrapamount = CMath::Min(extrapamount, predictoffset + kRemotePlayerTimeBaseOffset);
    timeoffsetout = extrapamount;
    offsetblendspeedout = timeoffsetblendspeed;
    posblenddurout = posblenddur;
    velblenddurout = kR14DoFastProjectiveVelBlend ? kFastProjectiveVelBlendTime : posblenddur;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14RemotePlayerCS::OnEnabledAfterComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    net.Listen<SR14NetPlayerStateMsg>(this, &CR14RemotePlayerCS::PlayerStateCB);
    net.Listen<SR14NetPlayerPausedMsg>(this, &CR14RemotePlayerCS::PlayerPausedCB);
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::OnDisabledBeforeComponents() { gamespace->GameMT<CR14Game>()->GetST()->NetGame()->UnlistenAll(this); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14RemotePlayerCS::Connect(SActor actor, SR14NetUserId userid)
{
    SCompactPoolHandle hcomp = Component(actor, kEmptySymbol);
    components.Get(hcomp).userid = userid;
    CR14NetPhysicsCS *netphysics = gamespace->GetST()->FindComponentSystem<CR14NetPhysicsCS>();
    SCompactPoolHandle hnetph = netphysics->Component(actor, kEmptySymbol);
    netphysics->SetOwner(hnetph, userid);
    CR14NetVoipReceiverCS *voip = gamespace->GetST()->FindComponentSystem<CR14NetVoipReceiverCS>();
    voip->Connect(actor, userid);
    gamespace->DeferredDisableActor(ComponentOwner(hcomp));
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14RemotePlayerCS::Disconnect(SActor actor)
{
    SR14RemotePlayerCI &ci = components.Get(Component(actor, kEmptySymbol));
    CR14NetVoipReceiverCS *voip = gamespace->GetST()->FindComponentSystem<CR14NetVoipReceiverCS>();
    voip->Disconnect(actor);
    CR14NetPhysicsCS *netphysics = gamespace->GetST()->FindComponentSystem<CR14NetPhysicsCS>();
    SCompactPoolHandle hnetph = netphysics->Component(actor, kEmptySymbol);
    netphysics->SetOwner(hnetph, SR14NetUserId::kInvalid);
    ci.userid = SR14NetUserId::kInvalid;
    ci.gotfirstupdate = 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14RemotePlayerCS::Initialize()
{
    physics = gamespace->FindComponentSystemMT<CPhysicsCS>();
    if (physics == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x350, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaPhysics");
    xf = gamespace->FindComponentSystemMT<CTransformCS>();
    if (xf == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x354, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaTransform");
    model = gamespace->FindComponentSystemMT<CModelCS>();
    if (model == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x358, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaModel");
    body = gamespace->FindComponentSystemMT<CR14BodyCS>();
    if (body == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x35c, RAD_SYM("RAD:CODE ERROR"), "R14RemotePlayer requires R14Body");
    netphysics = gamespace->FindComponentSystemMT<CR14NetPhysicsCS>();
    if (netphysics == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14remoteplayercs.cpp", 0x360, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires R14NetPhysics");
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14RemotePlayerCS::InitRemotePlayerCI, 0));
    CComponentHandle<CR14PlayerNavCS> navcomphandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    navcs = navcomphandle.ComponentSystem<CR14PlayerNavCS>();
    navhandle = navcomphandle.Component();
    unsigned __int64 historypoolsize = components.numitems * kNetPhysicsObjectHistorySize;
    historyalloctable.Reserve(historypoolsize);
    historyalloctable.SetExpansion(0);
    for (unsigned __int64 i = 0; i < historypoolsize; ++i) {
        historyalloctable.Grow();
        SR14NetPlayerHistoryState &node = historyalloctable.GetLast();
        freehistorylist.Insert(&node);
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14RemotePlayerCS::Finalize()
{
    RAD_CHECK_RETURN(CComponentSystem::Finalize());
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        body->DeferredPlayDefaultGripAnim(ci.hbody, (EArm)1, 1);
        body->DeferredPlayDefaultGripAnim(ci.hbody, (EArm)0, 1);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14RemotePlayerCS::RemoveReferences()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        CAnimationCS::MT *animcs = gamespace->FindComponentSystemMT<CAnimationCS>();
        if (animcs->IsComponentValid(ci.lefthandanim)) {
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftHandTriggerBlend"));
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftIndexFingerBlend"));
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftThumbBlend"));
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftFaceButtonBlend"));
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftHandOverrideBlend"));
            animcs->DeferredUnregisterBlender(ci.lefthandanim, RAD_SYM("LeftHandOverrideContextNormalBlend"));
        }
        if (animcs->IsComponentValid(ci.righthandanim)) {
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightHandTriggerBlend"));
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightIndexFingerBlend"));
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightThumbBlend"));
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightFaceButtonBlend"));
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightHandOverrideBlend"));
            animcs->DeferredUnregisterBlender(ci.righthandanim, RAD_SYM("RightHandOverrideContextNormalBlend"));
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14RemotePlayerCS::Shutdown()
{
    historyalloctable.RemoveAll();
    historyalloctable.Reset();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        RAD_DELETE_IN_(*mspace, ci.leftthumbblend);
        RAD_DELETE_IN_(*mspace, ci.leftindexfingerblend);
        RAD_DELETE_IN_(*mspace, ci.lefthandtriggerblend);
        RAD_DELETE_IN_(*mspace, ci.leftfacebuttonblend);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverrideblend);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverrideselectblend);
        RAD_DELETE_IN_(*mspace, ci.leftthumbupspring);
        RAD_DELETE_IN_(*mspace, ci.leftindexfingerspring);
        RAD_DELETE_IN_(*mspace, ci.lefthandtriggerspring);
        RAD_DELETE_IN_(*mspace, ci.leftfacebuttonspring);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverridespring);
        RAD_DELETE_IN_(*mspace, ci.lefthandoverrideselectspring);
        RAD_DELETE_IN_(*mspace, ci.rightthumbblend);
        RAD_DELETE_IN_(*mspace, ci.rightindexfingerblend);
        RAD_DELETE_IN_(*mspace, ci.righthandtriggerblend);
        RAD_DELETE_IN_(*mspace, ci.rightfacebuttonblend);
        RAD_DELETE_IN_(*mspace, ci.righthandoverrideselectblend);
        RAD_DELETE_IN_(*mspace, ci.rightthumbupspring);
        RAD_DELETE_IN_(*mspace, ci.rightindexfingerspring);
        RAD_DELETE_IN_(*mspace, ci.righthandtriggerspring);
        RAD_DELETE_IN_(*mspace, ci.rightfacebuttonspring);
        RAD_DELETE_IN_(*mspace, ci.righthandoverridespring);
        RAD_DELETE_IN_(*mspace, ci.righthandoverrideselectspring);
        ci.leftthumbblend = nullptr;
        ci.leftindexfingerblend = nullptr;
        ci.lefthandtriggerblend = nullptr;
        ci.leftfacebuttonblend = nullptr;
        ci.lefthandoverrideblend = nullptr;
        ci.lefthandoverrideselectblend = nullptr;
        ci.leftthumbupspring = nullptr;
        ci.leftindexfingerspring = nullptr;
        ci.lefthandtriggerspring = nullptr;
        ci.leftfacebuttonspring = nullptr;
        ci.lefthandoverridespring = nullptr;
        ci.lefthandoverrideselectspring = nullptr;
        ci.rightthumbblend = nullptr;
        ci.rightindexfingerblend = nullptr;
        ci.righthandtriggerblend = nullptr;
        ci.rightfacebuttonblend = nullptr;
        ci.righthandoverrideblend = nullptr;
        ci.righthandoverrideselectblend = nullptr;
        ci.rightthumbupspring = nullptr;
        ci.rightindexfingerspring = nullptr;
        ci.righthandtriggerspring = nullptr;
        ci.rightfacebuttonspring = nullptr;
        ci.righthandoverridespring = nullptr;
        ci.righthandoverrideselectspring = nullptr;
        RAD_DELETE(ci.statehistory);
        ci.statehistory = nullptr;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::UpdateBeforeScripts()
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    RAD_ASSERT(components.numenabled <= net.NumRemoteUsers());
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14RemotePlayerCI &ci = components.entries[entryidx];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(entryidx);
        ComputeDistanceToFrisbee(entryidx);
        if (!kEnablePlayerPhysicsTimeOffset || net.IsServer()) {
            netphysics->DeferredEnableTimeOffset(ci.hnetph, 0);
        } else {
            float timeoffset = 0.0f;
            float timeoffsetblendspeed = 1.0f;
            float posblenddur = kDefaultProjectiveBlendTime;
            float velblenddur = kDefaultProjectiveBlendTime;
            CalculateTimeOffset(hcomp, timeoffset, timeoffsetblendspeed, posblenddur, velblenddur);
            netphysics->DeferredSetTimeOffsetGoal(ci.hnetph, timeoffset);
            netphysics->DeferredSetTimeOffsetBlendSpeed(ci.hnetph, timeoffsetblendspeed);
            netphysics->DeferredEnableTimeOffset(ci.hnetph, 1);
            netphysics->DeferredSetProjectiveBlendTime(ci.hnetph, posblenddur, velblenddur);
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14RemotePlayerCS::UpdatePoseForPhysics()
{
    for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        body->GetST()->UpdatePosePrePhysics(ci.hbody);
    }
    CR14NetGameMT *netgame = gamespace->GameMT<CR14Game>()->NetGameMT();
    if (!netgame->IsDedicated()) {
        SetRefVelBasedOnHeldPlayer(eLeftArm);
        SetRefVelBasedOnHeldPlayer(eRightArm);
    }
}
}
}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14RemotePlayerCS::UpdateCachePoseForPhysics()
{
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        body->CachePosePostAnim(components.entries[i].hbody);
    }
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14RemotePlayerCS::UpdateBody()
{
    const CClock *clock = GameSpaceClock();
    updatedt = clock->TimeDelta();
    updateidt = clock->RealTimeDeltaUs();
    TaskedUpdate(&CR14RemotePlayerCS::UpdateRemoteBody, components.numenabled, 1, "CR14RemotePlayerCS::UpdateRemoteBody");
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnablePlayerHandsTimeOffset;
extern const unsigned __int64 kEnableSyncedPeerTime;
extern const float kPlayerHandsDebugTimeOffset;
}

namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::UpdateRemoteBody(unsigned int start, unsigned int end)
{
    for (unsigned int entryidx = start; entryidx < end; ++entryidx) {
        SR14RemotePlayerCI &ci = components.entries[entryidx];
        CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(uint16_(entryidx));
        ci.leftthumbupspring->TimeStep(updatedt);
        ci.leftindexfingerspring->TimeStep(updatedt);
        ci.lefthandtriggerspring->TimeStep(updatedt);
        ci.leftfacebuttonspring->TimeStep(updatedt);
        ci.lefthandoverridespring->TimeStep(updatedt);
        ci.lefthandoverrideselectspring->TimeStep(updatedt);
        ci.rightthumbupspring->TimeStep(updatedt);
        ci.rightindexfingerspring->TimeStep(updatedt);
        ci.righthandtriggerspring->TimeStep(updatedt);
        ci.rightfacebuttonspring->TimeStep(updatedt);
        ci.righthandoverridespring->TimeStep(updatedt);
        ci.righthandoverrideselectspring->TimeStep(updatedt);
        CTransfQ smoothxf = SmoothTransform(hcomp);
        const SR14NetPlayerState &playerstate = ci.playerstate;
        SR14NetPlayerHistoryState playerhistory;
        if (ci.statehistory->Tail() && kEnablePlayerHandsTimeOffset && !net.IsServer() && ci.localtimestamp > 0) {
            unsigned __int64 remotetime = net.FrameTimeStampMicroSeconds() - ci.localtimestamp + ci.remotetimestamp;
            if (kEnableSyncedPeerTime && !net.IsDedicated())
                remotetime = net.PeerTime(ci.userid);
            unsigned __int64 timeoffsetabs = (unsigned __int64)CMath::Abs(kPlayerHandsDebugTimeOffset * 1000000.0f);
            unsigned __int64 timetarget = remotetime;
            if (kPlayerHandsDebugTimeOffset <= 0.0f && timetarget > timeoffsetabs)
                timetarget = timetarget - timeoffsetabs;
            else if (kPlayerHandsDebugTimeOffset > 0.0f)
                timetarget = timetarget + timeoffsetabs;
            InterpolateState(*ci.statehistory->Tail(), timetarget, playerhistory);
            CPhBody *b = physics->PrimaryBody(ci.hph).ResolveBody();
            smoothxf.T() = b->PosImmediate();
            smoothxf.R() = b->OrientImmediate();
            smoothxf.R().Normalize();
        } else {
            playerhistory.ori = playerstate.ori;
            playerhistory.lhandtrans.T() = playerstate.lefthandoffset;
            playerhistory.lhandtrans.R() = playerstate.lefthandori;
            playerhistory.rhandtrans.T() = playerstate.righthandoffset;
            playerhistory.rhandtrans.R() = playerstate.righthandori;
        }
        const CTransfQ playertrans(smoothxf.T(), smoothxf.R(), 1.0f);
        CTransfQ lhandtrans = playerhistory.lhandtrans;
        CTransfQ rhandtrans = playerhistory.rhandtrans;
        lhandtrans.T() += playertrans.T();
        rhandtrans.T() += playertrans.T();
        body->GetST()->UpdateBodyFacing(ci.hbody, playerhistory.ori, CTransfQS(playertrans), CTransfQS(lhandtrans), CTransfQS(rhandtrans), updatedt);
        body->GetST()->UpdatePosePostPhysics(ci.hbody);
        body->GetST()->UpdateAnimation(ci.hbody, playerstate.grabbing, updatedt, updateidt);
        if (playerstate.usingtouch) {
            SR14GripSurfaceEstimate emptysurface;
            body->GetST()->UpdateTouchArmIK(ci.hbody, CTransfQS(lhandtrans), CTransfQS(rhandtrans), 0, emptysurface, 0, emptysurface);
        } else {
            body->GetST()->UpdateGamepadArmIK(ci.hbody, playerstate.lattached, playerstate.rattached, lhandtrans.T(), rhandtrans.T());
        }
        body->GetST()->CachePosePostAnim(ci.hbody);
    }
}
}}

namespace NRadEngine { extern const unsigned __int64 kEnableRemotePlayerPhysicsLOD; }
namespace NRadEngine { namespace NRadGame {
void CR14RemotePlayerCS::UpdateLODPhysics() {
    if (!kEnableRemotePlayerPhysicsLOD)
        return;
    struct SRemoteDist {
        unsigned short idx;
        SPad<2> pad;
        float dist;
    };
    CPhysicsCS *physicsst = physics->GetST();
    const C3Vector lefthandpos = navcs->FinalHandTransform(navhandle, (EArm)0, 1).T();
    const C3Vector righthandpos = navcs->FinalHandTransform(navhandle, (EArm)1, 1).T();
    const auto comparefn = [](const SRemoteDist &a, const SRemoteDist &b) { return CompareSimpleTypes<float, float>::Compare(a.dist, b.dist); };
    CFixedTable<SRemoteDist, 4> remotedists;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14RemotePlayerCI &ci = components.entries[i];
        const C3Vector pos = xf->ComputeLocalToWorldTransfQ(ci.hxf).T();
        SRemoteDist newrec;
        newrec.idx = i;
        newrec.dist = CMath::Min((lefthandpos - pos).SquaredMag(), (righthandpos - pos).SquaredMag());
        if (newrec.dist > 3.0f) {
            physicsst->EnableAllSkeletons(ci.hph, 0);
        } else if (remotedists.Full()) {
            physicsst->EnableAllSkeletons(components.entries[remotedists.GetLast().idx].hph, 0);
            if (remotedists.GetLast().dist > newrec.dist) {
                remotedists.GetLast() = newrec;
                remotedists.Sort(comparefn);
                physicsst->EnableAllSkeletons(ci.hph, 1);
            }
        } else {
            remotedists.Grow(newrec);
            remotedists.Sort(comparefn);
            physicsst->EnableAllSkeletons(ci.hph, 1);
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
SCompactPoolHandle CR14RemotePlayerCS::HeldRemotePlayer(EArm arm) const
{
    CComponentHandle<CR14TouchInteractCS> holdable = navcs->HoldableObject(navhandle, arm);
    if (!holdable.Valid())
        return SCompactPoolHandle();
    CPhBody *phbody = holdable.ComponentSystem<CR14TouchInteractCS>()->PhBody(holdable.Component());
    if (!phbody || !phbody->Context() || !phbody->Context()->IsType<CPhysicsCS>())
        return SCompactPoolHandle();
    CPhysicsCS *physicscs = (CPhysicsCS *)phbody->Context();
    SActor actor = physicscs->ComponentOwner(SCompactPoolHandle(phbody->IntContext()));
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        if (actor == components.owners[i].actor)
            return components.HandleFromCompactIndex(i);
    }
    return SCompactPoolHandle();
}
}
}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14RemotePlayerCS::NewStateThisFrame(SCompactPoolHandle hpool) const {
    const SR14RemotePlayerCI &ci = components.Get(hpool);
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    return ci.lastrecvtime == net.FrameTimeStampMicroSeconds();
}
SR14NetPlayerState CR14RemotePlayerCS::CurrentState(SCompactPoolHandle hpool) const { return components.Get(hpool).playerstate; }
unsigned __int64 CR14RemotePlayerCS::CurrentStateSendTime(SCompactPoolHandle hpool) const { return components.Get(hpool).lastsendtime; }
}}
