#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "numerics/c3vector.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/components/ctransformcs.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"
#include <string.h>
#include "physics/cphbody.h"
#include "game/cncagamespace.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "components/cmodelcs.h"
#include "components/cphysicscs.h"
#include "physics/cphzone.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/events/ceventdb_impl.h"

namespace NRadEngine {
extern const unsigned __int64 kNetPhysicsTotalHistorySize;
extern const unsigned __int64 kNetPhysicsObjectHistorySize;
extern const float kR14NetPhysicsSendRateHigh;
extern const float kR14NetPhysicsSendRateLow;
}

namespace NRadEngine { extern const unsigned __int64 kEnableSyncedPeerTime; }

namespace NRadEngine { extern const unsigned __int64 kR14EnableServerStealResolve; }

namespace NRadEngine { extern const unsigned __int64 kMaxBoxCycleSize; }

namespace NRadEngine { extern const float kNetDefaultMaxPredictTime; }
namespace NRadEngine { extern const float kDefaultProjectiveBlendTime; }

namespace NRadEngine {
void NRadGame::SR14NetPhysicsSimStateEvent::Send(CR14NetGameMT &net, SR14NetPhysicsSimState *states, unsigned __int64 size, unsigned __int64 mailbox)
{
    net.Broadcast(*this, states, size, SPeer::kAllPeers, mailbox);
}
}

namespace NRadEngine {
NRadGame::SR14NetPhysicsHistoryState *NRadGame::CR14NetPhysicsCS::AddHistoryState(SR14NetPhysicsCI &ci)
{
    if (!freehistorylist.Head())
        return nullptr;
    SR14NetPhysicsHistoryState *newstate = freehistorylist.Head();
    newstate->Remove();
    ++ci.historysize;
    return newstate;
}
}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14NetPhysicsCS::RemoveHistoryState(::NRadEngine::NRadGame::SR14NetPhysicsCI &ci, ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState *state)
{
    state->Remove();
    NRadEngine::CLinkedList<NRadEngine::NRadGame::SR14NetPhysicsHistoryState> &list = freehistorylist;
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

namespace NRadEngine {
unsigned int NRadGame::CR14NetPhysicsCS::ValidatePhysicsSimState(const SR14NetPhysicsSimState *simstate, unsigned __int64 count, SR14NetUserId owner) {
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    unsigned int valid = 1;
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int validcom = PhValidateR(simstate[i].com.SquaredMag());
        const unsigned int validv = PhValidateR(simstate[i].v.SquaredMag());
        const unsigned int validw = PhValidateR(simstate[i].w.SquaredMag());
        const unsigned int validori = PhValidateR(simstate[i].ori.SquaredMag());
        if (!(validcom && validv && validw && validori)) {
            SCompactPoolHandle hcomp;
            if (simstate[i].usescomphandle) {
                hcomp.index = simstate[i].index;
                hcomp.generation = simstate[i].genidx;
            } else {
                hcomp = Component(net.UserActor(SR14NetUserId(simstate[i].index, simstate[i].genidx)).actor, kEmptySymbol);
            }
            if (IsComponentValid(hcomp) && Transferable(hcomp)) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "ValidatePhysicsSimState: Correcting state owner %u %u", owner.genidx, owner.slotidx); } while (0);
                SR14NetPhysicsCI &ci = components.Get(hcomp);
                SetOwner(hcomp, SR14NetUserId::kInvalid);
                CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
                if (b) {
                    C3Vector correctedpos = ci.originalcom;
                    CTransfQ worldxf(correctedpos - b->COMOffset() * CQuaternion(), CQuaternion());
                    b->ReloadAt(worldxf.T(), worldxf.R());
                    gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
                }
                valid = 0;
            }
        }
    }
    return valid;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetPhysicsCS::ValidatePhysicsSimState2(SCompactPoolHandle hcomp, const SR14NetPhysicsSimState &ownerstate)
{
    const unsigned int validcom = PhValidateR(ownerstate.com.SquaredMag());
    const unsigned int validv = PhValidateR(ownerstate.v.SquaredMag());
    const unsigned int validw = PhValidateR(ownerstate.w.SquaredMag());
    const unsigned int validori = PhValidateR(ownerstate.ori.SquaredMag());
    unsigned int valid = 1;
    if (!(validcom && validv && validw && validori) && IsComponentValid(hcomp) && Transferable(hcomp)) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "ValidatePhysicsSimState: Correcting state owner"); } while (0);
        SR14NetPhysicsCI &ci = components.Get(hcomp);
        SetOwner(hcomp, SR14NetUserId::kInvalid);
        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        if (b) {
            C3Vector correctedpos = ci.originalcom;
            CTransfQ worldxf(correctedpos - b->COMOffset() * CQuaternion(), CQuaternion());
            b->ReloadAt(worldxf.T(), worldxf.R());
            gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
        }
        valid = 0;
    }
    return valid;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SimStateCB(const SMsg<SR14NetPhysicsSimStateEvent> &rec) {
    if (((__int64)gamespace->LevelName() & 0xffffffff) != rec->gamespace32)
        return;
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const SR14NetPhysicsSimState *simstatetable = (const SR14NetPhysicsSimState *)rec.buf;
    const unsigned __int64 recvtime = net.FrameTimeStampMicroSeconds();
    const unsigned __int64 n = rec.size / sizeof(SR14NetPhysicsSimState);
    if (net.IsServer()) {
        const unsigned int valid = ValidatePhysicsSimState(simstatetable, n, rec->ownerid);
        if (!valid)
            return;
    }
    for (unsigned __int64 i = 0; i < n; ++i) {
        const SR14NetPhysicsSimState &ownerstate = simstatetable[i];
        SCompactPoolHandle hcomp;
        if (ownerstate.usescomphandle) {
            hcomp.index = ownerstate.index;
            hcomp.generation = ownerstate.genidx;
        } else {
            hcomp = Component(net.UserActor(SR14NetUserId(ownerstate.index, ownerstate.genidx)).actor, kEmptySymbol);
        }
        if (!IsComponentValid(hcomp))
            continue;

        SR14NetPhysicsCI &ci = components.Get(hcomp);
        if (ci.ownerframe == 0xf || CMath::ModGT<unsigned short>(ownerstate.ownerframe, ci.ownerframe, 0xf))
            SetOwner(hcomp, rec->ownerid, ownerstate.ownerframe);
        else if (CMath::ModLT<unsigned short>(ownerstate.ownerframe, ci.ownerframe, 0xf))
            continue;
        if (ci.ownerid != rec->ownerid)
            continue;
        if (ci.statehistory->Tail() && rec->sendtime < ci.statehistory->Tail()->sendtime)
            continue;

        if (ci.warpframe == 0xf)
            ci.warpframe = ownerstate.warpframe;
        else if (CMath::ModLT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf))
            continue;

        if (CMath::ModGT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf))
            ClearStaleWarpHistory(ci, ownerstate.warpframe);

        if (ci.historysize >= kNetPhysicsObjectHistorySize || (!ci.enabletimeoffsets && ci.statehistory->Head()))
            RemoveHistoryState(ci, ci.statehistory->Head());
        if (!freehistorylist.Head() && ci.statehistory->Head())
            RemoveHistoryState(ci, ci.statehistory->Head());

        SR14NetPhysicsHistoryState *newstate = AddHistoryState(ci);
        if (newstate) {
            ci.statehistory->InsertAtEnd(newstate);
            newstate->simstate = ownerstate;
            newstate->ownerid = rec->ownerid;
            newstate->recvtime = recvtime;
            newstate->sendtime = rec->sendtime;
        }

        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        if (b) {
            const unsigned int validcom = PhValidateR(b->COMImmediate().SquaredMag());
            const unsigned int validv = PhValidateR(b->Velocity().SquaredMag());
            const unsigned int validw = PhValidateR(b->AngularVelocity().SquaredMag());
            const unsigned int validori = PhValidateR(b->OrientImmediate().SquaredMag());
            if (!validcom || !validv || !validw || !validori) {
                const CTransfQ worldxf(ownerstate.com - b->COMOffset() * ownerstate.ori, ownerstate.ori);
                b->ReloadAt(worldxf.T(), worldxf.R());
                gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
            }
        }

        if (CMath::ModGT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf) && b) {
            const CTransfQ worldxf(ownerstate.com - b->COMOffset() * ownerstate.ori, ownerstate.ori);
            gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
        }
    }
    if (net.IsServer())
        net.Broadcast(*rec, rec.buf, rec.size, SPeer::kAllPeers, rec.sender, rec.dst);
}
}}

