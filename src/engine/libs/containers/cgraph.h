#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
namespace NRadEngine {
class CAllocator;
class CSerializer;
template <class V, class E> class CGraphT {
public:
    enum EIteratorType : int { eSourceIterator = 0, eTargetIterator = 1 };
    class CIterator;
    CTableXT<V> verts;
    CTableXT<E> sedges;
    CTableXT<E> tedges;
    CMap<unsigned int, unsigned int> sourceleafs;
    CMap<unsigned int, unsigned int> targetleafs;
    CTable<unsigned int> idxremap;
    CTable<CPair<unsigned int, unsigned int> > deadlist;
    unsigned int unusedsedgeidx;
    unsigned int unusedtedgeidx;
    unsigned int sedgecount;
    unsigned int tedgecount;
protected:
    unsigned __int64 GetSourceVertexCount(const V &) const;
    unsigned __int64 GetTargetVertexCount(const V &) const;
    unsigned int GetNewTargetEdge();
    unsigned int GetNewSourceEdge();
    unsigned int AddTargetEdge(V &, V &);
    unsigned int AddSourceEdge(V &, V &);
    const CTableXT<V> &Vertices() const;
    static void UnlinkEdge(unsigned int, unsigned int, unsigned int, unsigned int &, CTableXT<E> &, unsigned int &,
                           CMap<unsigned int, unsigned int> &, unsigned int &);
public:
    CGraphT();
    void Prealloc(CAllocator &, unsigned int, unsigned int);
    unsigned int Add();
    unsigned int Add(const V &);
    void Remove(unsigned int);
    void RemoveAll();
    void Reset(unsigned int);
    void Detach();
    unsigned int Link(unsigned int, unsigned int, unsigned int, unsigned int *, unsigned int *);
    void Unlink(unsigned int);
    void Unlink(unsigned int, unsigned int);
    void UnlinkSources(unsigned int);
    void UnlinkTargets(unsigned int);
    void UnlinkSource(unsigned int, unsigned int);
    void UnlinkTarget(unsigned int, unsigned int);
    const V &Vertex(unsigned int) const;
    V &Vertex(unsigned int);
    const E &SourceEdge(unsigned int) const;
    const E &TargetEdge(unsigned int) const;
    E &SourceEdge_(unsigned int) const;
    E &TargetEdge_(unsigned int) const;
    unsigned int IsSourceLeaf(unsigned int) const;
    unsigned int IsSourceLeaf(unsigned int);
    unsigned int IsTargetLeaf(unsigned int) const;
    unsigned int IsTargetLeaf(unsigned int);
    unsigned int GetLink(unsigned int, unsigned int, EIteratorType) const;
    unsigned int GetLink(const V &, const V &, EIteratorType) const;
    const CMap<unsigned int, unsigned int> &SourceLeafs() const;
    const CMap<unsigned int, unsigned int> &TargetLeafs() const;
    unsigned __int64 HeapSize() const;
    unsigned __int64 VertexCount() const;
    unsigned __int64 DeadListCount() const;
    unsigned __int64 AliveVertexCount() const;
    unsigned __int64 SourceEdgeAliveCount() const;
    unsigned __int64 TargetEdgeAliveCount() const;
    unsigned __int64 SourceEdgeTotalCount() const;
    unsigned __int64 TargetEdgeTotalCount() const;
    unsigned __int64 SourceLeafCount() const;
    unsigned __int64 TargetLeafCount() const;
    CIterator BeginIter(const V &, EIteratorType) const;
    static CIterator EndIter();
    int Serialize(CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SPathVertex; }
namespace NRadEngine {
struct SSortedVertex {
    SSortedVertex();
    SSortedVertex(unsigned int, unsigned __int64);
    unsigned int handle;
    unsigned int target;
    unsigned __int64 depth;
};
}
static_assert(sizeof(::NRadEngine::SSortedVertex) == 16, "sizeof NRadEngine::SSortedVertex");
static_assert(offsetof(::NRadEngine::SSortedVertex, handle) == 0, "offsetof NRadEngine::SSortedVertex::handle");
static_assert(offsetof(::NRadEngine::SSortedVertex, target) == 4, "offsetof NRadEngine::SSortedVertex::target");
static_assert(offsetof(::NRadEngine::SSortedVertex, depth) == 8, "offsetof NRadEngine::SSortedVertex::depth");
namespace NRadEngine {
struct STargetVertex {
    STargetVertex();
    STargetVertex(unsigned __int64, unsigned __int64);
    unsigned __int64 dependentcount;
    unsigned __int64 depth;
};
}
static_assert(sizeof(::NRadEngine::STargetVertex) == 16, "sizeof NRadEngine::STargetVertex");
static_assert(offsetof(::NRadEngine::STargetVertex, dependentcount) == 0, "offsetof NRadEngine::STargetVertex::dependentcount");
static_assert(offsetof(::NRadEngine::STargetVertex, depth) == 8, "offsetof NRadEngine::STargetVertex::depth");
namespace NRadEngine {
struct SVertexEval {
    SVertexEval();
    SVertexEval(unsigned int, unsigned __int64);
    unsigned int vhandle;
    unsigned int _pad;
    unsigned __int64 depth;
};
}
static_assert(sizeof(::NRadEngine::SVertexEval) == 16, "sizeof NRadEngine::SVertexEval");
static_assert(offsetof(::NRadEngine::SVertexEval, vhandle) == 0, "offsetof NRadEngine::SVertexEval::vhandle");
static_assert(offsetof(::NRadEngine::SVertexEval, _pad) == 4, "offsetof NRadEngine::SVertexEval::_pad");
static_assert(offsetof(::NRadEngine::SVertexEval, depth) == 8, "offsetof NRadEngine::SVertexEval::depth");
namespace NRadEngine {
class CEdge {
public:
    unsigned int vhandle;
    unsigned int nextedge;
    CEdge();
    unsigned int Vertex() const;
    unsigned int NextEdge() const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CEdge) == 8, "sizeof NRadEngine::CEdge");
static_assert(offsetof(::NRadEngine::CEdge, vhandle) == 0, "offsetof NRadEngine::CEdge::vhandle");
static_assert(offsetof(::NRadEngine::CEdge, nextedge) == 4, "offsetof NRadEngine::CEdge::nextedge");
namespace NRadEngine {
class CVertex {
public:
    unsigned int targethead;
    unsigned int sourcehead;
    unsigned int id;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    CVertex();
    unsigned int TargetHead() const;
    unsigned int SourceHead() const;
    unsigned int ID() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & Flags();
    const ::NRadEngine::CFlagsT<unsigned int,1> & Flags() const;
    unsigned int Dead() const;
    void MarkAsDead();
    int Serialize(CSerializer &serializer) {
        RAD_RETURN_ON_ERROR(SerializeItem(serializer, targethead, RAD_SYM("targethead")));
        RAD_RETURN_ON_ERROR(SerializeItem(serializer, sourcehead, RAD_SYM("sourcehead")));
        RAD_RETURN_ON_ERROR(SerializeItem(serializer, id, RAD_SYM("id")));
        RAD_RETURN_ON_ERROR(SerializeItem(serializer, flags, RAD_SYM("flags")));
        return 0;
    }
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CVertex) == 16, "sizeof NRadEngine::CVertex");
static_assert(offsetof(::NRadEngine::CVertex, targethead) == 0, "offsetof NRadEngine::CVertex::targethead");
static_assert(offsetof(::NRadEngine::CVertex, sourcehead) == 4, "offsetof NRadEngine::CVertex::sourcehead");
static_assert(offsetof(::NRadEngine::CVertex, id) == 8, "offsetof NRadEngine::CVertex::id");
static_assert(offsetof(::NRadEngine::CVertex, flags) == 12, "offsetof NRadEngine::CVertex::flags");
namespace NRadEngine {
struct SPathVertex {
public:
    unsigned int id;
    unsigned int lastvertex;
    unsigned int distance;
    SPathVertex();
    SPathVertex(int);
    SPathVertex(unsigned int, unsigned int, unsigned int);
    unsigned int operator>(const ::NRadEngine::SPathVertex &);
    static unsigned int HasHigherPriority(const ::NRadEngine::SPathVertex &, const ::NRadEngine::SPathVertex &);
};
}
static_assert(sizeof(::NRadEngine::SPathVertex) == 12, "sizeof NRadEngine::SPathVertex");
static_assert(offsetof(::NRadEngine::SPathVertex, id) == 0, "offsetof NRadEngine::SPathVertex::id");
static_assert(offsetof(::NRadEngine::SPathVertex, lastvertex) == 4, "offsetof NRadEngine::SPathVertex::lastvertex");
static_assert(offsetof(::NRadEngine::SPathVertex, distance) == 8, "offsetof NRadEngine::SPathVertex::distance");
namespace NRadEngine {
inline CVertex::CVertex() : targethead(~0u), sourcehead(~0u), id(~0u), flags(0) {}
}
namespace NRadEngine {
inline unsigned int CVertex::Dead() const { return id == 0xffffffff; }
}

namespace NRadEngine {
inline CEdge::CEdge() : vhandle(~0u), nextedge(~0u) {}
}

namespace NRadEngine {
template <class V, class E>
void CGraphT<V, E>::Detach()
{
    verts.Detach();
    sedges.Detach();
    tedges.Detach();
    sourceleafs.Detach();
    targetleafs.Detach();
    idxremap.Detach();
    deadlist.Detach();
    unusedsedgeidx = ~0u;
    unusedtedgeidx = ~0u;
    sedgecount = 0;
    tedgecount = 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CEdge::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(vhandle);
    RAD_INSPECT(nextedge);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CVertex::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(targethead);
    RAD_INSPECT(sourcehead);
    RAD_INSPECT(id);
    RAD_INSPECT(flags);
    return 0;
}
}

namespace NRadEngine {
template <class V, class E> template <class I> int CGraphT<V, E>::Inspect(I &inspector) {
    RAD_INSPECT(verts);
    RAD_INSPECT(sedges);
    RAD_INSPECT(tedges);
    RAD_INSPECT(sourceleafs);
    RAD_INSPECT(targetleafs);
    RAD_INSPECT(idxremap);
    RAD_INSPECT(deadlist);
    RAD_INSPECT(unusedsedgeidx);
    RAD_INSPECT(unusedtedgeidx);
    RAD_INSPECT(sedgecount);
    RAD_INSPECT(tedgecount);
    return 0;
}
}

namespace NRadEngine {
inline void CVertex::MarkAsDead() { id = ~0u; }

template <class V, class E> unsigned int CGraphT<V, E>::Add(const V &newvertex) {
    unsigned int vertex = 0;
    unsigned int vidx = ~0u;
    if (deadlist.Used()) {
        CPair<unsigned int, unsigned int> ddata = deadlist.GetLast();
        vertex = ddata.first;
        vidx = ddata.second;
        deadlist.RemoveLast();
    } else {
        idxremap.Grow(0u);
        vertex = (unsigned int)(idxremap.Used() - 1);
        verts.Grow((const V *)0);
        vidx = (unsigned int)(verts.Used() - 1);
        RAD_ASSERT(vidx != (unsigned int)-1);
    }
    sourceleafs.AddKey(vertex, ~0u);
    targetleafs.AddKey(vertex, ~0u);
    idxremap[vertex] = vidx;
    verts[vidx] = newvertex;
    verts[vidx].id = vertex;
    return vertex;
}

template <class V, class E> void CGraphT<V, E>::Prealloc(CAllocator &alloc, unsigned int nvertices, unsigned int nedges) {
    CMemParmsT<unsigned __int64> vp(nvertices, 0, &alloc);
    CMemParmsT<unsigned __int64> ep(nedges, 0, &alloc);
    verts.Setup(vp, 0);
    sedges.Setup(ep, 0);
    tedges.Setup(ep, 0);
    sourceleafs.Setup(vp);
    targetleafs.Setup(vp);
    idxremap.Setup(vp);
    deadlist.Setup(vp);
}

template <class V, class E> void CGraphT<V, E>::Remove(unsigned int vertex) {
    const unsigned int vidx = idxremap[vertex];
    if (verts[vidx].Dead())
        return;
    Unlink(vertex);
    const unsigned __int64 sidx = sourceleafs.FindKey(vertex);
    const unsigned __int64 tidx = targetleafs.FindKey(vertex);
    if (sidx != (unsigned __int64)-1)
        sourceleafs.RemoveKeyAt(vertex, sidx);
    if (tidx != (unsigned __int64)-1)
        targetleafs.RemoveKeyAt(vertex, tidx);
    verts[vidx].MarkAsDead();
    deadlist.Grow(CPair<unsigned int, unsigned int>(vertex, vidx));
}

template <class V, class E> void CGraphT<V, E>::Unlink(unsigned int vertexhandle) {
    const unsigned int vidx = idxremap[vertexhandle];
    V &vert = verts[vidx];
    if (vert.Dead())
        return;
    unsigned int iter = vert.targethead;
    while (iter != ~0u) {
        E &edge = tedges[iter];
        iter = edge.nextedge;
        const unsigned int target = edge.vhandle;
        Unlink(vertexhandle, target);
    }
    iter = vert.sourcehead;
    while (iter != ~0u) {
        E &edge = sedges[iter];
        iter = edge.nextedge;
        const unsigned int source = edge.vhandle;
        Unlink(source, vertexhandle);
    }
}

template <class V, class E>
void CGraphT<V, E>::UnlinkEdge(unsigned int vert, unsigned int toremove, unsigned int toremoveprev, unsigned int &edgeshead, CTableXT<E> &edges,
                               unsigned int &unusedhead, CMap<unsigned int, unsigned int> &leafs, unsigned int &edgecount) {
    E &edge = edges[toremove];
    if (toremove == edgeshead)
        edgeshead = edge.nextedge;
    else if (toremoveprev == ~0u)
        edgeshead = edge.nextedge;
    else {
        E &prevedge = edges[toremoveprev];
        prevedge.nextedge = edge.nextedge;
    }
    edge.vhandle = ~0u;
    edge.nextedge = unusedhead == (unsigned __int64)-1 ? ~0u : unusedhead;
    unusedhead = toremove;
    if (edgeshead == ~0u && leafs.FindKey(vert) == (unsigned __int64)-1)
        leafs.AddKey(vert, ~0u);
    edgecount--;
}

template <class V, class E> void CGraphT<V, E>::Unlink(unsigned int source, unsigned int target) {
    const unsigned int svidx = idxremap[source];
    const unsigned int tvidx = idxremap[target];
    V &svert = verts[svidx];
    V &tvert = verts[tvidx];
    if (svert.Dead() || tvert.Dead())
        return;
    unsigned int found = 0;
    unsigned int iter = svert.targethead;
    unsigned int previter = ~0u;
    while (iter != ~0u) {
        E &edge = tedges[iter];
        if (edge.vhandle == target) {
            found = 1;
            UnlinkEdge(source, iter, previter, svert.targethead, tedges, unusedtedgeidx, targetleafs, tedgecount);
            break;
        }
        previter = iter;
        iter = edge.nextedge;
    }
    if (!found)
        return;
    iter = tvert.sourcehead;
    previter = ~0u;
    while (iter != ~0u) {
        E &edge = sedges[iter];
        if (edge.vhandle == source) {
            UnlinkEdge(target, iter, previter, tvert.sourcehead, sedges, unusedsedgeidx, sourceleafs, sedgecount);
            break;
        }
        previter = iter;
        iter = edge.nextedge;
    }
}
}

namespace NRadEngine {
template <class V, class E> class CGraphT<V, E>::CIterator {
public:
    CGraphT<V, E> *graph;
    unsigned int ehandle;
    EIteratorType iteratortype;
    CIterator(unsigned int handle, CGraphT<V, E> *g) : graph(g), ehandle(handle), iteratortype(eTargetIterator) {}
    CIterator(const CIterator &o) : graph(o.graph), ehandle(o.ehandle), iteratortype(o.iteratortype) {}
    const E &Edge() const {
        return iteratortype == eTargetIterator ? static_cast<const CGraphT<V, E> *>(graph)->TargetEdge(ehandle)
                                               : static_cast<const CGraphT<V, E> *>(graph)->SourceEdge(ehandle);
    }
    unsigned int operator!=(const CIterator &o) const { return ehandle != o.ehandle; }
    V &operator*() {
        const E &edge = iteratortype == eTargetIterator ? static_cast<const CGraphT<V, E> *>(graph)->TargetEdge(ehandle)
                                                        : static_cast<const CGraphT<V, E> *>(graph)->SourceEdge(ehandle);
        return graph->Vertex(edge.Vertex());
    }
    V *operator->() {
        const E &edge = iteratortype == eTargetIterator ? static_cast<const CGraphT<V, E> *>(graph)->TargetEdge(ehandle)
                                                        : static_cast<const CGraphT<V, E> *>(graph)->SourceEdge(ehandle);
        return &graph->Vertex(edge.Vertex());
    }
    CIterator &operator++() {
        const E &edge = iteratortype == eTargetIterator ? static_cast<const CGraphT<V, E> *>(graph)->TargetEdge(ehandle)
                                                        : static_cast<const CGraphT<V, E> *>(graph)->SourceEdge(ehandle);
        ehandle = edge.NextEdge();
        return *this;
    }
};
template <class V, class E> inline typename CGraphT<V, E>::CIterator CGraphT<V, E>::EndIter() { return CIterator(~0u, nullptr); }
template <class V, class E> inline typename CGraphT<V, E>::CIterator CGraphT<V, E>::BeginIter(const V &vertex, EIteratorType type) const {
    const unsigned int head = type == eTargetIterator ? vertex.TargetHead() : vertex.SourceHead();
    if (head != ~0u) {
        CIterator iter(head, const_cast<CGraphT<V, E> *>(this));
        iter.iteratortype = type;
        return iter;
    } else {
        CIterator iter = EndIter();
        iter.iteratortype = type;
        return iter;
    }
}
template <class V, class E> inline const V &CGraphT<V, E>::Vertex(unsigned int handle) const { RAD_ASSERT(handle != (unsigned int)-1); const unsigned int vidx = idxremap[handle]; RAD_ASSERT(vidx != (unsigned int)-1); return verts[vidx]; }
template <class V, class E> inline V &CGraphT<V, E>::Vertex(unsigned int handle) { RAD_ASSERT(handle != (unsigned int)-1); const unsigned int vidx = idxremap[handle]; RAD_ASSERT(vidx != (unsigned int)-1); return verts[vidx]; }
template <class V, class E> inline const E &CGraphT<V, E>::SourceEdge(unsigned int handle) const { RAD_ASSERT(handle != (unsigned int)-1); return sedges[handle]; }
template <class V, class E> inline const E &CGraphT<V, E>::TargetEdge(unsigned int handle) const { RAD_ASSERT(handle != (unsigned int)-1); return tedges[handle]; }
template <class V, class E> inline unsigned int CGraphT<V, E>::IsSourceLeaf(unsigned int handle) const { RAD_ASSERT(sourceleafs.Sorted()); return sourceleafs.FindKey(handle) != (unsigned __int64)-1; }
template <class V, class E> inline unsigned int CGraphT<V, E>::IsTargetLeaf(unsigned int handle) const { return targetleafs.FindKey(handle) != (unsigned __int64)-1; }
template <class V, class E> unsigned int CGraphT<V, E>::GetLink(const V &source, const V &target, EIteratorType type) const {
    if (source.Dead() || target.Dead())
        return ~0u;
    unsigned int iter;
    unsigned int vhandle;
    const CTableXT<E> *edges;
    if (type == eTargetIterator) {
        iter = source.targethead;
        edges = &tedges;
        vhandle = target.ID();
    } else {
        iter = target.sourcehead;
        edges = &sedges;
        vhandle = source.ID();
    }
    while (iter != ~0u) {
        const E &edge = (*edges)[iter];
        if (edge.vhandle == vhandle)
            return iter;
        iter = edge.nextedge;
    }
    return ~0u;
}
template <class V, class E>
unsigned int CGraphT<V, E>::Link(unsigned int source, unsigned int target, unsigned int allowmultiple, unsigned int *tedge, unsigned int *sedge) {
    RAD_ASSERT(target != ~0u && source != ~0u);
    const unsigned int svidx = idxremap[source];
    const unsigned int tvidx = idxremap[target];
    RAD_ASSERT(svidx != ~0u && tvidx != ~0u);
    unsigned int tedgehandle = ~0u;
    unsigned int sedgehandle = ~0u;
    V &svert = verts[svidx];
    V &tvert = verts[tvidx];
    if (!allowmultiple) {
        const unsigned int tlink = GetLink(svert, tvert, eTargetIterator);
        if (tlink != ~0u) {
            const unsigned int slink = GetLink(svert, tvert, eSourceIterator);
            RAD_ASSERT(slink != ~0u);
            if (tedge)
                *tedge = tlink;
            if (sedge)
                *sedge = slink;
            return 0;
        }
    }
    if (!svert.Dead() && !tvert.Dead()) {
        if (tvert.sourcehead == ~0u) {
            const unsigned __int64 at = sourceleafs.FindKey(target);
            if (at != (unsigned __int64)-1)
                sourceleafs.RemoveKeyAt(target, at);
        }
        if (svert.targethead == ~0u) {
            const unsigned __int64 at = targetleafs.FindKey(source);
            if (at != (unsigned __int64)-1)
                targetleafs.RemoveKeyAt(source, at);
        }
        tedgehandle = AddTargetEdge(svert, tvert);
        sedgehandle = AddSourceEdge(tvert, svert);
    }
    if (tedge)
        *tedge = tedgehandle;
    if (sedge)
        *sedge = sedgehandle;
    return 1;
}
template <class V, class E> inline unsigned __int64 CGraphT<V, E>::VertexCount() const { return verts.Used(); }
template <class V, class E> inline unsigned __int64 CGraphT<V, E>::AliveVertexCount() const { return verts.Used() - deadlist.Used(); }
}

namespace NRadEngine {
template <class V, class E> inline E &CGraphT<V, E>::SourceEdge_(unsigned int handle) const { RAD_ASSERT(handle != (unsigned int)-1); return sedges[handle]; }
template <class V, class E> inline E &CGraphT<V, E>::TargetEdge_(unsigned int handle) const { RAD_ASSERT(handle != (unsigned int)-1); return tedges[handle]; }
template <class V, class E> inline unsigned int CGraphT<V, E>::IsSourceLeaf(unsigned int handle) {
    sourceleafs.Prepare();
    return sourceleafs.FindKey(handle) != (unsigned __int64)-1;
}
template <class V, class E> inline unsigned int CGraphT<V, E>::IsTargetLeaf(unsigned int handle) {
    targetleafs.Prepare();
    return targetleafs.FindKey(handle) != (unsigned __int64)-1;
}
template <class V, class E> void CGraphT<V, E>::UnlinkSource(unsigned int vertexhandle, unsigned int edgehandle) {
    const unsigned int vidx = idxremap[vertexhandle];
    V &vert = verts[vidx];
    if (vert.Dead())
        return;
    unsigned int iter = vert.sourcehead;
    unsigned int previter = ~0u;
    while (iter != ~0u) {
        if (iter == edgehandle) {
            UnlinkEdge(vertexhandle, iter, previter, vert.sourcehead, sedges, unusedsedgeidx, sourceleafs, sedgecount);
            break;
        }
        previter = iter;
        iter = sedges[iter].nextedge;
    }
}
template <class V, class E> void CGraphT<V, E>::UnlinkTarget(unsigned int vertexhandle, unsigned int edgehandle) {
    const unsigned int vidx = idxremap[vertexhandle];
    V &vert = verts[vidx];
    if (vert.Dead())
        return;
    unsigned int iter = vert.targethead;
    unsigned int previter = ~0u;
    while (iter != ~0u) {
        if (iter == edgehandle) {
            UnlinkEdge(vertexhandle, iter, previter, vert.targethead, tedges, unusedtedgeidx, targetleafs, tedgecount);
            break;
        }
        previter = iter;
        iter = tedges[iter].nextedge;
    }
}
}

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cmemparms.h"
namespace NRadEngine {
template <class V, class E> unsigned int CGraphT<V, E>::GetNewTargetEdge() {
    unsigned int idx = ~0u;
    if (unusedtedgeidx != ~0u) {
        idx = unusedtedgeidx;
        unusedtedgeidx = tedges[unusedtedgeidx].nextedge;
        if (unusedtedgeidx == tedges.Used())
            unusedtedgeidx = ~0u;
    } else {
        tedges.Grow((const E *)0);
        idx = (unsigned int)(tedges.Used() - 1);
    }
    tedges[idx] = E();
    ++tedgecount;
    return idx;
}
template <class V, class E> unsigned int CGraphT<V, E>::GetNewSourceEdge() {
    unsigned int idx = ~0u;
    if (unusedsedgeidx != ~0u) {
        idx = unusedsedgeidx;
        unusedsedgeidx = sedges[unusedsedgeidx].nextedge;
        if (unusedsedgeidx == sedges.Used())
            unusedsedgeidx = ~0u;
    } else {
        sedges.Grow((const E *)0);
        idx = (unsigned int)(sedges.Used() - 1);
    }
    sedges[idx] = E();
    ++sedgecount;
    return idx;
}
template <class V, class E> CGraphT<V, E>::CGraphT()
    : verts(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      sedges(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      tedges(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      sourceleafs(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      targetleafs(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      idxremap(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      deadlist(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      unusedsedgeidx(~0u), unusedtedgeidx(~0u), sedgecount(0), tedgecount(0) {
    sourceleafs.SetExpansion(32);
    targetleafs.SetExpansion(32);
}
}

namespace NRadEngine {
template <class V, class E> inline const CMap<unsigned int, unsigned int> &CGraphT<V, E>::SourceLeafs() const { return sourceleafs; }
template <class V, class E> inline void CGraphT<V, E>::Reset(unsigned int dealloc) {
    dealloc ? verts.Reset() : verts.RemoveAll();
    dealloc ? sedges.Reset() : sedges.RemoveAll();
    dealloc ? tedges.Reset() : tedges.RemoveAll();
    sourceleafs.RemoveAllKeys();
    targetleafs.RemoveAllKeys();
    idxremap.Reset(0, dealloc ? 0 : idxremap.Allocated());
    deadlist.Reset(0, dealloc ? 0 : deadlist.Allocated());
    unusedsedgeidx = ~0u;
    unusedtedgeidx = ~0u;
    sedgecount = 0;
    tedgecount = 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
namespace NRadEngine {
template <class V, class E> int CGraphT<V, E>::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, verts, RAD_SYM("verts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sedges, RAD_SYM("sedges")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tedges, RAD_SYM("tedges")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sourceleafs, RAD_SYM("sourceleafs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, targetleafs, RAD_SYM("targetleafs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, idxremap, RAD_SYM("idxremap")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deadlist, RAD_SYM("deadlist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, unusedsedgeidx, RAD_SYM("unusedsedgeidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, unusedtedgeidx, RAD_SYM("unusedtedgeidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sedgecount, RAD_SYM("sedgecount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tedgecount, RAD_SYM("tedgecount")));
    return 0;
}
}

namespace NRadEngine {
template <class V, class E> unsigned int CGraphT<V, E>::AddSourceEdge(V &v0, V &v1)
{
    unsigned int edgehandle = GetNewSourceEdge();
    RAD_ASSERT(edgehandle != (unsigned int)-1);
    E &edge = sedges[edgehandle];
    edge.vhandle = v1.id;
    edge.nextedge = (unsigned int)-1;
    if (v0.sourcehead == (unsigned int)-1) {
        v0.sourcehead = edgehandle;
    } else {
        unsigned int cur = v0.sourcehead;
        while (true) {
            E &e = sedges[cur];
            if (e.nextedge == (unsigned int)-1) {
                e.nextedge = edgehandle;
                break;
            }
            cur = e.nextedge;
        }
    }
    return edgehandle;
}
template <class V, class E> unsigned int CGraphT<V, E>::AddTargetEdge(V &v0, V &v1)
{
    unsigned int edgehandle = GetNewTargetEdge();
    RAD_ASSERT(edgehandle != (unsigned int)-1);
    E &edge = tedges[edgehandle];
    edge.vhandle = v1.id;
    edge.nextedge = (unsigned int)-1;
    if (v0.targethead == (unsigned int)-1) {
        v0.targethead = edgehandle;
    } else {
        unsigned int cur = v0.targethead;
        while (true) {
            E &e = tedges[cur];
            if (e.nextedge == (unsigned int)-1) {
                e.nextedge = edgehandle;
                break;
            }
            cur = e.nextedge;
        }
    }
    return edgehandle;
}
}

namespace NRadEngine {
}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
inline int CEdge::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, vhandle, RAD_SYM("vhandle")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, nextedge, RAD_SYM("nextedge")));
    return 0;
}
}

inline unsigned int NRadEngine::CEdge::NextEdge() const { return nextedge; }
inline unsigned int NRadEngine::CEdge::Vertex() const { return vhandle; }
inline unsigned int NRadEngine::CVertex::ID() const { return id; }
inline unsigned int NRadEngine::CVertex::SourceHead() const { return sourcehead; }
inline unsigned int NRadEngine::CVertex::TargetHead() const { return targethead; }
