#include "animation/canimposestack.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"
#include "essentials/csymbol64.h"
#include "numerics/ctransf.h"
#include "animation/data/canimpose.h"
#include "essentials/cmemorycontext.h"
#include "animation/data/skeletontypes.h"
#include "animation/data/animtypes.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/animation/data/canimdata.h"
#include "engine/libs/animation/data/poseutils.h"

namespace NRadEngine {

CLocalLinearAllocator CAnimPoseStack::tempmem;
}

namespace NRadEngine {
inline void CLocalLinearAllocator::Initialize(CAllocator &alloc, unsigned __int64 size_, unsigned __int64 alignment_)
{
    allocator = &alloc;
    size = size_;
    alignment = alignment_;
    mem = (char *)allocator->AllocAligned(alignment, size);
    used = 0;
}
}

namespace NRadEngine {
void CAnimPoseStack::InternalPush(SPoseEntry *entry, char *memory)
{
    poses.Grow(entry);

    entry->memory = memory;
    entry->reals = (float *)(memory + offsets.reals);
    entry->transfs = (CTransfQ *)(memory + offsets.transfs);
    entry->nutransfs = (CTransfQS *)(memory + offsets.nutransfs);
    entry->symbols = (CSymbol64 *)(memory + offsets.symbols);

    unsigned __int64 numchannels;

    numchannels = counts.reals;
    entry->valids.reals.data = (unsigned int *)(memory + voffsets.reals);
    entry->valids.reals.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    numchannels = counts.transfs;
    entry->valids.transfts.data = (unsigned int *)(memory + voffsets.transfts);
    entry->valids.transfts.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    numchannels = counts.transfs;
    entry->valids.transfrs.data = (unsigned int *)(memory + voffsets.transfrs);
    entry->valids.transfrs.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    numchannels = counts.transfs;
    entry->valids.transfss.data = (unsigned int *)(memory + voffsets.transfss);
    entry->valids.transfss.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    numchannels = counts.nutransfs;
    entry->valids.nutransfs.data = (unsigned int *)(memory + voffsets.nutransfs);
    entry->valids.nutransfs.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    numchannels = counts.symbols;
    entry->valids.symbols.data = (unsigned int *)(memory + voffsets.symbols);
    entry->valids.symbols.size = align(numchannels, sizeof(unsigned int) * 8) >> 5;

    for (unsigned __int64 i = 0; i < entry->valids.reals.size; ++i)
        entry->valids.reals.data[i] = 0;
    for (unsigned __int64 i = 0; i < entry->valids.transfts.size; ++i)
        entry->valids.transfts.data[i] = 0;
    for (unsigned __int64 i = 0; i < entry->valids.transfrs.size; ++i)
        entry->valids.transfrs.data[i] = 0;
    for (unsigned __int64 i = 0; i < entry->valids.transfss.size; ++i)
        entry->valids.transfss.data[i] = 0;
    for (unsigned __int64 i = 0; i < entry->valids.nutransfs.size; ++i)
        entry->valids.nutransfs.data[i] = 0;
    for (unsigned __int64 i = 0; i < entry->valids.symbols.size; ++i)
        entry->valids.symbols.data[i] = 0;
}
}

namespace NRadEngine {
void CAnimPoseStack::AllocateScratchMemory(CAllocator &alloc, unsigned __int64 size)
{
    tempmem.Initialize(alloc, size, 64);
}
}

namespace NRadEngine {
void CAnimPoseStack::FreeScratchMemory() { tempmem.Shutdown(); }
void CAnimPoseStack::ResetScratchMemory() { tempmem.FreeAll(); }
}