namespace NRadEngine {

void NRadGame::CR14NetPhysicsCS::SimStateCB2(const SMsg<SR14NetPhysicsSimStateEvent> &rec)
{
    if (((__int64)gamespace->LevelName() & 0xffffffff) != rec->gamespace32)
        return;

    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const unsigned __int64 recvtime = net.FrameTimeStampMicroSeconds();
    const unsigned __int64 numstates = rec.size / sizeof(SR14NetPhysicsSimState);
    const SR14NetPhysicsSimState *simstatetable = (const SR14NetPhysicsSimState *)rec.buf;
    CThreadData<CStackAllocator, 0> stkalloc;
    CTable<SR14NetPhysicsSimState> forwardtable(CMemParmsT<unsigned __int64>(numstates, 0, stkalloc));

    for (unsigned __int64 i = 0; i < numstates; ++i) {
        const SR14NetPhysicsSimState &ownerstate = simstatetable[i];
        SCompactPoolHandle hcomp;
        if (ownerstate.usescomphandle) {
            hcomp.index = ownerstate.index;
            hcomp.generation = ownerstate.genidx;
        } else {
            hcomp = Component(net.UserActor(SR14NetUserId(ownerstate.index, ownerstate.genidx)).actor, kEmptySymbol);
        }
        if (!IsComponentValid(hcomp))
            continue;

        SR14NetPhysicsCI &ci = components.Get(hcomp);
        if (net.IsServer()) {
            if (rec->ownerid != ci.ownerid)
                continue;
            if (!ValidatePhysicsSimState2(hcomp, ownerstate))
                continue;
            forwardtable.Grow();
            SR14NetPhysicsSimState &forwardstate = forwardtable.GetLast();
            forwardstate = ownerstate;
            forwardstate.ownerframe = ci.ownerframe;
        } else {
            if (ci.statefiltercb.Valid()) {
                SR14NetPhysicsFilterInput filterinput;
                filterinput.state = &ownerstate;
                filterinput.hcomp = hcomp;
                filterinput.ownerid = rec->ownerid;
                filterinput.sendtime = rec->sendtime;
                const unsigned int ignorestate = ci.statefiltercb(filterinput);
                if (ignorestate)
                    continue;
            }
            if (ci.ownerframe == 0xf || CMath::ModGT<unsigned short>(ownerstate.ownerframe, ci.ownerframe, 0xf))
                SetOwner(hcomp, rec->ownerid, ownerstate.ownerframe);
            else if (CMath::ModLT<unsigned short>(ownerstate.ownerframe, ci.ownerframe, 0xf))
                continue;
            if (ci.ownerid != rec->ownerid)
                continue;
        }

        if (ci.statehistory->Tail() && rec->sendtime < ci.statehistory->Tail()->sendtime)
            continue;

        if (ci.warpframe == 0xf)
            ci.warpframe = ownerstate.warpframe;
        else if (CMath::ModLT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf))
            continue;

        if (CMath::ModGT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf))
            ClearStaleWarpHistory(ci, ownerstate.warpframe);

        if (ci.historysize >= kNetPhysicsObjectHistorySize || (!ci.enabletimeoffsets && ci.statehistory->Head()))
            RemoveHistoryState(ci, ci.statehistory->Head());
        if (!freehistorylist.Head() && ci.statehistory->Head())
            RemoveHistoryState(ci, ci.statehistory->Head());

        SR14NetPhysicsHistoryState *newstate = AddHistoryState(ci);
        if (newstate) {
            ci.statehistory->InsertAtEnd(newstate);
            newstate->simstate = ownerstate;
            newstate->ownerid = rec->ownerid;
            newstate->recvtime = recvtime;
            newstate->sendtime = rec->sendtime;
        }

        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        if (b) {
            const unsigned int validcom = PhValidateR(b->COMImmediate().SquaredMag());
            const unsigned int validv = PhValidateR(b->Velocity().SquaredMag());
            const unsigned int validw = PhValidateR(b->AngularVelocity().SquaredMag());
            const unsigned int validori = PhValidateR(b->OrientImmediate().SquaredMag());
            if (!validcom || !validv || !validw || !validori) {
                const CTransfQ worldxf(ownerstate.com - b->COMOffset() * ownerstate.ori, ownerstate.ori);
                b->ReloadAt(worldxf.T(), worldxf.R());
                gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
            }
        }

        if (CMath::ModGT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf) && b) {
            const CTransfQ worldxf(ownerstate.com - b->COMOffset() * ownerstate.ori, ownerstate.ori);
            gamespace->GetST()->WorldTeleport(ComponentOwner(hcomp), worldxf);
        }
    }

    if (net.IsServer() && forwardtable.UsedSize() > 0) {
        SR14NetPhysicsSimStateEvent forwardedstateevt = *rec;
        net.Broadcast(forwardedstateevt, forwardtable.Get(), forwardtable.UsedSize(), SPeer::kAllPeers, rec.sender, rec.dst);
    }
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnableSyncedPeerTime;
extern const unsigned __int64 kEnableRemoteMirrorBot;
extern const unsigned __int64 kEnableNetInterpDebug;
extern const unsigned __int64 kEnableNetExtrapRayCast;
extern const unsigned __int64 kDisableNetSmoothing;
static const float kProjectiveVelBlendTime = 0.2222f;
}
namespace NRadEngine { namespace NRadGame {

void CR14NetPhysicsCS::UpdateTargetState()
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    unsigned __int64 netframetime = net.FrameTimeStampMicroSeconds();
    float simdt = GlobalClock()->TimeDelta();

