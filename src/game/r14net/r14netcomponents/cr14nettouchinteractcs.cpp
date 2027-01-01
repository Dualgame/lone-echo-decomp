#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/cncagamespace.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "numerics/cmath.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/essentials/safecast.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"

namespace NRadEngine { extern const unsigned __int64 kR14EnableServerStealResolve; }

namespace NRadEngine { extern const unsigned __int64 kR14ResolveStealsWithPosession; }

namespace NRadEngine { extern const float kGrabTimeWindowMs; }

namespace NRadEngine { extern const unsigned __int64 kMaxBoxCycleSize; }

namespace NRadEngine { extern const unsigned __int64 kR14TouchStateForceSendFrames; }

namespace NRadEngine { extern const unsigned __int64 kForceServerOwnershipOnThrow; }

namespace NRadEngine { extern const unsigned __int64 kEnableMailboxCycling; }

namespace NRadEngine { extern const float kR14TouchStateSendRate; }

namespace NRadEngine { extern const float kR14StealPosessionMinDistTime; }

namespace NRadEngine { extern const float kR14StealPosessionMinDist; }

namespace NRadEngine { extern const float kR14StealPosessionMaxDist; }

namespace NRadEngine { namespace NRadGame {
void SR14NetTouchStateEvent::Send(CR14NetGameMT &net, unsigned __int64 dst) { net.Broadcast(*this, SPeer::kAllPeers, dst); }
}}