namespace NRadEngine {
void CAnimPoseStack::BlendPoses(float blend, int left, int right)
{
    RAD_ASSERT(poses.Used() > 1);
    SPoseEntry *__restrict l = &Pose(left);
    SPoseEntry *__restrict r = &Pose(right);
    if (CMath::FuzzyCmpNE(blend, 1.0f, 0.01f)) {
        for (unsigned __int64 i = 0; i < counts.reals; ++i) {
            if (r->valids.reals.Get(i)) {
                if (l->valids.reals.Get(i))
                    l->reals[i] = CMath::Lerp(blend, l->reals[i], r->reals[i]);
                else
                    l->reals[i] = r->reals[i];
            }
        }
        for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
            const unsigned int rtvalid = r->valids.transfts.Get(i);
            const unsigned int rrvalid = r->valids.transfrs.Get(i);
            const unsigned int rsvalid = r->valids.transfss.Get(i);
            const unsigned int ltvalid = l->valids.transfts.Get(i);
            const unsigned int lrvalid = l->valids.transfrs.Get(i);
            const unsigned int lsvalid = l->valids.transfss.Get(i);
            BlendTransforms(l->transfs[i], r->transfs[i], blend, (unsigned int)(rtvalid && ltvalid), (unsigned int)(rrvalid && lrvalid), (unsigned int)(rsvalid && lsvalid));
            if (rtvalid && !ltvalid)
                l->transfs[i].T() = r->transfs[i].T();
            if (rrvalid && !lrvalid)
                l->transfs[i].R() = r->transfs[i].R();
            if (rsvalid && !lsvalid)
                l->transfs[i].S() = r->transfs[i].S();
        }
        for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
            if (r->valids.nutransfs.Get(i)) {
                if (l->valids.nutransfs.Get(i))
                    BlendTransforms(&l->nutransfs[i], &r->nutransfs[i], blend);
                else
                    l->nutransfs[i] = r->nutransfs[i];
            }
        }
        for (unsigned __int64 i = 0; i < counts.symbols; ++i) {
            if (r->valids.symbols.Get(i)) {
                if (l->valids.symbols.Get(i))
                    l->symbols[i] = blend > 0.0f ? r->symbols[i] : l->symbols[i];
                else
                    l->symbols[i] = r->symbols[i];
            }
        }
    } else {
        for (unsigned __int64 i = 0; i < counts.reals; ++i) {
            if (r->valids.reals.Get(i))
                l->reals[i] = r->reals[i];
        }
        for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
            if (r->valids.transfts.Get(i))
                l->transfs[i].T() = r->transfs[i].T();
            if (r->valids.transfrs.Get(i))
                l->transfs[i].R() = r->transfs[i].R();
            if (r->valids.transfss.Get(i))
                l->transfs[i].S() = r->transfs[i].S();
        }
        for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
            if (r->valids.nutransfs.Get(i))
                l->nutransfs[i] = r->nutransfs[i];
        }
        for (unsigned __int64 i = 0; i < counts.symbols; ++i) {
            if (r->valids.symbols.Get(i))
                l->symbols[i] = r->symbols[i];
        }
    }
    l->valids.reals.Merge(r->valids.reals);
    l->valids.transfts.Merge(r->valids.transfts);
    l->valids.transfrs.Merge(r->valids.transfrs);
    l->valids.transfss.Merge(r->valids.transfss);
    l->valids.nutransfs.Merge(r->valids.nutransfs);
    l->valids.symbols.Merge(r->valids.symbols);
}
}

namespace NRadEngine {
void CAnimPoseStack::AddPoses(float blend, int left, int right)
{
    RAD_ASSERT(poses.Used() > 1);
    SPoseEntry *__restrict l = &Pose(left);
    SPoseEntry *__restrict r = &Pose(right);
    for (unsigned __int64 i = 0; i < counts.reals; ++i) {
        if (r->valids.reals.Get(i))
            l->reals[i] = l->reals[i] + r->reals[i] * blend;
    }
    for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
        const unsigned int tvalid = r->valids.transfts.Get(i);
        const unsigned int rvalid = r->valids.transfrs.Get(i);
        const unsigned int svalid = r->valids.transfss.Get(i);
        CTransfQ addition(C3Vector(0.0f), CQuaternion(), 1.0f);
        BlendTransforms(&addition, &r->transfs[i], blend, tvalid, rvalid, svalid);
        l->transfs[i].Prepend(addition);
    }
    for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
        if (r->valids.nutransfs.Get(i)) {
            CTransfQS addition(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
            BlendTransforms(&addition, &r->nutransfs[i], blend);
            l->nutransfs[i].Prepend(addition);
        }
    }
    for (unsigned __int64 i = 0; i < counts.symbols; ++i) {
        if (r->valids.symbols.Get(i))
            l->symbols[i] = blend < 0.5f ? l->symbols[i] : r->symbols[i];
    }
}
}