    CThreadData<CStackAllocator, 0> stkalloc;
    CTable<SR14NetPhysicsSimState> simstatetable(CMemParmsT<unsigned __int64>(components.numenabled, 0, stkalloc));

    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14NetPhysicsCI &ci = components.entries[i];
        if (ci.paused)
            continue;

        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        if (b == nullptr)
            continue;
        RAD_ASSERT(b->DynamicMode());

        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        if (!IsLocallyControlled(hcomp) && ci.statehistory->Tail()) {
            SR14NetPhysicsHistoryState &mostrecent = *ci.statehistory->Tail();
            const SR14NetPhysicsSimState &ownerstate = mostrecent.simstate;
            const unsigned int newstate = mostrecent.recvtime >= netframetime;

            if ((!mostrecent.Previous() && newstate) || ci.localtimestamp == 0) {
                ci.localtimestamp = netframetime;
                ci.remotetimestamp = mostrecent.sendtime;
                ci.ignoresynctime = 0;
            }

            unsigned __int64 remotetime = netframetime - ci.localtimestamp + ci.remotetimestamp;
            if (kEnableSyncedPeerTime && !net.IsDedicated()) {
                remotetime = net.PeerTime(ci.ownerid);
                if (kEnableRemoteMirrorBot && !net.IsServer())
                    remotetime = netframetime - (unsigned __int64)(net.PredictionOffset() * 1000000.0f);
            }

            if (newstate) {
                if (ci.projblendtimer < -1.1920929e-07f)
                    ci.blendprevstate = mostrecent.simstate;

                if (CMath::ModGT<unsigned short>(ownerstate.warpframe, ci.warpframe, 0xf)) {
                    ci.comerror = C3Vector::zero;
                    ci.orierror = CQuaternion::identity;
                    ci.warpframe = ownerstate.warpframe;
                    ci.projblendtimer = -1.0f;
                    ci.blendtointerp = 1;
                    continue;
                }
            }

            if (!newstate && !ci.enabletimeoffsets)
                continue;

            if (ownerstate.asleep) {
                if (ci.asleep) {
                    if (b->Velocity().SquaredMag() < 1.90734863e-06f && (b->COMImmediate() - ownerstate.com).SquaredMag() < 1.90734863e-06f)
                        continue;
                    else
                        ci.asleep = 0;
                }
            } else {
                ci.asleep = 0;
            }

            if (!net.IsServer() && ci.enabletimeoffsets && ci.ignoresynctime > mostrecent.sendtime)
                continue;
            ci.ignoresynctime = 0;

            SR14NetPhysicsSimState predictstate = ownerstate;

            ci.timeoffsetprev = ci.timeoffsetcurr;
            unsigned __int64 targettime = CalcTargetTimeForOffset(ci, ci.timeoffsetcurr);

            if (kEnableNetInterpDebug && ci.hasr14body) {
                SR14NetPhysicsHistoryState &oldeststate = *ci.statehistory->Head();
                if (targettime < oldeststate.sendtime) {
                    ++ci.interpdatamiss;
                    ci.interpmisstotaltime += oldeststate.sendtime - targettime;
                } else if (targettime > mostrecent.sendtime) {
                    ++ci.extrapdatamiss;
                    ci.extrapmisstotaltime += targettime - mostrecent.sendtime;
                } else {
                    ++ci.interpdatafound;
                    ci.interpfoundtotaltime += mostrecent.sendtime - targettime;
                }
            }

            float exrtrapamt = -1.0f;
            if (!net.IsServer() && ci.predictstepcb.Valid() && targettime > mostrecent.sendtime && ci.enabletimeoffsets) {
                exrtrapamt = (float)(targettime - mostrecent.sendtime) * 1e-6f;
                exrtrapamt = CMath::Min(exrtrapamt, ci.maxpredicttime);
                ExtrapolateState(ci.predictstepcb, exrtrapamt, ownerstate, predictstate);
                if (newstate) {
                    ci.projblendtimer = 0.0f;
                    ci.blendposdur = ci.blendposnextdur;
                    ci.blendveldur = ci.blendvelnextdur;
                    ci.blendstartstate = ci.blendprevstate;
                }
                ci.blendtointerp = 0;
            } else if (!net.IsServer() && (float)targettime + 1.1920929e-07f < (float)mostrecent.sendtime && ci.enabletimeoffsets) {
                InterpolateState(mostrecent, targettime, predictstate);
                if (newstate && ci.blendtointerp == 0) {
                    ci.projblendtimer = 0.0f;
                    ci.blendposdur = ci.blendposnextdur;
                    ci.blendveldur = ci.blendvelnextdur;
                    ci.blendstartstate = ci.blendprevstate;
                    ci.blendtointerp = 1;
                }
            }

            ci.lastsyncstate = predictstate;

            if (!net.IsServer() && ci.enabletimeoffsets && ci.enableprojblending && ci.projblendtimer > -1.1920929e-07f && ci.projblendtimer < ci.blendposdur) {
                ci.projblendtimer += simdt;
                SR14NetPhysicsSimState blendedstate;
                ProjectiveVelocityBlend(ci.predictstepcb, ci.projblendtimer, ci.blendposdur, ci.blendveldur, ci.blendstartstate, predictstate, blendedstate);
                predictstate = blendedstate;
            }

            ci.blendprevstate.com = predictstate.com;
            ci.blendprevstate.ori = predictstate.ori;
            ci.blendprevstate.v = (predictstate.com - b->COMImmediate()) / simdt;
            ci.blendprevstate.w = predictstate.w;

            const float distsq = (predictstate.com - b->COMImmediate()).SquaredMag();
            if (distsq > 1.0f) {
                if (kEnableNetExtrapRayCast && exrtrapamt > 1.1920929e-07f && b->Collides() && ownerstate.v.SquaredMag() > 4.76837158e-07f && !ci.hasr14body) {
                    float velmag = ownerstate.v.Mag();
                    const float bufferdist = 0.025f;
                    float buffertime = 0.0f;
                    if (velmag > 4.76837158e-07f)
                        buffertime = bufferdist / velmag;
                    float collisiontime = EstimateCollisionTime(ownerstate.com, ownerstate.v, exrtrapamt + buffertime);
                    if (collisiontime + 4.76837158e-07f < exrtrapamt + buffertime) {
                        collisiontime = CMath::Max(0.0f, collisiontime - buffertime);
                        ExtrapolateState(ci.predictstepcb, collisiontime, ownerstate, predictstate);
                        ci.timeoffsetcurr -= exrtrapamt - collisiontime;
                    }
                }
                b->SetOrientImmediate(predictstate.ori, 1, 1, 1);
                b->SetCOMImmediate(predictstate.com, 1, 1, 1);
                if (b->Integrates())
                    b->SetAngLinVelocity(predictstate.w, predictstate.v, 1.0f);
                ci.comerror = C3Vector::zero;
                ci.orierror = CQuaternion::identity;
                ExcludePlayerCollision(hcomp);
                continue;
            }

            if (!ci.nosmooth && !kDisableNetSmoothing) {
                ci.comerror = b->COMImmediate() + ci.comerror - predictstate.com;
                if (!ci.hasr14body)
                    ci.orierror = ci.orierror * b->OrientImmediate() * predictstate.ori.Conjugate();
                else
                    ci.orierror = CQuaternion::identity;
            } else {
                ci.comerror = C3Vector::zero;
                ci.orierror = CQuaternion::identity;
            }

            if (b->Integrates()) {
                CTransfQ from(b->COMImmediate(), b->OrientImmediate(), 1.0f);
                CTransfQ to(predictstate.com, predictstate.ori, 1.0f);
                b->SetInertiaFreeMotion(CTransfQ::CalcDelta(from, to));
                b->SetAngLinVelocity(predictstate.w, predictstate.v, 1.0f);
            } else {
                b->SetOrientGoal(predictstate.ori);
                b->SetCOMGoal(predictstate.com);
            }

            if (predictstate.asleep && !ci.asleep) {
                b->ClearVelocity();
                ci.asleep = 1;
            }
        }
    }
}

}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14NetPhysicsCS::ExtrapolateState(::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void> predictcb, float extraptarget, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &in, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &out)
{
    if (extraptarget < 4.76837158e-07f) {
        out = in;
        return;
    }

    SR14NetPhysicsPredictStep step;
    step.in = in;
    step.extraptime = extraptarget;
    if (extraptarget > 4.76837158e-07f) {
        predictcb(step);
        out = step.out;
    } else {
        out = in;
    }
}
}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14NetPhysicsCS::InterpolateState(const ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState &tail, unsigned __int64 targettime, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &out) const
{
    const ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState *prev = tail.previous;
    const ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState *curr = &tail;

    if (targettime >= tail.sendtime) {
        out = tail.simstate;
        return;
    }

    while (prev && curr && prev->previous && prev->sendtime >= targettime) {
        curr = prev;
        prev = prev->previous;
    }

    if (!prev) {
        out = curr->simstate;
        return;
    }

    if (prev->sendtime >= targettime) {
        out = prev->simstate;
        return;
    }

    float t = (float)(targettime - prev->sendtime) / (float)(curr->sendtime - prev->sendtime);
    out = prev->simstate;
    out.com = CMath::Lerp(t, prev->simstate.com, curr->simstate.com);
    out.ori = CQuaternion::Slerp(t, prev->simstate.ori, curr->simstate.ori);
    out.v = CMath::Lerp(t, prev->simstate.v, curr->simstate.v);
    out.w = CMath::Lerp(t, prev->simstate.w, curr->simstate.w);
}
}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14NetPhysicsCS::ProjectiveVelocityBlend(::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &, void> predictcb, float blendtime, float posblenddur, float velblenddur,
    const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &start, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &target, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &out)
{
    float postn = CMath::Clamp(blendtime / posblenddur, 0.0f, 1.0f);
    float veltn = CMath::Clamp(blendtime / velblenddur, 0.0f, 1.0f);
    C3Vector blendedvel = start.v + (target.v - start.v) * veltn;
    SR14NetPhysicsPredictStep startstep;
    startstep.extraptime = blendtime;
    startstep.in = start;
    startstep.in.v = blendedvel;
    startstep.in.w = target.w;
    predictcb(startstep);
    C3Vector finalpos = startstep.out.com + (target.com - startstep.out.com) * postn;
    CQuaternion finalori = CQuaternion::Slerp(postn, startstep.out.ori, target.ori);
    finalori.Normalize();
    out = target;
    out.com = finalpos;
    out.ori = finalori;
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::ClearStaleOwnerHistory(SR14NetPhysicsCI &ci, const SR14NetUserId &newownerid, unsigned short newownerframe)
{
    SR14NetPhysicsHistoryState *curr = ci.statehistory->Head();
    while (curr) {
        SR14NetPhysicsHistoryState *next = curr->Next();
        if (curr->ownerid != newownerid || CMath::ModLT<unsigned short>(curr->simstate.ownerframe, newownerframe, 0xF))
            RemoveHistoryState(ci, curr);
        curr = next;
    }
    ci.localtimestamp = 0;
    ci.ignoresynctime = 0;
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::ClearStaleWarpHistory(SR14NetPhysicsCI &ci, unsigned short newwarpframe)
{
    SR14NetPhysicsHistoryState *curr = ci.statehistory->Head();
    while (curr) {
        SR14NetPhysicsHistoryState *next = curr->Next();
        if (CMath::ModLT<unsigned short>(curr->simstate.warpframe, newwarpframe, 0xF))
            RemoveHistoryState(ci, curr);
        curr = next;
    }
    ci.localtimestamp = 0;
    ci.ignoresynctime = 0;
}
}

namespace NRadEngine {
int NRadGame::CR14NetPhysicsCS::InitNetPhysicsCI(SR14NetPhysicsCI &ci, const SR14NetPhysicsCD::SProperties &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = uint16_(dataidx);
    ci.ownerid = SR14NetUserId::kInvalid;
    ci.asleep = 0;
    ci.nosmooth = 0;
    const CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (net.IsServer() && Transferable(hcomp)) {
        ci.ownerframe = 0;
        ci.warpframe = 0;
    } else {
        ci.ownerframe = 0xf;
        ci.warpframe = 0xf;
    }
    CLocalComponentHandle<CR14BodyCS> hbody(gamespace, compid.actor, kEmptySymbol);
    ci.hasr14body = hbody.Valid() ? 1 : 0;
    ci.enabletimeoffsets = 0;
    ci.enableprojblending = 0;
    ci.paused = 0;
    ci.heldlocal = 0;
    ci.enabledbg = 0;
    if (model)
        ci.hmodel = model->Component(compid.actor, kEmptySymbol);
    else
        ci.hmodel = SCompactPoolHandle();
    ci.hphysics = physics->Component(compid.actor, kEmptySymbol);
    if (!ci.hphysics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x3b0, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics requires ncaPhysics");
    ci.hxf = xf->Component(compid.actor, kEmptySymbol);
    if (!ci.hxf.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x3b4, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics requires ncaTransform");
    const CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
    if (b && b->EffectBody())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x3b8, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics does not support sphere effect bodies");
    ci.originalcom = b->COMImmediate();
    ci.projblendtimer = -1.0f;
    ci.blendposdur = kDefaultProjectiveBlendTime;
    ci.blendposnextdur = kDefaultProjectiveBlendTime;
    ci.blendveldur = kDefaultProjectiveBlendTime;
    ci.blendvelnextdur = kDefaultProjectiveBlendTime;
    ci.blendtointerp = 1;
    ci.timeoffsetgoal = 0.0f;
    ci.timeoffsetcurr = 0.0f;
    ci.timeoffsetprev = 0.0f;
    ci.maxpredicttime = kNetDefaultMaxPredictTime;
    ci.ignoresynctime = 0;
    ci.localtimestamp = 0;
    ci.remotetimestamp = 0;
    ci.predictstepcb = CCallback<SR14NetPhysicsPredictStep &, void>();
    ci.historysize = 0;
    ci.statefiltercb = CCallback<SR14NetPhysicsFilterInput &, unsigned int>();
    ci.statehistory = RAD_NEW(CLinkedList<SR14NetPhysicsHistoryState>);
    ci.lastsyncstate.v = C3Vector::zero;
    ci.lastsyncstate.w = C3Vector::zero;
    ci.interpdatafound = 0;
    ci.interpdatamiss = 0;
    ci.extrapdatamiss = 0;
    ci.interpmisstotaltime = 0;
    ci.extrapmisstotaltime = 0;
    ci.interpfoundtotaltime = 0;
    ci.timeoffsetblendspeed = 1.0f;
    return 0;
}
}

namespace NRadEngine {
float NRadGame::CR14NetPhysicsCS::EstimateCollisionTime(const C3Vector &origin, const C3Vector &velocity, float maxtime)
{
    if (velocity.SquaredMag() < 4.76837158e-07f)
        return maxtime;
    const float speed = velocity.Mag();
    CRay r;
    r.origin = origin;
    r.dir = velocity / speed;
    CncaGameSpace::MT *hitgs = 0;
    SBVHHit statichit;
    const unsigned int staticintersected = gamespace->StaticRaycast(r, statichit, hitgs);
    SDynRayQueryResults dynhit;
    float dynlen = speed * maxtime;
    if (staticintersected)
        dynlen = CMath::Min(dynlen, statichit.t);
    SPhQueryCollisionRequest req(r.origin, r.origin + r.dir * dynlen);
    req.bsettype = CFlagsT<unsigned int, 1>(0);
    req.bodymask = CFlagsT<unsigned int, 1>(7);
    req.opts.dynamics = 1;
    req.opts.statics = 1;
    req.opts.statcomp = 0;
    req.opts.effects = 0;
    gamespace->QueryCollision(req, CPhId());
    float outtime = maxtime;
    if (staticintersected)
        outtime = CMath::Min(outtime, statichit.t / speed);
    if (req.hit != 0xffffffff)
        outtime = CMath::Min(outtime, req.toc * dynlen / speed);
    return outtime;
}
}
namespace NRadEngine { namespace NRadGame {
C3Vector CR14NetPhysicsCS::LastAppliedVelocity(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    return ci.lastsyncstate.v;
}
float CR14NetPhysicsCS::CurrentTimeOffset(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    return ci.timeoffsetcurr;
}
float CR14NetPhysicsCS::GoalTimeOffset(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    return ci.timeoffsetgoal;
}
float CR14NetPhysicsCS::TimeOffsetBlendSpeed(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    return ci.timeoffsetblendspeed;
}
unsigned int CR14NetPhysicsCS::IsExtrapolating(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (IsLocallyControlled(hcomp) || !ci.statehistory->Tail())
        return 0;

    const SR14NetPhysicsHistoryState &mostrecent = *ci.statehistory->Tail();
    unsigned __int64 targettime = CalcTargetTimeForOffset(ci, ci.timeoffsetcurr);
    return targettime > mostrecent.sendtime && ci.enabletimeoffsets;
}
CTransfQ CR14NetPhysicsCS::GetStateHistoryAtTimeOffset(SCompactPoolHandle hcomp, float timeoffset) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (IsLocallyControlled(hcomp) || !ci.statehistory->Tail()) {
        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        CTransfQ currenttrans;
        currenttrans.T() = b->COMImmediate();
        currenttrans.R() = b->OrientImmediate();
        return currenttrans;
    }

    unsigned __int64 targettime = CalcTargetTimeForOffset(ci, timeoffset);
    SR14NetPhysicsHistoryState &mostrecent = *ci.statehistory->Tail();
    SR14NetPhysicsSimState predictstate = mostrecent.simstate;
    if ((float)targettime + 1.1920929e-07f < (float)mostrecent.sendtime)
        InterpolateState(mostrecent, targettime, predictstate);

    CTransfQ trans;
    trans.T() = predictstate.com;
    trans.R() = predictstate.ori;
    return trans;
}
unsigned __int64 CR14NetPhysicsCS::CalcTargetTimeForOffset(const SR14NetPhysicsCI &ci, float timeoffset) const {
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    unsigned __int64 timeoffsetabs = (unsigned __int64)CMath::Abs(timeoffset * 1000000.0f);
    unsigned __int64 targettime = net.PeerTime(ci.ownerid);
    if (timeoffset <= 0.0f && targettime > timeoffsetabs)
        targettime -= timeoffsetabs;
    else if (timeoffset > 0.0f)
        targettime += timeoffsetabs;
    return targettime;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPhysicsCS::OnEnabledAfterComponents() {
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (kR14EnableServerStealResolve)
        net.Listen(this, &CR14NetPhysicsCS::SimStateCB2);
    else
        net.Listen(this, &CR14NetPhysicsCS::SimStateCB);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::OnDisabledBeforeComponents() { gamespace->GameMT<CR14Game>()->GetST()->NetGame()->UnlistenAll(this); }
}}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    if (Transferable(hcomp))
        SetOwner(hcomp, SR14NetUserId::kInvalid);
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    while (ci.statehistory->Head())
        RemoveHistoryState(ci, ci.statehistory->Head());
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::OnComponentRecycled(SCompactPoolHandle hcomp) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.hmodel.Valid())
        ci.hmodel.generation++;
    ci.hphysics.generation++;
    ci.hxf.generation++;
}
}}

