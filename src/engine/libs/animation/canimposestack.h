#pragma once

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/callocator.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine { template <class T0> struct SPerAnimType; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLocalLinearAllocator; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SAnimSampleContext; }
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine {
class CLocalLinearAllocator : public ::NRadEngine::CAllocator {
public:
    char *mem;
    volatile __int64 used;
    unsigned __int64 size;
    unsigned __int64 alignment;
    ::NRadEngine::CAllocator * allocator;
private:
    void Reset();
public:
    CLocalLinearAllocator() { Reset(); }
    ~CLocalLinearAllocator() {}
    void Initialize(::NRadEngine::CAllocator &, unsigned __int64, unsigned __int64);
    void Shutdown();
    char *DirectAlloc(unsigned __int64);
    void FreeAll();
    virtual void *Alloc(unsigned __int64 size_) {
        return DirectAlloc(size_);
    }
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64 alignment_, unsigned __int64 size_) {
        (void)alignment_;
        return DirectAlloc(size_);
    }
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    virtual unsigned __int64 Used() const;
    virtual unsigned __int64 Available() const;
    virtual void Stats(::NRadEngine::SAllocatorStats &) const;
    virtual void WriteAllocations() const;
};
}
static_assert(sizeof(::NRadEngine::CLocalLinearAllocator) == 88, "sizeof NRadEngine::CLocalLinearAllocator");
static_assert(offsetof(::NRadEngine::CLocalLinearAllocator, mem) == 48, "offsetof NRadEngine::CLocalLinearAllocator::mem");
static_assert(offsetof(::NRadEngine::CLocalLinearAllocator, used) == 56, "offsetof NRadEngine::CLocalLinearAllocator::used");
static_assert(offsetof(::NRadEngine::CLocalLinearAllocator, size) == 64, "offsetof NRadEngine::CLocalLinearAllocator::size");
static_assert(offsetof(::NRadEngine::CLocalLinearAllocator, alignment) == 72, "offsetof NRadEngine::CLocalLinearAllocator::alignment");
static_assert(offsetof(::NRadEngine::CLocalLinearAllocator, allocator) == 80, "offsetof NRadEngine::CLocalLinearAllocator::allocator");
typedef ::NRadEngine::SPerAnimType<unsigned int> NRadEngine_SPerAnimType_unsigned_int;
namespace NRadEngine {
template <> struct SPerAnimType<unsigned int> {
public:
    unsigned int reals;
    unsigned int transfs;
    unsigned int nutransfs;
    unsigned int symbols;
    void Reset(unsigned int);
};
}
static_assert(sizeof(::NRadEngine_SPerAnimType_unsigned_int) == 16, "sizeof NRadEngine_SPerAnimType_unsigned_int");
static_assert(offsetof(::NRadEngine_SPerAnimType_unsigned_int, reals) == 0, "offsetof NRadEngine_SPerAnimType_unsigned_int::reals");
static_assert(offsetof(::NRadEngine_SPerAnimType_unsigned_int, transfs) == 4, "offsetof NRadEngine_SPerAnimType_unsigned_int::transfs");
static_assert(offsetof(::NRadEngine_SPerAnimType_unsigned_int, nutransfs) == 8, "offsetof NRadEngine_SPerAnimType_unsigned_int::nutransfs");
static_assert(offsetof(::NRadEngine_SPerAnimType_unsigned_int, symbols) == 12, "offsetof NRadEngine_SPerAnimType_unsigned_int::symbols");
typedef ::NRadEngine::SPerAnimTypeTRS<unsigned int> NRadEngine_SPerAnimTypeTRS_unsigned_int;
namespace NRadEngine {
template <> struct SPerAnimTypeTRS<unsigned int> {
public:
    unsigned int reals;
    unsigned int transfts;
    unsigned int transfrs;
    unsigned int transfss;
    unsigned int nutransfs;
    unsigned int symbols;
    void Reset(unsigned int);
};
}
static_assert(sizeof(::NRadEngine_SPerAnimTypeTRS_unsigned_int) == 24, "sizeof NRadEngine_SPerAnimTypeTRS_unsigned_int");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, reals) == 0, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::reals");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, transfts) == 4, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::transfts");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, transfrs) == 8, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::transfrs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, transfss) == 12, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::transfss");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, nutransfs) == 16, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::nutransfs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_unsigned_int, symbols) == 20, "offsetof NRadEngine_SPerAnimTypeTRS_unsigned_int::symbols");
namespace NRadEngine {
class CAnimPoseStack {
public:
    struct SPoseEntry;
private:
    static const unsigned __int64 kPoseAlign;
public:
    struct SPoseEntry {
    public:
        char *memory;
        float * __restrict reals;
        ::NRadEngine::CTransfQ * __restrict transfs;
        ::NRadEngine::CTransfQS * __restrict nutransfs;
        ::NRadEngine::CSymbol64 * __restrict symbols;
        ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> valids;
    };
    unsigned __int64 posesize;
    ::NRadEngine::SPerAnimType<unsigned int> counts;
    ::NRadEngine::SPerAnimType<unsigned int> offsets;
    ::NRadEngine::SPerAnimTypeTRS<unsigned int> voffsets;
    ::NRadEngine::CAnimPose basepose;
    ::NRadEngine::CAllocator * allocator;
    ::NRadEngine::CAnimPoseStack::SPoseEntry baseposeentry;
    ::NRadEngine::CTable<::NRadEngine::CAnimPoseStack::SPoseEntry*> poses;
private:
    static ::NRadEngine::CLocalLinearAllocator tempmem;
    void Reset();
    void InternalPush(::NRadEngine::CAnimPoseStack::SPoseEntry *, char *);
    ::NRadEngine::CAnimPoseStack::SPoseEntry & Pose(__int64);
public:
    static void AllocateScratchMemory(::NRadEngine::CAllocator &, unsigned __int64);
    static void FreeScratchMemory();
    static void ResetScratchMemory();
    static ::NRadEngine::CAnimSampleMask * RequestTempMask(const ::NRadEngine::CSkeletonData &);
    CAnimPoseStack()
        : poses(CMemParmsT<unsigned __int64>(0x10, 0, CMemoryContext::CurrentPtr()))
    {
        posesize = 0;
        poses.RemoveAll();
        allocator = 0;
    }
    void Initialize(const ::NRadEngine::CSkeletonData &);
    void Shutdown();
    void Clear();
    void Push(unsigned __int64);
    void Pop(unsigned __int64);
    void BlendPoses(float, int, int);
    void AddPoses(float, int, int);
    void SquadBlendPoses(float, int, int, int);
    void Sample(::NRadEngine::SAnimSampleContext &, const ::NRadEngine::CAnimData &, const ::NRadEngine::CAnimSampleMask *, int);
    void ScaleTransforms(float, int);
    void AppendTransform(const ::NRadEngine::CTransfQ &, unsigned __int64, unsigned __int64, int);
    unsigned __int64 Count() const;
    ::NRadEngine::CAnimPose & BasePose();
    const ::NRadEngine::CAnimPose & BasePose() const;
    unsigned int IsBasePose(int) const;
    void AttachToPose(CAnimPose &pose, int index) {
        const SPoseEntry &entry = Pose(index);
        pose.Initialize(basepose.Skeleton());
        if (IsBasePose(index))
            pose.SetSpace(basepose.Space());
        SAnimPoseData &data = pose.Data();
        data.reals.SetExternalFixed(entry.reals, counts.reals);
        data.reals.SetUsed(counts.reals);
        data.transforms.SetExternalFixed(entry.transfs, counts.transfs);
        data.transforms.SetUsed(counts.transfs);
        data.transformsnu.SetExternalFixed(entry.nutransfs, counts.nutransfs);
        data.transformsnu.SetUsed(counts.nutransfs);
        data.symbols.SetExternalFixed(entry.symbols, counts.symbols);
        data.symbols.SetUsed(counts.symbols);
    }
    ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> & ValidFlags(int);
    void NormalizeRotations(int);
};
}
static_assert(sizeof(::NRadEngine::CAnimPoseStack) == 504, "sizeof NRadEngine::CAnimPoseStack");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, posesize) == 0, "offsetof NRadEngine::CAnimPoseStack::posesize");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, counts) == 8, "offsetof NRadEngine::CAnimPoseStack::counts");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, offsets) == 24, "offsetof NRadEngine::CAnimPoseStack::offsets");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, voffsets) == 40, "offsetof NRadEngine::CAnimPoseStack::voffsets");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, basepose) == 64, "offsetof NRadEngine::CAnimPoseStack::basepose");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, allocator) == 304, "offsetof NRadEngine::CAnimPoseStack::allocator");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, baseposeentry) == 312, "offsetof NRadEngine::CAnimPoseStack::baseposeentry");
static_assert(offsetof(::NRadEngine::CAnimPoseStack, poses) == 448, "offsetof NRadEngine::CAnimPoseStack::poses");
static_assert(sizeof(::NRadEngine::CAnimPoseStack::SPoseEntry) == 136, "sizeof NRadEngine::CAnimPoseStack::SPoseEntry");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, memory) == 0, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::memory");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, reals) == 8, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::reals");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, transfs) == 16, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::transfs");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, nutransfs) == 24, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::nutransfs");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, symbols) == 32, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::symbols");
static_assert(offsetof(::NRadEngine::CAnimPoseStack::SPoseEntry, valids) == 40, "offsetof NRadEngine::CAnimPoseStack::SPoseEntry::valids");

