#include "engine/libs/animation/canimcommandbuffer.h"
#include <stddef.h>
#include "animation/canimcommandbuffer.h"
#include "animation/canimposestack.h"
#include "animation/data/skeletontypes.h"
#include "engine/libs/animation/canimposestack.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { struct STreeEntry; }
namespace NRadEngine {
struct STreeEntry {
public:
    ::NRadEngine::SAnimCmdEntry cmd;
    unsigned int parent;
    unsigned int indexinparent;
    unsigned int children[3];
    unsigned int numchildren;
    const ::NRadEngine::CAnimSampleMask * mask;
    const ::NRadEngine::CAnimSampleMask * rmask;
};
}
static_assert(sizeof(::NRadEngine::STreeEntry) == 56, "sizeof NRadEngine::STreeEntry");
static_assert(offsetof(::NRadEngine::STreeEntry, cmd) == 0, "offsetof NRadEngine::STreeEntry::cmd");
static_assert(offsetof(::NRadEngine::STreeEntry, parent) == 16, "offsetof NRadEngine::STreeEntry::parent");
static_assert(offsetof(::NRadEngine::STreeEntry, indexinparent) == 20, "offsetof NRadEngine::STreeEntry::indexinparent");
static_assert(offsetof(::NRadEngine::STreeEntry, children) == 24, "offsetof NRadEngine::STreeEntry::children");
static_assert(offsetof(::NRadEngine::STreeEntry, numchildren) == 36, "offsetof NRadEngine::STreeEntry::numchildren");
static_assert(offsetof(::NRadEngine::STreeEntry, mask) == 40, "offsetof NRadEngine::STreeEntry::mask");
static_assert(offsetof(::NRadEngine::STreeEntry, rmask) == 48, "offsetof NRadEngine::STreeEntry::rmask");
namespace NRadEngine {
struct STreeData {
public:
    unsigned int rootidx;
    unsigned int _pad;
    ::NRadEngine::STreeEntry * elements;
    STreeData(unsigned __int64);
    ~STreeData();
};
}
static_assert(sizeof(::NRadEngine::STreeData) == 16, "sizeof NRadEngine::STreeData");
static_assert(offsetof(::NRadEngine::STreeData, rootidx) == 0, "offsetof NRadEngine::STreeData::rootidx");
static_assert(offsetof(::NRadEngine::STreeData, _pad) == 4, "offsetof NRadEngine::STreeData::_pad");
static_assert(offsetof(::NRadEngine::STreeData, elements) == 8, "offsetof NRadEngine::STreeData::elements");
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/safecast.h"

namespace NRadEngine {
STreeData::STreeData(unsigned __int64 count) : rootidx(uint32_(-1)) {
    CThreadData<CStackAllocator, 0> alloc;
    elements = (STreeEntry *)alloc->DirectAlloc(count * sizeof(STreeEntry), 0);
}

template <class T> class CTempStack {
public:
    unsigned __int64 maxsize;
    unsigned __int64 stacksize;
    T *stack;
    CTempStack(unsigned __int64 maxsize_) : maxsize(maxsize_), stacksize(0), stack(0) {
        if (maxsize > 0) {
            CThreadData<CStackAllocator, 0> alloc;
            stack = (T *)alloc->DirectAlloc(maxsize * sizeof(T), 0);
        }
    }
    ~CTempStack() {
        if (stack) {
            CThreadData<CStackAllocator, 0> alloc;
            alloc->DirectFree((const char *)stack, 0);
        }
    }
    void Push(const T &item) {
        RAD_ASSERT(stacksize < maxsize);
        stack[stacksize] = item;
        stacksize++;
    }
    void Pop(unsigned __int64 count) {
        RAD_ASSERT(count <= stacksize);
        stacksize -= count;
    }
    unsigned __int64 Size() const { return stacksize; }
    T &operator[](unsigned __int64 index) {
        RAD_ASSERT(index < stacksize);
        return stack[stacksize - index - 1];
    }
};
}

