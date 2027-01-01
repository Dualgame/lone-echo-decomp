#include "game/r14/r14components/cr14socketplugcs.h"
#include "components/cphysicscs.h"
#include "containers/ccompactpool.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/nodes/cnode3d.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "engine/libs/simulation/cclock.h"
#include <float.h>

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"

namespace NRadEngine {
namespace NRadGame {
int SR14SocketQuery::SaveLoad(CGameSaveStream &s, CncaGame &game)
{
    s.Copy(mask);
    s.Copy(category);
    s.Copy(requirements);
    s.Copy(distsqd);
    s.Copy(sockettype);
    s.Copy(tfindex);
    hsocket.SaveLoad(s, game);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
SR14SocketPlugCI::SR14SocketPlugCI()
    : state(0), switched(0), linkstate(0), socketindex(0xffff), prevsyncpct(0.0f), lastmag(-FLT_MAX), endrumble(0), lastsyncposls(0.0f)
{
}
}
}

namespace NRadEngine { namespace NRadGame {
int SR14SocketPlugCI::PrepareForLoad(CR14SocketPlugCS &cs, SCompactPoolHandle hpool)
{
    if (cs.Linked(hpool)) {
        SetLoadingSaveGame(1);
        cs.CompleteUnlink(hpool, CR14SocketPlugCS::eLinkedByLoad);
        SetLoadingSaveGame(0);
    }
    return 0;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
static const char *const kStateNames[] = {"Floating", "Held", "Syncing", "Linking", "Linked"};

int SR14SocketPlugCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool)
{
    if (s.Version() == 0) {
        SetLoadingSaveVersion0(1);
        CR14SocketPlugCS &plugcs = static_cast<CR14SocketPlugCS &>(cs);
        const unsigned int oldstate = state;
        s.Copy(state);
        if (s.Loading() && kSocketDebugPrint) {
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[PLUG0] %s => %s (%s)", kStateNames[oldstate], kStateNames[state], cs.ActorNodeID(hpool).String());
            } while (0);
        }
        s.Copy(socketindex);
        s.Copy(prevsocketindex);
        s.Copy(switched);
        s.Copy(sockettype);
        s.Copy(exclusionflagswhenlocked);
        CncaGame &game = *cs.GameSpaceMT()->GetST()->Game();
        hlinkedsocket.SaveLoad(s, game);
        hclosestsocket.SaveLoad(s, game);
        hprevioussocket.SaveLoad(s, game);
        s.Copy(prioritywhenlocked);
        s.Copy(lerpworldstart);
        s.Copy(lerpworldend);
        s.Copy(lerpelapsed);
        s.Copy(savedgraboffset);
        s.Copy(lerplocalstart);
        s.Copy(lerplocalend);
        s.Copy(prevsyncpct);
        prevcansyncsocket.SaveLoad(s, game);
        prevcanlinksocket.SaveLoad(s, game);
        const unsigned int needsdetach = NeedsDetach();
        s.Copy(flags);
        SetLoadingSaveVersion0(1);
        SetNeedsDetach(needsdetach);
        s.Copy(prevsyncpct);
        s.Copy(linkreason);
        s.Copy(lastmag);
        s.Copy(endrumble);
        s.Copy(lastsyncposls);
        if (int erval = query.SaveLoad(s, game))
            return erval;
        CPhysicsCS::MT *physicscs = hphysics.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle hphys = hphysics.Component();
        const unsigned short intcount = physicscs->GetST()->IntegrationDisabledCount(hphys);
        if (intcount > 0x7fff)
            physicscs->GetST()->ForceIntegration(hphys, 1);
        else if (intcount >= 2)
            physicscs->GetST()->ForceIntegration(hphys, 0);
        if (Locked()) {
            const unsigned int socketvalid = hlinkedsocket.Valid();
            const unsigned int socketsaveloaded = socketvalid && hlinkedsocket.ComponentSystem<CR14SocketCS>()->SaveFileLoaded();
            if (socketvalid && socketsaveloaded) {
                CComponentHandle<CR14SocketCS> htempsocket = hlinkedsocket;
                hlinkedsocket.Invalidate();
                SetLoadingSaveGame(1);
                Unlock();
                plugcs.Link(hpool, htempsocket, CR14SocketPlugCS::eLinkedByLoad);
                plugcs.StartLink(hpool);
                plugcs.CompleteLink(hpool);
                SetLoadingSaveVersion0(0);
                SetLoadingSaveGame(0);
            } else {
                plugcs.QueueRelink(hpool);
                state = 0;
            }
        } else {
            SetLoadingSaveVersion0(0);
        }
    } else {
        SetLoadingSaveVersion0(0);
        RAD_ASSERT(cs.SaveVersion() > 0);
        const unsigned int oldstate = state;
        s.Copy(state);
        if (s.Loading() && kSocketDebugPrint) {
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[PLUG1] %s => %s (%s)", kStateNames[oldstate], kStateNames[state], cs.ActorNodeID(hpool).String());
            } while (0);
        }
        s.Copy(socketindex);
        s.Copy(prevsocketindex);
        s.Copy(switched);
        s.Copy(sockettype);
        s.Copy(exclusionflagswhenlocked);
        CncaGame &game = *cs.GameSpaceMT()->GetST()->Game();
        hlinkedsocket.SaveLoad(s, game);
        hclosestsocket.SaveLoad(s, game);
        hprevioussocket.SaveLoad(s, game);
        s.Copy(prioritywhenlocked);
        s.Copy(lerpworldstart);
        s.Copy(lerpworldend);
        s.Copy(lerpelapsed);
        s.Copy(savedgraboffset);
        s.Copy(lerplocalstart);
        s.Copy(lerplocalend);
        s.Copy(prevsyncpct);
        prevcansyncsocket.SaveLoad(s, game);
        prevcanlinksocket.SaveLoad(s, game);
        s.Copy(flags);
        s.Copy(prevsyncpct);
        s.Copy(linkreason);
        s.Copy(lastmag);
        s.Copy(endrumble);
        s.Copy(lastsyncposls);
        if (int erval = query.SaveLoad(s, game))
            return erval;
        if (s.Loading() && hlinkedsocket.Valid()) {
            CComponentHandle<CR14SocketPlugCS> hself;
            hself.Set(static_cast<CR14SocketPlugCS &>(cs).GetMT(), hpool);
            CR14SocketCS *socketcs = hlinkedsocket.ComponentSystem<CR14SocketCS>()->GetST();
            SCompactPoolHandle socketcomp = hlinkedsocket.Component();
            socketcs->ReinitPhysics(socketcomp, hself);
        }
    }
    if (s.Loading())
        graboffset.Invalidate();
    return 0;
}
}
}

namespace NRadEngine {

extern const float kSocketLockedPriority;

namespace NRadGame {

void SR14SocketPlugCI::Lock(unsigned int usephysics)
{
    SCompactPoolHandle hphys = hphysics.Component();
    CPhysicsCS* physicscs = hphysics.compsys;
    prioritywhenlocked = physicscs->Priority(hphys);
    if (!usephysics) {
        exclusionflagswhenlocked = physicscs->BodyTypeExclusionFlags(hphys);
        physicscs->DeferredSetBodyTypeExclusionFlags(hphys, exclusionflagswhenlocked | 0x450);
        if (!flags.True(0x800)) {
            physicscs->DeferredEnableIntegration(hphys, 0);
        }
        if (!flags.True_(11) || flags.True_(10)) {
            physicscs->DeferredSetPriority(hphys, kSocketLockedPriority);
            physicscs->DeferredSetPullsFromPhysics(hphys, 0);
        }
    }
    flags.SetTo(0x80, 1);
    flags.SetTo(0x100, usephysics);
}

}

}

