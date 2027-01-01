#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/numerics/cquaternion.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "essentials/csymbol64.h"
#include "numerics/c3vector.h"
#include "script/cscriptinstance.h"
#include "gs/cgtexturecache.h"
#include "containers/cmemblock.h"
#include "containers/ctable.h"
#include "input/cinputcontext.h"
#include "containers/ckeytable.h"
#include "containers/cfreelist.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/physics/cphsystem.h"
#include "game/r14/r14game/cr14furyphnarrowphase.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include <stddef.h>
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { namespace NRadGame { class CR14GameplayConstraintSolver; }}
namespace NRadEngine { namespace NRadGame {
struct SUpdateRigidBodiesTask {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody> * activerigidbodies;
    float timeratioinv;
    unsigned int prepass;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SUpdateRigidBodiesTask) == 24, "sizeof NRadEngine::NRadGame::SUpdateRigidBodiesTask");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRigidBodiesTask, zone) == 0, "offsetof NRadEngine::NRadGame::SUpdateRigidBodiesTask::zone");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRigidBodiesTask, activerigidbodies) == 8, "offsetof NRadEngine::NRadGame::SUpdateRigidBodiesTask::activerigidbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRigidBodiesTask, timeratioinv) == 16, "offsetof NRadEngine::NRadGame::SUpdateRigidBodiesTask::timeratioinv");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRigidBodiesTask, prepass) == 20, "offsetof NRadEngine::NRadGame::SUpdateRigidBodiesTask::prepass");
namespace NRadEngine { namespace NRadGame {
struct SProjectRigidBodiesTask {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GameplayConstraintSolver::SActiveRigidBody> * activerigidbodies;
    float timeratio;
    ::NRadEngine::SPad<4> pad_;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SProjectRigidBodiesTask) == 24, "sizeof NRadEngine::NRadGame::SProjectRigidBodiesTask");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectRigidBodiesTask, zone) == 0, "offsetof NRadEngine::NRadGame::SProjectRigidBodiesTask::zone");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectRigidBodiesTask, activerigidbodies) == 8, "offsetof NRadEngine::NRadGame::SProjectRigidBodiesTask::activerigidbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectRigidBodiesTask, timeratio) == 16, "offsetof NRadEngine::NRadGame::SProjectRigidBodiesTask::timeratio");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectRigidBodiesTask, pad_) == 20, "offsetof NRadEngine::NRadGame::SProjectRigidBodiesTask::pad_");
namespace NRadEngine { namespace NRadGame {
struct SProjectConstraintsByIslandTask {
public:
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver * solver;
    unsigned __int64 iter;
    unsigned __int64 itercount;
    unsigned int prepass;
    ::NRadEngine::SPad<4> pad_;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask) == 32, "sizeof NRadEngine::NRadGame::SProjectConstraintsByIslandTask");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask, solver) == 0, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandTask::solver");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask, iter) == 8, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandTask::iter");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask, itercount) == 16, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandTask::itercount");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask, prepass) == 24, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandTask::prepass");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandTask, pad_) == 28, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandTask::pad_");
namespace NRadEngine { namespace NRadGame {
struct SProjectConstraintsByIslandNItersTask {
public:
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver * solver;
    unsigned __int64 itercount;
    unsigned int prepass;
    ::NRadEngine::SPad<4> pad_;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask) == 24, "sizeof NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask, solver) == 0, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask::solver");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask, itercount) == 8, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask::itercount");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask, prepass) == 16, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask::prepass");