namespace NRadEngine {
STreeData::~STreeData() {
    CThreadData<CStackAllocator, 0> alloc;
    alloc->DirectFree((const char *)elements, 0);
}
}

namespace NRadEngine {
static const CAnimSampleMask *kUnknownMask = (const CAnimSampleMask *)-1;

static void AddChild(STreeData &out, unsigned int parentidx, unsigned int childidx) {
    STreeEntry &parent = out.elements[parentidx];
    STreeEntry &child = out.elements[childidx];
    parent.children[parent.numchildren] = childidx;
    child.parent = parentidx;
    child.indexinparent = parent.numchildren;
    parent.numchildren++;
    if (parent.mask == 0)
        parent.mask = child.mask;
    else if (child.mask == kUnknownMask || (child.mask != 0 && parent.mask != child.mask))
        parent.mask = kUnknownMask;
}
}

namespace NRadEngine {
static unsigned int MasksCompatible(const STreeEntry &a, const STreeEntry &b) {
    return b.mask == 0 || (b.mask == a.mask && a.mask != kUnknownMask);
}

static unsigned int ShouldRemoveBlend(const STreeData &tree, const CTable<SAnimBlendCmd> &blendcmds, unsigned int blendidx, unsigned int &childtokeep) {
    const STreeEntry &entry = tree.elements[blendidx];
    const float blend = blendcmds[entry.cmd.index].blend;
    childtokeep = (unsigned int)-1;
    switch (entry.cmd.type) {
    case 2: {
        RAD_ASSERT(entry.numchildren == 2);
        const STreeEntry &l = tree.elements[entry.children[0]];
        const STreeEntry &r = tree.elements[entry.children[1]];
        if (CMath::FuzzyCmpEQ(blend, 0.0f, 0.01f) && MasksCompatible(r, l))
            childtokeep = 0;
        else if (CMath::FuzzyCmpEQ(blend, 1.0f, 0.01f) && MasksCompatible(l, r))
            childtokeep = 1;
        break;
    }
    case 3:
        if (CMath::FuzzyCmpEQ(blend, 0.0f, 0.01f))
            childtokeep = 0;
        break;
    case 4:
        break;
    default:
        RAD_ASSERT(false);
        break;
    }
    return childtokeep != (unsigned int)-1;
}
}

namespace NRadEngine {
static void RemoveElement(STreeData &tree, unsigned int elementidx, unsigned int childtokeep) {
    STreeEntry &entry = tree.elements[elementidx];
    const unsigned int childidx = entry.numchildren > 0 ? entry.children[childtokeep] : (unsigned int)-1;
    if (entry.parent != (unsigned int)-1) {
        STreeEntry &parent = tree.elements[entry.parent];
        parent.children[entry.indexinparent] = childidx;
        unsigned int childcursor = 0;
        for (unsigned __int64 i = 0; i < parent.numchildren; i++) {
            const unsigned int curidx = parent.children[i];
            if (curidx != (unsigned int)-1) {
                parent.children[childcursor] = curidx;
                STreeEntry &curchild = tree.elements[curidx];
                curchild.parent = entry.parent;
                curchild.indexinparent = childcursor;
                childcursor++;
            }
        }
        parent.numchildren = childcursor;
    } else {
        RAD_ASSERT(elementidx == tree.rootidx);
        tree.rootidx = childidx;
        if (childidx != (unsigned int)-1) {
            STreeEntry &child = tree.elements[childidx];
            child.parent = (unsigned int)-1;
            child.indexinparent = (unsigned int)-1;
        }
    }
}
}

