#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CUpdateLists; }
namespace NRadEngine {
class C3DSceneGraph {
public:
    struct SOrderedList {
    public:
        unsigned short offset = 0;
        unsigned short count = 0;
    };
    struct SNode {
    public:
        unsigned short siblingidx = 0xffff;
        unsigned short childidx = 0xffff;
        unsigned short parentidx = 0xffff;
    };
    ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > status;
    ::NRadEngine::CSimpleTable<::NRadEngine::CTransfQS> ctrs;
    ::NRadEngine::CSimpleTable<::NRadEngine::C34Matrix> transforms;
    ::NRadEngine::CSimplePool<::NRadEngine::C3DSceneGraph::SNode,unsigned short> tree;
    ::NRadEngine::CSimpleTable<::NRadEngine::C3DSceneGraph::SOrderedList> orderedlists;
    ::NRadEngine::CSimpleTable<unsigned short> orderedindices;
    ::NRadEngine::CFlagsT<unsigned __int64,1> opts;
    ::NRadEngine::CUpdateLists * updatelists;
    ::NRadEngine::CSpinLockPtr scenelock;
    ::NRadEngine::TTaskGroup taskgroup;
    unsigned short rootnodeidx;
    ::NRadEngine::SPad<6> padding;
protected:
    void InitNode(unsigned short);
    void UnlinkNodeFromParentInternal(unsigned short);
    void RebuildOrderedLists();
public:
    C3DSceneGraph() : opts(0), updatelists(0), scenelock(), taskgroup(), rootnodeidx(0xffff), padding(0) {}
    ~C3DSceneGraph() {}
    void Initialize();
    void Shutdown();
    unsigned short AddNode();
    void RemoveNode(unsigned short);
    void LinkNodeToParent(unsigned short, unsigned short);
    void UnlinkNodeFromParent(unsigned short);
    void FlattenGraph();
    void LockWorldTransform();
    void UnlockWorldTransform();
    unsigned int WorldTransformLocked() const;
    void SignalReset();
    unsigned short ChildIdx(unsigned short) const;
    unsigned short ParentIdx(unsigned short) const;
    unsigned short SiblingIdx(unsigned short) const;
    unsigned int HasChildren(unsigned short) const;
    unsigned __int64 NodeCount() const;
    unsigned int NodeInUse(unsigned short) const;
    const ::NRadEngine::CTransfQS & Local(unsigned short) const;
    ::NRadEngine::CTransfQS & Local(unsigned short);
    const ::NRadEngine::C34Matrix & Transform(unsigned short) const;
    ::NRadEngine::C34Matrix & Transform(unsigned short);
    ::NRadEngine::CUpdateLists & UpdateLists();
    const ::NRadEngine::CUpdateLists & UpdateLists() const;
    unsigned short RootNodeIdx() const;
};
}
static_assert(sizeof(::NRadEngine::C3DSceneGraph) == 320, "sizeof NRadEngine::C3DSceneGraph");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, status) == 0, "offsetof NRadEngine::C3DSceneGraph::status");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, ctrs) == 32, "offsetof NRadEngine::C3DSceneGraph::ctrs");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, transforms) == 64, "offsetof NRadEngine::C3DSceneGraph::transforms");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, tree) == 96, "offsetof NRadEngine::C3DSceneGraph::tree");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, orderedlists) == 208, "offsetof NRadEngine::C3DSceneGraph::orderedlists");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, orderedindices) == 240, "offsetof NRadEngine::C3DSceneGraph::orderedindices");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, opts) == 272, "offsetof NRadEngine::C3DSceneGraph::opts");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, updatelists) == 280, "offsetof NRadEngine::C3DSceneGraph::updatelists");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, scenelock) == 288, "offsetof NRadEngine::C3DSceneGraph::scenelock");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, taskgroup) == 304, "offsetof NRadEngine::C3DSceneGraph::taskgroup");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, rootnodeidx) == 312, "offsetof NRadEngine::C3DSceneGraph::rootnodeidx");
static_assert(offsetof(::NRadEngine::C3DSceneGraph, padding) == 314, "offsetof NRadEngine::C3DSceneGraph::padding");
static_assert(sizeof(::NRadEngine::C3DSceneGraph::SNode) == 6, "sizeof NRadEngine::C3DSceneGraph::SNode");
static_assert(offsetof(::NRadEngine::C3DSceneGraph::SNode, siblingidx) == 0, "offsetof NRadEngine::C3DSceneGraph::SNode::siblingidx");
static_assert(offsetof(::NRadEngine::C3DSceneGraph::SNode, childidx) == 2, "offsetof NRadEngine::C3DSceneGraph::SNode::childidx");
static_assert(offsetof(::NRadEngine::C3DSceneGraph::SNode, parentidx) == 4, "offsetof NRadEngine::C3DSceneGraph::SNode::parentidx");
static_assert(sizeof(::NRadEngine::C3DSceneGraph::SOrderedList) == 4, "sizeof NRadEngine::C3DSceneGraph::SOrderedList");
static_assert(offsetof(::NRadEngine::C3DSceneGraph::SOrderedList, offset) == 0, "offsetof NRadEngine::C3DSceneGraph::SOrderedList::offset");
static_assert(offsetof(::NRadEngine::C3DSceneGraph::SOrderedList, count) == 2, "offsetof NRadEngine::C3DSceneGraph::SOrderedList::count");
#include "engine/libs/numerics/c34matrix.h"

namespace NRadEngine {
inline void C3DSceneGraph::LockWorldTransform() { opts.SetTo(1, 1); }
inline void C3DSceneGraph::UnlockWorldTransform() { opts.SetTo(1, 0); }
}

#include "engine/libs/numerics/ctransf.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline CTransfQS &C3DSceneGraph::Local(unsigned short i) { return ctrs[i]; }
inline C34Matrix &C3DSceneGraph::Transform(unsigned short i) { RAD_ASSERT(!WorldTransformLocked()); return transforms[i]; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned short C3DSceneGraph::RootNodeIdx() const { return rootnodeidx; }
}

inline unsigned int NRadEngine::C3DSceneGraph::WorldTransformLocked() const { return opts.True(1); }
