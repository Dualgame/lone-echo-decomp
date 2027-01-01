#include <stddef.h>
#include "scene/c3dscenegraph.h"
#include "numerics/cmath.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include <new>
#include "essentials/cglobal.h"
namespace NRadEngine { class C3DSceneGraph; }
namespace NRadEngine {
struct S3DSceneGraphFlattenTask {
    static const unsigned __int64 kMinNodesPerTask;
    ::NRadEngine::C3DSceneGraph * sg;
    const unsigned short * indices;
    unsigned __int64 numnodes;
    static void RunTask(::NRadEngine::C3DSceneGraph *, const unsigned short *, unsigned __int64);
    void Main();
};
}
static_assert(sizeof(::NRadEngine::S3DSceneGraphFlattenTask) == 24, "sizeof NRadEngine::S3DSceneGraphFlattenTask");
static_assert(offsetof(::NRadEngine::S3DSceneGraphFlattenTask, sg) == 0, "offsetof NRadEngine::S3DSceneGraphFlattenTask::sg");
static_assert(offsetof(::NRadEngine::S3DSceneGraphFlattenTask, indices) == 8, "offsetof NRadEngine::S3DSceneGraphFlattenTask::indices");
static_assert(offsetof(::NRadEngine::S3DSceneGraphFlattenTask, numnodes) == 16, "offsetof NRadEngine::S3DSceneGraphFlattenTask::numnodes");
#include "essentials/utils.h"
#include "essentials/cmemorycontext.h"
#include "scene/cupdatelists.h"
#include "engine/libs/numerics/c34matrix.h"
#include "numerics/csphere.h"
#include "numerics/cquaternion.h"

namespace NRadEngine {
static void MatrixMultiply(const C34Matrix *__restrict lhs, const C34Matrix *__restrict rhs, C34Matrix *__restrict result) {
    result->a0 = rhs->a0 * lhs->a0 + rhs->b0 * lhs->a1 + rhs->c0 * lhs->a2;
    result->b0 = rhs->a0 * lhs->b0 + rhs->b0 * lhs->b1 + rhs->c0 * lhs->b2;
    result->c0 = rhs->a0 * lhs->c0 + rhs->b0 * lhs->c1 + rhs->c0 * lhs->c2;
    result->d0 = rhs->a0 * lhs->d0 + rhs->b0 * lhs->d1 + rhs->c0 * lhs->d2 + rhs->d0;
    result->a1 = rhs->a1 * lhs->a0 + rhs->b1 * lhs->a1 + rhs->c1 * lhs->a2;
    result->b1 = rhs->a1 * lhs->b0 + rhs->b1 * lhs->b1 + rhs->c1 * lhs->b2;
    result->c1 = rhs->a1 * lhs->c0 + rhs->b1 * lhs->c1 + rhs->c1 * lhs->c2;
    result->d1 = rhs->a1 * lhs->d0 + rhs->b1 * lhs->d1 + rhs->c1 * lhs->d2 + rhs->d1;
    result->a2 = rhs->a2 * lhs->a0 + rhs->b2 * lhs->a1 + rhs->c2 * lhs->a2;
    result->b2 = rhs->a2 * lhs->b0 + rhs->b2 * lhs->b1 + rhs->c2 * lhs->b2;
    result->c2 = rhs->a2 * lhs->c0 + rhs->b2 * lhs->c1 + rhs->c2 * lhs->c2;
    result->d2 = rhs->a2 * lhs->d0 + rhs->b2 * lhs->d1 + rhs->c2 * lhs->d2 + rhs->d2;
}
}