namespace NRadEngine {
static void BuildCommandTree(const CTable<SAnimCmdEntry> &cmds, const CTable<SAnimSampleCmd> &samplecmds, STreeData &out) {
    const unsigned __int64 numcmds = cmds.Used();
    RAD_ASSERT(numcmds > 0);
    CTempStack<unsigned int> stack(numcmds);
    stack.Push((unsigned int)-1);
    unsigned int cursor = 0;
    for (unsigned int i = 0; i < numcmds; i++) {
        if (cmds[i].type == 0)
            continue;
        STreeEntry &entry = out.elements[cursor];
        entry.cmd = cmds[i];
        entry.numchildren = 0;
        entry.indexinparent = (unsigned int)-1;
        entry.parent = (unsigned int)-1;
        entry.mask = 0;
        entry.rmask = 0;
        switch (cmds[i].type) {
        case 1:
            stack.Push((unsigned int)-1);
            entry.mask = samplecmds[cmds[i].index].samplemask;
            break;
        case 3:
            AddChild(out, cursor, stack[1]);
            AddChild(out, cursor, stack[0]);
            entry.mask = out.elements[stack[1]].mask;
            stack.Pop(1);
            break;
        case 2:
            AddChild(out, cursor, stack[1]);
            AddChild(out, cursor, stack[0]);
            entry.mask = out.elements[stack[1]].mask;
            entry.rmask = out.elements[stack[0]].mask;
            stack.Pop(1);
            break;
        case 4:
            AddChild(out, cursor, stack[2]);
            AddChild(out, cursor, stack[1]);
            AddChild(out, cursor, stack[0]);
            entry.mask = out.elements[stack[2]].mask;
            entry.rmask = out.elements[stack[1]].mask;
            RAD_ASSERT(entry.rmask == out.elements[stack[0]].mask);
            stack.Pop(2);
            break;
        default:
            if (stack[0] != (unsigned int)-1)
                AddChild(out, cursor, stack[0]);
            break;
        }
        stack[0] = cursor;
        cursor++;
    }
    RAD_ASSERT(stack.Size() == 1 || stack.Size() == 2);
    out.rootidx = cursor - 1;
}
}

namespace NRadEngine {
static void OptimizeTree(STreeData &tree, unsigned __int64 numcmds, unsigned int convertsquads, const CTable<SAnimBlendCmd> &blendcmds, const CTable<SAnimSampleCmd> &samplecmds, const CSkeletonData &skeleton) {
    CTempStack<unsigned int> stack(numcmds);
    stack.Push(tree.rootidx);
    CTempStack<const CAnimSampleMask *> maskstack(numcmds);
    maskstack.Push(0);

    const unsigned int purgeblends = 1;
    const unsigned int purgesquadblends = 1;
    const unsigned int purgeik = 1;
    const unsigned int propagatemasks = 0;

    while (stack.Size() > 0) {
        const unsigned int elemidx = stack[0];
        STreeEntry &entry = tree.elements[elemidx];
        const unsigned int type = entry.cmd.type;
        switch (type) {
        case 6: {
            if (purgeik) {
                const unsigned __int64 pidx = entry.parent;
                STreeEntry *parent = pidx != (unsigned int)-1 ? &tree.elements[pidx] : 0;
                if (parent == 0 || (parent->cmd.type != 7 && parent->cmd.type != 8 && parent->cmd.type != 6))
                    RemoveElement(tree, elemidx, 0);
            }
            break;
        }
        case 2:
        case 3:
        case 4: {
            unsigned int childtokeep;
            if (purgeblends && ShouldRemoveBlend(tree, blendcmds, elemidx, childtokeep)) {
                RemoveElement(tree, elemidx, childtokeep);
                entry.numchildren = 1;
                entry.children[0] = entry.children[childtokeep];
                break;
            }
            const STreeEntry &root = entry;
            if (purgesquadblends && type == 4 && convertsquads && root.parent == 0) {
                entry.cmd.type = 2;
                entry.cmd.poseidx = -2;
                entry.numchildren = 2;
                entry.children[1] = entry.children[2];
            }
            if (propagatemasks) {
                const float blend = blendcmds[entry.cmd.index].blend;
                const CAnimSampleMask *mask = maskstack[0];
                if ((type == 4 || type == 2) && CMath::FuzzyCmpEQ(blend, 1.0f, 0.01f)) {
                    CAnimSampleMask *newmask = CAnimPoseStack::RequestTempMask(skeleton);
                    if (mask)
                        newmask->Copy(*mask);
                    else
                        newmask->Flood(1);
                    if (entry.rmask)
                        newmask->InverseCombine(*entry.rmask);
                    maskstack.Push(newmask);
                } else {
                    maskstack.Push(mask);
                }
                maskstack.Push(mask);
                if (type == 4)
                    maskstack.Push(mask);
            }
            break;
        }
        case 1: {
            if (propagatemasks) {
                SAnimSampleCmd &scmd = samplecmds[entry.cmd.index];
                const CAnimSampleMask *mask = maskstack[0];
                if (mask) {
                    if (scmd.samplemask) {
                        CAnimSampleMask *newmask = CAnimPoseStack::RequestTempMask(skeleton);
                        newmask->Copy(*scmd.samplemask);
                        newmask->Combine(*mask);
                        scmd.samplemask = newmask;
                    } else {
                        scmd.samplemask = mask;
                    }
                }
                maskstack.Pop(1);
            }
            break;
        }
        default:
            break;
        }
        stack.Pop(1);
        for (unsigned __int64 i = 0; i < entry.numchildren; i++)
            stack.Push(entry.children[i]);
    }
}
}