namespace NRadEngine {
int NRadGame::CR14NetPhysicsCS::Initialize()
{
    model = gamespace->FindComponentSystemMT<CModelCS>();
    if (!model)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x449, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics requires ncaModel");
    physics = gamespace->FindComponentSystemMT<CPhysicsCS>();
    if (!physics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x44d, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics requires ncaPhysics");
    xf = gamespace->FindComponentSystemMT<CTransformCS>();
    if (!xf)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netphysicscs.cpp", 0x451, RAD_SYM("RAD:DATA ERROR"), "R14NetPhysics requires ncaTransform");
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14NetPhysicsCS::InitNetPhysicsCI, 0));
    masterownerframes = (unsigned short *)mspace->Alloc(components.numitems * sizeof(unsigned short));
    CMemory::Fill(masterownerframes, 0, components.numitems * sizeof(unsigned short));
    mailboxid = (unsigned __int64)-1;
    historyalloctable.Reserve(kNetPhysicsTotalHistorySize);
    historyalloctable.SetExpansion(0);
    for (unsigned __int64 i = 0; i < kNetPhysicsTotalHistorySize; ++i) {
        historyalloctable.Grow();
        SR14NetPhysicsHistoryState &node = historyalloctable.GetLast();
        freehistorylist.Insert(&node);
    }
    lastsendtime = 0;
    lastsendoverflow = 0;
    sendintervalhigh = (unsigned __int64)(1000000.0f / kR14NetPhysicsSendRateHigh);
    sendintervallow = (unsigned __int64)(1000000.0f / kR14NetPhysicsSendRateLow);
    playerphysicstgt = CPhTarget();
    CComponentHandle<CPhysicsCS> playerphysicshandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (playerphysicshandle.Valid()) {
        CPhysicsCS::MT *playerphycs = playerphysicshandle.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle playerphycomp = playerphysicshandle.Component();
        playerphysicstgt = playerphycs->PrimaryBody(playerphycomp);
    }
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14NetPhysicsCS::Finalize()
{
    RAD_CHECK_RETURN(CComponentSystem::Finalize());
    if (mailboxid == (unsigned __int64)-1) {
        CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        mailboxid = net.AllocMailboxRange(kMaxBoxCycleSize * 15);
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetPhysicsCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

namespace NRadEngine {
int NRadGame::CR14NetPhysicsCS::Shutdown()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (mailboxid != (unsigned __int64)-1) {
        net.FreeMailboxRange(mailboxid, kMaxBoxCycleSize * 15);
        mailboxid = (unsigned __int64)-1;
    }
    historyalloctable.RemoveAll();
    historyalloctable.Reset();
    for (unsigned __int64 i = 0; i < components.numitems; ++i) {
        SR14NetPhysicsCI &ci = components.entries[i];
        RAD_DELETE(ci.statehistory);
        ci.statehistory = 0;
    }
    components.Shutdown();
    mspace->Free(masterownerframes);
    masterownerframes = 0;
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetPhysicsCS::IsLocallyControlled(SCompactPoolHandle hcomp) const
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId ownerid = Owner(hcomp);
    return (net.IsServer() && ownerid == SR14NetUserId::kInvalid) || net.IsLocalUser(ownerid);
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetPhysicsCS::Transferable(SCompactPoolHandle hcomp) const
{
    CSymbol64 name = gamespace->ActorName(components.Owner(hcomp).actor);
    return name != RAD_SYM("Player") && name != RAD_SYM("RemotePlayer");
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPhysicsCS::HeldByOwner(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (IsLocallyControlled(hcomp))
        return ci.heldlocal;
    if (ci.statehistory->Tail())
        return ci.statehistory->Tail()->simstate.heldbyowner;
    return 0;
}
}}

namespace NRadEngine {
float NRadEngine::NRadGame::CR14NetPhysicsCS::Speed(::NRadEngine::SCompactPoolHandle hcomp) const
{
    const ::NRadEngine::NRadGame::SR14NetPhysicsCI &ci = components.Get(hcomp);
    const ::NRadEngine::CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
    if (!b)
        return 0.0f;
    ::NRadEngine::C3Vector v = b->Velocity();
    return v.Mag();
}
}

namespace NRadEngine {
::NRadEngine::C3Vector NRadEngine::NRadGame::CR14NetPhysicsCS::SmoothedWorldPosition(::NRadEngine::SCompactPoolHandle hcomp) const {
    const ::NRadEngine::NRadGame::SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.hmodel.Valid())
        return model->ComputeLocalToWorldTransfQ(ci.hmodel).T();

    const ::NRadEngine::CTransformCS *xfcs =
        static_cast<const ::NRadEngine::CTransformCS *>(static_cast<const void *>(xf));
    return xfcs->ComputeLocalToWorldTransfQ(ci.hxf).T();
}
}

namespace NRadEngine { namespace NRadGame {
float CR14NetPhysicsCS::PredictionOffset(SCompactPoolHandle hcomp) const {
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    return net.PredictionOffset();
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14NetPhysicsCS::ServerPing(SCompactPoolHandle hcomp) const {
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    return net.ServerPing();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetPhysicsCS::IsServer() const {
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    return net.IsServer();
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14NetPhysicsCS::LastRecievedVelocity(SCompactPoolHandle hcomp) const {
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.statehistory->Tail())
        return ci.statehistory->Tail()->simstate.v;
    return C3Vector::zero;
}
}}

namespace NRadEngine {
C3Vector NRadGame::CR14NetPhysicsCS::LastRecievedPosition(SCompactPoolHandle hcomp) const
{
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.statehistory->Tail()) {
        const SR14NetPhysicsHistoryState *state = ci.statehistory->Tail();
        return state->simstate.com;
    } else
        return C3Vector::zero;
}
}

namespace NRadEngine {
unsigned __int64 NRadGame::CR14NetPhysicsCS::LastRecievedOwnerTime(SCompactPoolHandle hcomp) const
{
    const SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (IsLocallyControlled(hcomp)) {
        const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
        return net.FrameTimeStampMicroSeconds();
    }
    if (ci.statehistory->Tail())
        return ci.statehistory->Tail()->sendtime;
    return 0;
}
}

namespace NRadEngine {
unsigned short NRadGame::CR14NetPhysicsCS::IncrementOwnerFrame(SCompactPoolHandle hcomp)
{
    RAD_ASSERT(gamespace->GameMT<CR14Game>()->NetGameMT()->IsServer());
    return Transferable(hcomp) ? (++masterownerframes[hcomp.index], masterownerframes[hcomp.index] %= 0xf) : 0xf;
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::SetOwner(SCompactPoolHandle hcomp, SR14NetUserId ownerid, unsigned short frame)
{
    RAD_ASSERT(frame <= 0xF);
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.ownerid != ownerid) {
        SR14NetPhysicsOwnershipTransfer transfer;
        transfer.gamespace = gamespace->LevelName();
        transfer.actor = ComponentOwner(hcomp);
        transfer.from = ci.ownerid;
        transfer.to = ownerid;
        gamespace->SendEvent(transfer, transfer.gamespace);
        if (!net.IsLocalUser(ownerid))
            ExcludePlayerCollision(hcomp);
        ClearStaleOwnerHistory(ci, ownerid, frame);
    }
    ci.ownerid = ownerid;
    ci.ownerframe = frame;
    ci.warpframe = IsLocallyControlled(hcomp) ? 0 : 0xf;
    if (IsLocallyControlled(hcomp)) {
        ci.comerror = C3Vector::zero;
        ci.orierror = CQuaternion::identity;
        if (!ci.hasr14body && ci.hmodel.Valid()) {
            model->SetOffsetRotation(ci.hmodel, CQuaternion::identity);
            model->SetOffsetPosition(ci.hmodel, C3Vector::zero);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::SetOwner(SCompactPoolHandle hcomp, SR14NetUserId ownerid)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SetOwner(hcomp, ownerid, net.IsServer() ? IncrementOwnerFrame(hcomp) : 0xf);
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::SetOwnerLocal(SCompactPoolHandle hcomp, SR14NetUserId ownerid)
{
    if (kR14EnableServerStealResolve)
        SetOwner(hcomp, ownerid, Transferable(hcomp) ? OwnerFrame(hcomp) : 0xf);
    else
        SetOwner(hcomp, ownerid, Transferable(hcomp) ? (OwnerFrame(hcomp) + 1) % 15 : 0xf);
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::EnableProjectiveBlending(SCompactPoolHandle hcomp, unsigned int enable) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.enableprojblending = enable;
}
void CR14NetPhysicsCS::SetProjectiveBlendTime(SCompactPoolHandle hcomp, float posduration, float velduration) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.blendposnextdur = posduration;
    ci.blendvelnextdur = velduration;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::EnableTimeOffset(SCompactPoolHandle hcomp, unsigned int enable) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.enabletimeoffsets != enable) {
        if (!enable) {
            ci.ignoresynctime = 0;
            ci.timeoffsetcurr = 0.0f;
        }
        ci.enabletimeoffsets = enable;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetTimeOffsetBlendSpeed(SCompactPoolHandle hcomp, float speed) { components.Get(hcomp).timeoffsetblendspeed = speed; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetTimeOffsetGoal(SCompactPoolHandle hcomp, float extraptime) { components.Get(hcomp).timeoffsetgoal = extraptime; }
void CR14NetPhysicsCS::SnapTimeOffset(SCompactPoolHandle hcomp, float extraptime) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.timeoffsetgoal = ci.timeoffsetcurr = extraptime;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetMaxPredictTime(SCompactPoolHandle hcomp, float seconds) { components.Get(hcomp).maxpredicttime = seconds; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetPredictStepCB(SCompactPoolHandle hcomp, CCallback<SR14NetPhysicsPredictStep &, void> cb) { components.Get(hcomp).predictstepcb = cb; }
}}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::SetIgnoreSyncMarker(SCompactPoolHandle hcomp)
{
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.enabletimeoffsets && !IsLocallyControlled(hcomp) && ci.statehistory->Tail() && ci.timeoffsetprev > 4.76837158e-07f && ci.localtimestamp > 0) {
        const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
        const unsigned __int64 frametimestamp = net.FrameTimeStampMicroSeconds();
        const unsigned __int64 dtus = GameSpaceClock()->TimeDeltaUs();
        unsigned __int64 remotetime = frametimestamp - ci.localtimestamp + ci.remotetimestamp;
        if (kEnableSyncedPeerTime && !net.IsDedicated())
            remotetime = net.PeerTime(ci.ownerid);
        ci.ignoresynctime = remotetime + dtus + 22222;
        const unsigned __int64 timeoffsetus = (unsigned __int64)(CMath::Abs(ci.timeoffsetprev) * 1000000.0f);
        if (ci.timeoffsetprev < 0.0f && ci.ignoresynctime > timeoffsetus)
            ci.ignoresynctime -= timeoffsetus;
        else if (ci.timeoffsetprev > 0.0f)
            ci.ignoresynctime += timeoffsetus;
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetPaused(SCompactPoolHandle hcomp, unsigned int paused) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.paused = paused;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::SetHeldLocal(SCompactPoolHandle hcomp, unsigned int heldlocally) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.heldlocal = heldlocally;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::ClearIgnoreSyncMarker(SCompactPoolHandle hcomp) { components.Get(hcomp).ignoresynctime = 0; }
}}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::ClearOwnership(SR14NetUserId userid)
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14NetPhysicsCI &ci = components.entries[i];
        SCompactPoolHandle hnd = components.HandleFromCompactIndex(i);
        if (ci.ownerid == userid && Transferable(hnd))
            SetOwner(hnd, SR14NetUserId::kInvalid);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::SetNetStateFilter(SCompactPoolHandle hcomp, CCallback<SR14NetPhysicsFilterInput &, unsigned int> cb)
{
    components.Get(hcomp).statefiltercb = cb;
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::ExcludePlayerCollision(SCompactPoolHandle hcomp)
{
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.hasr14body)
        return;
    CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
    if (!b)
        return;
    CPhZone *zone = gamespace->ResolveZone();
    if (!playerphysicstgt.ResolveBody())
        return;
    zone->AddUniqueRecoverableExclusionRecord(b->Target(), playerphysicstgt, 0.0f, 0xffff);
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPhysicsCS::UpdateBeforePhysics() { UpdateTargetState(); }
}}

namespace NRadEngine {
extern const float kRemoteMirrorOffsetZ;
extern const unsigned __int64 kEnableMailboxCycling;
extern const unsigned __int64 kNetInterpDebugInterval;

void NRadGame::CR14NetPhysicsCS::UpdateAfterPhysics()
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    CThreadData<CStackAllocator, 0> stkalloc;
    CTable<SR14NetPhysicsSimState> simstatetable(CMemParmsT<unsigned __int64>(components.numenabled, 0, stkalloc));
    unsigned __int64 sendtime = net.FrameTimeStampMicroSeconds();
    unsigned __int64 currsendinterval = net.NumRemoteUsers() > 5 ? sendintervallow : sendintervalhigh;
    unsigned __int64 senddelta = sendtime - lastsendtime + lastsendoverflow;
    const unsigned int shouldsend = senddelta + 1000 >= currsendinterval;
    if (shouldsend) {
        if (senddelta > currsendinterval)
            lastsendoverflow = senddelta - currsendinterval;
        else
            lastsendoverflow = 0;
        lastsendoverflow = CMath::Clamp(lastsendoverflow, (unsigned __int64)0, currsendinterval / 2);
        lastsendtime = net.FrameTimeStampMicroSeconds();
    }

    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14NetPhysicsCI &ci = components.entries[i];
        CPhBody *b = physics->PrimaryBody(ci.hphysics).ResolveBody();
        if (!b)
            continue;
        RAD_ASSERT(b->DynamicMode());

        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        if (IsLocallyControlled(hcomp)) {
            if (net.IsGhost(ci.ownerid))
                continue;
            RAD_ASSERT(ci.ownerframe != 0xF);
            RAD_ASSERT(ci.warpframe != 0xF);

            if (net.IsBot(ci.ownerid) && kEnableRemoteMirrorBot) {
                const SR14NetUserId mirroruserid = net.UserId((unsigned short)2);
                if (net.HasUser(mirroruserid)) {
                    for (unsigned short j = 0; j < components.numenabled; ++j) {
                        SR14NetPhysicsCI &mirrorci = components.entries[j];
                        if (mirrorci.ownerid == mirroruserid && mirrorci.statehistory->Tail()) {
                            const SR14NetPhysicsHistoryState &mostrecent = *mirrorci.statehistory->Tail();
                            const unsigned int newstate = mostrecent.recvtime >= net.FrameTimeStampMicroSeconds();
                            if (newstate) {
                                simstatetable.Grow();
                                SR14NetPhysicsSimState &simstate = simstatetable.GetLast();
                                simstate = mostrecent.simstate;
                                simstate.com += C3Vector::unitz * kRemoteMirrorOffsetZ;
                                simstate.ownerframe = ci.ownerframe;
                                simstate.warpframe = ci.warpframe;
                                const SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), components.owners[i].actor));
                                if (userid != SR14NetUserId::kInvalid) {
                                    simstate.index = userid.slotidx;
                                    simstate.genidx = userid.genidx;
                                    simstate.usescomphandle = 0;
                                } else {
                                    simstate.index = hcomp.index;
                                    simstate.genidx = hcomp.generation;
                                    simstate.usescomphandle = 1;
                                }
                                simstate.heldbyowner = 0;
                                sendtime = mostrecent.sendtime;
                            }
                        }
                    }
                }
            } else if (shouldsend) {
                simstatetable.Grow();
                SR14NetPhysicsSimState &simstate = simstatetable.GetLast();
                simstate.ownerframe = ci.ownerframe;
                simstate.warpframe = ci.warpframe;
                const SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), components.owners[i].actor));
                if (userid != SR14NetUserId::kInvalid) {
                    simstate.index = userid.slotidx;
                    simstate.genidx = userid.genidx;
                    simstate.usescomphandle = 0;
                } else {
                    simstate.index = hcomp.index;
                    simstate.genidx = hcomp.generation;
                    simstate.usescomphandle = 1;
                }
                simstate.heldbyowner = ci.heldlocal;
                simstate.asleep = b->Asleep() ? 1 : 0;
                simstate.com = b->COMImmediate();
                simstate.ori = b->OrientImmediate();
                simstate.w = C3Vector::zero;
                simstate.v = C3Vector::zero;
                PH_VALIDATE(simstate.com);
                PH_VALIDATE(simstate.ori);
                if (!simstate.asleep) {
                    simstate.v = b->Velocity();
                    simstate.w = b->AngularVelocity();
                    PH_VALIDATE(simstate.w);
                }
                ci.asleep = simstate.asleep;
            }
            ci.ignoresynctime = 0;
            ci.timeoffsetcurr = 0.0f;
        } else {
            float commag = ci.comerror.Mag();
            float orimag = CQuaternion::Dot(ci.orierror, CQuaternion::identity);
            if (orimag < 0.0f)
                orimag = CQuaternion::Dot(-ci.orierror, CQuaternion::identity);
            commag = CMath::Clamp(commag, 0.25f, 1.0f);
            orimag = CMath::Clamp(orimag, 0.1f, 0.5f);
            const float comt = (commag - 0.25f) / (1.0f - 0.25f);
            const float orit = (orimag - 0.1f) / (0.5f - 0.1f);
            const float commagreduce = 0.1f + (0.3f - 0.1f) * comt;
            const float orimagreduce = 0.1f + (0.3f - 0.1f) * orit;
            ci.comerror *= 1.0f - commagreduce;
            ci.orierror = CQuaternion::Slerp(orimagreduce, ci.orierror, CQuaternion::identity);

            const CQuaternion ori = ci.orierror * b->OrientImmediate();
            const C3Vector com = b->COMImmediate() + ci.comerror;
            const C3Vector pos = com - b->COMOffset() * ori;
            const CTransfQ wtol = xf->ComputeWorldToLocalTransfQ(ci.hxf);
            if (ci.hmodel.Valid())
                model->GetST()->SetOffsetPosition(ci.hmodel, pos * wtol);
            if (!ci.hasr14body && ci.hmodel.Valid())
                model->GetST()->SetOffsetRotation(ci.hmodel, wtol.R() * ori);

            if (ci.enabletimeoffsets) {
                if (4.76837158e-07f > ci.timeoffsetcurr)
                    ci.ignoresynctime = 0;
                if (ci.ignoresynctime == 0 && CMath::FuzzyCmpNE(ci.timeoffsetcurr, ci.timeoffsetgoal, 4.76837158e-07f)) {
                    if (ci.timeoffsetcurr < ci.timeoffsetgoal) {
                        ci.timeoffsetcurr += ci.timeoffsetblendspeed / 90.0f;
                        ci.timeoffsetcurr = CMath::Min(ci.timeoffsetcurr, ci.timeoffsetgoal);
                    } else {
                        ci.timeoffsetcurr -= ci.timeoffsetblendspeed / 90.0f;
                        ci.timeoffsetcurr = CMath::Max(ci.timeoffsetcurr, ci.timeoffsetgoal);
                    }
                }
            } else {
                ci.ignoresynctime = 0;
                ci.timeoffsetcurr = 0.0f;
            }
        }
    }

    if (simstatetable.Used() > 0) {
        const unsigned short slot = net.UserSlot();
        SR14NetPhysicsSimStateEvent simstateevt;
        simstateevt.gamespace32 = (unsigned int)((__int64)gamespace->LevelName() & 0xffffffff);
        simstateevt.ownerid = net.UserId();
        simstateevt.sendtime = sendtime;
        unsigned __int64 mailbox = mailboxid;
        if (kEnableMailboxCycling) {
            unsigned __int64 mailboxcyle = gamespace->FrameNumber() % kMaxBoxCycleSize;
            mailbox += mailboxcyle * 15;
        }
        simstateevt.Send(net, simstatetable.Get(), simstatetable.UsedSize(), mailbox + slot);
    }

    if (kEnableNetInterpDebug && gamespace->FrameNumber() % kNetInterpDebugInterval == 0) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14NetPhysicsCI &ci = components.entries[i];
            if (ci.hasr14body) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "InterpDebug: %s interp hit %u %llu miss %u %llu extrap miss %u %llu", net.UserName(ci.ownerid), ci.interpdatafound, ci.interpdatafound > 0 ? ci.interpfoundtotaltime / ci.interpdatafound : 0, ci.interpdatamiss, ci.interpdatamiss > 0 ? ci.interpmisstotaltime / ci.interpdatamiss : 0, ci.extrapdatamiss, ci.extrapdatamiss > 0 ? ci.extrapmisstotaltime / ci.extrapdatamiss : 0); } while (0);
                ci.interpdatamiss = 0;
                ci.extrapdatamiss = 0;
                ci.interpdatafound = 0;
                ci.interpmisstotaltime = 0;
                ci.extrapmisstotaltime = 0;
                ci.interpfoundtotaltime = 0;
            }
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetPhysicsCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf)
{
    if (gamespace->Initializing())
        return;
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (IsLocallyControlled(hcomp)) {
        ++ci.warpframe;
        ci.warpframe = ci.warpframe % 0xf;
    }
    ExcludePlayerCollision(hcomp);
}
}