namespace NRadEngine {
void CAnimPoseStack::SquadBlendPoses(float blend, int center, int left, int right)
{
    RAD_ASSERT(poses.Used() > 2);
    SPoseEntry *__restrict c = &Pose(center);
    SPoseEntry *__restrict l = &Pose(left);
    SPoseEntry *__restrict r = &Pose(right);
    for (unsigned __int64 i = 0; i < counts.reals; ++i) {
        if (r->valids.reals.Get(i))
            c->reals[i] = CMath::Lerp(blend, c->reals[i], r->reals[i]);
    }
    for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
        const unsigned int tvalid = l->valids.transfts.Get(i) && r->valids.transfts.Get(i);
        const unsigned int rvalid = l->valids.transfrs.Get(i) && r->valids.transfrs.Get(i);
        const unsigned int svalid = l->valids.transfss.Get(i) && r->valids.transfss.Get(i);
        BlendTransforms(l->transfs[i], c->transfs[i], r->transfs[i], r->transfs[i], blend, tvalid, rvalid, svalid);
    }
    for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
        if (l->valids.nutransfs.Get(i) && r->valids.nutransfs.Get(i))
            BlendTransforms(l->nutransfs[i], c->nutransfs[i], r->nutransfs[i], r->nutransfs[i], blend);
    }
    for (unsigned __int64 i = 0; i < counts.symbols; ++i) {
        if (r->valids.symbols.Get(i))
            c->symbols[i] = blend < 0.5f ? c->symbols[i] : r->symbols[i];
    }
}
}

namespace NRadEngine {
void CAnimPoseStack::Sample(SAnimSampleContext &context, const CAnimData &anim, const CAnimSampleMask *mask, int poseidx)
{
    SPoseEntry &pose = Pose(poseidx);
    anim.Sample(context, pose.reals, pose.transfs, pose.nutransfs, pose.symbols, pose.valids, mask);
    const unsigned int zerojntidx = context.skeleton->ZeroJoint();
    if (zerojntidx == 0xffffffff)
        return;
    const unsigned int synchjntidx = context.skeleton->SynchJoint();
    if (synchjntidx == 0xffffffff)
        return;
    if (context.skeleton->NonUniformJointScale()) {
        if (zerojntidx >= counts.nutransfs || synchjntidx >= counts.nutransfs)
            return;
        if (pose.valids.nutransfs.Get(zerojntidx) && pose.valids.nutransfs.Get(synchjntidx)) {
            CTransfQS zerojoint = pose.nutransfs[zerojntidx];
            zerojoint.SetS(C3Vector(1.0f));
            zerojoint.Invert();
            pose.nutransfs[synchjntidx].Append(zerojoint);
        }
    } else {
        if (zerojntidx >= counts.transfs || synchjntidx >= counts.transfs)
            return;
        if (pose.valids.transfts.Get(zerojntidx) && pose.valids.transfts.Get(synchjntidx)) {
            CTransfQ zerojoint = pose.transfs[zerojntidx];
            zerojoint.SetS(1.0f);
            zerojoint.Invert();
            pose.transfs[synchjntidx].Append(zerojoint);
        }
    }
}
}

namespace NRadEngine {
void CAnimPoseStack::ScaleTransforms(float scale, int pose)
{
    SPoseEntry &p = Pose(pose);
    C3Vector zero(0.0f);
    CQuaternion qzero;

    if (CMath::FuzzyCmpNE(scale, 0.0f, 4.76837158e-07f)) {
        for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
            if (p.valids.transfts.Get(i)) {
                C3Vector &t = p.transfs[i].T();
                t = CMath::Lerp(scale, zero, t);
            }
            if (p.valids.transfrs.Get(i)) {
                CQuaternion &r = p.transfs[i].R();
                r = CQuaternion::Slerp(scale, qzero, r);
            }
        }
        for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
            if (p.valids.nutransfs.Get(i)) {
                C3Vector &t = p.nutransfs[i].T();
                t = CMath::Lerp(scale, zero, t);
                CQuaternion &r = p.nutransfs[i].R();
                r = CQuaternion::Slerp(scale, qzero, r);
            }
        }
    } else {
        for (unsigned __int64 i = 0; i < counts.transfs; ++i) {
            if (p.valids.transfts.Get(i))
                p.transfs[i].T() = zero;
            if (p.valids.transfrs.Get(i))
                p.transfs[i].R() = qzero;
        }
        for (unsigned __int64 i = 0; i < counts.nutransfs; ++i) {
            if (p.valids.nutransfs.Get(i)) {
                p.nutransfs[i].T() = zero;
                p.nutransfs[i].R() = qzero;
            }
        }
    }
}
}