#include "engine/libs/essentials/utils.h"
#include "engine/libs/os/thread/csysthread.h"
namespace NRadEngine {
inline char *CLocalLinearAllocator::DirectAlloc(unsigned __int64 n) {
    unsigned __int64 asize = align(n, alignment);
    __int64 offset;
    unsigned __int64 next;
    do {
        offset = used;
        next = offset + asize;
        if (next > size)
            return 0;
    } while (!CSysThread::AtomicUpdateVariable64(&used, offset, next));
    return mem + offset;
}
}
namespace NRadEngine {
inline CAnimPose & CAnimPoseStack::BasePose() { return basepose; }
inline const CAnimPose & CAnimPoseStack::BasePose() const { return basepose; }
}

namespace NRadEngine {
inline CAnimPose::CAnimPose() : skeleton(0) {}

}

namespace NRadEngine {
inline CAnimPoseStack::SPoseEntry &CAnimPoseStack::Pose(__int64 index) {
    if (index >= 0) {
        RAD_ASSERT((unsigned __int64)index < poses.Used());
        return *poses[index];
    } else {
        RAD_ASSERT((unsigned __int64)-index <= poses.Used());
        return *poses[poses.Used() + index];
    }
}
inline unsigned int CAnimPoseStack::IsBasePose(int pose) const { return pose == 0 || (poses.Used() == 1 && pose == -1); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CAnimPose::Initialize(const CSkeletonData &skeleton_) {
    skeleton = &skeleton_;
    data.space = eJointPoseJointSpace;
}
}

namespace NRadEngine {
inline unsigned __int64 CLocalLinearAllocator::Available() const { return 0; }
inline void *CLocalLinearAllocator::Calloc(unsigned __int64 , unsigned __int64 ) { return 0; }
inline void *CLocalLinearAllocator::ReCalloc(const void * , unsigned __int64 , unsigned __int64 ) { return 0; }
inline unsigned __int64 CLocalLinearAllocator::Used() const { return 0; }
}

namespace NRadEngine {
inline void *CLocalLinearAllocator::ReAlloc(const void *, unsigned __int64) { return nullptr; }
inline void CLocalLinearAllocator::Free(const void *) {}
inline void CLocalLinearAllocator::FreeAligned(const void *) {}
inline void CLocalLinearAllocator::Stats(::NRadEngine::SAllocatorStats &) const {}
inline void CLocalLinearAllocator::WriteAllocations() const {}
}

namespace NRadEngine {
inline void CAnimPoseStack::AppendTransform(const CTransfQ &transform, unsigned __int64 usage, unsigned __int64 index, int poseidx)
{
    SPoseEntry &pose = Pose(poseidx);
    pose.transfs[basepose.Skeleton().UsageOffset(usage) + index].Append(transform);
}
inline SPerAnimTypeTRS<CAnimPoseFlags> &CAnimPoseStack::ValidFlags(int poseidx)
{
    return Pose(poseidx).valids;
}
}

namespace NRadEngine {
inline void CLocalLinearAllocator::Reset() {
    mem = nullptr;
    used = 0;
    size = 0;
    alignment = 0;
    allocator = nullptr;
}
inline void CLocalLinearAllocator::Shutdown() {
    if (mem) allocator->FreeAligned(mem);
    Reset();
}
inline void CLocalLinearAllocator::FreeAll() { used = 0; }
}