static_assert(offsetof(::NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask, pad_) == 20, "offsetof NRadEngine::NRadGame::SProjectConstraintsByIslandNItersTask::pad_");
#include "engine/libs/containers/cgraph.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/physics/phevents.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "game/r14/r14game/cr14furyphmidphase.h"
#include "game/r14/r14game/cr14furyphzone.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14game/cr14furyphbody.h"
#include "multicore/ctaskscheduler.h"
#include "physics/cphzone.h"
#include "physics/cphbody.h"
#include "game/r14/r14utils/sr14constraintutils.h"
using namespace NRadEngine;
typedef CKeyT<CSymbol64> *PKey;

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::Initialize(CAllocator *alloc, unsigned int maxverts, unsigned int maxedges) {
    graph.Prealloc(*alloc, maxverts, maxedges);
    vertexhandles.Setup(CMemParmsT<unsigned __int64>(maxverts, 0, alloc));
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::SConstraintGraph::Contains(CPhId body)
{
    return vertexhandles.FindKey(body) != 0xffffffffffffffff;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::SConstraintGraph::Contains(CPhId body, unsigned int &handle)
{
    unsigned __int64 idx = 0xffffffffffffffff;
    if (vertexhandles.FindKey(body, idx))
    {
        handle = vertexhandles.GetValue(idx);
        return 1;
    }
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {

unsigned int CR14GameplayConstraintSolver::SConstraintGraph::Add(CPhId body)
{
    RAD_ASSERT(!Contains(body));
    SVertex newvert;
    newvert.body = body;
    unsigned int handle = graph.Add(newvert);
    vertexhandles.InsertSorted(body, handle);
    return handle;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14GameplayConstraintSolver::SConstraintGraph::SLinkHandle CR14GameplayConstraintSolver::SConstraintGraph::Link(CPhId body1, CPhId body2, unsigned __int64 constraintid, SCompactPoolHandle constrainthandle)
{
    SLinkHandle linkhandle;
    if (Contains(body1, linkhandle.body1verth) && Contains(body2, linkhandle.body2verth))
    {
        graph.Link(linkhandle.body1verth, linkhandle.body2verth, 1, &linkhandle.body1tedgeh, &linkhandle.body2sedgeh);
        {
            SEdge &tedge = graph.TargetEdge_(linkhandle.body1tedgeh);
            tedge.constraintid = constraintid;
            tedge.constrainthandle = constrainthandle;
            SEdge &sedge = graph.SourceEdge_(linkhandle.body2sedgeh);
            sedge.constraintid = constraintid;
            sedge.constrainthandle = constrainthandle;
        }
        graph.Link(linkhandle.body2verth, linkhandle.body1verth, 1, &linkhandle.body2tedgeh, &linkhandle.body1sedgeh);
        {
            SEdge &tedge = graph.TargetEdge_(linkhandle.body2tedgeh);
            tedge.constraintid = constraintid;
            tedge.constrainthandle = constrainthandle;
            SEdge &sedge = graph.SourceEdge_(linkhandle.body1sedgeh);
            sedge.constraintid = constraintid;
            sedge.constrainthandle = constrainthandle;
        }
    }
    return linkhandle;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::Unlink(CPhId body1, CPhId body2, const SLinkHandle &handle)
{
    if (Contains(body1) && Contains(body2))
    {
        graph.UnlinkSource(handle.body1verth, handle.body1sedgeh);
        graph.UnlinkSource(handle.body2verth, handle.body2sedgeh);
        graph.UnlinkTarget(handle.body1verth, handle.body1tedgeh);
        graph.UnlinkTarget(handle.body2verth, handle.body2tedgeh);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::SConstraintGraph::RemoveVertexIfOrphaned(unsigned int handle)
{
    if (graph.IsSourceLeaf(handle) && graph.IsTargetLeaf(handle))
    {
        const SVertex &vert = graph.Vertex(handle);
        vertexhandles.RemoveKey(vert.body);
        graph.Remove(handle);
        return 1;
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
float CR14GameplayConstraintSolver::SConstraintGraph::MaxConnectedPriority(CPhZone *zone, CPhId bodyid, CPhId excludedbody)
{
    float pri = 0.0f;
    if (bodyid.id == 0xffffffff)
        return INFINITY;
    unsigned __int64 idx = vertexhandles.FindKey(bodyid);
    if (idx == 0xffffffffffffffff)
    {
        float bodypri = 0.0f;
        CPhBody &body = zone->Body(bodyid);
        bodypri = body.Priority();
        return bodypri;
    }
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vcount = graph.VertexCount();
    CSimpleQueue<SVertex> openlist;
    openlist.Init(vcount, 0, allocator);
    CSet<CPhId, CTable> visitqueued(CMemParmsT<unsigned __int64>(vcount, 0, allocator));
    SVertex &v = graph.Vertex(vertexhandles.GetValue(idx));
    openlist.Enqueue(v);
    visitqueued.Add(v.body);
    SVertex cur;
    while (openlist.Dequeue(cur))
    {
        float curpri;
        if (cur.body.id == 0xffffffff)
            curpri = INFINITY;
        else
        {
            CPhBody &body = zone->Body(cur.body.id);
            curpri = body.StaticMode() ? INFINITY : body.Priority();
        }
        pri = CMath::Max(pri, curpri);
        if (pri == INFINITY)
            break;
        for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(cur, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it)
        {
            if (!visitqueued.Contains(it->body) && it->body != excludedbody)
            {
                openlist.Enqueue(*it);
                visitqueued.Add(it->body);
            }
        }
    }
    return pri;
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::SConstraintGraph::Connected(CPhId body1, CPhId body2, CPhId excludedbody)
{
    unsigned __int64 idx = vertexhandles.FindKey(body1);
    unsigned __int64 idx2 = vertexhandles.FindKey(body1);
    if (idx == 0xffffffffffffffff || idx2 == 0xffffffffffffffff)
        return 0;
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vcount = graph.VertexCount();
    CSimpleQueue<SVertex> openlist;
    openlist.Init(vcount, 0, allocator);
    CSet<CPhId, CTable> visitqueued(CMemParmsT<unsigned __int64>(vcount, 0, allocator));
    SVertex &v = graph.Vertex(vertexhandles.GetValue(idx));
    openlist.Enqueue(v);
    visitqueued.Add(v.body);
    SVertex cur;
    while (openlist.Dequeue(cur))
    {
        if (cur.body == body2)
            return 1;
        for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(cur, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it)
        {
            if (!visitqueued.Contains(it->body) && it->body != excludedbody)
            {
                openlist.Enqueue(*it);
                visitqueued.Add(it->body);
            }
        }
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::WakeConnectedBodies(CPhZone *zone, CPhId bodyid)
{
    unsigned __int64 idx = vertexhandles.FindKey(bodyid);
    if (idx == 0xffffffffffffffff) {
        CPhBody *body = zone->BodyIfAlive(bodyid);
        if (body) {
            body->WakeUp(0);
            CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(body);
            if (hphysics.Valid())
                hphysics.ComponentSystem<CPhysicsCS>()->UnsafeGetST()->WakeDescendants(hphysics.Component());
        }
        return;
    }
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vcount = graph.VertexCount();
    CSimpleQueue<SVertex> openlist;
    openlist.Init(vcount, 0, allocator);
    CSet<CPhId, CTable> visitqueued(CMemParmsT<unsigned __int64>(vcount, 0, allocator));
    SVertex &v = graph.Vertex(vertexhandles.GetValue(idx));
    openlist.Enqueue(v);
    visitqueued.Add(v.body);
    SVertex cur;
    while (openlist.Dequeue(cur)) {
        if (cur.body.id != 0xffffffff) {
            CPhBody *body = zone->BodyIfAlive(cur.body.id);
            if (body) {
                body->WakeUp(0);
                CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(body);
                if (hphysics.Valid())
                    hphysics.ComponentSystem<CPhysicsCS>()->UnsafeGetST()->WakeDescendants(hphysics.Component());
            }
            for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(cur, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it) {
                if (!visitqueued.Contains(it->body)) {
                    openlist.Enqueue(*it);
                    visitqueued.Add(it->body);
                }
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::RecoverableExcludeConnectedBodies(CPhZone *zone, CPhId bodyid, CPhTarget target)
{
    unsigned __int64 idx = vertexhandles.FindKey(bodyid);
    if (idx == 0xffffffffffffffff) {
        CPhBody *body = zone->BodyIfAlive(bodyid);
        if (body) {
            zone->AddUniqueRecoverableExclusionRecord(body->Target(), target, 0.0f, 0xffff);
        }
        return;
    }
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vcount = graph.VertexCount();
    CSimpleQueue<SVertex> openlist;
    openlist.Init(vcount, 0, allocator);
    CSet<CPhId, CTable> visitqueued(CMemParmsT<unsigned __int64>(vcount, 0, allocator));
    SVertex &v = graph.Vertex(vertexhandles.GetValue(idx));
    openlist.Enqueue(v);
    visitqueued.Add(v.body);
    SVertex cur;
    while (openlist.Dequeue(cur)) {
        if (cur.body.id != 0xffffffff) {
            CPhBody *body = zone->BodyIfAlive(cur.body.id);
            if (body) {
                zone->AddUniqueRecoverableExclusionRecord(body->Target(), target, 0.0f, 0xffff);
            }
            for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(cur, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it) {
                if (!visitqueued.Contains(it->body) && it->body != target.Id()) {
                    openlist.Enqueue(*it);
                    visitqueued.Add(it->body);
                }
            }
        }
    }
}
}
}
namespace NRadEngine {
namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::PrepareConstraintIslands(CPhZone *zone, const CMap<unsigned __int64, SR14Constraint> &constraints,
    const CMap<CPhId, SR14ConstraintUtils::SRigidBody> &rigidbodies, CTable<SProjectionContext> &constraintfns, CTable<SIslandRange> &islands,
    CTable<SActiveRigidBody> &activerigidbodies)
{
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vcount = graph.VertexCount();
    CSimpleQueue<SVertex> firstpassopenlist;
    firstpassopenlist.Init(vcount, 0, allocator);
    CSimpleQueue<SVertex> secondpassopenlist;
    secondpassopenlist.Init(vcount, 0, allocator);
    unsigned __int64 nbodies = zone->Bodies().Used();
    CBitMap firstpassqueued(allocator, nbodies);
    CBitMap secondpassqueued(allocator, nbodies);
    CBitMap finalizednodes(allocator, nbodies);
    CBitMap rigidbodiesactivated(allocator, nbodies);
    for (unsigned __int64 i = 0; i < vertexhandles.Used(); ++i)
    {
        CPhId id = vertexhandles.GetKeyID(i);
        const unsigned int vhandle = vertexhandles.GetValue(i);
        if (id == 0xffffffff || finalizednodes.True(id))
            continue;
        do {} while (0);
        const SVertex &v = graph.Vertex(vhandle);
        firstpassopenlist.Enqueue(v);
        firstpassqueued.Set(v.body);

        struct SFakeTraversal
        {
            SVertex childvert;
            SPad<4> pad_;
            SEdge graphedge;
        };
        unsigned int firstislandidx = (unsigned int)constraintfns.Used();
        float highestpri = 0.0f;
        SVertex nextvert;
        CFixedTable<SFakeTraversal, 8> staticedges;
        unsigned int anyawake = 0;
        while (firstpassopenlist.Dequeue(nextvert))
        {
            do {} while (0);
            const CPhBody &phbody = zone->Body(nextvert.body);
            anyawake |= !phbody.Asleep();
            float pri = phbody.Priority();
            if (pri > highestpri)
            {
                secondpassopenlist.RemoveAll();
                secondpassqueued.ClearAll();
                highestpri = pri;
            }
            if (pri == highestpri)
            {
                secondpassopenlist.Enqueue(nextvert);
                secondpassqueued.Set(nextvert.body);
            }
            for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(nextvert, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it)
            {
                CPhId connectedid = it->body;
                if (connectedid != 0xffffffff && firstpassqueued.True(connectedid))
                    continue;
                const SEdge &edge = it.Edge();
                do {} while (0);
                if (connectedid == 0xffffffff)
                {
                    if (!staticedges.Full())
                    {
                        staticedges.Grow();
                        SFakeTraversal &traversal = staticedges.GetLast();
                        traversal.childvert = nextvert;
                        traversal.graphedge = edge;
                        if (highestpri < INFINITY)
                        {
                            secondpassopenlist.RemoveAll();
                            secondpassqueued.ClearAll();
                            highestpri = INFINITY;
                        }
                    }
                    else
                        do {
                            NWriteLog::WriteLog(NWriteLog::eError, 0, "Constraint chain with more than %llu static connections! This probably means a grab constraint is not letting go properly. Notify a gameplay programmer.", staticedges.Used());
                        } while (0);
                }
                if (connectedid != 0xffffffff && !firstpassqueued.True(connectedid))
                {
                    firstpassopenlist.Enqueue(*it);
                    firstpassqueued.Set(connectedid);
                }
            }
        }

        for (unsigned __int64 j = 0; j < staticedges.Used(); ++j)
        {
            const SFakeTraversal &traversal = staticedges[j];
            const SEdge &edge = traversal.graphedge;
            unsigned __int64 constraintidx = constraints.FindKey(edge.constraintid);
            do {} while (0);
            SProjectionContext fn = { &constraints.GetValue(constraintidx), edge.constrainthandle, traversal.childvert.body, CPhId(0xffffffff) };
            if (!constraintfns.Full())
                constraintfns.Grow(fn);
            else
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to queue more gameplay constraint functions than constraints.This should never happen! Programmer needed.");
                } while (0);
            secondpassopenlist.Enqueue(traversal.childvert);
        }

        while (secondpassopenlist.Dequeue(nextvert))
        {
            if (finalizednodes.True(nextvert.body))
                continue;
            finalizednodes.Set(nextvert.body);
            if (anyawake && nextvert.body != 0xffffffff && !rigidbodiesactivated.True(nextvert.body))
            {
                unsigned __int64 idx = 0xffffffffffffffff;
                if (rigidbodies.FindKey(nextvert.body, idx))
                {
                    activerigidbodies.Grow();
                    SActiveRigidBody &activebody = activerigidbodies.GetLast();
                    activebody.rigidbody = &rigidbodies.GetValue(idx);
                    activebody.body = &zone->Body(nextvert.body);
                    do {} while (0);
                    rigidbodiesactivated.Set(nextvert.body);
                }
            }
            for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(nextvert, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it)
            {
                CPhId connectedid = it->body;
                if (connectedid == 0xffffffff || finalizednodes.True(connectedid))
                    continue;
                const SEdge &edge = it.Edge();
                do {} while (0);
                unsigned __int64 constraintidx = constraints.FindKey(edge.constraintid);
                do {} while (0);
                SProjectionContext fn = { &constraints.GetValue(constraintidx), edge.constrainthandle, nextvert.body, connectedid };
                if (!constraintfns.Full())
                    constraintfns.Grow(fn);
                else
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "Tried to queue more gameplay constraint functions than constraints. This should never happen! Programmer needed.");
                    } while (0);
                if (connectedid != 0xffffffff && !secondpassqueued.True(connectedid))
                {
                    secondpassopenlist.Enqueue(*it);
                    secondpassqueued.Set(connectedid);
                }
            }
        }

        if (firstislandidx == constraintfns.Used())
            continue;
        unsigned int lastislandidx = (unsigned int)(constraintfns.Used() - 1);
        do {} while (0);
        SIslandRange indices = { firstislandidx, lastislandidx };
        if (!islands.Full())
        {
            if (anyawake)
                islands.Grow(indices);
        }
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "More constraint islands than bodies. Should never happen! Contact programmer. Some bodies must be in multiple islands.");
            } while (0);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UpdateRigidBody(SR14ConstraintUtils::SRigidBody &rigidbody, CPhBody &body, float timeratioinv, unsigned int)
{
    rigidbody.active = body.Active();
    rigidbody.asleep = body.Asleep();
    rigidbody.warped = body.Active() && body.Warped();
    rigidbody.priority = body.EffectBody() ? 10000.0f : body.Priority();
    rigidbody.shock = 0;
    if (rigidbody.active && !rigidbody.asleep)
    {
        if (body.DynamicMode())
        {
            body.GoToTimeT_(timeratioinv);
            body.UpdateCachedMassProperties(0, 1, 1);
            body.UpdateCachedOrientation();
        }
        rigidbody.mass = body.Mass();
        rigidbody.imass = body.InverseMass();
        rigidbody.it = body.InertiaTensor();
        rigidbody.iit = body.InverseInertiaTensor();
    }
    if (body.Alive())
    {
        rigidbody.dyntrans = CTransfQ(body.PosImmediate(), body.OrientImmediate(), 1.0f);
        rigidbody.com = body.COMImmediate();
        rigidbody.comoffset = body.COMOffset();
    }
    rigidbody.dirty = 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline void SUpdateRigidBodiesTask::Main(unsigned int i) {
    CR14GameplayConstraintSolver::SActiveRigidBody &arb = (*activerigidbodies)[i];
    CR14GameplayConstraintSolver::UpdateRigidBody(*arb.rigidbody, *arb.body, timeratioinv, prepass);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UpdateRigidBodies(unsigned int prepass)
{
    RAD_ASSERT(!rigidbodies.Unsorted());
    SUpdateRigidBodiesTask task;
    task.zone = zone;
    task.activerigidbodies = &activerigidbodies;
    task.timeratioinv = zone->TimeRatioInv();
    task.prepass = prepass;
    PhMap(task, activerigidbodies.Used(), 1, "gpl|gplconstraintsolver|updaterigidbodies");
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::ProjectRigidBody(NRadGame::SR14ConstraintUtils::SRigidBody &rigidbody, CPhBody &body, float timeratio) {
    if (rigidbody.deferwakeup)
        body.WakeUpDeferred();
    rigidbody.deferwakeup = 0;
    if (rigidbody.dirty && body.Active() && !body.Asleep() && body.DynamicMode())
    {
        NRadGame::SR14ConstraintUtils::Project(rigidbody.dyntrans, &body);
        body.GoToTimeT_(timeratio);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
inline void SProjectRigidBodiesTask::Main(unsigned int i) {
    CR14GameplayConstraintSolver::SActiveRigidBody &arb = (*activerigidbodies)[i];
    CR14GameplayConstraintSolver::ProjectRigidBody(*arb.rigidbody, *arb.body, timeratio);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::ProjectRigidBodies()
{
    SProjectRigidBodiesTask task = { zone, &activerigidbodies, zone->TimeRatio() };
    PhMap(task, activerigidbodies.Used(), 1, "gpl|gplconstraintsolver|projectrigidbodies");
}
}}

namespace NRadEngine { namespace NRadGame {
CR14GameplayConstraintSolver::CR14GameplayConstraintSolver()
    : spinlock(nullptr), nextconstraintid(0), zone(nullptr), postintegrationconstraintid(0xffffffffffffffff), furycollisiondiscoverconstraintsid(0xffffffffffffffff),
      furycollisioncollisioniterationsid(0xffffffffffffffff), furycollisionsecondarycollisionresolutionid(0xffffffffffffffff),
      furycollisionprocesscontactsid(0xffffffffffffffff), duringphysicsconstraintid(0xffffffffffffffff), furycollisionplayerid(0xffffffff)
{
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14GameplayConstraintSolver::Initialize(CPhZone *zone_)
{
    zone = zone_;
    spinlock.Create(CMemoryContext::Current());
    rigidbodies.Setup(CMemParmsT<unsigned __int64>(350, 0, &CMemoryContext::Current()));
    constraints.Setup(CMemParmsT<unsigned __int64>(64, 0, &CMemoryContext::Current()));
    constraintgraph.Initialize(&CMemoryContext::Current(), 350, 1400);
    bodyrelationships.Setup(CMemParmsT<unsigned __int64>(700, 0, &CMemoryContext::Current()));
    contextsbyisland.Setup(CMemParmsT<unsigned __int64>(700, 0, &CMemoryContext::Current()));
    activerigidbodies.Setup(CMemParmsT<unsigned __int64>(350, 0, &CMemoryContext::Current()));
    islandranges.Setup(CMemParmsT<unsigned __int64>(350, 0, &CMemoryContext::Current()));

    furyzone.originalzone = zone_;
    furyzone.broad = RAD_NEW(CR14FuryPhBroadPhase)(furyzone);
    furyzone.broad->Initialize();
    furyzone.mid = RAD_NEW(CR14FuryPhMidPhase)(furyzone, furyzone.broad);
    furyzone.narrow = RAD_NEW(CR14FuryPhNarrowPhase)(furyzone, furyzone.broad, furyzone.mid);

    if (postintegrationconstraintid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeSolver, *zone_);
        postintegrationconstraintid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::PostIntegrationPreSolverStep>(this));
    }
    if (furycollisiondiscoverconstraintsid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeInternalConstraints, *zone_);
        furycollisiondiscoverconstraintsid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::FuryCollisionDiscoverConstraints>(this));
    }
    if (furycollisioncollisioniterationsid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeCollision, *zone_);
        furycollisioncollisioniterationsid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::FuryCollisionCollisionIterations>(this));
    }
    if (furycollisionsecondarycollisionresolutionid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eAfterSecondaryCollisionResolution, *zone_);
        furycollisionsecondarycollisionresolutionid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::FuryCollisionSecondaryCollisionResolution>(this));
    }
    if (duringphysicsconstraintid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeCollision, *zone_);
        duringphysicsconstraintid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::DuringPhysicsSolverConstraint>(this));
    }
    if (furycollisionprocesscontactsid == 0xffffffffffffffff)
    {
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeProcessContacts, *zone_);
        furycollisionprocesscontactsid = CGlobal<CPhSystem>(nullptr)->EventDB().RegisterListener<SPhCustomConstraintEventRecord>(
            filter, CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14GameplayConstraintSolver, &CR14GameplayConstraintSolver::FuryCollisionProcessContacts>(this));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14GameplayConstraintSolver::Shutdown()
{
    constraints.Reset();
    if (postintegrationconstraintid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(postintegrationconstraintid);
        postintegrationconstraintid = 0xffffffffffffffff;
    }
    if (furycollisiondiscoverconstraintsid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(furycollisiondiscoverconstraintsid);
        furycollisiondiscoverconstraintsid = 0xffffffffffffffff;
    }
    if (furycollisioncollisioniterationsid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(furycollisioncollisioniterationsid);
        furycollisioncollisioniterationsid = 0xffffffffffffffff;
    }
    if (furycollisionsecondarycollisionresolutionid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(furycollisionsecondarycollisionresolutionid);
        furycollisionsecondarycollisionresolutionid = 0xffffffffffffffff;
    }
    if (duringphysicsconstraintid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(duringphysicsconstraintid);
        duringphysicsconstraintid = 0xffffffffffffffff;
    }
    if (furycollisionprocesscontactsid != 0xffffffffffffffff)
    {
        CGlobal<CPhSystem>(nullptr)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(furycollisionprocesscontactsid);
        furycollisionprocesscontactsid = 0xffffffffffffffff;
    }
    RAD_DELETE(furyzone.broad);
    RAD_DELETE(furyzone.mid);
    RAD_DELETE(furyzone.narrow);
    spinlock.Destroy();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
SR14ConstraintUtils::SRigidBody *CR14GameplayConstraintSolver::GetRigidBody(CPhId bodyid)
{
    unsigned __int64 idx = 0xffffffffffffffff;
    if (rigidbodies.FindKey(bodyid, idx))
        return &rigidbodies.GetValue(idx);
    return nullptr;
}
}}

namespace NRadEngine { namespace NRadGame {
void SProjectConstraintsByIslandTask::Main(unsigned int islandidx)
{
    const unsigned int firstidx = solver->islandranges[islandidx].firstidx;
    const unsigned int lastidx = solver->islandranges[islandidx].lastidx;
    for (unsigned __int64 contextidx = firstidx; contextidx <= lastidx; ++contextidx)
    {
        CR14GameplayConstraintSolver::SProjectionContext context = solver->contextsbyisland[contextidx];
        const unsigned int shock = iter == itercount - 1 ? 1 : 0;
        SR14ConstraintUtils::SConstraintProjectionContext projectioncontext;
        projectioncontext.context = context.constraint->data;
        projectioncontext.handle = context.constrainthandle;
        projectioncontext.body1 = context.body1;
        projectioncontext.body2 = context.body2;
        projectioncontext.iter = iter;
        projectioncontext.itercount = itercount;
        projectioncontext.prepass = prepass;
        projectioncontext.solver = solver;
        projectioncontext.playerdata = &solver->playerdata;
        projectioncontext.shock = shock;
        context.constraint->method(projectioncontext);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void SProjectConstraintsByIslandNItersTask::Main(unsigned int islandidx)
{
    const unsigned int firstidx = solver->islandranges[islandidx].firstidx;
    const unsigned int lastidx = solver->islandranges[islandidx].lastidx;
    for (unsigned __int64 iter = 0; iter < itercount; ++iter)
    {
        for (unsigned __int64 contextidx = firstidx; contextidx <= lastidx; ++contextidx)
        {
            CR14GameplayConstraintSolver::SProjectionContext context = solver->contextsbyisland[contextidx];
            const unsigned int shock = iter == itercount - 1 ? 1 : 0;
            SR14ConstraintUtils::SConstraintProjectionContext projectioncontext;
            projectioncontext.context = context.constraint->data;
            projectioncontext.handle = context.constrainthandle;
            projectioncontext.body1 = context.body1;
            projectioncontext.body2 = context.body2;
            projectioncontext.iter = iter;
            projectioncontext.itercount = itercount;
            projectioncontext.prepass = prepass;
            projectioncontext.solver = solver;
            projectioncontext.playerdata = &solver->playerdata;
            projectioncontext.shock = shock;
            context.constraint->method(projectioncontext);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::PostIntegrationPreSolverStep(const SPhCustomConstraintEventRecord &)
{
    furyzone.mid->FrameReset();
    furyzone.narrow->FrameReset();

    float maxexcludepriority = -INFINITY;
    CPhBody *head = playerdata.headbody.ResolveBody();
    if (head)
        maxexcludepriority = head->Priority();

    for (unsigned __int64 armidx = 0; armidx < eArmCount; ++armidx)
    {
        CPhId heldbodyid = playerdata.heldbodies[armidx].Id();
        if (heldbodyid == CPhId(0xffffffff))
            continue;
        constraintgraph.WakeConnectedBodies(zone, heldbodyid);
        float maxconnectedpriority = constraintgraph.MaxConnectedPriority(zone, heldbodyid, playerdata.headbody.Id());
        if (maxconnectedpriority <= maxexcludepriority)
            constraintgraph.RecoverableExcludeConnectedBodies(zone, heldbodyid, playerdata.headbody);
    }

    rigidbodies.Prepare();
    contextsbyisland.RemoveAll();
    islandranges.RemoveAll();
    activerigidbodies.RemoveAll();
    constraintgraph.PrepareConstraintIslands(zone, constraints, rigidbodies, contextsbyisland, islandranges, activerigidbodies);
    playerdata.UpdateAnchor(1, 0);
    UpdateRigidBodies(1);
    {
        SR14ConstraintUtils::CBodyLock headbody(this, playerdata.headbody.Id());
        headbody.ResetShock();
        SR14ConstraintUtils::CBodyLock lefthandbody(this, playerdata.handbodies[eLeftArm].Id());
        lefthandbody.ResetShock();
        SR14ConstraintUtils::CBodyLock righthandbody(this, playerdata.handbodies[eRightArm].Id());
        righthandbody.ResetShock();
    }

    SProjectConstraintsByIslandNItersTask task = {this, 10, 1};
    PhMap(task, islandranges.Used(), 1, "gpl|gplconstraintsolver|constraintislandsfns");
    ProjectRigidBodies();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int ObjectsColliding(const CPhZone *zone, CPhId id0, CPhId id1)
{
    if (id0 != CPhId(0xffffffff) && id1 != CPhId(0xffffffff))
    {
        const CPhTable<CPhContact> &contacts = zone->ContactsTable();
        const unsigned __int64 used = contacts.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
        {
            const CPhContact &contact = contacts[i];
            const CPhTarget &b0 = contact.Body(0);
            const CPhTarget &b1 = contact.Body(1);
            if ((b0.Id() == id0 && b1.Id() == id1) || (b1.Id() == id0 && b0.Id() == id1))
                return 1;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::FuryCollisionDiscoverConstraints(const SPhCustomConstraintEventRecord &)
{
    const unsigned __int64 iter = zone->Iter();
    if (iter != 2)
        return 0;
    CPhId playerheadid = playerdata.headbody.Id();
    if (playerheadid == CPhId(0xffffffff))
        return 0;
    CPhBody *playerhead = zone->BodyIfAlive(playerheadid);
    if (!playerhead)
        return 0;
    CPhTarget closestfurytgt = newclosestfurytgt;
    if (closestfurytgt.Id() == CPhId(0xffffffff))
        return 0;
    CPhBody *furybody = closestfurytgt.ResolveBody();
    if (!furybody)
    {
        furycollisionfurytgt = CPhTarget();
        return 0;
    }
    if (closestfurytgt != furycollisionfurytgt)
    {
        CPhTarget playertarget = playerhead->Target();
        if (furycollisionfurytgt.Id() != CPhId(0xffffffff))
        {
            CPhTarget oldfurytarget = furycollisionfurytgt;
            zone->RemoveExclusionRecord(oldfurytarget, playertarget);
        }
        CPhTarget newfurytarget = closestfurytgt;
        zone->AddUniqueExclusionRecord(newfurytarget, playertarget);
    }
    furycollisionplayerid = playerheadid;
    furycollisionfurytgt = closestfurytgt;

    const unsigned int first = 1;
    if (!furyzone.Initialized())
        furyzone.Initialize(playerheadid, closestfurytgt);
    furyzone.UpdatePlayer(playerheadid, closestfurytgt);
    furyzone.DiscoverConstraints(first);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::FuryCollisionCollisionIterations(const SPhCustomConstraintEventRecord &)
{
    if (furycollisionplayerid == CPhId(0xffffffff) || furycollisionfurytgt.Id() == CPhId(0xffffffff))
        return 0;
    const unsigned __int64 n = furyzone.narrow->colls.Used() + furyzone.narrow->eclls.Used();
    if (n == 0)
        return 0;
    furyzone.UpdatePlayer(furycollisionplayerid, furycollisionfurytgt);
    furyzone.CollisionIterations(zone->MaxInnerCollisionIterations(), !zone->RigidCollisionsDisabled(), 1);
    furyzone.ProjectPlayer(furycollisionplayerid);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::FuryCollisionSecondaryCollisionResolution(const SPhCustomConstraintEventRecord &)
{
    if (furycollisionplayerid == CPhId(0xffffffff) || furycollisionfurytgt.Id() == CPhId(0xffffffff))
        return 0;
    furyzone.UpdatePlayer(furycollisionplayerid, furycollisionfurytgt);
    unsigned int cleared = 0;
    furyzone.SecondaryCollisionResolution(cleared, 1, 1);
    furyzone.ProjectPlayer(furycollisionplayerid);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::FuryCollisionProcessContacts(const SPhCustomConstraintEventRecord &rec)
{
    for (unsigned __int64 i = 0; i < furyzone.narrow->colls.Used(); ++i)
    {
        const SR14FuryPhDeltaParms &parms = furyzone.narrow->cpprm[i];
        if (parms.avgsum > FLT_EPSILON) {
        const CR14FuryPhCtCollision &coll = furyzone.narrow->colls[i];
        C3Vector tocfuryframet = C3Vector::Lerp(parms.toc, furyzone.furyqframe.T(), furyzone.furypframe.T());
        CQuaternion tocfuryframer = CQuaternion::Slerp(parms.toc, furyzone.furyqframe.R(), furyzone.furypframe.R());
        CTransfQ tocfuryframe(tocfuryframet, tocfuryframer, 1.0f);
        C3Vector avgpoc = parms.avgpoc * tocfuryframe;
        C3Vector avgnrm = parms.avgnrm * tocfuryframer;
        C3Vector avgclv = parms.avgnrm * tocfuryframer;
        zone->RecordContact((unsigned short)(unsigned int)furyzone.Body(coll.bp).originalzoneid,
            (unsigned short)(unsigned int)furyzone.Body(coll.bt).originalzoneid, avgpoc, avgnrm, avgclv, parms.avgsum,
            CPhSamplePoint(coll.p, CPhSamplePoint::eParticle, 0.0f, 0.0f, 0.0f), CPhSamplePoint(coll.t, CPhSamplePoint::eTriangle, parms.fu, parms.fv, parms.fw));
        }
    }
    for (unsigned __int64 i = 0; i < furyzone.narrow->eclls.Used(); ++i)
    {
        const SR14FuryPhEdgeDeltaParms &parms = furyzone.narrow->ceprm[i];
        if (parms.avgsum > FLT_EPSILON) {
        const CR14FuryPhCtEdgeCollision &coll = furyzone.narrow->eclls[i];
        C3Vector tocfuryframet = C3Vector::Lerp(parms.toc, furyzone.furyqframe.T(), furyzone.furypframe.T());
        CQuaternion tocfuryframer = CQuaternion::Slerp(parms.toc, furyzone.furyqframe.R(), furyzone.furypframe.R());
        CTransfQ tocfuryframe(tocfuryframet, tocfuryframer, 1.0f);
        C3Vector avgpoc = parms.avgpoc * tocfuryframe;
        C3Vector avgnrm = parms.avgnrm * tocfuryframer;
        C3Vector avgclv = parms.avgnrm * tocfuryframer;
        zone->RecordContact((unsigned short)(unsigned int)furyzone.Body(coll.be).originalzoneid,
            (unsigned short)(unsigned int)furyzone.Body(coll.bf).originalzoneid, avgpoc, avgnrm, avgclv, parms.avgsum,
            CPhSamplePoint(coll.e, CPhSamplePoint::eEdge, parms.few, 0.0f, 0.0f), CPhSamplePoint(coll.f, CPhSamplePoint::eEdge, parms.ffw, 0.0f, 0.0f));
        }
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::DuringPhysicsSolverConstraint(const SPhCustomConstraintEventRecord &)
{
    unsigned __int64 iter = zone->Iter();
    unsigned __int64 itercount = zone->IterCount();
    unsigned int heldobjectscolliding = ObjectsColliding(zone, playerdata.heldbodies[eLeftArm].Id(), playerdata.heldbodies[eRightArm].Id());
    UpdateRigidBodies(0);
    {
        SR14ConstraintUtils::CBodyLock headbody(this, playerdata.headbody.Id());
        headbody.ResetShock();
        SR14ConstraintUtils::CBodyLock lefthandbody(this, playerdata.handbodies[eLeftArm].Id());
        lefthandbody.ResetShock();
        SR14ConstraintUtils::CBodyLock righthandbody(this, playerdata.handbodies[eRightArm].Id());
        righthandbody.ResetShock();
    }
    playerdata.UpdateAnchor(0, heldobjectscolliding);

    SProjectConstraintsByIslandTask task = {this, iter, itercount, 0};
    PhMap(task, islandranges.Used(), 1, "gpl|gplconstraintsolver|constraintislandsfns");
    ProjectRigidBodies();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::AcquireBody_(CPhId bodyid, SR14ConstraintUtils::SRigidBody *&rigidbody, CPhBody *&body) {
    rigidbody = GetRigidBody(bodyid);
    body = zone->BodyIfAlive(bodyid);
}
}}
void NRadEngine::NRadGame::CR14GameplayConstraintSolver::ReleaseBody_(::NRadEngine::NRadGame::SR14ConstraintUtils::SRigidBody *, ::NRadEngine::CPhBody *) {}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::AddBody(CPhId bodyid, unsigned int destroywhenorphaned)
{
    if (bodyid.id != 0xffffffff)
    {
        unsigned __int64 rigidbodyidx = 0xffffffffffffffff;
        const CPhBody &body = zone->Body(bodyid);
        if (!body.IsSkinned())
        {
            if (!rigidbodies.FindKey(bodyid, rigidbodyidx))
            {
                SR14ConstraintUtils::SRigidBody rigidbody;
                rigidbody.destroywhenorphaned = destroywhenorphaned;
                rigidbody.deferwakeup = 0;
                rigidbody.dyntrans = CTransfQ(body.PosImmediate(), body.OrientImmediate(), 1.0f);
                rigidbody.com = body.COMImmediate();
                rigidbody.comoffset = body.COMOffset();
                rigidbody.mass = body.Mass();
                rigidbody.imass = body.InverseMass();
                rigidbody.it = body.InertiaTensor();
                rigidbody.iit = body.InverseInertiaTensor();
                rigidbodies.AddKey(bodyid, rigidbody);
            }
            else if (!destroywhenorphaned)
            {
                rigidbodies.GetValue(rigidbodyidx).destroywhenorphaned = 0;
            }
        }
    }
    unsigned int handle;
    if (!constraintgraph.Contains(bodyid, handle))
        handle = constraintgraph.Add(bodyid);
    return handle;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RemoveRigidBody(CPhId bodyid)
{
    unsigned __int64 idx;
    if (rigidbodies.FindKey(bodyid, idx))
        rigidbodies.RemoveKeyAt(idx);
    else
        do {} while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RemoveBodyIfOrphaned(CPhId id)
{
    unsigned int orphaned = 1;
    unsigned int handle;
    if (constraintgraph.Contains(id, handle))
    {
        orphaned = constraintgraph.RemoveVertexIfOrphaned(handle);
        if (orphaned && id != CPhId(0xffffffff))
        {
            SR14ConstraintUtils::SRigidBody *rigidbody = GetRigidBody(id);
            if (rigidbody && rigidbody->destroywhenorphaned)
                RemoveRigidBody(id);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RemoveBody(CPhId id) {
    unsigned int orphaned = 1;
    unsigned int handle;
    if (constraintgraph.Contains(id, handle))
        orphaned = constraintgraph.RemoveVertexIfOrphaned(handle);
    RemoveRigidBody(id);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::AddBodyRelationship(unsigned __int64 constraintid, CPhId body1, CPhId body2, SCompactPoolHandle handle)
{
    if (!bodyrelationships.Full())
    {
        bodyrelationships.Grow();
        SBodyRelationship &newrel = bodyrelationships.GetLast();
        newrel.constraintid = constraintid;
        newrel.constrainthandle = handle;
        newrel.body1 = body1;
        newrel.body2 = body2;
        newrel.linkhandle = constraintgraph.Link(body1, body2, constraintid, handle);
    }
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Budget for number of gameplay physics constraints is blown! Contact programmer."); } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::InvalidateBodyRelationship(SBodyRelationship &relationship)
{
    constraintgraph.Unlink(relationship.body1, relationship.body2, relationship.linkhandle);
    RemoveBodyIfOrphaned(relationship.body1);
    RemoveBodyIfOrphaned(relationship.body2);
    relationship.constraintid = 0xffffffffffffffff;
    relationship.body1 = CPhId(0xffffffff);
    relationship.body2 = CPhId(0xffffffff);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::IsConstrained(CPhTarget target) { return constraintgraph.Contains(target.Id()); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RecursiveTeleport(CPhTarget tgt, const CTransfQ &worldxf) { constraintgraph.RecursiveTeleport(zone, tgt, worldxf, playerdata.headbody); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14GameplayConstraintSolver::SConstraintGraph::RecursiveTeleport(CPhZone *zone, CPhTarget tgt, const CTransfQ &worldxf, CPhTarget excludebody)
{
    struct SOpenListEntry
    {
        SVertex v;
        CTransfQ parentold;
        CTransfQ parentnew;
    };
    if (tgt.Id() == CPhId(0xffffffff))
        return;
    unsigned __int64 idx = vertexhandles.FindKey(tgt.Id());
    if (idx == 0xffffffffffffffff)
        return;
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    CSimpleQueue<SOpenListEntry> openlist;
    openlist.Init(20, 0, allocator);
    CSet<CPhId, CTable> visitqueued(CMemParmsT<unsigned __int64>(20, 0, allocator));
    SVertex &v = graph.Vertex(vertexhandles.GetValue(idx));
    SOpenListEntry topentry = {v, CTransfQ(), CTransfQ()};
    openlist.Enqueue(topentry);
    visitqueued.Add(v.body);
    unsigned int first = 1;
    SOpenListEntry cur;
    while (openlist.Dequeue(cur))
    {
        if (cur.v.body.id == 0xffffffff)
            continue;
        CPhBody &body = zone->Body(cur.v.body);
        CTransfQ trans;
        unsigned int transvalid = 0;
        CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(&body);
        if (!hphysics.Valid())
            continue;
        if (body.LocallyActive())
        {
            trans = CTransfQ(body.PosImmediate(), body.OrientImmediate(), 1.0f);
            transvalid = 1;
        }
        else
        {
            CComponentHandle<CTransformCS> htransform;
            htransform.Find(hphysics, kEmptySymbol);
            if (htransform.Valid())
            {
                const SCompactPoolHandle hcomp = htransform.Component();
                trans = htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(hcomp);
                transvalid = 1;
            }
        }
        if (!transvalid)
            continue;
        CTransfQ newworld;
        if (first)
        {
            first = 0;
            newworld = worldxf;
        }
        else
        {
            CTransfQ local = CTransfQ::CalcLocal(cur.parentold, trans);
            newworld = CTransfQ::Combine(local, cur.parentnew);
        }
        CPhysicsCS::MT *cs = hphysics.ComponentSystem<CPhysicsCS>();
        cs->GameSpaceMT()->DeferredWorldTeleport(cs->ComponentOwner(hphysics.Component()), newworld);
        for (CGraphT<SVertex, SEdge>::CIterator it = graph.BeginIter(cur.v, CGraphT<SVertex, SEdge>::eTargetIterator); it != graph.EndIter(); ++it)
        {
            if (!visitqueued.Contains(it->body) && !visitqueued.Full() && it->body != excludebody.Id())
            {
                SOpenListEntry newentry = {*it, trans, newworld};
                openlist.Enqueue(newentry);
                visitqueued.Add(it->body);
            }
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14GameplayConstraintSolver::RegisterConstraint(void *data, void (*method)(SR14ConstraintUtils::SConstraintProjectionContext &))
{
    unsigned __int64 newid = 0xffffffffffffffff;
    if (!constraints.Full())
    {
        SR14Constraint newconstraint;
        newconstraint.data = data;
        newconstraint.method = method;
        newid = nextconstraintid++;
        constraints.InsertSorted(newid, newconstraint);
    }
    else
        do {} while (0);
    return newid;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14GameplayConstraintSolver::BodyRelationshipRangeForConstraint(unsigned __int64 constraintid, unsigned __int64 &outfirstidx, unsigned __int64 &outlastidx)
{
    bodyrelationships.Sort(CompareSimpleTypes<SBodyRelationship, SBodyRelationship>::Compare);
    outfirstidx = 0xffffffffffffffff;
    outlastidx = 0xffffffffffffffff;
    SBodyRelationship searchrecord;
    searchrecord.constraintid = constraintid;
    if (bodyrelationships.BinarySearch(searchrecord, outfirstidx))
    {
        if (outfirstidx > 0)
        {
            unsigned __int64 backidx = outfirstidx - 1;
            while (true)
            {
                const SBodyRelationship &relationship = bodyrelationships[backidx];
                if (relationship.constraintid == constraintid)
                    outfirstidx = backidx;
                else
                    break;
                if (backidx == 0)
                    break;
                --backidx;
            }
        }
        outlastidx = outfirstidx;
        for (unsigned __int64 i = outfirstidx, used = bodyrelationships.Used(); i < used; ++i)
        {
            const SBodyRelationship &relationship = bodyrelationships[i];
            if (relationship.constraintid != constraintid)
                break;
            outlastidx = i;
        }
    }
    else
        return 0;
    do {} while (0);
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UnregisterConstraint(unsigned __int64 id)
{
    unsigned __int64 idx;
    if (constraints.FindKey(id, idx))
    {
        constraints.RemoveKeyAt(idx);
        unsigned __int64 firstidx;
        unsigned __int64 lastidx;
        if (BodyRelationshipRangeForConstraint(id, firstidx, lastidx))
        {
            for (unsigned __int64 i = firstidx; i <= lastidx; ++i)
                InvalidateBodyRelationship(bodyrelationships[i]);
            bodyrelationships.Remove(firstidx, lastidx - firstidx + 1);
        }
    }
    else
        do {} while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UnregisterPlayerConstraints() {
    playerdata.headbody.Reset();
    for (unsigned int i = 0; i < 2; ++i) {
        playerdata.handbodies[i].Reset();
        playerdata.heldbodies[i].Reset();
        playerdata.palmbodies[i].Reset();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RegisterConstraintBodyPair(unsigned __int64 constraintid, const CPair<CPhTarget, CPhTarget> &bodypair, SCompactPoolHandle handle) {
    RAD_ASSERT(constraintid != (unsigned __int64)-1);
    CPhId body1 = bodypair.first.Id();
    CPhId body2 = bodypair.second.Id();
    RAD_ASSERT(body1.id != 0xffffffff || body2.id != 0xffffffff);
    AddBody(body1, 1);
    AddBody(body2, 1);
    AddBodyRelationship(constraintid, body1, body2, handle);
    zone->AddExclusionRecord(bodypair.first, bodypair.second);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UnregisterConstraintBodyPair(unsigned __int64 id, const CPair<CPhTarget, CPhTarget> &bodypair, SCompactPoolHandle handle)
{
    do {} while (0);
    unsigned __int64 idx;
    if (constraints.FindKey(id, idx))
    {
        unsigned __int64 firstidx;
        unsigned __int64 lastidx;
        if (BodyRelationshipRangeForConstraint(id, firstidx, lastidx))
        {
            unsigned __int64 relationshipidx = 0xffffffffffffffff;
            for (unsigned __int64 i = firstidx; i <= lastidx; ++i)
            {
                const SBodyRelationship &relationship = bodyrelationships[i];
                if (relationship.body1 == bodypair.first.Id() && relationship.body2 == bodypair.second.Id() && relationship.constraintid == id &&
                    relationship.constrainthandle == handle)
                {
                    relationshipidx = i;
                    break;
                }
            }
            if (relationshipidx != 0xffffffffffffffff)
            {
                InvalidateBodyRelationship(bodyrelationships[relationshipidx]);
                bodyrelationships.Remove(relationshipidx, 1);
                zone->RemoveExclusionRecord(bodypair.first, bodypair.second);
            }
        }
    }
    else
        do {} while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RegisterConstraintHandHead(unsigned __int64 id, NRadGame::EArm hand, SCompactPoolHandle handle) {
    CPair<CPhTarget, CPhTarget> bodypair(playerdata.headbody, playerdata.handbodies[hand]);
    RegisterConstraintBodyPair(id, bodypair, handle);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::RegisterConstraintBodyHand(unsigned __int64 id, CPhTarget body, NRadGame::EArm hand, SCompactPoolHandle handle) {
    CSpinLocker locker(spinlock, 0, 1);
    CPair<CPhTarget, CPhTarget> bodypair(body, playerdata.handbodies[hand]);
    RegisterConstraintBodyPair(id, bodypair, handle);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14GameplayConstraintSolver::UnregisterConstraintBodyHand(unsigned __int64 id, CPhTarget body, EArm hand, SCompactPoolHandle handle)
{
    CSpinLocker _lock(spinlock, 0, 1);
    CPair<CPhTarget, CPhTarget> bodypair(body, playerdata.handbodies[hand]);
    UnregisterConstraintBodyPair(id, bodypair, handle);
}
}}

void NRadEngine::NRadGame::CR14GameplayConstraintSolver::SetClosestFury(::NRadEngine::CPhTarget a0) { newclosestfurytgt = a0; }
