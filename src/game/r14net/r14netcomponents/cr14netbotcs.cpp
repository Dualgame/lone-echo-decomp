#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/simulation/cclock.h"

#include "engine/libs/engine/cengine.h"
#include "engine/libs/events/cevent.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/nodes/ceventnode.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
extern const float kBotCatchRadius;
namespace NRadGame {
int CR14NetBotCS::InitNetBotCI(SR14NetBotCI &ci, const SR14NetBotCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = uint16_(dataidx);
    ci.hxf = xf->Component(compid.actor, kEmptySymbol);
    if (!ci.hxf.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netbotcs.cpp", 47, RAD_SYM("RAD:DATA ERROR"), "R14NetBot requires Transform");
    ci.hbody = body->Component(compid.actor, kEmptySymbol);
    if (!ci.hbody.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netbotcs.cpp", 51, RAD_SYM("RAD:DATA ERROR"), "R14NetBot requires R14Body");
    CPhZone &zone = *CGlobal<CEngine>::Instance()->RootNode3D()->Zone().ResolveZone();
    ci.catchregion = zone.CreateRegionEvent();
    CPhRegionEvent &catchregion = zone.RegionEvent(ci.catchregion);
    catchregion.AddSphere(CSphere(C3Vector::zero, kBotCatchRadius), 0);
    catchregion.UpdateBounds();
    catchregion.BodyMask() = 0x80000002;
    catchregion.SetEventData(comphandle.AsUint32());
    catchregion.SetLocallyActive(0);
    ci.catchregionnode = RAD_NEW_IN_(*mspace, CEventNode)();
    ci.catchregionnode->SetNoParentDelete(1);
    ci.catchregionnode->SetEvent(catchregion.Target());
    CLocalComponentHandle<CTransformCS> hxf(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.catchregionnode->LinkToParent(hxf.compsys->Node(hxf.Component()));
    CEventDB &eventdb = CPhSystem::CurrentSystem().EventDB();
    CSymbol64 filter = SPhRegionEventRecord::MakeFilter(catchregion);
    CCallback<const SPhRegionEventRecord &, unsigned int> cb = CCallback<const SPhRegionEventRecord &, unsigned int>::Create<CR14NetBotCS, &CR14NetBotCS::CatchRegionCB>(this);
    eventdb.RegisterListener<SPhRegionEventRecord>(filter, cb);
    return 0;
}
}}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/phevents.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
namespace NRadEngine {
extern const unsigned __int64 kR14EnableServerStealResolve;
extern const float kBotPassSpeed;
namespace NRadGame {
unsigned int CR14NetBotCS::CatchRegionCB(const SPhRegionEventRecord &record)
{
    if (record.type != SPhRegionEventRecord::eEnter)
        return 0;
    CPhRegionEvent *region = record.region.ResolveRegionEvent();
    CPhBody *caughtbody = record.body.ResolveBody();
    if (!region || !caughtbody || !caughtbody->Context()->IsType<CPhysicsCS::MT>())
        return 0;
    CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(caughtbody->Context());
    SCompactPoolHandle hphys((unsigned int)caughtbody->IntContext());
    CComponentHandle<CR14NetTouchInteractCS> hnettouch(physicscs->GameSpaceMT(), physicscs->ComponentOwner(hphys), kEmptySymbol);
    if (!hnettouch.Valid())
        return 0;
    CR14NetTouchInteractCS::MT *nettouchcs = hnettouch.ComponentSystem<CR14NetTouchInteractCS>();
    if (!nettouchcs->CanPlayerMoveObject(hnettouch.Component()) || nettouchcs->Held(hnettouch.Component()))
        return 0;
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId ownerid = nettouchcs->OwnerID(hnettouch.Component());
    if (!net.HasUser(ownerid))
        return 0;
    SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), components.Owner(SCompactPoolHandle(region->EventData())).actor));
    RAD_ASSERT(net.HasUser(userid));
    CLocalComponentHandle<CR14NetPhysicsCS> hnetph(physicscs->GameSpaceMT(), physicscs->ComponentOwner(hphys), kEmptySymbol);
    RAD_ASSERT(hnetph.Valid());
    CR14NetPhysicsCS::MT *netphcs = hnetph.ComponentSystem<CR14NetPhysicsCS>();
    netphcs->DeferredSetOwnerLocal(hnetph.Component(), userid);
    if (!kR14EnableServerStealResolve) {
        SR14NetTouchOwnershipTransferReq req;
        req.gamespace = nettouchcs->GameSpaceMT()->LevelName();
        req.ownerid = userid;
        req.hcomp = hnettouch.Component();
        net.Broadcast(req, net.Server(), CBroadcaster::kReliable);
    } else {
        nettouchcs->DeferredTransferOwnershipRequest(hnettouch.Component(), userid);
    }
    CLocalComponentHandle<CTransformCS> hxf(gamespace, net.UserActor(ownerid).actor, kEmptySymbol);
    RAD_ASSERT(hxf.Valid());
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    C3Vector ownerpos = xfcs->ComputeLocalToWorldTransfQ(hxf.Component()).T();
    C3Vector dir = (ownerpos - caughtbody->PosImmediate()).Normalized();
    passvel = dir * kBotPassSpeed;
    passbody = caughtbody;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetBotCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    const SR14NetBotCI &ci = components.Get(hcomp);
    CPhZone &zone = *CGlobal<CEngine>::Instance()->RootNode3D()->Zone().ResolveZone();
    zone.RegionEvent(ci.catchregion).SetLocallyActive(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetBotCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    const SR14NetBotCI &ci = components.Get(hcomp);
    CPhZone &zone = *CGlobal<CEngine>::Instance()->RootNode3D()->Zone().ResolveZone();
    CPhRegionEvent &catchregion = zone.RegionEvent(ci.catchregion);
    catchregion.ForceExitEvents();
    catchregion.SetLocallyActive(0);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetBotCS::Initialize() {
    int error = CComponentSystem::Initialize();
    if (error)
        return error;
    xf = static_cast<CTransformCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("ncaTransform")));
    if (!xf)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netbotcs.cpp", 184, RAD_SYM("RAD:DATA ERROR"), "R14NetBot requires Transform");
    body = static_cast<CR14BodyCS::MT *>(GameSpaceMT()->FindComponentSystem(RAD_SYM("R14Body")));
    if (!body)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netbotcs.cpp", 188, RAD_SYM("RAD:DATA ERROR"), "R14NetBot requires R14Body");
    error = InitializeComponentsFromData(datatable, components, &CR14NetBotCS::InitNetBotCI, 0);
    if (error)
        return error;
    passvel = C3Vector::zero;
    passbody = nullptr;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetBotCS::RemoveReferences() {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14NetBotCI &ci = components.entries[i];
        CPhSystem::CurrentSystem().EventDB().UnregisterListeners(this);
        ci.catchregionnode->LinkToParent(nullptr);
    }
    return CComponentSystem::RemoveReferences();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetBotCS::Shutdown() {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14NetBotCI &ci = components.entries[i];
        RAD_DELETE_IN_(*mspace, ci.catchregionnode);
        ci.catchregionnode = nullptr;
        CPhZone &zone = *CGlobal<CEngine>::Instance()->RootNode3D()->Zone().ResolveZone();
        zone.DeleteRegionEvent(ci.catchregion);
        ci.catchregion = CPhId();
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetBotCS::UpdateBody() {
    if (passbody) {
        passbody->OffsetVelocity(passvel - passbody->Velocity(), 0);
        passbody = nullptr;
    }
    updatedt = GameSpaceMT()->Clock()->timedelta;
    updateidt = GameSpaceMT()->Clock()->realtimedeltaus;
    TaskedUpdate(&CR14NetBotCS::UpdateBotBody, components.numenabled, 1, "CR14NetBotCS");
}
}
}

#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetBotCS::UpdateBotBody(unsigned int start, unsigned int end) {
    for (unsigned int i = start; i < end; ++i) {
        SR14NetBotCI &ci = components.entries[i];
        CTransfQ playertrans = xf->ComputeLocalToWorldTransfQ(ci.hxf);
        CTransfQ lhandtrans = playertrans;
        CTransfQ rhandtrans = playertrans;
        CTransfQS vrtrans(playertrans.T(), CQuaternion::identity, C3Vector(1.0f));
        body->GetST()->UpdateBodyFacing(ci.hbody, playertrans.R() * vrtrans.R().Inverse(), CTransfQS(playertrans), CTransfQS(lhandtrans), CTransfQS(rhandtrans), updatedt);
        body->GetST()->UpdateAnimation(ci.hbody, 0, updatedt, updateidt);
        body->GetST()->UpdateGamepadArmIK(ci.hbody, 0, 0, lhandtrans.T(), rhandtrans.T());
    }
}
}}
