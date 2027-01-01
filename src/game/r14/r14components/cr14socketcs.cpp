#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/os/thread/csysthread.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14game/cr14game.h"
#include <float.h>

#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { namespace NRadGame {
struct SInitSocketCI {
public:
    ::NRadEngine::NRadGame::CR14PowerCS * powercs;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitSocketCI) == 8, "sizeof NRadEngine::NRadGame::SInitSocketCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSocketCI, powercs) == 0, "offsetof NRadEngine::NRadGame::SInitSocketCI::powercs");
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/script/cscriptinstance.h"

namespace NRadEngine {
namespace NRadGame {
SR14SocketCI::SR14SocketCI()
    : cd(0), linkstate(0)
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
int SR14SocketCI::SaveLoad(CGameSaveStream &s, CComponentSystem &compsys, SCompactPoolHandle hcomp)
{
    if (s.Version() == 0) {
        s.Copy(loadflags);
        unsigned short oldtransformindex;
        s.Copy(oldtransformindex);
        unsigned short oldprevtransformindex;
        s.Copy(oldprevtransformindex);
        CR14SocketCS &socketcs = static_cast<CR14SocketCS &>(compsys);
        if (socketcs.Linked(hcomp)) {
            socketcs.ClearLinkState(hcomp, CR14SocketPlugCS::eLinkedByLoad);
            CR14SocketPlugCS::GlobalSocketReadyForRelink(hself);
        }
    } else {
        s.Copy(flags);
        CncaGame &game = *compsys.GameSpaceMT()->GetST()->Game();
        hsocketplug.SaveLoad(s, game);
        hprevioussocketplug.SaveLoad(s, game);
        hplugconstraint.SaveLoad(s, game);
        s.Copy(transformindex);
        s.Copy(prevtransformindex);
        s.Copy(owningpluguid);
        s.Copy(linkreason);
        s.Copy(linkstate);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketCS::InitSocketCI(SR14SocketCI &ci, const SR14SocketCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitSocketCI &init = *static_cast<SInitSocketCI *>(context);
    SActor owner(cd.lookup.actorid);
    ci.cd = const_cast<SR14SocketCD::SProperties *>(&cd);
    ci.dataidx = dataidx;
    ci.owningpluguid = (unsigned __int64)-1;
    ci.linkreason = CR14SocketPlugCS::eLinkedByNone;
    ci.transformindex = 0xffff;
    ci.SetLinkingEnabled(cd.CanLink());
    ci.SetUnlinkingEnabled(cd.CanUnlink());
    ci.hself.Set(GetMT(), comphandle);
    ci.hphysics.Find(gamespace, compid.actor, kEmptySymbol);
    if (cd.UsePhysics())
        ci.hpooledrigidconstraint.Find(gamespace, compid.actor, cd.lookup.name);
    CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
    SR14SocketCI::SR14SocketRTTransform &primary = PrimaryTransform(ci.dataidx);
    transforms.Reserve(cd.transforms.Used());
    transforms.SetExpansion(0);
    for (unsigned __int64 i = 0, used = cd.transforms.Used(); i < used; ++i) {
        transforms.Grow();
        CreateRTTransform(comphandle, i, compid);
    }
    if (cd.primarytransform.type == 4)
        primary = transforms[0];
    else
        CreateRTTransform(comphandle, (unsigned __int64)-1, compid);
    ci.linearconstraintdir.Find(gamespace, cd.linearconstraintdir.actor.NodeID(), cd.linearconstraintdir.component);
    if (cd.targetcomponent != kEmptySymbol) {
        SActor poweractor = owner;
        if (cd.targetactor.NodeID() != kEmptySymbol)
            gamespace->LocalActor(cd.targetactor.NodeID(), poweractor);
        if (!poweractor.Valid())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't find power target actor '%s' specified in '%s'", cd.targetactor.NodeID().String(), gamespace->ActorDisplayName(cd.lookup.actorid)); } while (0);
        if (init.powercs != nullptr)
            ci.hpower.Set(init.powercs->GetMT(), init.powercs->Component(poweractor, cd.targetcomponent));
        if (ci.hpower == CComponentHandle<CR14PowerCS>())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't find power component '%s' on actor '%s' specified by '%s'", cd.targetcomponent.String(), gamespace->ActorDisplayName(poweractor), gamespace->ActorDisplayName(cd.lookup.actorid)); } while (0);
    }
    SActor eventactor(cd.lookup.actorid);
    SComponentEvent event;
    event.name = kEmptySymbol;
    event.actor = gamespace->ActorName(eventactor);
    event.nodeid = gamespace->ActorNodeID(eventactor);
    event.component = cd.lookup.name != kEmptySymbol ? cd.lookup.name : Identity_();
    for (unsigned int i = 0; i < 8; ++i)
        ci.rtevents[i] = event;
    ci.rtevents[6].name = cd.cansyncevent;
    ci.rtevents[7].name = cd.cannotsyncevent;
    ci.rtevents[4].name = cd.canlinkevent;
    ci.rtevents[5].name = cd.cannotlinkevent;
    ci.rtevents[0].name = cd.linkevent;
    ci.rtevents[2].name = cd.unlinkevent;
    ci.rtevents[1].name = cd.linkbyplayerevent;
    ci.rtevents[3].name = cd.unlinkbyplayerevent;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketCS::SaveLoadInternal(CGameSaveStream &s)
{
    if (s.Loading()) {
        savefileloaded = 1;
        loadfileversion = s.Version();
    }
    return SaveLoadComponentInstances(s, components);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SocketCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::CreateRTTransform(const SCompactPoolHandle hpool, unsigned __int64 index, SComponentID compid)
{
    SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
    SR14SocketCI::SR14SocketRTTransform &primarytransform = PrimaryTransform(ci.dataidx);
    unsigned int primary = index == 0xffffffffffffffffULL;
    const SR14SocketTransform &tf = primary ? cd.primarytransform : cd.transforms[index];
    SR14SocketCI::SR14SocketRTTransform &rtt = primary ? primarytransform : transforms[index];
    rtt.refpointidx = 0xffffffffffffffffULL;
    rtt.jointidx = 0xffffffff;
    rtt.type = tf.type;
    switch (tf.type) {
    case 0:
        rtt.htransform.Find(gamespace, tf.transform.actor.NodeID(), tf.transform.component);
        if (!rtt.htransform.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' couldn't find transform '%s' / '%s'", ActorDisplayName(hpool), cd.lookup.name.String(),
                                    tf.transform.actor.NodeID().String(), tf.transform.component.String());
            } while (0);
            return;
        }
        break;
    case 1:
        rtt.hmodel.Find(gamespace, compid.actor, tf.attachmodelname);
        if (rtt.hmodel.Valid()) {
            CModelCS::MT *modelcs = rtt.hmodel.ComponentSystem<CModelCS>();
            if (tf.attachrefpointname != kEmptySymbol) {
                rtt.refpointidx = modelcs->RefPointIndex(rtt.hmodel.Component(), tf.attachrefpointname);
                if (rtt.refpointidx == 0xffffffffffffffffULL) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' couldn't find specified ref point '%s'", ActorDisplayName(hpool), cd.lookup.name.String(),
                                            tf.attachrefpointname.String());
                    } while (0);
                    return;
                }
            }
            if (tf.attachjointname != kEmptySymbol) {
                rtt.jointidx = modelcs->JointIndex(rtt.hmodel.Component(), tf.attachjointname);
                if (rtt.jointidx == 0xffffffff) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' couldn't find specified joint '%s'", ActorDisplayName(hpool), cd.lookup.name.String(),
                                            tf.attachjointname.String());
                    } while (0);
                    return;
                }
            }
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' couldn't find specified attach model '%s'", ActorDisplayName(hpool), cd.lookup.name.String(),
                                    tf.attachmodelname.String());
            } while (0);
        }
        break;
    case 2:
        rtt.linktransf = tf.legacytransform;
        rtt.linktransf.SetS(1.0f);
        break;
    default:
        if (!primary) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid transform type '%u' on '%s' / '%s', index '%llu'", tf.type, ActorDisplayName(hpool), cd.lookup.name.String(),
                                    index);
            } while (0);
        }
        break;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SocketCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitSocketCI compinit;
        compinit.powercs = gamespace->GetST()->FindComponentSystem<CR14PowerCS>();
        unsigned __int64 used = datatable->Used();
        ciprimarytransforms.Reserve(used);
        ciprimarytransforms.SetExpansion(0);
        ciprimarytransforms.GrowAll();
        citransforms.Reserve(used);
        citransforms.SetExpansion(0);
        citransforms.GrowAll();
        erval = InitializeComponentsFromData(datatable, components, &CR14SocketCS::InitSocketCI, &compinit);
    }
    return erval;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SocketCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::OnEnabledBeforeComponents()
{
    const unsigned short iused = components.numenabled;
    for (unsigned short i = 0; i < iused; ++i) {
        SR14SocketCI &ci = components.entries[i];
        const SComponentID owner = components.owners[i];
        ci.hmysocketplug.Find(gamespace, owner.actor, kEmptySymbol);
        if (ci.PreviouslyLinked() && !ci.hsocketplug.Valid() && ci.hprevioussocketplug.Valid() && ci.hprevioussocketplug.GamespaceMT()->Enabled()) {
            ci.transformindex = ci.prevtransformindex;
            ci.hprevioussocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredLink(ci.hprevioussocketplug.Component(), ci.hself, CR14SocketPlugCS::eLinkedByEnable);
            ci.hprevioussocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredStartLink(ci.hprevioussocketplug.Component());
            ci.hprevioussocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredCompleteLink(ci.hprevioussocketplug.Component());
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::OnDisabledBeforeComponents()
{
    const unsigned short iused = components.numenabled;
    for (unsigned short i = 0; i < iused; ++i) {
        SR14SocketCI &ci = components.entries[i];
        if (ci.hsocketplug.Valid() && ci.hsocketplug.GamespaceMT() != gamespace) {
            ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredCompleteUnlink(ci.hsocketplug.Component(), CR14SocketPlugCS::eLinkedByEnable);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SocketCS::PrepareForLoad() {
    savefileloaded = 0;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SocketCS::SyncToLinearConstraint(SCompactPoolHandle hpool) const {
    RAD_ASSERT(IsComponentValid(hpool));
    return (*datatable)[components.Get(hpool).dataidx].SyncToLinearConstraint();
}
}}

namespace NRadEngine {
extern const float kSocketStateChangeBufferDist;
extern const unsigned __int64 kEnableSocketDistOverrides;
extern const float kSocketDistOverrideX;
extern const float kSocketDistOverrideY;
extern const float kSocketDistOverrideZ;
extern const float kSocketSyncDistOverrideZ;
namespace NRadGame {
unsigned int CR14SocketCS::MeetsRequirements(SCompactPoolHandle hpool, SR14SocketQuery &query) const
{
    if (query.requirements == SR14SocketQuery::eNoRequirements) {
        return 1;
    }
    unsigned int syncing = query.requirements == SR14SocketQuery::eSyncRequirements || query.requirements == SR14SocketQuery::eUnsyncRequirements;
    unsigned int undoing = query.requirements == SR14SocketQuery::eUnsyncRequirements || query.requirements == SR14SocketQuery::eUnlinkRequirements;
    float buffer = undoing ? kSocketStateChangeBufferDist : 0.0f;
    RAD_ASSERT(IsComponentValid(hpool));
    const SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
    RAD_ASSERT(query.tfindex == 0xffff || query.tfindex < transforms.Used());
    unsigned short i = query.tfindex == 0xffff ? 0 : query.tfindex;
    unsigned short end = query.tfindex == 0xffff ? (unsigned short)transforms.Used() : query.tfindex + 1;
    float linkmaxdistancex = cd.linkmaxdistancex;
    float linkmaxdistancey = cd.linkmaxdistancey;
    float linkmaxdistancez = cd.linkmaxdistancez;
    if (syncing) {
        linkmaxdistancez = CMath::Max(cd.syncmaxdistancez, cd.linkmaxdistancez);
    }
    if (kEnableSocketDistOverrides) {
        linkmaxdistancex = kSocketDistOverrideX;
        linkmaxdistancey = kSocketDistOverrideY;
        linkmaxdistancez = kSocketDistOverrideZ;
        if (syncing) {
            linkmaxdistancez = kSocketSyncDistOverrideZ;
        }
    }
    CTransfQ maintransform = WorldLinkTransform(hpool, 0xffff);
    CQuaternion linearconstraintdir;
    if (!LinearConstraintDirection(hpool, linearconstraintdir)) {
        linearconstraintdir = maintransform.R();
    }
    C3Vector toobj = query.plugworldtf.T() - maintransform.T();
    unsigned int touchcontrols = CGlobal<CR14Game>(0)->UseTouchControls();
    float maxx = touchcontrols ? linkmaxdistancex : linkmaxdistancex * 3.0f;
    float maxy = touchcontrols ? linkmaxdistancey : linkmaxdistancey * 3.0f;
    float maxz = touchcontrols ? linkmaxdistancez : linkmaxdistancez * 3.0f;
    float zdot = toobj.Dot(linearconstraintdir.LeftMultUnitZ());
    if (CMath::Abs(zdot) > maxz + buffer) {
        return 0;
    }
    float xdot = toobj.Dot(linearconstraintdir.LeftMultUnitX());
    if (CMath::Abs(xdot) > maxx + buffer) {
        return 0;
    }
    float ydot = toobj.Dot(linearconstraintdir.LeftMultUnitY());
    if (CMath::Abs(ydot) > maxy + buffer) {
        return 0;
    }
    if (!touchcontrols) {
        return 1;
    }
    for (; i < end; ++i) {
        CTransfQ sockettransf = WorldLinkTransform(hpool, i);
        CQuaternion rotdiff = sockettransf.R().Inverse() * query.plugworldtf.R();
        C3Vector eulers(true);
        rotdiff.ToEulerAngles(eulers.x, eulers.y, eulers.z);
        eulers.Abs();
        C3Vector plugrange = cd.transforms[i].angleranges;
        if (eulers.x <= plugrange.x && eulers.y <= plugrange.y && eulers.z <= plugrange.z) {
            return 1;
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CQuaternion CR14SocketCS::ClampedAngles(SCompactPoolHandle hpool, const CTransfQ &worldtf, unsigned short index, float pct) const
{
    const SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    RAD_ASSERT(index < Transforms(ci.dataidx).Used());
    C3Vector socketeulers(true);
    C3Vector diffeulers(true);
    CTransfQ socketworldtf = WorldLinkTransform(hpool, index);
    socketworldtf.R().ToEulerAngles(socketeulers.x, socketeulers.y, socketeulers.z);
    CQuaternion rotdiff = socketworldtf.R().Inverse() * worldtf.R();
    rotdiff.ToEulerAngles(diffeulers.x, diffeulers.y, diffeulers.z);
    C3Vector signs(diffeulers.x < 0.0f ? -1.0f : 1.0f, diffeulers.y < 0.0f ? -1.0f : 1.0f, diffeulers.z < 0.0f ? -1.0f : 1.0f);
    C3Vector plugrange = cd.transforms[index].angleranges;
    diffeulers = C3Vector::Min(diffeulers * signs, plugrange * pct) * signs;
    CQuaternion result(true);
    result.FromEulerAngles(diffeulers.x, diffeulers.y, diffeulers.z);
    return socketworldtf.R() * result;
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketCS::ClosestOpenSocket(SR14SocketQuery &query) const
{
    CComponentHandle<CR14SocketCS> hcomp;
    unsigned short finalsocketindex = query.tfindex;
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SCompactPoolHandle hsocket = components.HandleFromCompactIndex(i);
        SComponentID compid = components.Owner(hsocket);
        if (compid.actor == query.actor) {
            continue;
        }
        const SR14SocketCI &ci = components.entries[i];
        const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
        unsigned int usecategory = query.category != kEmptySymbol || cd.category != kEmptySymbol;
        unsigned int categorymatch = usecategory && query.category == cd.category;
        unsigned int maskmatch = !usecategory && (cd.mask & query.mask);
        if (!(categorymatch || maskmatch) || Linked(hsocket) || (query.requirements < SR14SocketQuery::eInitialLinkRequirements && !LinkingEnabled(hsocket))) {
            continue;
        }
        for (unsigned short j = 0, jused = transforms.Used(); j < jused; ++j) {
            query.tfindex = j;
            if (!MeetsRequirements(hsocket, query)) {
                continue;
            }
            CTransfQ socketworldtf = WorldLinkTransform(hsocket, j);
            float distsqd = (socketworldtf.T() - query.plugworldtf.T()).SquaredMag();
            if (distsqd < query.distsqd) {
                finalsocketindex = j;
                query.sockettype = cd.transforms[j].type;
                query.distsqd = distsqd;
                query.hsocket = ci.hself;
            }
        }
    }
    query.tfindex = finalsocketindex;
    return query.hsocket.Valid();
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketCS::ClosestGlobalOpenSocket(SR14SocketQuery &query)
{
    query.tfindex = 0xffff;
    query.sockettype = 0xffffffff;
    query.distsqd = FLT_MAX;
    query.hsocket.Invalidate();
    RAD_ASSERT(query.gamespace);
    CMemParmsT<unsigned __int64> mparms(query.gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14SocketCS::MT *> scs(mparms);
    query.gamespace->GlobalFindComponentSystemMT<CR14SocketCS>(&scs);
    for (unsigned __int64 i = 0, numcs = scs.Used(); i < numcs; ++i) {
        scs[i]->ClosestOpenSocket(query);
    }
    return query.hsocket.Valid();
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14SocketCS::WorldLinkTransform(SCompactPoolHandle hpool, unsigned short index) const
{
    const SR14SocketCI &ci = components.Get(hpool);
    CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
    SR14SocketCI::SR14SocketRTTransform &primarytransform = PrimaryTransform(ci.dataidx);
    RAD_ASSERT(index == 0xffff || index < transforms.Used());
    SR14SocketCI::SR14SocketRTTransform &rtt = index == 0xffff ? primarytransform : transforms[index];
    switch (rtt.type) {
    case 0: {
        CTransformCS::MT *transformcs = rtt.htransform.ComponentSystem<CTransformCS>();
        SCompactPoolHandle htransform = rtt.htransform.Component();
        if (transformcs != 0) {
            return transformcs->ComputeLocalToWorldTransfQ(htransform);
        }
    }
    case 1:
        if (rtt.jointidx != 0xffffffff) {
            return rtt.hmodel.ComponentSystem<CModelCS>()->ComputeJointToWorldTransfQ(rtt.hmodel.Component(), rtt.jointidx);
        } else if (rtt.refpointidx != 0xffffffffffffffffULL) {
            return rtt.hmodel.ComponentSystem<CModelCS>()->ComputeRefPointToWorldTransfQ(rtt.hmodel.Component(), rtt.refpointidx);
        }
    case 2: {
        CTransfQ leveltoworld;
        gamespace->ComputeLevelToWorld(leveltoworld);
        CTransfQ linktransf = rtt.linktransf;
        linktransf.Append(leveltoworld);
        return linktransf;
    }
    default:
        RAD_ASSERT(0);
    }
    return CTransfQ();
}
}
}

namespace NRadEngine {
namespace NRadGame {
CTransfQ CR14SocketCS::LocalLinkTransform(SCompactPoolHandle hpool, unsigned short index) const
{
    SR14SocketCI &ci = components.Get(hpool);
    SR14SocketCI::SR14SocketRTTransform &rtt = index == 0xffff ? PrimaryTransform(ci.dataidx) : Transforms(ci.dataidx)[index];
    switch (rtt.type) {
    case 0:
        return CTransfQ();
    case 1:
        if (rtt.refpointidx != 0xffffffffffffffffULL) {
            const CTransformData *refpt = rtt.hmodel.compsys->RefPoint(rtt.hmodel.comp, rtt.refpointidx);
            return refpt->trans;
        }
        if (rtt.jointidx != 0xffffffff) {
            return CTransfQ();
        }
    case 2:
        return rtt.linktransf;
    }
    return CTransfQ();
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketCS::LinkedWithPhysics(SCompactPoolHandle hpool) const
{
    const SR14SocketCI &ci = components.Get(hpool);
    return ci.hplugconstraint.Valid();
}
}
}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14RigidAttachConstraintCS> CR14SocketCS::ActiveLinkPhysicsConstraint(SCompactPoolHandle hpool) const { return components.Get(hpool).hplugconstraint; }
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CPhysicsCS> CR14SocketCS::Physics(SCompactPoolHandle hpool) const { return components.Get(hpool).hphysics; }
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14SocketCS::Reserve(SCompactPoolHandle hpool, unsigned __int64 pluguid)
{
    SR14SocketCI &ci = components.Get(hpool);
    unsigned int result = CSysThread::AtomicUpdateVariable64((volatile __int64 *)&ci.owningpluguid, 0xffffffffffffffffULL, pluguid);
    if (result) {
        ci.SetReservedForLink(1);
        ci.linkstate = 0;
    }
    return result;
}
void CR14SocketCS::Release(SCompactPoolHandle hpool, unsigned __int64 pluguid)
{
    SR14SocketCI &ci = components.Get(hpool);
    unsigned int result = CSysThread::AtomicUpdateVariable64((volatile __int64 *)&ci.owningpluguid, pluguid, 0xffffffffffffffffULL);
    RAD_ASSERT(result);
    ci.linkstate = 1;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::StartLink(SCompactPoolHandle hpool, CComponentHandle<CR14SocketPlugCS> hplug, unsigned short index, CR14SocketPlugCS::ER14LinkReason reason)
{
    SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (!hplug.Valid()) {
        RAD_ASSERT(0);
        ci.linkstate = 1;
        return;
    }
    if (Enabled(hpool) && ci.hmysocketplug.Valid()) {
        ci.hmysocketplug.ComponentSystem<CR14SocketPlugCS>()->GetST()->QueueEnableCustomDuringUpdate(ci.hmysocketplug.Component(), 0);
    }
    ci.linkreason = reason;
    ci.hsocketplug = hplug;
    ci.transformindex = index == 0xffff ? 0 : index;
    CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
    if (!ci.hsocketplug.Valid()) {
        RAD_ASSERT(0);
        ci.linkstate = 1;
        return;
    }
    CR14SocketPlugCS::MT *socketplugcs = ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>();
    SCompactPoolHandle socketplugcomp = ci.hsocketplug.Component();
    unsigned int usephysics = 0;
    if (socketplugcs->UsePhysics(socketplugcomp)) {
        usephysics = 1;
        ci.hplugconstraint = socketplugcs->PhysicsConstraint(socketplugcomp);
        if (!ci.hplugconstraint.Valid()) {
            RAD_ASSERT(0);
            ci.linkstate = 1;
            return;
        }
    } else if (cd.UsePhysics()) {
        usephysics = 1;
        CComponentHandle<CPhysicsCS> hphysics;
        hphysics.Find(ci.hsocketplug, kEmptySymbol);
        if (!hphysics.Valid()) {
            RAD_ASSERT(0);
            ci.linkstate = 1;
            return;
        }
        ci.hplugconstraint = ci.hpooledrigidconstraint;
        ci.hplugconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->GetST()->ReinitializeToPhysics(ci.hplugconstraint.Component(), hphysics);
    }
    CComponentHandle<CTransformCS> plugtransform;
    plugtransform.Find(ci.hsocketplug, kEmptySymbol);
    if (!plugtransform.Valid()) {
        RAD_ASSERT(0);
        ci.linkstate = 1;
        return;
    }
    CComponentHandle<CPhysicsCS> plugphysics;
    plugphysics.Find(ci.hsocketplug, kEmptySymbol);
    if (!plugphysics.Valid()) {
        RAD_ASSERT(0);
        ci.linkstate = 1;
        return;
    }
    SR14SocketCI::SR14SocketRTTransform &rtt = transforms[ci.transformindex];
    switch (rtt.type) {
    case 0:
        if (!ci.hplugconstraint.Valid()) {
            if (rtt.htransform.Valid() && plugtransform.Valid()) {
                plugtransform.ComponentSystem<CTransformCS>()->GetST()->AttachToTransform(plugtransform.Component(), rtt.htransform, eAttachOffsetAuto, CTransfQ::identity, usephysics);
            }
        } else if (ci.hphysics.Valid() && rtt.htransform.Valid()) {
            ci.hplugconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->GetST()->AttachToParent(ci.hplugconstraint.Component(), rtt.htransform,
                                                                                             CComponentHandle<CPhysicsCS>(ci.hphysics));
        }
        break;
    case 1:
        if (rtt.hmodel.Valid()) {
            CModelCS::MT *modelcs = rtt.hmodel.ComponentSystem<CModelCS>();
            SCompactPoolHandle hmodel = rtt.hmodel.Component();
            CTransformCS::MT *transformcs = plugtransform.ComponentSystem<CTransformCS>();
            SCompactPoolHandle htransform = plugtransform.Component();
            CPhysicsNode *plugnode = transformcs->GetST()->Node(plugtransform.Component());
            CPhysicsCS::MT *physicscs = plugphysics.ComponentSystem<CPhysicsCS>();
            CTransfQ plugworldtf = transformcs->ComputeLocalToWorldTransfQ(htransform);
            if (rtt.refpointidx != 0xffffffffffffffffULL) {
                CTransfQ offset = modelcs->ComputeRefPointToWorldTransfQ(hmodel, ciprimarytransforms[ci.dataidx].refpointidx);
                offset.Invert();
                offset.Prepend(plugworldtf);
                modelcs->GetST()->AttachToRefPoint(plugnode, hmodel, rtt.refpointidx, 0);
                transformcs->GetST()->SetLocalRotation(htransform, offset.R());
            } else if (rtt.jointidx != 0xffffffff) {
                CTransfQ offset = modelcs->ComputeJointToWorldTransfQ(hmodel, ciprimarytransforms[ci.dataidx].jointidx);
                offset.Invert();
                CQuaternion localrot = offset.R() * plugworldtf.R();
                CTransfQ localtf(C3Vector::zero, localrot);
                modelcs->GetST()->AttachToJoint(plugnode, hmodel, rtt.jointidx);
                physicscs->GetST()->WarpAllPhysics(plugphysics.Component(), localtf, 0);
            }
        }
        break;
    }
    if (plugphysics.Valid() && ci.hphysics.Valid()) {
        CPhTarget plugbody = plugphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(plugphysics.Component());
        CPhTarget socketbody = ci.hphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.hphysics.Component());
        if (plugbody.HasTarget() && socketbody.HasTarget()) {
            CPhZone *zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
            RAD_ASSERT(zone != nullptr);
            if (zone != nullptr) {
                zone->AddExclusionRecord(plugbody, socketbody);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::CompleteLink(SCompactPoolHandle hpool)
{
    SR14SocketCI &ci = components.Get(hpool);
    ci.SetReservedForLink(0);
    ci.SetLinked(1);
    if (ci.hsocketplug.Valid()) {
        if (ci.linkreason != CR14SocketPlugCS::eLinkedByLoad) {
            CR14SocketPlugCS::MT *socketplugcs = ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>();
            SCompactPoolHandle socketplugcomp = ci.hsocketplug.Component();
            CComponentHandle<CR14PowerCS> hpowersource = socketplugcs->PowerComponent(socketplugcomp);
            if (hpowersource.Valid() && ci.hpower.Valid()) {
                CR14PowerCS::Link(hpowersource, ci.hpower, SR14PowerCD::ePowerTargetA, 1);
            }
            if (ci.linkreason == CR14SocketPlugCS::eLinkedByPlayer) {
                SendEvent(hpool, 1);
                EmitOnLinkedByPlayer(hpool);
            }
            SendEvent(hpool, 0);
            EmitOnLinked(hpool);
            ci.linkstate = 1;
        }
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' tried CompleteLink() but the plug was not valid.", ActorDisplayName(hpool), ComponentDisplayName(hpool));
        } while (0);
        ci.SetLinked(0);
        ci.linkstate = 1;
    }
    if (ci.linkreason == CR14SocketPlugCS::eLinkedByLoad && loadfileversion == 0) {
        ci.flags = ci.loadflags;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::Unlink(SCompactPoolHandle hpool, CR14SocketPlugCS::ER14LinkReason reason)
{
    SR14SocketCI &ci = components.Get(hpool);
    if (!ci.hsocketplug.Valid()) {
        RAD_ASSERT(0);
        ci.linkstate = 1;
        return;
    }
    ci.linkstate = 0;
    ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>()->GetST()->Unlink(ci.hsocketplug.Component(), reason);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::ClearLinkState(SCompactPoolHandle hpool, CR14SocketPlugCS::ER14LinkReason reason)
{
    SR14SocketCI &ci = components.Get(hpool);
    if (ci.hmysocketplug.Valid()) {
        ci.hmysocketplug.ComponentSystem<CR14SocketPlugCS>()->QueueEnableCustomDuringUpdate(ci.hmysocketplug.Component(), 1);
    }
    if (!ci.hsocketplug.Valid()) {
        RAD_ASSERT(0);
        return;
    }
    ci.SetLinked(0);
    CR14SocketPlugCS::MT *socketplugcs = ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>();
    SCompactPoolHandle socketplugcomp = ci.hsocketplug.Component();
    DetachPlug(hpool, ci.hsocketplug);
    if (reason != CR14SocketPlugCS::eLinkedByLoad) {
        CComponentHandle<CR14PowerCS> hpowersource = socketplugcs->PowerComponent(socketplugcomp);
        if (hpowersource.Valid() && ci.hpower.Valid()) {
            CR14PowerCS::Unlink(hpowersource, ci.hpower, SR14PowerCD::ePowerTargetA, 1);
        }
    }
    if (reason == CR14SocketPlugCS::eLinkedByEnable) {
        ci.SetPreviouslyLinked(1);
        ci.hprevioussocketplug = ci.hsocketplug;
        ci.prevtransformindex = ci.transformindex;
    }
    ci.hsocketplug.Invalidate();
    ci.transformindex = 0xffff;
    ci.linkreason = reason;
    if (ci.linkreason == CR14SocketPlugCS::eLinkedByPlayer) {
        SendEvent(hpool, 3);
        EmitOnUnlinkedByPlayer(hpool);
    }
    if (ci.linkreason != CR14SocketPlugCS::eLinkedByLoad) {
        SendEvent(hpool, 2);
        EmitOnUnlinked(hpool);
    }
    Release(hpool, ci.owningpluguid);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SocketCS::EnableLinking(SCompactPoolHandle h, unsigned int on) {
    components.Get(h).SetLinkingEnabled(on);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::EnableUnlinking(SCompactPoolHandle hpool, unsigned int enable)
{
    SR14SocketCI &ci = components.Get(hpool);
    ci.SetUnlinkingEnabled(enable);
    if (ci.hsocketplug.Valid()) {
        ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredEnableGrabWhenLocked(ci.hsocketplug.Component(), enable);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::SendEvent(SCompactPoolHandle hpool, unsigned short type)
{
    SR14SocketCI &ci = components.Get(hpool);
    const SComponentEvent &event = ci.rtevents[type];
    if (!gamespace->Initializing() && event.name != kEmptySymbol) {
        gamespace->SendComponentEvent(event);
    }
    switch (type) {
    case 0:
        EmitOnLinked(hpool);
        EmitOnLinkChanged(hpool);
        break;
    case 1:
        EmitOnLinkedByPlayer(hpool);
        EmitOnLinkChanged(hpool);
        break;
    case 2:
        EmitOnUnlinked(hpool);
        EmitOnLinkChanged(hpool);
        break;
    case 3:
        EmitOnUnlinkedByPlayer(hpool);
        EmitOnLinkChanged(hpool);
        break;
    case 4:
        EmitCanLink(hpool);
        break;
    case 5:
        EmitCannotLink(hpool);
        break;
    case 6:
        EmitCanSync(hpool);
        break;
    case 7:
        EmitCannotSync(hpool);
        break;
    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown event type '%u' in CR14SocketCS::SendEvent", type); } while (0);
        break;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::SetSocketedPlugVisible(SCompactPoolHandle hpool, unsigned int visible)
{
    SR14SocketCI &ci = components.Get(hpool);
    if (ci.hsocketplug.Valid()) {
        CComponentHandle<CModelCS> plugmodel;
        plugmodel.Find(ci.hsocketplug, kEmptySymbol);
        if (plugmodel.Valid()) {
            plugmodel.ComponentSystem<CModelCS>()->DeferredSetVisible(plugmodel.Component(), visible);
        }
        CComponentHandle<CPhysicsCS> plugphysics;
        plugphysics.Find(ci.hsocketplug, kEmptySymbol);
        if (plugphysics.Valid()) {
            plugphysics.ComponentSystem<CPhysicsCS>()->DeferredEnableCollision(plugphysics.Component(), CPhysicsCS::SEnableCollisionOpts(visible), kEmptySymbol);
            plugphysics.ComponentSystem<CPhysicsCS>()->DeferredEnableIntegration(plugphysics.Component(), visible);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::ReinitPhysics(SCompactPoolHandle hpool, const CComponentHandle<CR14SocketPlugCS> &hplug)
{
    SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    RAD_ASSERT(hplug.Valid());
    ci.hsocketplug = hplug;
    CR14SocketPlugCS::MT *socketplugcs = ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>();
    SCompactPoolHandle socketplugcomp = ci.hsocketplug.Component();
    unsigned int usephysics = 0;
    if (socketplugcs->UsePhysics(socketplugcomp)) {
        usephysics = 1;
        ci.hplugconstraint = socketplugcs->PhysicsConstraint(socketplugcomp);
        if (!ci.hplugconstraint.Valid()) {
            RAD_ASSERT(0);
            ci.linkstate = 1;
            return;
        }
    } else if (cd.UsePhysics()) {
        usephysics = 1;
        CComponentHandle<CPhysicsCS> plugphysics;
        plugphysics.Find(ci.hsocketplug, kEmptySymbol);
        if (!plugphysics.Valid()) {
            RAD_ASSERT(0);
            ci.linkstate = 1;
            return;
        }
        ci.hplugconstraint = ci.hpooledrigidconstraint;
        ci.hplugconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->GetST()->ReinitializeToPhysics(ci.hplugconstraint.Component(), plugphysics);
    }
    if (ci.transformindex != 0xffff) {
        SR14SocketCI::SR14SocketRTTransform &rtt = Transforms(ci.dataidx)[ci.transformindex];
        if (rtt.type == 0) {
            if (ci.hplugconstraint.Valid() && ci.hphysics.Valid() && rtt.htransform.Valid()) {
                ci.hplugconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->GetST()->AttachToParent(ci.hplugconstraint.Component(), rtt.htransform,
                                                                                                 CComponentHandle<CPhysicsCS>(ci.hphysics));
            }
        } else if (rtt.type == 1) {
            CComponentHandle<CTransformCS> plugtransform;
            plugtransform.Find(ci.hsocketplug, kEmptySymbol);
            CModelCS::MT *modelcs = rtt.hmodel.ComponentSystem<CModelCS>();
            SCompactPoolHandle hmodel = rtt.hmodel.Component();
            CTransformCS::MT *transformcs = plugtransform.ComponentSystem<CTransformCS>();
            SCompactPoolHandle htransform = plugtransform.Component();
            CPhysicsNode *plugnode = transformcs->GetST()->Node(plugtransform.Component());
            CTransfQ plugworldtf = transformcs->ComputeLocalToWorldTransfQ(htransform);
            if (rtt.refpointidx != 0xffffffffffffffffULL) {
                CTransfQ offset = modelcs->ComputeRefPointToWorldTransfQ(hmodel, ciprimarytransforms[ci.dataidx].refpointidx);
                offset.Invert();
                offset.Prepend(plugworldtf);
                modelcs->GetST()->AttachToRefPoint(plugnode, hmodel, rtt.refpointidx, 0);
            } else if (rtt.jointidx != 0xffffffff) {
                CTransfQ offset = modelcs->ComputeJointToWorldTransfQ(hmodel, ciprimarytransforms[ci.dataidx].jointidx);
                offset.Invert();
                CQuaternion localrot = offset.R() * plugworldtf.R();
                CTransfQ localtf(C3Vector::zero, localrot);
                modelcs->GetST()->AttachToJoint(plugnode, hmodel, rtt.jointidx);
            }
        }
    }
    CComponentHandle<CPhysicsCS> plugphysics;
    plugphysics.Find(ci.hsocketplug, kEmptySymbol);
    if (plugphysics.Valid() && ci.hphysics.Valid()) {
        CPhTarget plugbody = plugphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(plugphysics.Component());
        CPhTarget socketbody = ci.hphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.hphysics.Component());
        if (plugbody.HasTarget() && socketbody.HasTarget()) {
            CPhZone *zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
            RAD_ASSERT(zone != nullptr);
            if (zone != nullptr) {
                zone->AddExclusionRecord(plugbody, socketbody);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SocketCS::DetachPlug(SCompactPoolHandle hpool, CComponentHandle<CR14SocketPlugCS> &hplug)
{
    SR14SocketCI &ci = components.Get(hpool);
    RAD_ASSERT(ci.transformindex != 0xffff || ci.linkreason == CR14SocketPlugCS::eLinkedByLoad);
    if (ci.transformindex != 0xffff) {
        CTable<SR14SocketCI::SR14SocketRTTransform> &transforms = Transforms(ci.dataidx);
        SR14SocketCI::SR14SocketRTTransform &rtt = transforms[ci.transformindex];
        CR14SocketPlugCS::MT *socketplugcs = hplug.ComponentSystem<CR14SocketPlugCS>();
        SCompactPoolHandle socketplugcomp = hplug.Component();
        CComponentHandle<CTransformCS> plugtransform;
        plugtransform.Find(hplug, kEmptySymbol);
        if (!plugtransform.Valid()) {
            RAD_ASSERT(0);
            return;
        }
        switch (rtt.type) {
        case 0:
            if (!ci.hplugconstraint.Valid()) {
                if (rtt.htransform.Valid() && plugtransform.Valid()) {
                    CTransformCS::MT *transformcs = plugtransform.ComponentSystem<CTransformCS>();
                    SCompactPoolHandle htransform = plugtransform.Component();
                    unsigned int pullsfromphysics = socketplugcs->PullsFromPhysics(socketplugcomp);
                    transformcs->GetST()->DetachFromTransform(htransform, rtt.htransform, pullsfromphysics);
                }
            } else {
                ci.hplugconstraint.ComponentSystem<CR14RigidAttachConstraintCS>()->GetST()->DetachFromParent(ci.hplugconstraint.Component());
                ci.hplugconstraint.Invalidate();
            }
            break;
        case 1:
            if (rtt.hmodel.Valid()) {
                CModelCS::MT *modelcs = rtt.hmodel.ComponentSystem<CModelCS>();
                CTransformCS *transformcs = plugtransform.ComponentSystem<CTransformCS>()->GetST();
                CPhysicsNode *plugnode = transformcs->Node(plugtransform.Component());
                CTransfQ plugworldtf = transformcs->ComputeLocalToWorldTransfQ(plugtransform.Component());
                CTransfQ worldtolevel;
                CncaGameSpace *pluggs = plugtransform.GamespaceMT()->GetST();
                pluggs->ComputeWorldToLevel(worldtolevel);
                plugworldtf.Append(worldtolevel);
                modelcs->GetST()->DetachFromJoint(plugnode, rtt.hmodel.Component());
                transformcs->AttachToRoot(plugtransform.Component());
                plugnode->SetT(plugworldtf.T());
                plugnode->SetQ(plugworldtf.R());
            }
            break;
        case 2:
            break;
        default:
            RAD_ASSERT(0);
            break;
        }
    }
    CComponentHandle<CPhysicsCS> plugphysics;
    plugphysics.Find(ci.hsocketplug, kEmptySymbol);
    if (plugphysics.Valid() && ci.hphysics.Valid()) {
        CPhTarget plugbody = plugphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(plugphysics.Component());
        CPhTarget socketbody = ci.hphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.hphysics.Component());
        if (plugbody.HasTarget() && socketbody.HasTarget()) {
            CPhZone *zone = CGlobal<CEngine>(nullptr)->RootNode3D()->Zone().ResolveZone();
            RAD_ASSERT(zone != nullptr);
            if (zone != nullptr) {
                zone->RemoveExclusionRecord(plugbody, socketbody);
            }
        }
    }
}
}
}