namespace NRadEngine {
static unsigned __int64 WriteBackCommandBuffer(const STreeData &tree, SAnimCmdEntry *out, unsigned __int64 numcmds) {
    CTempStack<unsigned int> stack(numcmds);
    stack.Push(tree.rootidx);
    __int64 cursor = numcmds - 1;
    while (stack.Size() > 0) {
        const STreeEntry &entry = tree.elements[stack[0]];
        RAD_ASSERT(cursor != -1);
        RAD_ASSERT(entry.cmd.type != 1 || entry.numchildren == 0);
        out[cursor] = entry.cmd;
        if (entry.cmd.type == 1 && stack.Size() > 1) {
            cursor--;
            out[cursor].type = 0;
            out[cursor].index = 1;
            out[cursor].poseidx = -1;
        }
        cursor--;
        stack.Pop(1);
        for (unsigned __int64 i = 0; i < entry.numchildren; i++)
            stack.Push(entry.children[i]);
    }
    RAD_ASSERT(cursor >= -1);
    if (cursor >= 0) {
        const unsigned __int64 offset = cursor + 1;
        const unsigned __int64 numcmdswritten = numcmds - offset;
        for (unsigned __int64 i = 0; i < numcmdswritten; i++)
            out[i] = out[offset + i];
        numcmds = numcmdswritten;
    }
    return numcmds;
}
}