namespace NRadEngine {
namespace NRadGame {
void SR14SocketPlugCI::Unlock()
{
    CPhysicsCS::MT *physicscs = hphysics.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle hphys = hphysics.Component();
    if (!LockedWithPhysics()) {
        physicscs->DeferredSetBodyTypeExclusionFlags(hphys, exclusionflagswhenlocked);
        if (!LoadingSaveGame()) {
            physicscs->DeferredEnableIntegration(hphys, 1);
        }
        if (!LoadingSaveGame() || LoadingSaveVersion0()) {
            physicscs->DeferredSetPriority(hphys, prioritywhenlocked);
            physicscs->DeferredSetPullsFromPhysics(hphys, PullsFromPhysics());
        }
    }
    EnableGrabWhenLocked(0);
    SetLocked(0);
    SetLockedWithPhysics(0);
}

void SR14SocketPlugCI::EnableGrabWhenLocked(unsigned int enable)
{
    touchinteract.ComponentSystem<CR14TouchInteractCS>()->DeferredOverrideCanMoveObject(touchinteract.Component(), enable);
}
}
}

namespace NRadEngine {
void NRadGame::CR14SocketPlugCS::SwitchState(NRadGame::SR14SocketPlugCI &ci, unsigned int newstate) {
    if (ci.state == 2 && newstate != 2) {
        ci.touchinteract.ComponentSystem<NRadGame::CR14TouchInteractCS>()->DeferredSetCantMovePlayer(ci.touchinteract.Component(), 0);
        SetExclusionRecord(ci.hphysics, ci.hsyncsocket, 0);
        NRadGame::CR14PlayerNavCS::MT *playernav = hplayer.ComponentSystem<NRadGame::CR14PlayerNavCS>();
        SCompactPoolHandle playerhandle = hplayer.Component();
        CComponentHandle<NRadGame::CR14LinearPositionConstraintCS> leftpos = playernav->SocketDynamicLinearPositionConstraint(playerhandle, NRadGame::eLeftArm);
        if (leftpos.Valid())
            leftpos.ComponentSystem<NRadGame::CR14LinearPositionConstraintCS>()->DeferredDisableComponent(leftpos.Component(), (EComponentEnableCategory)1);
        CComponentHandle<NRadGame::CR14LinearPositionConstraintCS> rightpos = playernav->SocketDynamicLinearPositionConstraint(playerhandle, NRadGame::eRightArm);
        if (rightpos.Valid())
            rightpos.ComponentSystem<NRadGame::CR14LinearPositionConstraintCS>()->DeferredDisableComponent(rightpos.Component(), (EComponentEnableCategory)1);
        CComponentHandle<NRadGame::CR14OrientationConstraintCS> leftori = playernav->SocketDynamicOrientationConstraint(playerhandle, NRadGame::eLeftArm);
        if (leftori.Valid())
            leftori.ComponentSystem<NRadGame::CR14OrientationConstraintCS>()->DeferredDisableComponent(leftori.Component(), (EComponentEnableCategory)1);
        CComponentHandle<NRadGame::CR14OrientationConstraintCS> rightori = playernav->SocketDynamicOrientationConstraint(playerhandle, NRadGame::eRightArm);
        if (rightori.Valid())
            rightori.ComponentSystem<NRadGame::CR14OrientationConstraintCS>()->DeferredDisableComponent(rightori.Component(), (EComponentEnableCategory)1);
    } else if (newstate == 2 && ci.state != 2) {
        ci.touchinteract.ComponentSystem<NRadGame::CR14TouchInteractCS>()->DeferredSetCantMovePlayer(ci.touchinteract.Component(), 1);
        ci.hsyncsocket = ci.hclosestsocket;
        SetExclusionRecord(ci.hphysics, ci.hsyncsocket, 1);
    }
    if (ci.state <= 2 && newstate >= 3) {
        if (Enabled(ci.hself.Component())) {
            if (ci.hmysocket.Valid()) {
                NRadGame::CR14PowerCS *power = ci.hmysocket.ComponentSystem<NRadGame::CR14PowerCS>()->GetST();
                power->DisableComponent(ci.hmysocket.Component(), (EComponentEnableCategory)0x80);
            }
        }
    } else if (ci.state >= 3 && newstate <= 2) {
        if (ci.hmysocket.Valid()) {
            NRadGame::CR14PowerCS *power = ci.hmysocket.ComponentSystem<NRadGame::CR14PowerCS>()->GetST();
            power->EnableComponent(ci.hmysocket.Component(), (EComponentEnableCategory)0x80);
        }
    }
    ci.state = newstate;
    ci.switched = 1;
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::EnableGrabWhenLocked(SCompactPoolHandle hpool, unsigned int enable)
{
    components.Get(hpool).EnableGrabWhenLocked(enable);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::QueueEnableCustomDuringUpdate(SCompactPoolHandle hpool, unsigned int enable)
{
    if (updatependingcustomenablechange.Used() < updatependingcustomenablechange.Max()) {
        SPendingCustomEnableChange change;
        change.hpool = hpool;
        change.enable = enable;
        updatependingcustomenablechange.Grow(change);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SocketPlugCS needed to en/disable more than %llu components during its update! programmer needs to bump this size.",
                            updatependingcustomenablechange.Max()); } while (0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::UpdateLink(SCompactPoolHandle hpool, unsigned int grabbed, unsigned int, float dt)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    CTransformCS::MT *transformcs = ci.htransform.ComponentSystem<CTransformCS>();
    SCompactPoolHandle htransformpool = ci.htransform.Component();
    if (transformcs == 0)
        return;
    if (ci.switched) {
        CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
        SCompactPoolHandle hsockpool = ci.hlinkedsocket.Component();
        if (grabbed) {
            socketcs->Release(hsockpool, ci.uid);
            ci.Unlock();
            ci.hlinkedsocket.Invalidate();
            SwitchState(ci, 1);
            RAD_ASSERT(!ci.hlinkedsocket.Valid());
        } else {
            ci.switched = 0;
            ci.lerpelapsed = 0.0f;
            ci.SetRestoreGrabOffset(0);
            ci.SetLinkStartRequired(1);
            if (!eupdaterequired) {
                RegisterExclusiveUpdate(&CR14SocketPlugCS::UpdateExclusive, (EExclusiveUpdatePriority)0);
                eupdaterequired = 1;
            }
        }
    } else if (grabbed) {
        Unlink(hpool, eLinkedByPlayer);
    } else {
        ci.lerpelapsed += dt;
        float lerp = CMath::Clamp(ci.lerpelapsed / cd.linklerptime, 0.0f, 1.0f);
        lerp = CMathUtil::accelstep_(lerp, 0.0f, cd.lerpsmoothin, 1.0f - cd.lerpsmoothout, 1.0f);
        if (CMath::FuzzyCmpEQ(lerp, 1.0f, 4.76837158e-07f)) {
            ci.SetLinkEndRequired(1);
            if (!eupdaterequired) {
                RegisterExclusiveUpdate(&CR14SocketPlugCS::UpdateExclusive, (EExclusiveUpdatePriority)0);
                eupdaterequired = 1;
            }
        } else {
            C3Vector nextpos = C3Vector::Lerp(lerp, ci.lerplocalstart.T(), ci.lerplocalend.T());
            CQuaternion nextrot = CQuaternion::Slerp(lerp, ci.lerplocalstart.R(), ci.lerplocalend.R());
            CTransfQ localxf(nextpos, nextrot);
            CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
            SCompactPoolHandle socketcomp = ci.hlinkedsocket.Component();
            if (socketcs->LinkedWithPhysics(socketcomp)) {
                CComponentHandle<CR14RigidAttachConstraintCS> activeconstraint = socketcs->ActiveLinkPhysicsConstraint(socketcomp);
                activeconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->DeferredSetRigidLocalTransform(activeconstraint.Component(), localxf);
            } else {
                transformcs->DeferredSetLocalTransform(htransformpool, localxf);
            }
        }
    }
}
}
}

namespace NRadEngine {
extern const float kSocketSyncNearnessDist;
extern const float kSocketSyncPushInDist;
extern const float kSocketMinMove;
extern const float kSocketMoveScalar;
extern const float kSocketNoise1Freq;
extern const float kSocketNoise2Freq;
extern const float kSocketNoise3Freq;
extern const float kSocketExtentDuration;
extern const float kSocketExtentMoveScalar;
extern const unsigned __int64 kDefaultSocketMode;
extern const unsigned __int64 kDefaultSocketOrientationMode;
namespace NRadGame {
void CR14SocketPlugCS::UpdateSync(SR14SocketPlugCI &ci, EArm armidx, CPhBody *body, float dt)
{
    CR14PlayerNavCS::MT *playernavcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = hplayer.Component();
    CTransfQS handtransfqs = playernavcs->FinalHandTransform(hplayernavpool, armidx, 1);
    CTransfQ handworldtf(handtransfqs.T(), handtransfqs.R(), 1.0f);
    const CTransfQ &bodydelta = ci.savedgraboffset;
    CTransfQ plugworldtf = handworldtf;
    plugworldtf.Prepend(bodydelta);
    C3Vector plugworldpos = plugworldtf.T();
    CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
    CR14SocketCS::MT *socketcs = ci.hclosestsocket.ComponentSystem<CR14SocketCS>();
    SCompactPoolHandle hsock = ci.hclosestsocket.Component();
    unsigned __int64 socketposmode = socketcs->SyncToLinearConstraint(hsock) ? 3 : kDefaultSocketMode;
    unsigned __int64 socketorimode = socketcs->SyncToLinearConstraint(hsock) ? 1 : kDefaultSocketOrientationMode;
    CTransfQ linkworldtf = socketcs->WorldLinkTransform(hsock, ci.socketindex);
    CQuaternion linearconstraintdir;
    if (!socketcs->LinearConstraintDirection(hsock, linearconstraintdir)) {
        CTransfQ mainsockettransf = socketcs->WorldLinkTransform(hsock, 0);
        linearconstraintdir = mainsockettransf.R();
    }
    C3Vector socketfwd = linearconstraintdir.LeftMultUnitZ();
    C3Vector plugdelta = plugworldpos - linkworldtf.T();
    CQuaternion neworient = plugworldtf.R();
    C3Vector projection = C3Vector::ProjectionOnVector(plugdelta, socketfwd);
    if (plugdelta.Dot(socketfwd) < 0.0f) {
        projection = C3Vector::zero;
    }
    float projmag = projection.Mag();
    float nearnesspercent = CMath::Clamp(projmag / kSocketSyncNearnessDist, 0.0f, 1.0f);
    C3Vector origdelta = ci.lerpworldstart.T() - linkworldtf.T();
    float movement = plugdelta.Dot(socketfwd) - origdelta.Dot(socketfwd);
    movement = CMath::Clamp(movement * -1.0f, 0.0f, 100.0f);
    if (ci.lastmag < 0.0f) {
        ci.lastmag = projmag;
        SR14RumbleData sdata;
        ci.shakeid = rcs->DeferredShake(rumble.Component(), sdata);
    }
    float shakemag = CMath::Abs(ci.lastmag - projmag);
    ci.lastmag = projmag;
    unsigned int isleft = armidx == eLeftArm;
    float shakepct = CMath::Clamp(shakemag / 0.003f, 0.0f, 1.0f);
    CFixedTable<float, 3> &rumblesamples = RumbleSamples(ci.dataidx);
    if (ci.shakeid.Ready()) {
        rumblesamples.RemoveAll();
        shakepct = CMath::Max(kSocketMinMove, shakepct);
        shakepct = CMath::Saturate(shakepct * kSocketMoveScalar);
        CR14RumbleCS::Noise(movement, shakepct * kSocketMoveScalar, kSocketNoise1Freq, kSocketNoise2Freq, kSocketNoise3Freq, rumblesamples);
        rcs->DeferredUpdateShake(rumble.Component(), ci.shakeid.Get(), isleft ? &rumblesamples : 0, isleft ? 0 : &rumblesamples);
    }
    if (projmag < 0.001f && !ci.endrumble) {
        SR14RumbleData sdata;
        sdata.seconds = kSocketExtentDuration;
        sdata.priority = 10;
        if (armidx == eLeftArm) {
            sdata.lefttouchmotor.amplitude = shakepct * kSocketExtentMoveScalar;
            sdata.lefttouchmotor.application = 4;
        } else {
            sdata.righttouchmotor.amplitude = shakepct * kSocketExtentMoveScalar;
            sdata.righttouchmotor.application = 4;
        }
        rcs->DeferredShake(rumble.Component(), sdata);
        ci.endrumble = 1;
    } else if (projmag > 0.015f && ci.endrumble) {
        ci.endrumble = 0;
    }
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    float pushdistpercent = 1.0f - CMath::Clamp(movement / kSocketSyncPushInDist, 0.0f, 1.0f);
    float lerp = CMath::Clamp(ci.lerpelapsed / cd.synclerptime, 0.0f, 1.0f);
    lerp = CMathUtil::accelstep_(lerp, 0.0f, cd.lerpsmoothin, 1.0f - cd.lerpsmoothout, 1.0f);
    switch (socketorimode) {
    case 0:
        neworient = linkworldtf.R();
        break;
    case 1:
        neworient = CQuaternion::Slerp(lerp, ci.lerpworldstart.R(), linkworldtf.R());
        break;
    case 2:
        neworient = socketcs->ClampedAngles(hsock, plugworldtf, ci.socketindex, nearnesspercent);
        neworient = CQuaternion::Slerp(lerp, plugworldtf.R(), neworient);
        break;
    case 4:
        neworient = plugworldtf.R();
        break;
    case 3: {
        float pct = 1.0f - pushdistpercent;
        pct = CMath::Max(pct, ci.prevsyncpct);
        ci.prevsyncpct = pct;
        neworient = socketcs->ClampedAngles(hsock, plugworldtf, ci.socketindex, 1.0f - pct);
        neworient = CQuaternion::Slerp(lerp, ci.lerpworldstart.R(), neworient);
        break;
    }
    default:
        do {
        } while (0);
    }
    switch (socketposmode) {
    case 0:
        break;
    case 1:
        plugworldpos = C3Vector::Lerp(1.0f - nearnesspercent, ci.lerpworldstart.T(), projection + linkworldtf.T());
        break;
    case 2: {
        C3Vector origpara = origdelta.Dot(socketfwd) * socketfwd;
        C3Vector origperp = origdelta - origpara;
        C3Vector start = origperp + projection + linkworldtf.T();
        float pct = 1.0f - pushdistpercent;
        pct = CMath::Max(pct, ci.prevsyncpct);
        ci.prevsyncpct = pct;
        plugworldpos = C3Vector::Lerp(pct, start, projection + linkworldtf.T());
        break;
    }
    case 3: {
        C3Vector origpara = origdelta.Dot(socketfwd) * socketfwd;
        C3Vector origperp = origdelta - origpara;
        C3Vector start = origperp + projection + linkworldtf.T();
        plugworldpos = C3Vector::Lerp(lerp, start, projection + linkworldtf.T());
        break;
    }
    default:
        do {
        } while (0);
    }
    CTransfQ newtf(plugworldpos, neworient, 1.0f);
    newtf = socketcs->CalcIgnoreTransform(hsock, plugworldtf, newtf);
    neworient = newtf.R();
    CTransfQ newbodydelta = handworldtf.Inverse();
    newbodydelta.Prepend(newtf);
    newbodydelta.R().Normalize();
    ci.graboffset.transform = newbodydelta;
    ci.graboffset.arm = armidx;
    playernavcs->AddGrabOffset(hplayernavpool, ci.graboffset);
    body->SetOrientGoal(neworient);
    body->SetPosGoal(plugworldpos);
    if (cd.syncusephysicsconstraints) {
        CComponentHandle<CR14LinearPositionConstraintCS> linconstraint = playernavcs->SocketDynamicLinearPositionConstraint(hplayernavpool, armidx);
        if (linconstraint.Valid()) {
            CR14LinearPositionConstraintCS *cs = linconstraint.ComponentSystem<CR14LinearPositionConstraintCS>()->GetST();
            SCompactPoolHandle comp = linconstraint.Component();
            if (socketposmode != 0) {
                CComponentHandle<CPhysicsCS> physics(ci.hphysics);
                CComponentHandle<CPhysicsCS> parentphsyics = socketcs->Physics(hsock);
                cs->Reinitialize(comp, physics, parentphsyics, linkworldtf.T(), 2.0f * (plugworldpos - linkworldtf.T()));
                cs->DeferredEnableComponent(comp, eEnableComponent);
            } else {
                cs->DeferredDisableComponent(comp, eEnableComponent);
            }
        } else {
            do {
            } while (0);
        }
        CComponentHandle<CR14OrientationConstraintCS> oriconstraint = playernavcs->SocketDynamicOrientationConstraint(hplayernavpool, armidx);
        if (oriconstraint.Valid()) {
            CR14OrientationConstraintCS *cs = oriconstraint.ComponentSystem<CR14OrientationConstraintCS>()->GetST();
            SCompactPoolHandle comp = oriconstraint.Component();
            if (socketorimode != 4) {
                CComponentHandle<CPhysicsCS> physics(ci.hphysics);
                CComponentHandle<CPhysicsCS> parentphsyics = socketcs->Physics(hsock);
                cs->Reinitialize(comp, physics, parentphsyics, neworient);
                cs->DeferredEnableComponent(comp, eEnableComponent);
            } else {
                cs->DeferredDisableComponent(comp, eEnableComponent);
            }
        } else {
            do {
            } while (0);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketPlugCS::UpdateCanLinkStatus(SR14SocketPlugCI &ci)
{
    unsigned int canlink = 0;
    CComponentHandle<CR14SocketCS> canlinksocket = ci.hlinkedsocket.Valid() ? ci.hlinkedsocket : ci.hclosestsocket;
    CR14SocketCS::MT *linksocketcs = 0;
    SCompactPoolHandle hlinksocketpool;
    if (canlinksocket.Valid()) {
        linksocketcs = canlinksocket.ComponentSystem<CR14SocketCS>();
        hlinksocketpool = canlinksocket.Component();
        if (ci.state == 0) {
            canlink = 0;
        } else if (ci.state == 4) {
            canlink = 1;
        } else {
            ci.query.requirements = ci.PrevCanLink() ? SR14SocketQuery::eUnlinkRequirements : SR14SocketQuery::eLinkRequirements;
            ci.query.tfindex = ci.socketindex;
            canlink = linksocketcs->MeetsRequirements(hlinksocketpool, ci.query);
        }
    }
    if (canlink != ci.PrevCanLink()) {
        if (canlink) {
            linksocketcs->SendEvent(hlinksocketpool, 4);
            EmitCanLink(ci.hself.Component());
            ci.prevcanlinksocket = canlinksocket;
        } else {
            if (ci.prevcanlinksocket.Valid()) {
                CR14SocketCS::MT *prevlinksocketcs = ci.prevcanlinksocket.ComponentSystem<CR14SocketCS>();
                SCompactPoolHandle hprevlinksocketpool = ci.prevcanlinksocket.Component();
                prevlinksocketcs->SendEvent(hprevlinksocketpool, 5);
                EmitCannotLink(ci.hself.Component());
            }
        }
    }
    ci.SetPrevCanLink(canlink);
    return canlink;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketPlugCS::UpdateCanSyncStatus(SR14SocketPlugCI &ci)
{
    unsigned int cansync = 0;
    if (ci.hlinkedsocket.Valid() || ci.hclosestsocket.Valid()) {
        cansync = 1;
    }
    if (cansync != ci.PrevCanSync()) {
        if (cansync) {
            CComponentHandle<CR14SocketCS> cansyncsocket = ci.hlinkedsocket.Valid() ? ci.hlinkedsocket : ci.hclosestsocket;
            CR14SocketCS::MT *linksocketcs = cansyncsocket.ComponentSystem<CR14SocketCS>();
            SCompactPoolHandle hlinksocketpool = cansyncsocket.Component();
            linksocketcs->SendEvent(hlinksocketpool, 6);
            EmitCanSync(ci.hself.Component());
            ci.prevcansyncsocket = cansyncsocket;
        } else {
            if (ci.prevcansyncsocket.Valid()) {
                CR14SocketCS::MT *prevlinksocketcs = ci.prevcansyncsocket.ComponentSystem<CR14SocketCS>();
                SCompactPoolHandle hprevlinksocketpool = ci.prevcansyncsocket.Component();
                prevlinksocketcs->SendEvent(hprevlinksocketpool, 7);
            }
            EmitCannotSync(ci.hself.Component());
        }
    }
    ci.SetPrevCanSync(cansync);
    return cansync;
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
int NRadGame::CR14SocketPlugCS::InitSocketPlugCI(NRadGame::SR14SocketPlugCI &ci, const NRadGame::SR14SocketPlugCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    SActor owner = ComponentOwner(comphandle);
    ci.dataidx = dataidx;
    ci.linkreason = 0;
    ci.hself.Set(GetMT(), comphandle);
    ci.prioritywhenlocked = -1.0f;
    CFixedStringT<256> str;
    str.SPrintF("%s_%u_%u", gamespace->LevelNameStr(), owner.idx, owner.poolidx);
    ci.uid = str.ToSymbol(1, 1);
    if (kSocketDebugPrint)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s uid: %s / %llu", ActorDisplayName(comphandle), str.Ascii(), ci.uid); } while (0);
    ci.hphysics.Find(gamespace, owner, kEmptySymbol);
    if (!ci.hphysics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14socketplugcs.cpp", 0x37a, RAD_SYM("RAD:DATA ERROR"), "Could not find ncaPhysics component on %s required by R14SocketPlug", gamespace->ActorDisplayName(cd.lookup.actorid));
    CPhysicsCS::MT *physicscs = ci.hphysics.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle hphys = ci.hphysics.Component();
    ci.prioritywhenlocked = physicscs->Priority(hphys);
    ci.SetPullsFromPhysics(physicscs->PullsFromPhysics(hphys));
    ci.htransform.Find(gamespace, owner, kEmptySymbol);
    if (!ci.htransform.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14socketplugcs.cpp", 0x385, RAD_SYM("RAD:DATA ERROR"), "Could not find ncaTransform component on %s required by R14SocketPlug", gamespace->ActorDisplayName(cd.lookup.actorid));
    ci.touchinteract.Find(gamespace, owner, kEmptySymbol);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14socketplugcs.cpp", 0x38b, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract component on %s required by R14SocketPlug", gamespace->ActorDisplayName(cd.lookup.actorid));
    if (cd.usephysics) {
        ci.hconstraint.Find(gamespace, owner, cd.lookup.name);
        if (!ci.hconstraint.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14socketplugcs.cpp", 0x392, RAD_SYM("RAD:DATA ERROR"), "Could not find R14RigidAttachConstraint component on %s required by R14SocketPlug", gamespace->ActorDisplayName(cd.lookup.actorid));
    }
    ci.hpower.Find(gamespace, owner, RAD_SYM("R14PowerSource"));
    ci.hmysocket.Find(gamespace, owner, kEmptySymbol);
    SActor actor(cd.lookup.actorid);
    SComponentEvent eventtemplate;
    eventtemplate.name = kEmptySymbol;
    eventtemplate.actor = gamespace->ActorName(actor);
    eventtemplate.nodeid = gamespace->ActorNodeID(actor);
    eventtemplate.component = cd.lookup.name;
    for (unsigned __int64 i = 0; i < 4; ++i)
        ci.rtevents[i] = eventtemplate;
    ci.rtevents[0].name = cd.linkevent;
    ci.rtevents[2].name = cd.unlinkevent;
    ci.rtevents[1].name = cd.linkbyplayerevent;
    ci.rtevents[3].name = cd.unlinkbyplayerevent;
    ci.query = NRadGame::SR14SocketQuery{CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f), gamespace, cd.mask, cd.category, (NRadGame::SR14SocketQuery::ESocketRequirements)5, owner, 3.402823466e+38f, 0xffffffff, 0xffff};
    ci.graboffset.priority = (NRadGame::SR14GrabOffset::EGrabOffsetPriority)0x32;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SocketPlugCS::SaveLoadInternal(CGameSaveStream &s) {
    savefileloaded = 1;
    return SaveLoadComponentInstances(s, components);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SocketPlugCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
extern const float kRestoreGrabOffsetLerpTime;
namespace NRadGame {
unsigned int CR14SocketPlugCS::RestoreGrabOffset(SR14SocketPlugCI &ci, EArm arm)
{
    if (arm >= eArmCount) {
        return 1;
    }
    CR14PlayerNavCS::MT *playernavcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = hplayer.Component();
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    float lerp = CMath::Clamp(ci.lerpelapsed / kRestoreGrabOffsetLerpTime, 0.0f, 1.0f);
    lerp = CMathUtil::accelstep_(lerp, 0.0f, cd.lerpsmoothin, 1.0f - cd.lerpsmoothout, 1.0f);
    const CTransfQ &goal = playernavcs->GrabOffset(hplayernavpool, arm);
    C3Vector newpos = CMath::Lerp(lerp, C3Vector(goal.T()), C3Vector(ci.savedgraboffset.T()));
    CQuaternion newori = CQuaternion::Slerp(lerp, goal.R(), ci.savedgraboffset.R());
    CTransfQ newtrans(newpos, newori.Normalized());
    if (lerp >= 0.999999046f) {
        return 1;
    }
    ci.graboffset.transform = newtrans;
    ci.graboffset.arm = arm;
    playernavcs->AddGrabOffset(hplayernavpool, ci.graboffset);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::SetExclusionRecord(CLocalComponentHandle<CPhysicsCS> &physics, CComponentHandle<CR14SocketCS> &linkedsocket, unsigned int add)
{
    CComponentHandle<CPhysicsCS> socketphys;
    socketphys.Find(linkedsocket, kEmptySymbol);
    if (physics.Valid() && socketphys.Valid()) {
        CPhTarget plugbody = physics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(physics.Component());
        CPhTarget socketbody = socketphys.ComponentSystem<CPhysicsCS>()->PrimaryBody_(socketphys.Component());
        if (plugbody.HasTarget() && socketbody.HasTarget()) {
            CPhZone *zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
            if (zone != nullptr) {
                if (add) {
                    zone->AddExclusionRecord(socketbody, plugbody);
                } else {
                    zone->RemoveExclusionRecord(socketbody, plugbody);
                }
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14SocketPlugCS::CR14SocketPlugCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(0), respawncbid((unsigned __int64)-1), eupdaterequired(0), savefileloaded(0)
{
    saveversion = 1;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14SocketPlugCS::~CR14SocketPlugCS() {}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketPlugCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0) {
        return erval;
    }
    components.Initialize(datatable->Used(), *mspace);
    awaitingrelink.Setup(CMemParmsT<unsigned __int64>(datatable->Used(), 0, CMemoryContext::CurrentPtr()));
    hplayer.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    rumble.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    cirumblesamples.Setup(CMemParmsT<unsigned __int64>(datatable->Used(), 0, CMemoryContext::CurrentPtr()), 0);
    cirumblesamples.Grow(0, cirumblesamples.Allocated() - cirumblesamples.Used());
    erval = InitializeComponentsFromData(datatable, components, &CR14SocketPlugCS::InitSocketPlugCI, 0);
    if (erval != 0) {
        return erval;
    }
    CRxRespawnCS *respawn = gamespace->FindComponentSystem<CRxRespawnCS>();
    if (respawn != 0) {
        respawn->RegisterRespawnListener<CR14SocketPlugCS, &CR14SocketPlugCS::RespawnCB>(this);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketPlugCS::InitializeLinks()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14SocketPlugCI &ci = components.entries[i];
        OnRespawn(components.HandleFromCompactIndex(i), ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(ci.htransform.Component()));
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketPlugCS::Shutdown()
{
    CRxRespawnCS::MT *respawn = gamespace->FindComponentSystemMT<CRxRespawnCS>();
    if (respawn && respawncbid != (unsigned __int64)-1) {
        respawn->UnregisterRespawnListener<CR14SocketPlugCS>(respawncbid);
    }
    awaitingrelink.RemoveAll();
    components.Shutdown();
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::OnEnabledBeforeComponents()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14SocketPlugCI &ci = components.entries[i];
        if (ci.PreviouslyLinked() && !ci.hlinkedsocket.Valid() && ci.hprevioussocket.Valid() && ci.hprevioussocket.GamespaceMT()->Enabled()) {
            SCompactPoolHandle hpool = components.HandleFromCompactIndex(i);
            ci.socketindex = ci.prevsocketindex;
            if (Link(hpool, ci.hprevioussocket, eLinkedByEnable)) {
                StartLink(hpool);
                CompleteLink(hpool);
            }
        }
    }
    CComponentSystem::OnEnabledBeforeComponents();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::OnDisabledBeforeComponents()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14SocketPlugCI &ci = components.entries[i];
        ci.SetPreviouslyLinked(0);
        if (ci.hlinkedsocket.Valid() && ci.hlinkedsocket.GamespaceMT() != GameSpaceMT()) {
            CompleteUnlink(components.HandleFromCompactIndex(i), eLinkedByEnable);
        }
    }
    CComponentSystem::OnDisabledBeforeComponents();
}
}
}

namespace NRadEngine {
namespace NRadGame {

int CR14SocketPlugCS::PrepareForLoad()
{
    savefileloaded = 0;
    awaitingrelink.RemoveAll();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        RAD_CHECK_RETURN(components.entries[i].PrepareForLoad(*this, components.HandleFromCompactIndex(i)));
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketPlugCS::SocketReadyForRelink(const CComponentHandle<CR14SocketCS> &hsocket)
{
    for (unsigned __int64 i = awaitingrelink.Used() - 1; i != 0xffffffffffffffff; --i) {
        SCompactPoolHandle hpool = awaitingrelink[i];
        SR14SocketPlugCI &ci = components.Get(hpool);
        if (ci.hlinkedsocket == hsocket) {
            CComponentHandle<CR14SocketCS> htempsocket = ci.hlinkedsocket;
            ci.hlinkedsocket.Invalidate();
            ci.SetLoadingSaveGame(1);
            ci.Unlock();
            if (ci.NeedsDetach()) {
                ci.hdetachsocket.ComponentSystem<CR14SocketCS>()->GetST()->DetachPlug(ci.hdetachsocket.Component(), ci.hself);
                ci.SetNeedsDetach(0);
            }
            Link(hpool, htempsocket, eLinkedByLoad);
            StartLink(hpool);
            CompleteLink(hpool);
            ci.SetLoadingSaveVersion0(0);
            awaitingrelink.Remove(i, 1);
            ci.SetLoadingSaveGame(0);
            return 1;
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::GlobalSocketReadyForRelink(const CComponentHandle<CR14SocketCS> &hsocket)
{
    CncaGameSpace *hgs = hsocket.GamespaceMT()->GetST();
    for (unsigned __int64 i = 0, gscount = hgs->Game()->NumLoadedGameSpaces(); i < gscount; ++i) {
        CncaGameSpace *gs = hgs->Game()->LoadedGameSpace(i);
        CR14SocketPlugCS *cs = gs->FindComponentSystem<CR14SocketPlugCS>();
        if (cs != 0 && cs->SocketReadyForRelink(hsocket)) {
            return;
        }
    }
}
}
}

namespace NRadEngine {
extern const float kSocketCanSyncDuration;
extern const float kSocketCanSyncAmplitude;
extern const float kSocketCannotSyncDuration;
extern const float kSocketCannotSyncAmplitude;
extern const unsigned __int64 kRestoreGrabOffsetOnSyncExit;
namespace NRadGame {
void CR14SocketPlugCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = hplayer.Component();
    if (playercs == nullptr) {
        do {
        } while (0);
        return;
    }
    CR14RumbleCS::MT *rcs = rumble.ComponentSystem<CR14RumbleCS>();
    CPhysicsCS::MT *physicscs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    CTransformCS::MT *tfcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CPhBody *lbody = playercs->GetBodyHandIsHoldingOnto(hplayernavpool, eLeftArm);
    CPhBody *rbody = playercs->GetBodyHandIsHoldingOnto(hplayernavpool, eRightArm);
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(i);
        SR14SocketPlugCI &ci = components.entries[i];
        const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
        unsigned int pendingchange = 0;
        for (unsigned __int64 j = 0, jused = updatependingcustomenablechange.Used(); j < jused; ++j) {
            if (updatependingcustomenablechange[j].hpool == hpool) {
                pendingchange = 1;
                break;
            }
        }
        if (pendingchange) {
            continue;
        }
        if (!ci.hphysics.Valid()) {
            continue;
        }
        if (!ci.htransform.Valid()) {
            continue;
        }
        SCompactPoolHandle hphysicspool = ci.hphysics.Component();
        SCompactPoolHandle htransformpool = ci.htransform.Component();
        ci.query.plugworldtf = tfcs->ComputeLocalToWorldTransfQ(htransformpool);
        CPhBody *body = physicscs->PrimaryBody(hphysicspool).ResolveBody();
        if (body == nullptr) {
            continue;
        }
        EArm arm = lbody != nullptr && body == lbody ? eLeftArm : (rbody != nullptr && body == rbody ? eRightArm : eArmCount);
        unsigned int held = arm < eArmCount ? 1 : 0;
        unsigned int released = (ci.state == 1 || ci.state == 2) && !held ? 1 : 0;
        unsigned int grabbed = ci.state != 1 && ci.state != 2 && held ? 1 : 0;
        if (released && ci.graboffset.Valid()) {
            playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
        }
        if (held || released) {
            ci.query.requirements = ci.PrevCanSync() ? SR14SocketQuery::eUnsyncRequirements : SR14SocketQuery::eSyncRequirements;
            CR14SocketCS::ClosestGlobalOpenSocket(ci.query);
            ci.hpreferredsocket = ci.query.hsocket;
            if (ci.hpreferredsocket.Valid()) {
                ci.hclosestsocket = ci.hpreferredsocket;
                ci.socketindex = ci.query.tfindex;
                ci.sockettype = ci.query.sockettype;
            }
        }
        unsigned int canlink = UpdateCanLinkStatus(ci);
        unsigned int prevcansync = ci.PrevCanSync();
        UpdateCanSyncStatus(ci);
        if (held) {
            if (!ci.PrevCanSync() && prevcansync) {
                SR14RumbleData sdata;
                sdata.seconds = kSocketCannotSyncDuration;
                if (arm == eLeftArm) {
                    sdata.lefttouchmotor.amplitude = kSocketCannotSyncAmplitude;
                } else {
                    sdata.righttouchmotor.amplitude = kSocketCannotSyncAmplitude;
                }
                rcs->DeferredShake(rumble.Component(), sdata);
            } else if (!prevcansync && ci.PrevCanSync()) {
                SR14RumbleData sdata;
                sdata.seconds = kSocketCanSyncDuration;
                if (arm == eLeftArm) {
                    sdata.lefttouchmotor.amplitude = kSocketCanSyncAmplitude;
                } else {
                    sdata.righttouchmotor.amplitude = kSocketCanSyncAmplitude;
                }
                rcs->DeferredShake(rumble.Component(), sdata);
            }
        }
        switch (ci.state) {
        case 0:
            if (ci.switched) {
                ci.switched = 0;
                ci.SetRestoreGrabOffset(0);
                ci.hclosestsocket = ci.hpreferredsocket;
            }
            if (grabbed) {
                SwitchState(ci, 1);
            }
            break;
        case 1:
            if (ci.switched) {
                ci.switched = 0;
                ci.lerpelapsed = 0.0f;
                if (ci.graboffset.Valid()) {
                    playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                }
            }
            if (ci.RestoreGrabOffset()) {
                unsigned int complete = RestoreGrabOffset(ci, arm);
                ci.SetRestoreGrabOffset(!complete);
                ci.lerpelapsed += dt;
                if (complete && ci.graboffset.Valid()) {
                    playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                }
            }
            if (released) {
                if (ci.hpreferredsocket.Valid() && canlink && Link(hpool, ci.hpreferredsocket, eLinkedByPlayer)) {
                    do {
                    } while (0);
                } else {
                    SwitchState(ci, 0);
                }
            } else if (ci.hpreferredsocket.Valid()) {
                CTransfQ currenttf;
                gamespace->ComputeWorldToLevel(currenttf);
                currenttf.Prepend(ci.query.plugworldtf);
                C3Vector currentpos = currenttf.T();
                float diffsqd = (currentpos - ci.lastsyncposls).SquaredMag();
                if (diffsqd > cd.syncswitchmindist * cd.syncswitchmindist) {
                    SwitchState(ci, 2);
                }
            }
            if (ci.state != 1 && ci.state != 2) {
                ci.SetRestoreGrabOffset(0);
            }
            break;
        case 2:
            if (ci.switched) {
                ci.switched = 0;
                ci.lerpworldstart = ci.query.plugworldtf;
                ci.lerpelapsed = 0.0f;
                ci.prevsyncpct = 0.0f;
                ci.lastmag = -FLT_MAX;
                CR14SocketCS::MT *socketcs = ci.hsyncsocket.ComponentSystem<CR14SocketCS>();
                SCompactPoolHandle socketcomp = ci.hsyncsocket.Component();
                if (socketcs->LinkedWithPhysics(socketcomp)) {
                    CComponentHandle<CR14RigidAttachConstraintCS> activeconstraint = socketcs->ActiveLinkPhysicsConstraint(socketcomp);
                    ci.lastsyncposls = activeconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->LocalTransform(activeconstraint.Component()).T();
                } else {
                    ci.lastsyncposls = ci.htransform.ComponentSystem<CTransformCS>()->LocalTransform(ci.htransform.Component()).T();
                }
                if (ci.graboffset.Valid()) {
                    playercs->RemoveGrabOffset(hplayernavpool, ci.graboffset);
                }
                if (held) {
                    CTransfQ handtf(playercs->FinalHandTransform(hplayernavpool, arm, 1));
                    CTransfQ objwstf = body->Frame();
                    ci.graboffset.transform = CTransfQ::Combine(objwstf, handtf.Inverse());
                    ci.graboffset.arm = arm;
                    playercs->AddGrabOffset(hplayernavpool, ci.graboffset);
                }
                if (held && !ci.RestoreGrabOffset()) {
                    ci.savedgraboffset = playercs->GrabOffset(hplayernavpool, arm);
                }
            }
            if (released) {
                if (ci.shakeid.Ready()) {
                    rcs->DeferredRemoveShake(rumble.Component(), ci.shakeid.Get());
                    ci.shakeid.Reset();
                }
                if (ci.hpreferredsocket.Valid() && canlink && Link(hpool, ci.hpreferredsocket, eLinkedByPlayer)) {
                    do {
                    } while (0);
                } else {
                    SwitchState(ci, 0);
                }
            } else if (!ci.hpreferredsocket.Valid()) {
                if (ci.hclosestsocket.Valid()) {
                    CTransfQ currenttf;
                    gamespace->ComputeWorldToLevel(currenttf);
                    currenttf.Prepend(ci.query.plugworldtf);
                    C3Vector currentpos = currenttf.T();
                    float diffsqd = (currentpos - ci.lastsyncposls).SquaredMag();
                    if (diffsqd > cd.syncswitchmindist * cd.syncswitchmindist) {
                        ci.hclosestsocket.Invalidate();
                        ci.SetRestoreGrabOffset((unsigned int)kRestoreGrabOffsetOnSyncExit);
                        SwitchState(ci, 1);
                        if (ci.shakeid.Ready()) {
                            rcs->DeferredRemoveShake(rumble.Component(), ci.shakeid.Get());
                            ci.shakeid.Reset();
                        }
                        ci.lastsyncposls = currentpos;
                    } else {
                        ci.lerpelapsed += dt;
                        UpdateSync(ci, arm, body, dt);
                    }
                }
            } else {
                ci.lerpelapsed += dt;
                UpdateSync(ci, arm, body, dt);
            }
            break;
        case 3:
            if (!ci.LinkStartRequired() && !ci.LinkEndRequired()) {
                UpdateLink(hpool, grabbed, released, dt);
            }
            break;
        case 4: {
            if (!ci.hlinkedsocket.Valid()) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SocketPlug '%s' / '%s' has lost its socket!", ActorDisplayName(hpool),
                                        (*datatable)[ci.dataidx].lookup.name.String());
                } while (0);
                ci.Unlock();
                ci.hlinkedsocket.Invalidate();
                SwitchState(ci, 0);
                continue;
            }
            if (ci.switched) {
                ci.switched = 0;
                ci.SetRestoreGrabOffset(0);
            }
            CR14SocketCS::MT *hlinksocketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
            SCompactPoolHandle hlinksocketpool = ci.hlinkedsocket.Component();
            const unsigned int unlinkingenabled = hlinksocketcs->UnlinkingEnabled(hlinksocketpool);
            unsigned int socketgrabbed = 0;
            if (cd.usephysics && cd.requireholdsockettounlink) {
                CComponentHandle<CPhysicsCS> socketphysics;
                socketphysics.Find(ci.hlinkedsocket, kEmptySymbol);
                if (socketphysics.Valid()) {
                    CPhTarget socketbody = socketphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(socketphysics.Component());
                    socketgrabbed = playercs->IsHoldingBody(hplayernavpool, socketbody.Id()) != eInvalidArm;
                }
            }
            if (!cd.usephysics && grabbed && unlinkingenabled) {
                Unlink(hpool, eLinkedByPlayer);
            } else if (cd.usephysics && grabbed && (socketgrabbed || !cd.requireholdsockettounlink) && unlinkingenabled) {
                Unlink(hpool, eLinkedByPlayer);
            } else {
                CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
                SCompactPoolHandle socketcomp = ci.hlinkedsocket.Component();
                if (socketcs->LinkedWithPhysics(socketcomp)) {
                    CComponentHandle<CR14RigidAttachConstraintCS> activeconstraint = socketcs->ActiveLinkPhysicsConstraint(socketcomp);
                    activeconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->DeferredSetRigidLocalTransform(activeconstraint.Component(), ci.lerplocalend);
                }
            }
            break;
        }
        default:
            do {
            } while (0);
        }
    }
    for (unsigned __int64 j = 0, jused = updatependingcustomenablechange.Used(); j < jused; ++j) {
        if (updatependingcustomenablechange[j].enable) {
            EnableComponent(updatependingcustomenablechange[j].hpool, eEnableCustom);
        } else {
            DisableComponent(updatependingcustomenablechange[j].hpool, eEnableCustom);
        }
    }
    updatependingcustomenablechange.RemoveAll();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::UpdateExclusive()
{
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14SocketPlugCI &ci = components.entries[i];
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(i);
        if (ci.LinkStartRequired()) {
            ci.SetLinkStartRequired(0);
            StartLink(hpool);
        } else if (ci.LinkEndRequired()) {
            ci.SetLinkEndRequired(0);
            CompleteLink(hpool);
            SwitchState(ci, 4);
        } else if (ci.UnlinkRequired()) {
            ci.SetUnlinkRequired(0);
            CompleteUnlink(hpool, (ER14LinkReason)ci.linkreason);
        }
    }
    eupdaterequired = 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketPlugCS::Linked(SCompactPoolHandle hpool) const { return components.Get(hpool).hlinkedsocket.Valid(); }
}
}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14PowerCS> CR14SocketPlugCS::PowerComponent(SCompactPoolHandle hpool) const {
    SR14SocketPlugCI &ci = components.Get(hpool);
    CComponentHandle<CR14PowerCS> hpower;
    hpower.Set(ci.hpower.ComponentSystem<CR14PowerCS>(), ci.hpower.Component());
    return hpower;
}
unsigned int CR14SocketPlugCS::UsePhysics(SCompactPoolHandle hpool) const { return (*datatable)[components.Get(hpool).dataidx].usephysics; }
CComponentHandle<CR14RigidAttachConstraintCS> CR14SocketPlugCS::PhysicsConstraint(SCompactPoolHandle hpool) { return components.Get(hpool).hconstraint; }
}}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
unsigned int CR14SocketPlugCS::Link(SCompactPoolHandle hpool, CComponentHandle<CR14SocketCS> htarget, ER14LinkReason reason)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    if (!htarget.Valid()) {
        ci.linkstate = 1;
        return 0;
    }
    CR14SocketCS::MT *socketcs = htarget.ComponentSystem<CR14SocketCS>();
    unsigned int plugalreadylinked = Linked(hpool);
    unsigned int objectlinked = !socketcs->Reserve(htarget.Component(), ci.uid);
    if (plugalreadylinked) {
        ci.linkstate = 1;
        return 0;
    }
    if (objectlinked) {
        ci.linkstate = 1;
        return 0;
    }
    ci.linkreason = reason;
    ci.hlinkedsocket = htarget;
    if (reason == eLinkedByEnable) {
        ci.socketindex = ci.prevsocketindex;
    }
    if (kSocketDebugPrint) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[R14SOCKETPLUGCS] Link initiated between '%s' and '%s'", ActorDisplayName(hpool),
                                socketcs->ActorDisplayName(ci.hlinkedsocket.Component()));
        } while (0);
    }
    ci.linkstate = 0;
    SwitchState(ci, 3);
    return 1;
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
void CR14SocketPlugCS::StartLink(SCompactPoolHandle hpool)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    ci.linkstate = 0;
    RAD_ASSERT(ci.hlinkedsocket.Valid());
    CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
    SCompactPoolHandle socketcomp = ci.hlinkedsocket.Component();
    socketcs->GetST()->StartLink(socketcomp, ci.hself, ci.socketindex, (ER14LinkReason)ci.linkreason);
    CR14SocketCS::MT *hlinksocketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
    SCompactPoolHandle hlinksocketpool = ci.hlinkedsocket.Component();
    if (hlinksocketcs->LinkedWithPhysics(hlinksocketpool)) {
        CComponentHandle<CR14RigidAttachConstraintCS> activeconstraint = hlinksocketcs->ActiveLinkPhysicsConstraint(hlinksocketpool);
        ci.lerplocalstart = activeconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->LocalTransform(activeconstraint.Component());
    } else {
        ci.lerplocalstart = ci.htransform.ComponentSystem<CTransformCS>()->LocalTransform(ci.htransform.Component());
    }
    ci.lerplocalend = socketcs->LocalLinkTransform(socketcomp, ci.socketindex);
    ci.lerplocalend = socketcs->CalcIgnoreTransform(socketcomp, ci.lerplocalstart, ci.lerplocalend);
    if (ci.sockettype == 0)
        ci.lerplocalend.T() = C3Vector::zero;
    ci.EnableGrabWhenLocked(socketcs->UnlinkingEnabled(ci.hlinkedsocket.Component()));
    const unsigned int socketusephysics = socketcs->LinkedWithPhysics(socketcomp);
    ci.Lock(cd.usephysics || socketusephysics);
    if (kSocketDebugPrint) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[R14SOCKETPLUGCS] StartLink() between '%s' and '%s'", ActorDisplayName(hpool), socketcs->ActorDisplayName(socketcomp));
        } while (0);
    }
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
void CR14SocketPlugCS::CompleteLink(SCompactPoolHandle hpool)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    if (!ci.hlinkedsocket.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[R14SOCKETPLUGCS] Trying to link '%s' to a socket but the socket was lost.", ActorDisplayName(hpool)); } while (0);
        ci.hlinkedsocket.Invalidate();
        ci.socketindex = 0xffff;
        ci.sockettype = 0xffffffff;
        ci.Unlock();
        ci.SetLinkEndRequired(0);
        SwitchState(ci, 0);
        ci.linkstate = 1;
        return;
    }
    CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
    SCompactPoolHandle socketcomp = ci.hlinkedsocket.Component();
    if (socketcs->LinkedWithPhysics(socketcomp)) {
        CComponentHandle<CR14RigidAttachConstraintCS> activeconstraint = socketcs->ActiveLinkPhysicsConstraint(socketcomp);
        activeconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->DeferredSetRigidLocalTransform(activeconstraint.Component(), ci.lerplocalend);
    }
    socketcs->GetST()->CompleteLink(ci.hlinkedsocket.Component());
    ci.SetLinkEndRequired(0);
    SwitchState(ci, 4);
    if (ci.linkreason == eLinkedByPlayer) {
        gamespace->SendComponentEvent(ci.rtevents[1]);
        EmitOnLinkedByPlayer(hpool);
    }
    if (ci.linkreason != eLinkedByLoad) {
        gamespace->SendComponentEvent(ci.rtevents[0]);
        EmitOnLinked(hpool);
        EmitOnLinkChanged(hpool);
    }
    ci.linkstate = 1;
    if (kSocketDebugPrint) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[R14SOCKETPLUGCS] CompleteLink() between '%s' and '%s'", ActorDisplayName(hpool), socketcs->ActorDisplayName(ci.hlinkedsocket.Component()));
        } while (0);
    }
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
void CR14SocketPlugCS::Unlink(SCompactPoolHandle hpool, ER14LinkReason reason)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    if (!ci.hlinkedsocket.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to unlink '%s' from an invalid socket.", ActorDisplayName(hpool)); } while (0);
        ci.linkstate = 1;
        return;
    }
    if (kSocketDebugPrint) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[R14SOCKETPLUGCS] Unlink() between '%s' and '%s'", ActorDisplayName(hpool),
                            ci.hlinkedsocket.ComponentSystem<CR14SocketCS>()->ActorDisplayName(ci.hlinkedsocket.Component()));
        } while (0);
    }
    ci.linkreason = reason;
    if (ci.linkreason == eLinkedByLoad) {
        CompleteUnlink(hpool, reason);
    } else {
        ci.SetUnlinkRequired(1);
        if (!eupdaterequired) {
            RegisterExclusiveUpdate(&CR14SocketPlugCS::UpdateExclusive, (EExclusiveUpdatePriority)0);
            eupdaterequired = 1;
        }
        ci.linkstate = 0;
    }
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kSocketDebugPrint;
namespace NRadGame {
void CR14SocketPlugCS::CompleteUnlink(SCompactPoolHandle hpool, ER14LinkReason reason)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    if (!ci.hlinkedsocket.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to unlink '%s' from an invalid socket.", ActorDisplayName(hpool)); } while (0);
        ci.linkstate = 1;
        return;
    }
    if (!Linked(hpool)) {
        ci.linkstate = 1;
        return;
    }
    ci.linkreason = reason;
    CR14SocketCS::MT *socketcs = ci.hlinkedsocket.ComponentSystem<CR14SocketCS>();
    SCompactPoolHandle socketcomp = ci.hlinkedsocket.Component();
    CComponentHandle<CR14SocketPlugCS> linkedobj = socketcs->LinkedObject(socketcomp);
    const unsigned int socketlinked = linkedobj == ci.hself;
    if (kSocketDebugPrint && ci.hlinkedsocket.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[R14SOCKETPLUGCS] CompleteUnlink() between '%s' and '%s'", ActorDisplayName(hpool),
                                socketcs->ActorDisplayName(ci.hlinkedsocket.Component()));
        } while (0);
    }
    RAD_ASSERT(socketlinked);
    if (socketlinked) {
        if (reason != eLinkedByLoad || ci.hlinkedsocket.GamespaceMT()->Initialized()) {
            socketcs->GetST()->ClearLinkState(socketcomp, (ER14LinkReason)ci.linkreason);
        } else {
            ci.SetNeedsDetach(1);
            ci.hdetachsocket = ci.hlinkedsocket;
        }
    }
    if (reason == eLinkedByEnable) {
        ci.SetPreviouslyLinked(1);
        ci.hprevioussocket = ci.hlinkedsocket;
        ci.prevsocketindex = ci.socketindex;
        SwitchState(ci, 0);
    } else if (reason == eLinkedByPlayer) {
        SwitchState(ci, 1);
    } else {
        SwitchState(ci, 0);
    }
    ci.hlinkedsocket.Invalidate();
    ci.socketindex = 0xffff;
    ci.sockettype = 0xffffffff;
    ci.Unlock();
    ci.SetUnlinkRequired(0);
    ci.linkstate = 1;
    if (ci.linkreason == eLinkedByPlayer) {
        gamespace->SendComponentEvent(ci.rtevents[3]);
        EmitOnUnlinkedByPlayer(hpool);
    }
    if (ci.linkreason != eLinkedByLoad) {
        gamespace->SendComponentEvent(ci.rtevents[2]);
        EmitOnUnlinked(hpool);
        EmitOnLinkChanged(hpool);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::RespawnCB(const CRxRespawnCS::SRespawnParams &respawnparams)
{
    CComponentHandle<CRxRespawnCS> hrespawn = respawnparams.hrespawn;
    CComponentHandle<CR14SocketPlugCS> hplug;
    hplug.Find(hrespawn, kEmptySymbol);
    if (hplug.Valid()) {
        CR14SocketPlugCS::MT *plugcs = hplug.ComponentSystem<CR14SocketPlugCS>();
        SCompactPoolHandle hplugpool = hplug.Component();
        if (plugcs == GetMT()) {
            CTransfQ levelxf;
            gamespace->ComputeWorldToLevel(levelxf);
            levelxf.Prepend(respawnparams.worldtf);
            OnRespawn(hplugpool, levelxf);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketPlugCS::OnRespawn(SCompactPoolHandle hpool, const CTransfQ &levelxf)
{
    SR14SocketPlugCI &ci = components.Get(hpool);
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (ci.state == 1 || ci.state == 2) {
        CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        SCompactPoolHandle hplayernavpool = hplayer.Component();
        CPhBody *lbody = playercs->GetBodyHandIsHoldingOnto(hplayernavpool, eLeftArm);
        CPhBody *body = ci.hphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.hphysics.Component()).ResolveBody();
        hplayer.ComponentSystem<CR14PlayerNavCS>()->DeferredForceReleaseHeldObject(hplayernavpool, lbody == body ? eLeftArm : eRightArm, 0);
    }
    ci.state = 0;
    ci.hclosestsocket.Invalidate();
    if (cd.startsocketed) {
        ci.query.plugworldtf = CTransfQ(C3Vector(0.0f), CQuaternion());
        gamespace->ComputeLevelToWorld(ci.query.plugworldtf);
        ci.query.plugworldtf.Prepend(levelxf);
        ci.query.requirements = SR14SocketQuery::eInitialLinkRequirements;
        CR14SocketCS::ClosestGlobalOpenSocket(ci.query);
        ci.hclosestsocket = ci.query.hsocket;
        ci.socketindex = ci.query.tfindex;
        ci.sockettype = ci.query.sockettype;
        const float maxdist = 0.5f;
        if (ci.hclosestsocket.Valid() && maxdist * maxdist < ci.query.distsqd) {
            CR14SocketCS::MT *socketcs = ci.hclosestsocket.ComponentSystem<CR14SocketCS>();
            SCompactPoolHandle socketpool = ci.hclosestsocket.Component();
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "'%s' / '%s' is marked to start socketed but the nearest socket '%s' / '%s' is %5.3fm away. Access denied.",
                                    ActorDisplayName(hpool), cd.lookup.name.String(), socketcs->ActorDisplayName(socketpool),
                                    socketcs->ComponentDisplayName(socketpool), CMath::Sqrt(ci.query.distsqd));
            } while (0);
            ci.hclosestsocket.Invalidate();
        } else if (ci.hclosestsocket.Valid()) {
            if (Link(hpool, ci.hclosestsocket, eLinkedByStartup)) {
                if (gamespace->Initializing()) {
                    StartLink(hpool);
                    CompleteLink(hpool);
                } else {
                    SwitchState(ci, 3);
                    UpdateLink(hpool, 0, 0, cd.linklerptime);
                }
            } else {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' is set to start socketed but linking failed.", ActorDisplayName(hpool),
                                        cd.lookup.name.String());
                } while (0);
            }
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' is set to start socketed but could not find a valid socket.",
                                    ActorDisplayName(hpool), cd.lookup.name.String());
            } while (0);
        }
    }
}
}
}