namespace NRadEngine {

void S3DSceneGraphFlattenTask::RunTask(C3DSceneGraph *sg, const unsigned short *indices, unsigned __int64 numnodes) {
    for (unsigned __int64 i = 0; i < numnodes; ++i) {
        const unsigned short idx = indices[i];
        C34Matrix mat(sg->ctrs[idx]);
        C3DSceneGraph::SNode node = sg->tree[idx];
        if (node.parentidx == 0xffff) {
            sg->transforms[idx] = mat;
        } else {
            C34Matrix *parentmat = &sg->transforms[node.parentidx];
            MatrixMultiply(&mat, parentmat, &sg->transforms[idx]);
        }
    }
}
}

namespace NRadEngine {
inline void S3DSceneGraphFlattenTask::Main() { RunTask(sg, indices, numnodes); }
}

namespace NRadEngine {
void C3DSceneGraph::InitNode(unsigned short idx) {
    ctrs[idx] = CTransfQS(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    transforms[idx] = C34Matrix();
    status[idx] = CFlagsT<unsigned int, 1>(0);
    tree[idx] = SNode();
}
}

namespace NRadEngine {
void C3DSceneGraph::UnlinkNodeFromParentInternal(unsigned short idx) {
    unsigned short parent = tree[idx].parentidx;
    if (parent == 0xffff) return;
    if (tree[parent].childidx == idx) {
        tree[parent].childidx = tree[idx].siblingidx;
        tree[idx].parentidx = 0xffff;
        tree[idx].siblingidx = 0xffff;
        return;
    }
    unsigned short prev = tree[parent].childidx;
    unsigned short curr = tree[prev].siblingidx;
    while (curr != idx) {
        prev = curr;
        curr = tree[curr].siblingidx;
        if (curr == 0xffff) return;
    }
    tree[prev].siblingidx = tree[idx].siblingidx;
    tree[idx].parentidx = 0xffff;
    tree[idx].siblingidx = 0xffff;
    opts.Set(2);
}
}

namespace NRadEngine {
void C3DSceneGraph::RebuildOrderedLists() {
    if (opts.False(2))
        return;
    CSpinLocker slock_(scenelock, 0, 1);
    orderedlists.SetUsed(0);
    orderedindices.SetUsed(0);
    for (unsigned short nodeidx = 0, ilast = tree.LastUsed(); nodeidx <= ilast; ++nodeidx) {
        if (!tree.InUse(nodeidx))
            continue;
        unsigned __int64 depth = 0;
        unsigned short parentidx = tree[nodeidx].parentidx;
        while (parentidx != 0xffff) {
            if (depth >= 0xff) {
                do {} while (0);
                break;
            }
            ++depth;
            parentidx = tree[parentidx].parentidx;
        }
        if (depth >= orderedlists.Used()) {
            SOrderedList newlist;
            if (orderedlists.Used() > 0)
                newlist.offset = orderedlists.GetLast().offset + orderedlists.GetLast().count;
            for (unsigned __int64 i = orderedlists.Used(); i <= depth; ++i)
                orderedlists.Grow(newlist);
        }
        orderedindices.Grow();
        unsigned short tempidx = nodeidx;
        for (unsigned __int64 listidx = depth; listidx < orderedlists.Used(); ++listidx) {
            if (listidx == depth || orderedlists[listidx].count > 0) {
                const unsigned short orderedidx = orderedlists[listidx].offset + orderedlists[listidx].count;
                swap(orderedindices[orderedidx], tempidx);
            }
            if (listidx != depth)
                orderedlists[listidx].offset++;
        }
        orderedlists[depth].count++;
    }
    opts.Clear(2);
}
}

namespace NRadEngine {
void C3DSceneGraph::Initialize() {
    status.Init(60000, 0, CMemoryContext::CurrentPtr());
    ctrs.Init(60000, 0, CMemoryContext::CurrentPtr());
    transforms.Init(60000, 0, CMemoryContext::CurrentPtr());
    tree.Initialize(60000, CMemoryContext::CurrentPtr());
    orderedindices.Init(60000, 0, CMemoryContext::CurrentPtr());
    orderedlists.Init(255, 0, CMemoryContext::CurrentPtr());
    status.SetUsed(60000);
    ctrs.SetUsed(60000);
    transforms.SetUsed(60000);
    for (unsigned short i = 0; i < 60000; ++i)
        InitNode(i);
    updatelists = RAD_NEW(CUpdateLists)();
    updatelists->Initialize();
    rootnodeidx = AddNode();
}
}

namespace NRadEngine {
void C3DSceneGraph::Shutdown() {
    status.Reset(0);
    ctrs.Reset(0);
    transforms.Reset(0);
    tree.Shutdown();
    orderedindices.Reset(0);
    orderedlists.Reset(0);
    if (updatelists)
        updatelists->Shutdown();
    RAD_DELETE(updatelists);
    updatelists = 0;
}
}

namespace NRadEngine {
unsigned short C3DSceneGraph::AddNode() {
    CSpinLocker guard(scenelock, 0, 1);
    unsigned short idx = tree.Grow();
    InitNode(idx);
    opts.Set(2);
    return idx;
}
}

namespace NRadEngine {
void C3DSceneGraph::RemoveNode(unsigned short nodeidx) {
    if (nodeidx == 0xffff)
        return;
    CSpinLocker locker(scenelock, 0, 1);
    UnlinkNodeFromParentInternal(nodeidx);
    tree.Free(nodeidx);
}
}

namespace NRadEngine {
void C3DSceneGraph::LinkNodeToParent(unsigned short idx, unsigned short parent) {
    if (idx == 0xffff) return;
    if (parent == 0xffff) {
        UnlinkNodeFromParent(idx);
        return;
    }
    CSpinLocker guard(scenelock, 0, 1);
    if (tree[idx].parentidx != 0xffff) UnlinkNodeFromParentInternal(idx);
    tree[idx].parentidx = parent;
    unsigned short first = tree[parent].childidx;
    if (first == 0xffff) {
        tree[parent].childidx = idx;
        tree[idx].siblingidx = 0xffff;
        return;
    }
    tree[idx].siblingidx = first;
    tree[parent].childidx = idx;
    opts.Set(2);
}
}

namespace NRadEngine {
void C3DSceneGraph::UnlinkNodeFromParent(unsigned short childidx) {
    if (childidx != 0xffff) {
        CSpinLocker slock_(*scenelock, 0, 1);
        UnlinkNodeFromParentInternal(childidx);
    }
}
}

namespace NRadEngine {
void C3DSceneGraph::FlattenGraph() {
    RebuildOrderedLists();

    CThreadData<CTaskKernel, 0> kernel;
    CGlobal<CTaskScheduler> taskscheduler(0);
    const unsigned __int64 nodespertask = (unsigned int)taskscheduler->kernels.Used() + 1;

    for (C3DSceneGraph::SOrderedList &list : orderedlists) {
        if (list.count == 0)
            continue;
        if (list.count < 50) {
            S3DSceneGraphFlattenTask::RunTask(this, &orderedindices[list.offset], list.count);
        } else {
            const unsigned __int64 numnodespertask =
                CMath::Max((list.count + nodespertask - 1) / nodespertask, (unsigned __int64)50);
            unsigned __int64 j = 0;
            while (j < list.count) {
                S3DSceneGraphFlattenTask task;
                task.sg = this;
                task.indices = &orderedindices[list.offset + j];
                task.numnodes = CMath::Min(list.count - j, numnodespertask);
                while (!taskscheduler->WriteTask(task, &taskgroup, 0, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                                                "Flatten Scene Graph Task", 0x800000ff)
                            .Valid()) {
                    kernel->ExecuteTask(0);
                }
                j += task.numnodes;
            }
            kernel->SyncOnGroup(&taskgroup, eTaskGroupSyncGroupOnly, "<sync>");
        }
    }
}
}

namespace NRadEngine {
CUpdateLists &C3DSceneGraph::UpdateLists() { return *updatelists; }
}