namespace NRadEngine {
static unsigned int NeedsOptimization(const CTable<SAnimCmdEntry>& cmds, const CSkeletonData& skeleton, SAnimComputePoseContext& context) {
    if (skeleton.jointhierarchy.Used() < 30)
        return 0;
    if (context.mask)
        return 0;
    for (unsigned __int64 i = 0; i < cmds.Used(); i++) {
        unsigned int type = cmds[i].type;
        if (type > 1 && type != 5 && type < 0xb)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CAnimCommandBuffer::RunCommand(unsigned __int64 cmdidx, CAnimPoseStack &posestack) {
    RAD_ASSERT(cmdidx < cmds.Used());
    const SAnimCmdEntry &cmd = cmds[cmdidx];
    switch (cmd.type) {
    case 0:
        RAD_ASSERT(cmd.index != (unsigned int)-1);
        posestack.Push(cmd.index);
        break;
    case 1: {
        SAnimSampleCmd &scmd = samplecmds[cmd.index];
        posestack.Sample(scmd.context, *scmd.anim, scmd.samplemask, cmd.poseidx);
        break;
    }
    case 2: {
        const SAnimBlendCmd &bcmd = blendcmds[cmd.index];
        posestack.BlendPoses(bcmd.blend, cmd.poseidx, bcmd.right);
        if (bcmd.pop)
            posestack.Pop(1);
        break;
    }
    case 3: {
        const SAnimBlendCmd &bcmd = blendcmds[cmd.index];
        posestack.AddPoses(bcmd.blend, cmd.poseidx, bcmd.right);
        if (bcmd.pop)
            posestack.Pop(1);
        break;
    }
    case 4: {
        const SAnimBlendCmd &bcmd = blendcmds[cmd.index];
        posestack.SquadBlendPoses(bcmd.blend, cmd.poseidx, bcmd.squadleft, bcmd.right);
        if (bcmd.pop)
            posestack.Pop(2);
        break;
    }
    case 5:
        posestack.ScaleTransforms(scaletransfscmds[cmd.index].scale, cmd.poseidx);
        break;
    case 6: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        CAnimIK::ComputeJointOffset(pose, joffsetcmds[cmd.index].params);
        break;
    }
    case 7: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        CAnimIK::ProcessTwoBoneIK(pose, twoboneikcmds[cmd.index].params);
        break;
    }
    case 8: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        CAnimIK::ProcessOneBoneIK(pose, oneboneikcmds[cmd.index].params);
        break;
    }
    case 9: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        CAnimIK::ProcessTwistJointIK(pose, twistikcmds[cmd.index].params);
        break;
    }
    case 10: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        CAnimIK::ProcessAimConstraintIK(pose, aimconstraintikcmds[cmd.index].params);
        break;
    }
    case 11: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        SAnimCallbackCmd &ccmd = callbackcmds[cmd.index];
        ccmd.callback(pose, posestack.ValidFlags(cmd.poseidx), ccmd.data1, ccmd.data2);
        break;
    }
    case 12: {
        SAnimAppendTransformCmd &acmd = appendtransfcmds[cmd.index];
        posestack.AppendTransform(acmd.transform, acmd.usage, acmd.index, cmd.poseidx);
        break;
    }
    case 13: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        SAnimPhysicsCmd &pcmd = physicscmds[cmd.index];
        CAnimPhysics::ProcessPhysicsPose(pose, posestack.ValidFlags(cmd.poseidx), pcmd.params);
        break;
    }
    case 14: {
        CAnimPose pose;
        posestack.AttachToPose(pose, cmd.poseidx);
        pose.ToSpace(jointspacecmds[cmd.index].space);
        if (posestack.IsBasePose(cmd.poseidx))
            posestack.BasePose().SetSpace(pose.Space());
        break;
    }
    }
}
}

namespace NRadEngine {
void CAnimCommandBuffer::OptimizeCommands(CAnimPoseStack &posestack, SAnimComputePoseContext &context) {
    const unsigned __int64 numcmds = cmds.Used();
    STreeData tree(numcmds);
    BuildCommandTree(cmds, samplecmds, tree);
    const unsigned int convertsquads = (unsigned int)(context.flags & 1);
    OptimizeTree(tree, numcmds, convertsquads, blendcmds, samplecmds, posestack.BasePose().Skeleton());
    const unsigned __int64 numtotalcmds = WriteBackCommandBuffer(tree, cmds.Get(), numcmds);
    cmds.SetUsed(numtotalcmds, 0);
}
}

namespace NRadEngine {

void CAnimCommandBuffer::RunCommands(CAnimPoseStack &posestack) {
    for (unsigned __int64 i = 0, iused = cmds.Used(); i < iused; ++i)
        RunCommand(i, posestack);
    posestack.NormalizeRotations(0);
    posestack.Clear();
    ClearCommands();
}
}

namespace NRadEngine {

void CAnimCommandBuffer::Run(CAnimPoseStack& posestack, SAnimComputePoseContext& context) {
    if (!cmds.Used())
        return;
    if (NeedsOptimization(cmds, *posestack.BasePose().skeleton, context))
        OptimizeCommands(posestack, context);
    RunCommands(posestack);
}
}

namespace NRadEngine {
inline void CAnimCommandBuffer::ClearCommands() {
    blendcmds.RemoveAll();
    samplecmds.RemoveAll();
    scaletransfscmds.RemoveAll();
    joffsetcmds.RemoveAll();
    twoboneikcmds.RemoveAll();
    oneboneikcmds.RemoveAll();
    callbackcmds.RemoveAll();
    appendtransfcmds.RemoveAll();
    physicscmds.RemoveAll();
    jointspacecmds.RemoveAll();
    cmds.RemoveAll();
}
}