namespace NRadEngine {
int NRadGame::CR14NetTouchInteractCS::InitNetTouchInteractCI(SR14NetTouchInteractCI &ci, const SR14NetTouchInteractCD::SProperties &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = uint16_(dataidx);
    ci.hph = physics->Component(compid.actor, kEmptySymbol);
    if (!ci.hph.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14nettouchinteractcs.cpp", 66, RAD_SYM("RAD:DATA ERROR"), "R14NetTouchInteract requires ncaPhysics");
    ci.hti = touch->Component(compid.actor, kEmptySymbol);
    if (!ci.hti.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14nettouchinteractcs.cpp", 70, RAD_SYM("RAD:DATA ERROR"), "R14NetTouchInteract requires R14TouchInteract");
    if (netphysics)
        ci.hnetph = netphysics->Component(compid.actor, kEmptySymbol);
    ci.lastownerteamid = 0xffff;
    ci.lastownerid = SR14NetUserId::kInvalid;
    ci.flags = 0;
    ci.timesincelastheld = 0.0f;
    ci.timeheld = 0.0f;
    ci.ownertime = 0.0f;
    ci.possessionstart = 0;
    ci.haspossession = 0;
    ci.transferpeertime = 0;
    ci.transferhadpossession = 0;
    ci.currtransferid = 0xffff;
    ci.transferstate = SR14NetTouchInteractCI::eNone;
    return 0;
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::OnEnabledAfterComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    net.Listen<SR14NetTouchStateEvent>(this, &CR14NetTouchInteractCS::TouchStateCB);
    if (netphysics) {
        if (net.IsServer()) {
            if (kR14EnableServerStealResolve) {
                net.Listen<SR14NetTouchOwnershipTransferReliable>(this, &CR14NetTouchInteractCS::OwnershipTransferReqReliableCB);
                net.Listen<SR14NetTouchOwnershipTransferMailbox>(this, &CR14NetTouchInteractCS::OwnershipTransferReqMailboxCB);
            } else {
                net.Listen<SR14NetTouchOwnershipTransferReq>(this, &CR14NetTouchInteractCS::OwnershipTransferReqCB);
            }
        }
        net.Listen<SR14NetTouchOwnershipGranted>(this, &CR14NetTouchInteractCS::OwnershipGrantedCB);
        net.Listen<SR14NetTouchOwnershipDeclined>(this, &CR14NetTouchInteractCS::OwnershipDeclinedCB);
        gamespace->GetST()->RegisterEventListener<SR14NetPhysicsOwnershipTransfer, CR14NetTouchInteractCS, &CR14NetTouchInteractCS::OwnershipTransferCB>(this, gamespace->LevelName());
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14NetTouchInteractCS, &CR14NetTouchInteractCS::PhContactCB>(this));
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::OnDisabledBeforeComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    net.UnlistenAll(this);
    if (netphysics) {
        gamespace->GetST()->UnregisterEventListeners(this);
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListeners(this);
    }
}
}}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::PhContactCB(const SPhCollisionEventRecord &rec)
{
    const CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    const CPhBody *b0 = contact->Body(0).ResolveBody();
    const CPhBody *b1 = contact->Body(1).ResolveBody();
    if (!b0 || !b1)
        return 0;
    const CR14PlayerNavCS::MT *plrcs = playernav.ComponentSystem<CR14PlayerNavCS>();
    const CPhBody *plrbody = plrcs->DriverBodyTarget(playernav.Component()).ResolveBody();
    if (b0 != plrbody && b1 != plrbody)
        return 0;
    if (b1 == plrbody)
        swap(b0, b1);
    if (!b1->Context()->IsType<CPhysicsCS>())
        return 0;
    const CPhysicsCS::MT *b1physics = static_cast<const CPhysicsCS::MT *>(b1->Context());
    if (b1physics->GameSpaceMT() != gamespace)
        return 0;
    CLocalComponentHandle<CR14NetTouchInteractCS> hnettouch(gamespace, b1physics->ComponentOwner(SCompactPoolHandle((unsigned int)b1->IntContext())), kEmptySymbol);
    if (!hnettouch.Valid())
        return 0;
    CR14NetTouchInteractCS::MT *nettouch = hnettouch.ComponentSystem<CR14NetTouchInteractCS>();
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (!nettouch->HasNetPhysics(hnettouch.Component()))
        return 0;
    if (nettouch->CanLocalPlayerRequestOwnership(hnettouch.Component())) {
        nettouch->DeferredTransferOwnershipRequest(hnettouch.Component(), net.UserId());
        nettouch->SetOwnerLocal(hnettouch.Component(), net.UserId());
    } else if (net.UserId() != nettouch->OwnerID(hnettouch.Component())) {
        nettouch->ExcludePlayerCollision(hnettouch.Component());
    }
    return 0;
}
}
namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::OwnershipTransferReqReliableCB(const SMsg<SR14NetTouchOwnershipTransferReliable> &msg) {
    ProcessTransferRequest(msg.item.data, msg.sender);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetTouchInteractCS::OwnershipTransferReqMailboxCB(const SMsg<SR14NetTouchOwnershipTransferMailbox> &msg) {
    ProcessTransferRequest(msg.item.data, msg.sender);
}
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::ProcessTransferRequest(const SR14NetTouchOwnershipTransferData &req, const SPeer &sender)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (((__int64)gamespace->LevelName() & 0xffffffff) != req.gamespace32)
        return;
    const unsigned short userslot = net.UserSlot(req.requestinguser);
    if (userslot == 0xffff)
        return;
    if (req.requestid != (unsigned short)((transferrequest[userslot] + 1) % 0xffff))
        return;
    transferrequest[userslot] = req.requestid;
    if (!components.IsValidHandle(req.hcomp))
        return;
    const SR14NetTouchInteractCI &ci = components.Get(req.hcomp);
    unsigned int decline = 0;
    if (net.IsGhost(req.newownerid)) {
        decline = 1;
    } else if (req.newownerid == SR14NetUserId::kInvalid) {
        if (netphysics->Owner(ci.hnetph) != req.requestinguser)
            decline = 1;
    } else {
        SR14NetUserId currentowner = netphysics->Owner(ci.hnetph);
        if (currentowner != req.prevownerid || ci.lastownerid != req.prevownerid) {
            decline = 1;
        } else {
            if (!ci.haspossession)
                UpdatePossessionState(req.hcomp, 0);
            if (ci.possessionstart > req.peertime)
                decline = 1;
        }
    }
    if (!decline) {
        SR14NetTouchOwnershipGranted granted;
        granted.gamespace = gamespace->LevelName();
        granted.ownerid = req.newownerid;
        granted.ownerframe = netphysics->IncrementOwnerFrame(ci.hnetph);
        granted.hcomp = req.hcomp;
        granted.requestid = req.requestid;
        net.Broadcast(granted, sender, CBroadcaster::kReliable);
        netphysics->SetOwner(ci.hnetph, req.newownerid, granted.ownerframe);
    } else {
        SR14NetTouchOwnershipDeclined declined;
        declined.gamespace = gamespace->LevelName();
        declined.ownerid = netphysics->Owner(ci.hnetph);
        declined.hcomp = req.hcomp;
        declined.ownerframe = netphysics->OwnerFrame(ci.hnetph);
        declined.requestid = req.requestid;
        net.Broadcast(declined, sender, CBroadcaster::kReliable);
    }
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::FilterStateDuringTransfer(SR14NetPhysicsFilterInput &filterinput)
{
    if (netphysics) {
        SCompactPoolHandle htouchcomp = Component(netphysics->ComponentOwner(filterinput.hcomp), kEmptySymbol);
        SR14NetTouchInteractCI &ci = components.Get(htouchcomp);
        switch (ci.transferstate) {
        case SR14NetTouchInteractCI::eNone:
            return 0;
        case SR14NetTouchInteractCI::eWaitingForResponse:
            if (CMath::ModGT<unsigned short>(filterinput.state->ownerframe, netphysics->OwnerFrame(filterinput.hcomp), 0xF)) {
                ci.transferstate = SR14NetTouchInteractCI::eDeclinePredicted;
                return 0;
            }
            if (kR14ResolveStealsWithPosession && filterinput.sendtime > ci.transferpeertime && !ci.transferhadpossession &&
                filterinput.state->heldbyowner && CMath::ModEQ<unsigned short>(filterinput.state->ownerframe, netphysics->OwnerFrame(filterinput.hcomp), 0xF)) {
                ci.transferstate = SR14NetTouchInteractCI::eDeclinePredicted;
                netphysics->SetOwner(ci.hnetph, filterinput.ownerid, filterinput.state->ownerframe);
                return 0;
            }
            return 1;
        case SR14NetTouchInteractCI::eDeclinePredicted:
            return 0;
        case SR14NetTouchInteractCI::eWaitingForPhysicsState:
            if (CMath::ModGE<unsigned short>(filterinput.state->ownerframe, netphysics->OwnerFrame(filterinput.hcomp), 0xF)) {
                netphysics->SetOwner(ci.hnetph, filterinput.ownerid, filterinput.state->ownerframe);
                ci.transferstate = SR14NetTouchInteractCI::eNone;
                netphysics->SetNetStateFilter(ci.hnetph, CCallback<SR14NetPhysicsFilterInput &, unsigned int>());
            }
            return 0;
        }
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::OwnershipTransferReqCB(const SMsg<SR14NetTouchOwnershipTransferReq> &rec) {
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (gamespace->LevelName() != rec->gamespace)
        return;
    if (rec->ownerid == SR14NetUserId::kInvalid) {
        TransferOwnershipToServer(rec->hcomp);
        return;
    }
    if (!components.IsValidHandle(rec->hcomp)) {
        SR14NetTouchOwnershipDeclined declined;
        declined.gamespace = rec->gamespace;
        declined.ownerid = rec->ownerid;
        declined.hcomp = rec->hcomp;
        net.Broadcast(declined, rec.sender, CBroadcaster::kReliable);
        return;
    }
    if (!net.IsGhost(rec->ownerid)) {
        const SR14NetTouchInteractCI &ci = components.Get(rec->hcomp);
        SR14NetTouchOwnershipGranted granted;
        granted.gamespace = rec->gamespace;
        granted.ownerid = rec->ownerid;
        granted.ownerframe = netphysics->GetST()->IncrementOwnerFrame(ci.hnetph);
        granted.hcomp = rec->hcomp;
        net.Broadcast(granted, rec.sender, CBroadcaster::kReliable);
    } else {
        SR14NetTouchOwnershipDeclined declined;
        declined.gamespace = rec->gamespace;
        declined.ownerid = rec->ownerid;
        declined.hcomp = rec->hcomp;
        net.Broadcast(declined, rec.sender, CBroadcaster::kReliable);
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::OwnershipGrantedCB(const SMsg<SR14NetTouchOwnershipGranted> &rec)
{
    if (gamespace->LevelName() != rec->gamespace || !components.IsValidHandle(rec->hcomp))
        return;
    SR14NetTouchInteractCI &ci = components.Get(rec->hcomp);
    if (kR14EnableServerStealResolve) {
        if (rec->requestid != ci.currtransferid)
            return;
        if (CMath::ModLE<unsigned short>(netphysics->OwnerFrame(ci.hnetph), rec->ownerframe, 0xF))
            netphysics->SetOwner(ci.hnetph, rec->ownerid, rec->ownerframe);
        ci.transferstate = SR14NetTouchInteractCI::eNone;
        netphysics->SetNetStateFilter(ci.hnetph, CCallback<SR14NetPhysicsFilterInput &, unsigned int>());
    } else {
        netphysics->SetOwner(ci.hnetph, rec->ownerid, rec->ownerframe);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::OwnershipDeclinedCB(const SMsg<SR14NetTouchOwnershipDeclined> &rec)
{
    if (gamespace->LevelName() != rec->gamespace || !components.IsValidHandle(rec->hcomp))
        return;
    if (kR14EnableServerStealResolve) {
        SR14NetTouchInteractCI &ci = components.Get(rec->hcomp);
        if (rec->requestid != ci.currtransferid)
            return;
        EmitOnOwnershipDeclined(rec->hcomp);
        if (CMath::ModLE<unsigned short>(netphysics->OwnerFrame(ci.hnetph), rec->ownerframe, 0xF)) {
            ci.transferstate = SR14NetTouchInteractCI::eWaitingForPhysicsState;
        } else {
            ci.transferstate = SR14NetTouchInteractCI::eNone;
            netphysics->SetNetStateFilter(ci.hnetph, CCallback<SR14NetPhysicsFilterInput &, unsigned int>());
        }
    } else {
        Detach(rec->hcomp);
    }
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::OwnershipTransferCB(const SR14NetPhysicsOwnershipTransfer &rec)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SCompactPoolHandle hcomp = Component(rec.actor, kEmptySymbol);
    if (!components.IsValidHandle(hcomp))
        return 0;
    if (rec.to != net.UserId())
        Detach(hcomp);
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::ShouldChangePossession(unsigned int haspossession, unsigned int held, float timesinceheld, C3Vector a, C3Vector b)
{
    if (!haspossession && held)
        return 1;
    if (haspossession && !held) {
        const float t = CMath::Clamp(timesinceheld / kR14StealPosessionMinDistTime, 0.0f, 1.0f);
        const float disttarget = CMath::Lerp(t, kR14StealPosessionMaxDist, kR14StealPosessionMinDist);
        const float distsq = (a - b).SquaredMag();
        if (distsq > CMath::Square(disttarget))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::UpdatePossessionState(SCompactPoolHandle hcomp, unsigned int ownerchanged)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetTouchInteractCI &ci = components.Get(hcomp);
    const unsigned int held = Held(hcomp);
    const SR14NetUserId curownerid = OwnerID(hcomp);
    if (!HasNetPhysics(hcomp))
        return;
    if (ownerchanged) {
        ci.possessionstart = netphysics->LastRecievedOwnerTime(ci.hnetph);
        ci.haspossession = curownerid != SR14NetUserId::kInvalid;
    }
    if (!ci.possessionstart)
        ci.possessionstart = netphysics->LastRecievedOwnerTime(ci.hnetph);
    if (curownerid != SR14NetUserId::kInvalid && ci.possessionstart) {
        C3Vector ownerposition = C3Vector::zero;
        C3Vector itemposition = C3Vector::zero;
        if (curownerid == net.UserId()) {
            const CR14PlayerNavCS::MT *plrcs = playernav.ComponentSystem<CR14PlayerNavCS>();
            ownerposition = plrcs->FinalTransform(playernav.Component()).T();
            const CPhBody *b0 = physics->PrimaryBody(ci.hph).ResolveBody();
            itemposition = b0->COMImmediate();
        } else {
            CComponentHandle<CR14NetPhysicsCS> ownerplayerphysics;
            ownerplayerphysics.Find(net.GlobalGameSpaceMT(), net.UserActor(curownerid).actor, kEmptySymbol);
            if (ownerplayerphysics.Valid()) {
                CR14NetPhysicsCS::MT *ownernetphysics = ownerplayerphysics.ComponentSystem<CR14NetPhysicsCS>();
                SCompactPoolHandle ownerphycomp = ownerplayerphysics.Component();
                ownerposition = ownernetphysics->LastRecievedPosition(ownerphycomp);
            }
            itemposition = netphysics->LastRecievedPosition(ci.hnetph);
        }
        if (ShouldChangePossession(ci.haspossession, held, ci.timesincelastheld, ownerposition, itemposition)) {
            ci.haspossession = !ci.haspossession;
            if (kR14ResolveStealsWithPosession && ci.haspossession)
                ci.possessionstart = netphysics->LastRecievedOwnerTime(ci.hnetph);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::TouchStateCB(const SMsg<SR14NetTouchStateEvent> &rec)
{
    if (((__int64)gamespace->LevelName() & 0xffffffff) != rec->gamespace32)
        return;
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (!net.HasUser(rec->userid))
        return;
    const unsigned short userslot = net.UserSlot(rec->userid);
    if (rec->frame < lastrecvdframe[userslot])
        return;
    lastrecvdframe[userslot] = rec->frame;
    held[userslot] = rec->helditems;
    if (net.IsServer())
        net.Broadcast(*rec, SPeer::kAllPeers, rec.sender, rec.dst);
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::Detach(SCompactPoolHandle handle)
{
    const SR14NetTouchInteractCI &ci = components.Get(handle);
    if (touch->Held(ci.hti)) {
        CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
        if (touch->GrabbedByArm(ci.hti, eLeftArm))
            playercs->DeferredForceReleaseHeldObject(playernav.Component(), eLeftArm, 0);
        if (touch->GrabbedByArm(ci.hti, eRightArm))
            playercs->DeferredForceReleaseHeldObject(playernav.Component(), eRightArm, 0);
    }
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::CanLocalPlayerRequestOwnership(SCompactPoolHandle hcomp)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetTouchInteractCI &ci = components.Get(hcomp);
    unsigned int grabwindow = kGrabTimeWindowMs - ci.ownertime < 0.0f ? 1 : 0;
    unsigned int unowned = SR14NetUserId::kInvalid == netphysics->Owner(ci.hnetph);
    unsigned int mine = net.UserId() == netphysics->Owner(ci.hnetph);
    if (net.IsGhost())
        return 0;
    if (!mine && (grabwindow || unowned))
        return 1;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::ExcludePlayerCollision(SCompactPoolHandle handle)
{
    SR14NetTouchInteractCI &ci = components.Get(handle);
    netphysics->DeferredExcludePlayerCollision(ci.hnetph);
}
}}

namespace NRadEngine {
int NRadGame::CR14NetTouchInteractCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    physics = gamespace->FindComponentSystemMT<CPhysicsCS>();
    if (!physics)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14nettouchinteractcs.cpp", 0x2b2, RAD_SYM("RAD:DATA ERROR"), "R14NetTouchInteract requires ncaPhysics");
    touch = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    if (!touch)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14nettouchinteractcs.cpp", 0x2b6, RAD_SYM("RAD:DATA ERROR"), "R14NetTouchInteract requires R14TouchInteract");
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14nettouchinteractcs.cpp", 0x2ba, RAD_SYM("RAD:DATA ERROR"), "Could not find R14PlayerNav component on player!");
    netphysics = gamespace->FindComponentSystemMT<CR14NetPhysicsCS>();
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14NetTouchInteractCS::InitNetTouchInteractCI, 0));
    for (unsigned short i = 0; i < 15; ++i) {
        held[i][0] = 0xffff;
        held[i][1] = 0xffff;
        lastrecvdframe[i] = 0;
        transferrequest[i] = 0;
    }
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    transfermailboxid = net.AllocMailboxRange(kMaxBoxCycleSize * 15);
    mailboxid = (unsigned __int64)-1;
    lastsendtime = 0;
    lastsendoverflow = 0;
    sendinterval = (unsigned __int64)(1000000.0f / kR14TouchStateSendRate);
    forcesendframes = 0;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetTouchInteractCS::Finalize() {
    RAD_CHECK_RETURN(CComponentSystem::Finalize());
    if (mailboxid == ~0ull) {
        CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        mailboxid = net.AllocMailboxRange(kMaxBoxCycleSize * 15);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetTouchInteractCS::Shutdown()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (mailboxid != (unsigned __int64)-1) {
        net.FreeMailboxRange(mailboxid, kMaxBoxCycleSize * 15);
        mailboxid = (unsigned __int64)-1;
    }
    if (transfermailboxid != (unsigned __int64)-1) {
        net.FreeMailboxRange(transfermailboxid, kMaxBoxCycleSize * 15);
        transfermailboxid = (unsigned __int64)-1;
    }
    for (unsigned short i = 0; i < 15; ++i) {
        held[i][0] = 0xffff;
        held[i][1] = 0xffff;
        lastrecvdframe[i] = 0;
        transferrequest[i] = 0;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14NetTouchInteractCS::UpdateAfterPlayer()
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (!net.InGame())
        return;
    CFixedArray<unsigned short, 2> *heldbyme = nullptr;
    if (!net.IsDedicated())
        heldbyme = &held[net.UserSlot()];
    if (heldbyme) {
        (*heldbyme)[0] = 0xffff;
        (*heldbyme)[1] = 0xffff;
    }
    const unsigned int isghost = net.IsGhost();
    const float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14NetTouchInteractCI &ci = components.entries[i];
        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        const SR14NetUserId curownerid = OwnerID(hcomp);
        const unsigned int heldlocal = touch->Held(ci.hti);
        if (HasNetPhysics(hcomp))
            netphysics->GetST()->SetHeldLocal(ci.hnetph, heldlocal);
        if (heldlocal && !isghost) {
            RAD_ASSERT(heldbyme != nullptr);
            (*heldbyme)[touch->LastAttachedArm(ci.hti)] = hcomp.index;
        }
        const unsigned int held = Held(hcomp);
        if (held && ci.lastownerid == curownerid) {
            ci.timesincelastheld = 0.0f;
            ci.timeheld += dt;
            if (!heldlocal)
                touch->DeferredSetLastHeldWorldPosition(ci.hti, touch->ComputeLocalToWorldTransfQ(ci.hti).T());
        } else {
            ci.timeheld = 0.0f;
            ci.timesincelastheld += dt;
        }
        if (ci.lastownerid == curownerid)
            ci.ownertime += dt;
        else
            ci.ownertime = 0.0f;
        UpdatePossessionState(hcomp, ci.lastownerid != curownerid);
        if (HasNetPhysics(hcomp) && touch->CanPlayerMoveObject(ci.hti)) {
            if (!isghost && touch->AttachedThisFrame(ci.hti)) {
                if (CanLocalPlayerRequestOwnership(hcomp)) {
                    if (!kR14EnableServerStealResolve) {
                        SR14NetTouchOwnershipTransferReq req;
                        req.gamespace = gamespace->LevelName();
                        req.ownerid = net.UserId();
                        req.hcomp = hcomp;
                        net.Broadcast(req, net.Server(), CBroadcaster::kReliable);
                        netphysics->GetST()->SetOwnerLocal(ci.hnetph, net.UserId());
                        forcesendframes = kR14TouchStateForceSendFrames;
                    } else {
                        TransferOwnershipRequest(hcomp, net.UserId());
                        netphysics->GetST()->SetOwnerLocal(ci.hnetph, net.UserId());
                    }
                } else if (curownerid != net.UserId())
                    Detach(hcomp);
            } else if (!isghost && touch->ReleasedThisFrame(ci.hti))
                forcesendframes = kR14TouchStateForceSendFrames;
            netphysics->GetST()->EnableSmoothing(ci.hnetph, !Held(hcomp));
            const float releasetime = 0.1f;
            if (!isghost && kForceServerOwnershipOnThrow && !touch->Held(ci.hti) && ci.timesincelastheld > releasetime &&
                ci.timesincelastheld < dt + releasetime + 9.53674316e-07f && !net.IsServer()) {
                TransferOwnershipRequest(hcomp, SR14NetUserId::kInvalid);
                netphysics->GetST()->SetOwnerLocal(ci.hnetph, SR14NetUserId::kInvalid);
            }
        }
        if (heldlocal && HasNetPhysics(hcomp) && !touch->CanPlayerMoveObject(ci.hti)) {
            const EArm arm = touch->LastAttachedArm(ci.hti);
            const C3Vector netvel = netphysics->GetST()->LastAppliedVelocity(ci.hnetph);
            CR14PlayerNavCS::MT *plrcs = playernav.ComponentSystem<CR14PlayerNavCS>();
            plrcs->DeferredOverrideRefVelocity(playernav.Component(), arm, netvel);
        }
        const unsigned int stolen = ci.lastownerid != SR14NetUserId::kInvalid && curownerid != SR14NetUserId::kInvalid && ci.lastownerid != curownerid;
        if ((ci.HeldLastFrame() && !held) || stolen)
            EmitOnRelease(hcomp);
        if ((!ci.HeldLastFrame() && held) || stolen)
            EmitOnGrab(hcomp);
        ci.SetHeldLastFrame(held);
        ci.lastownerid = curownerid;
        ci.lastownerteamid = net.TeamId(curownerid);
    }
    const unsigned __int64 senddelta = net.FrameTimeStampMicroSeconds() - lastsendtime + lastsendoverflow;
    const unsigned int shouldsend = senddelta + 1000 >= sendinterval || forcesendframes > 0;
    if (forcesendframes > 0)
        --forcesendframes;
    if (shouldsend) {
        if (senddelta >= sendinterval)
            lastsendoverflow = senddelta - sendinterval;
        else
            lastsendoverflow = 0;
        lastsendoverflow = CMath::Clamp<unsigned __int64>(lastsendoverflow, 0, sendinterval / 2);
        lastsendtime = net.FrameTimeStampMicroSeconds();
    }
    if (heldbyme && !isghost && shouldsend) {
        SR14NetTouchStateEvent msg;
        msg.gamespace32 = (__int64)gamespace->LevelName() & 0xffffffff;
        msg.frame = gamespace->FrameNumber();
        msg.userid = net.UserId();
        msg.helditems = *heldbyme;
        unsigned __int64 mailbox = mailboxid;
        if (kEnableMailboxCycling)
            mailbox += gamespace->FrameNumber() % kMaxBoxCycleSize * 15;
        msg.Send(net, mailbox + net.UserSlot());
    }
}
SActorGUID CR14NetTouchInteractCS::OwnerActor(SCompactPoolHandle handle) const {
    if (HasNetPhysics(handle)) {
        CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
        return net.UserActor(OwnerID(handle));
    }
    return SActorGUID(kEmptySymbol, (unsigned short)0xffff);
}
}}

namespace NRadEngine {
unsigned short NRadGame::CR14NetTouchInteractCS::OwnerTeamID(SCompactPoolHandle handle) const
{
    if (HasNetPhysics(handle)) {
        const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
        return net.TeamId(netphysics->Owner(components.Get(handle).hnetph));
    }
    return 3;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14NetTouchInteractCS::Held(SCompactPoolHandle handle) const
{
    unsigned int held = 0;
    if (HasNetPhysics(handle))
        return netphysics->HeldByOwner(components.Get(handle).hnetph);
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    for (unsigned short i = 0; !held && i < net.NumUsers(); ++i) {
        const CFixedArray<unsigned short, 2> &helditems = this->held[net.UserSlot(i)];
        for (int a = 0; !held && a < 2u; ++a)
            held = helditems[a] == handle.index ? 1 : 0;
    }
    return held;
}
}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::TransferOwnershipRequest(SCompactPoolHandle handle, SR14NetUserId toownerid)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetTouchInteractCI &ci = components.Get(handle);
    if (toownerid == netphysics->Owner(ci.hnetph))
        return;
    if (!kR14EnableServerStealResolve) {
        SR14NetTouchOwnershipTransferReq req;
        req.gamespace = gamespace->LevelName();
        req.ownerid = toownerid;
        req.hcomp = handle;
        net.Broadcast(req, net.Server(), CBroadcaster::kReliable);
        return;
    }
    const unsigned short userslot = net.UserSlot(net.UserId());
    const unsigned short requestid = (transferrequest[userslot] + 1) % 0xffff;
    transferrequest[userslot] = requestid;
    SR14NetTouchOwnershipTransferData req;
    req.gamespace32 = (__int64)gamespace->LevelName() & 0xffffffff;
    req.newownerid = toownerid;
    req.hcomp = handle;
    req.prevownerid = netphysics->Owner(ci.hnetph);
    req.requestinguser = net.UserId();
    req.requestid = requestid;
    req.peertime = netphysics->LastRecievedOwnerTime(ci.hnetph);
    ci.currtransferid = requestid;
    ci.transferstate = SR14NetTouchInteractCI::eWaitingForResponse;
    ci.transferhadpossession = ci.haspossession;
    ci.transferpeertime = netphysics->LastRecievedOwnerTime(ci.hnetph);
    if (toownerid == net.UserId())
        netphysics->DeferredSetNetStateFilter(ci.hnetph, CCallback<SR14NetPhysicsFilterInput &, unsigned int>::Create<CR14NetTouchInteractCS, &CR14NetTouchInteractCS::FilterStateDuringTransfer>(this));
    SR14NetTouchOwnershipTransferReliable reliablemsg;
    reliablemsg.data = req;
    net.Broadcast(reliablemsg, net.Server(), CBroadcaster::kReliable);
    if (!net.IsDedicated()) {
        SR14NetTouchOwnershipTransferMailbox mailboxmsg;
        mailboxmsg.data = req;
        unsigned __int64 mailbox = transfermailboxid;
        if (kEnableMailboxCycling)
            mailbox += gamespace->FrameNumber() % kMaxBoxCycleSize * 15;
        net.Broadcast(mailboxmsg, SPeer::kAllPeers, mailbox + net.UserSlot());
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::SetOwnerLocal(SCompactPoolHandle handle, SR14NetUserId touserid)
{
    SR14NetTouchInteractCI &ci = components.Get(handle);
    netphysics->DeferredSetOwnerLocal(ci.hnetph, touserid);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::TransferOwnershipToServer(SCompactPoolHandle handle)
{
    RAD_ASSERT(HasNetPhysics(handle));
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetTouchInteractCI &ci = components.Get(handle);
    if (net.IsServer())
        netphysics->DeferredSetOwner(ci.hnetph, SR14NetUserId::kInvalid);
    else
        TransferOwnershipRequest(handle, SR14NetUserId::kInvalid);
}
}}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::StripOwnership(SR14NetUserId userid, unsigned int msg)
{
    if (!netphysics)
        return;
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14NetTouchInteractCI &ci = components.entries[entryidx];
        if (netphysics->IsComponentValid(ci.hnetph) && netphysics->Owner(ci.hnetph) == userid && netphysics->Transferable(ci.hnetph)) {
            if (msg) {
                CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
                if (!net.IsServer()) {
                    if (!kR14EnableServerStealResolve) {
                        SR14NetTouchOwnershipTransferReq req;
                        req.gamespace = gamespace->LevelName();
                        req.ownerid = SR14NetUserId::kInvalid;
                        req.hcomp = components.HandleFromCompactIndex(entryidx);
                        net.Broadcast(req, net.Server(), CBroadcaster::kReliable);
                    } else {
                        TransferOwnershipRequest(components.HandleFromCompactIndex(entryidx), SR14NetUserId::kInvalid);
                    }
                }
            }
            netphysics->SetOwner(ci.hnetph, SR14NetUserId::kInvalid);
        }
    }
}
}
namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::StripOwnershipGlobal(CncaGameSpace *gs, SR14NetUserId userid, unsigned int flags) {
    CTable<CR14NetTouchInteractCS *> systems;
    gs->GetST()->GlobalFindComponentSystem<CR14NetTouchInteractCS>(&systems);
    for (unsigned __int64 i = 0; i < systems.Used(); ++i)
        systems[i]->StripOwnership(userid, flags);
}
}}

namespace NRadEngine {
void NRadGame::CR14NetTouchInteractCS::Disconnect(SR14NetUserId userid)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const unsigned short userslot = net.UserSlot(userid);
    held[userslot][0] = 0xffff;
    held[userslot][1] = 0xffff;
    lastrecvdframe[userslot] = 0;
    transferrequest[userslot] = 0;
    if (!netphysics)
        return;
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14NetTouchInteractCI &ci = components.entries[entryidx];
        if (netphysics->IsComponentValid(ci.hnetph) && netphysics->Owner(ci.hnetph) == userid && netphysics->Transferable(ci.hnetph)) {
            ci.possessionstart = 0;
            ci.currtransferid = 0xffff;
            ci.transferstate = SR14NetTouchInteractCI::eNone;
            if (net.IsServer())
                netphysics->SetOwner(ci.hnetph, SR14NetUserId::kInvalid);
            netphysics->SetNetStateFilter(ci.hnetph, CCallback<SR14NetPhysicsFilterInput &, unsigned int>());
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::Disconnect(CncaGameSpace *gamespace, SR14NetUserId userid)
{
    RAD_ASSERT(gamespace != nullptr);
    CTable<CR14NetTouchInteractCS *> cstable;
    gamespace->GetST()->GlobalFindComponentSystem<CR14NetTouchInteractCS>(&cstable);
    for (unsigned __int64 i = 0; i < cstable.Used(); ++i)
        cstable[i]->Disconnect(userid);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf) { Detach(hcomp); }
}}