namespace NRadEngine {
static unsigned int PoseUInt32(unsigned __int64 value) {
    return value == (unsigned __int64)-1 ? 0xffffffffu : (unsigned int)value;
}

static unsigned __int64 PoseFlagsMemory(unsigned __int64 count) {
    return (count + ((0 - count) & 31)) >> 3;
}

void CAnimPoseStack::Initialize(const CSkeletonData &skeleton) {
    posesize = 0;
    poses.RemoveAll();
    allocator = 0;

    const SAnimPoseData &bindpose = skeleton.bindpose;
    counts.reals = PoseUInt32(bindpose.reals.Used());
    counts.transfs = PoseUInt32(bindpose.transforms.Used());
    counts.nutransfs = PoseUInt32(bindpose.transformsnu.Used());
    counts.symbols = PoseUInt32(bindpose.symbols.Used());

    offsets.reals = PoseUInt32(posesize);
    posesize += counts.reals * sizeof(float);
    offsets.transfs = PoseUInt32(posesize);
    posesize += counts.transfs * sizeof(CTransfQ);
    offsets.nutransfs = PoseUInt32(posesize);
    posesize += counts.nutransfs * sizeof(CTransfQS);
    offsets.symbols = PoseUInt32(posesize);
    posesize += counts.symbols * sizeof(CSymbol64);

    voffsets.reals = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.reals);
    voffsets.transfts = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.transfs);
    voffsets.transfrs = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.transfs);
    voffsets.transfss = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.transfs);
    voffsets.nutransfs = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.nutransfs);
    voffsets.symbols = PoseUInt32(posesize);
    posesize += PoseFlagsMemory(counts.symbols);

    allocator = CMemoryContext::CurrentPtr();
    char *mem = static_cast<char *>(allocator->AllocAligned(0x40, posesize));
    InternalPush(&baseposeentry, mem);

    CAnimPose &base = BasePose();
    base.skeleton = &skeleton;
    base.data.space = eJointPoseJointSpace;
    AttachToPose(base, 0);
}
}

namespace NRadEngine {
void CAnimPoseStack::Shutdown()
{
    if (posesize > 0) {
        allocator->FreeAligned(poses[0]->memory);
        posesize = 0;
        poses.SetUsed(0);
        allocator = 0;
    }
}
}

namespace NRadEngine {
void CAnimPoseStack::Clear()
{
    poses.SetUsed(1);
}
}

namespace NRadEngine {
void CAnimPoseStack::Push(unsigned __int64 count)
{
    while (count--) {
        const unsigned __int64 memsize = posesize + sizeof(SPoseEntry);
        char *mem = tempmem.DirectAlloc(memsize);
        InternalPush((SPoseEntry *)(mem + posesize), mem);
    }
}
}

namespace NRadEngine {
void CAnimPoseStack::Pop(unsigned __int64 count)
{
    poses.SetUsed(poses.Used() - count);
}
}

namespace NRadEngine {
void CAnimPoseStack::NormalizeRotations(int poseidx)
{
    SPoseEntry &entry = Pose(poseidx);
    const CSkeletonData &skel = basepose.Skeleton();
    const unsigned __int64 trasfqcount = skel.BindPoseData().transforms.Used();
    for (unsigned __int64 i = 0; i < trasfqcount; ++i)
        entry.transfs[i].R().Normalize();
    const unsigned __int64 trasfqscount = skel.BindPoseData().transformsnu.Used();
    for (unsigned __int64 i = 0; i < trasfqscount; ++i)
        entry.nutransfs[i].R().Normalize();
}
}
