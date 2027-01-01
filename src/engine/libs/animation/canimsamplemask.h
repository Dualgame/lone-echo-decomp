#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/data/animtypes.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlagsEx; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { class CAnimSampleMaskStack; }
typedef ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx;
namespace NRadEngine {
template <> struct SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> {
public:
    ::NRadEngine::CAnimPoseFlagsEx reals;
    ::NRadEngine::CAnimPoseFlagsEx transfts;
    ::NRadEngine::CAnimPoseFlagsEx transfrs;
    ::NRadEngine::CAnimPoseFlagsEx transfss;
    ::NRadEngine::CAnimPoseFlagsEx nutransfs;
    ::NRadEngine::CAnimPoseFlagsEx symbols;
    void Reset(::NRadEngine::CAnimPoseFlagsEx);
};
}
static_assert(sizeof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx) == 144, "sizeof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, reals) == 0, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::reals");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, transfts) == 24, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::transfts");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, transfrs) == 48, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::transfrs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, transfss) == 72, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::transfss");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, nutransfs) == 96, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::nutransfs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx, symbols) == 120, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlagsEx::symbols");
namespace NRadEngine {
class CAnimSampleMask {
public:
    unsigned __int64 enabled;
    const ::NRadEngine::CSkeletonData * skeleton;
    ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> masks;
    char *memory;
    ::NRadEngine::CAllocator * allocator;
private:
    void Reset();
public:
    static unsigned __int64 RequiredMemory(const ::NRadEngine::CSkeletonData &);
    CAnimSampleMask();
    ~CAnimSampleMask();
    void Initialize(char *, const ::NRadEngine::CSkeletonData *);
    void Initialize(::NRadEngine::CAllocator &, const ::NRadEngine::CSkeletonData *);
    void Initialize(const ::NRadEngine::CSkeletonData *);
    void Shutdown();
    void Copy(const ::NRadEngine::CAnimSampleMask &);
    void Combine(const ::NRadEngine::CAnimSampleMask &);
    void InverseCombine(const ::NRadEngine::CAnimSampleMask &);
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
    void Flood(unsigned int);
    unsigned int HasAtLeastOne() const;
    unsigned int HasAll() const;
    ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> & RawMasks();
    const ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> & RawMasks() const;
    char *RawMasksBuffer();
    char * const RawMasksBuffer() const;
    const ::NRadEngine::CSkeletonData * Skeleton() const;
    void SetRealUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetTransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetTransformTUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetTransformRUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetTransformSUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetNonUniformTransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    void SetSymbolUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int);
    unsigned int RealUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    unsigned int TransformTUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    unsigned int TransformRUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    unsigned int TransformSUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    unsigned int NonUniformTransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    void NonUniformTransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int &, unsigned int &, unsigned int &) const;
    unsigned int SymbolUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    void TransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, unsigned int &, unsigned int &, unsigned int &) const;
};
}
static_assert(sizeof(::NRadEngine::CAnimSampleMask) == 176, "sizeof NRadEngine::CAnimSampleMask");
static_assert(offsetof(::NRadEngine::CAnimSampleMask, enabled) == 0, "offsetof NRadEngine::CAnimSampleMask::enabled");
static_assert(offsetof(::NRadEngine::CAnimSampleMask, skeleton) == 8, "offsetof NRadEngine::CAnimSampleMask::skeleton");
static_assert(offsetof(::NRadEngine::CAnimSampleMask, masks) == 16, "offsetof NRadEngine::CAnimSampleMask::masks");
static_assert(offsetof(::NRadEngine::CAnimSampleMask, memory) == 160, "offsetof NRadEngine::CAnimSampleMask::memory");
static_assert(offsetof(::NRadEngine::CAnimSampleMask, allocator) == 168, "offsetof NRadEngine::CAnimSampleMask::allocator");
namespace NRadEngine {
class CTempAnimSampleMask : public ::NRadEngine::CAnimSampleMask {
public:
    void Initialize(const ::NRadEngine::CSkeletonData *);
};
}
static_assert(sizeof(::NRadEngine::CTempAnimSampleMask) == 176, "sizeof NRadEngine::CTempAnimSampleMask");
namespace NRadEngine {
class CAnimSampleMaskStack {
    static const unsigned __int64 kMaxMasks;
public:
    unsigned __int64 maskcount;
    const ::NRadEngine::CAnimSampleMask * masks[16];
private:
    void Reset();
public:
    CAnimSampleMaskStack();
    void Initialize();
    void Shutdown();
    void Push(const ::NRadEngine::CAnimSampleMask &, ::NRadEngine::CAnimSampleMask &);
    void PushFirst(const ::NRadEngine::CAnimSampleMask &);
    void Pop();
    const ::NRadEngine::CAnimSampleMask * Current();
    unsigned __int64 NumMasks() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimSampleMaskStack) == 136, "sizeof NRadEngine::CAnimSampleMaskStack");
static_assert(offsetof(::NRadEngine::CAnimSampleMaskStack, maskcount) == 0, "offsetof NRadEngine::CAnimSampleMaskStack::maskcount");
static_assert(offsetof(::NRadEngine::CAnimSampleMaskStack, masks) == 8, "offsetof NRadEngine::CAnimSampleMaskStack::masks");
namespace NRadEngine {
class CAnimSampleMaskContext {
public:
    ::NRadEngine::CAnimSampleMaskStack * stack;
    CAnimSampleMaskContext(CAnimSampleMaskStack &s, const CAnimSampleMask *mask) {
        if (mask && mask->Enabled()) {
            s.PushFirst(*mask);
            stack = &s;
        } else {
            stack = 0;
        }
    }
    CAnimSampleMaskContext(CAnimSampleMaskStack &s, const CAnimSampleMask *mask, CAnimSampleMask *refmask)
    {
        RAD_ASSERT(refmask);
        if (mask && mask->Enabled()) {
            s.Push(*mask, *refmask);
            stack = &s;
        } else {
            stack = 0;
        }
    }
    ~CAnimSampleMaskContext() {
        if (stack)
            stack->Pop();
    }
};
}
static_assert(sizeof(::NRadEngine::CAnimSampleMaskContext) == 8, "sizeof NRadEngine::CAnimSampleMaskContext");
static_assert(offsetof(::NRadEngine::CAnimSampleMaskContext, stack) == 0, "offsetof NRadEngine::CAnimSampleMaskContext::stack");

namespace NRadEngine {
}

#include "engine/libs/animation/data/skeletontypes.h"
namespace NRadEngine {
inline void CAnimSampleMask::SetEnabled(unsigned int enable) { enabled = enable; }
inline void CAnimSampleMask::SetTransformTUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    RAD_ASSERT(ChannelUsageType(usage) == eTransfQChannel);
    const unsigned __int64 maskidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.transfts.Set(maskidx);
    else
        masks.transfts.Clear(maskidx);
}
inline void CAnimSampleMask::SetTransformRUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    RAD_ASSERT(ChannelUsageType(usage) == eTransfQChannel);
    const unsigned __int64 maskidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.transfrs.Set(maskidx);
    else
        masks.transfrs.Clear(maskidx);
}
inline void CAnimSampleMask::SetTransformSUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    RAD_ASSERT(ChannelUsageType(usage) == eTransfQChannel);
    const unsigned __int64 maskidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.transfss.Set(maskidx);
    else
        masks.transfss.Clear(maskidx);
}
}

namespace NRadEngine {
inline CAnimPoseFlags::~CAnimPoseFlags() { Reset(); }
inline CAnimSampleMask::~CAnimSampleMask() { Shutdown(); }
}

namespace NRadEngine {
inline unsigned int CAnimSampleMask::Enabled() const { return enabled ? 1 : 0; }
inline void CAnimSampleMask::TransformUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int &t, unsigned int &r, unsigned int &s) const {
    unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    t = masks.transfts.Get(typeidx);
    r = masks.transfrs.Get(typeidx);
    s = masks.transfss.Get(typeidx);
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned __int64 CAnimPoseFlags::RequiredMemory(unsigned __int64 count) { return align<unsigned __int64>(count, 32) / 8; }
inline unsigned __int64 CAnimSampleMask::RequiredMemory(const CSkeletonData &skeleton) {
    const SAnimPoseData &bindpose = skeleton.BindPoseData();
    return CAnimPoseFlags::RequiredMemory(bindpose.reals.Used()) + CAnimPoseFlags::RequiredMemory(bindpose.transforms.Used()) * 3 +
           CAnimPoseFlags::RequiredMemory(bindpose.transformsnu.Used()) + CAnimPoseFlags::RequiredMemory(bindpose.symbols.Used());
}
inline char *CAnimSampleMask::RawMasksBuffer() { return memory; }
}

namespace NRadEngine {
inline void CAnimSampleMask::Reset() {
    enabled = 0;
    skeleton = 0;
    memory = 0;
    allocator = 0;
}
inline CAnimSampleMask::CAnimSampleMask() { Reset(); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CAnimSampleMaskStack::Reset() { maskcount = 0; }
inline CAnimSampleMaskStack::CAnimSampleMaskStack() { Reset(); }
}

namespace NRadEngine {
inline const CAnimSampleMask *CAnimSampleMaskStack::Current() { return maskcount > 0 ? masks[maskcount - 1] : 0; }
}

namespace NRadEngine {
inline void CAnimSampleMask::NonUniformTransformUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int &t, unsigned int &r, unsigned int &s) const {
    const unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    t = masks.nutransfs.Get(typeidx);
    r = masks.nutransfs.Get(typeidx);
    s = masks.nutransfs.Get(typeidx);
}
}

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/data/skeletontypes.h"
namespace NRadEngine {
inline void CAnimSampleMask::SetRealUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    const unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.reals.Set(typeidx);
    else
        masks.reals.Clear(typeidx);
}
inline void CAnimSampleMask::SetTransformUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    const unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    if (use) {
        masks.transfts.Set(typeidx);
        masks.transfrs.Set(typeidx);
        masks.transfss.Set(typeidx);
    } else {
        masks.transfts.Clear(typeidx);
        masks.transfrs.Clear(typeidx);
        masks.transfss.Clear(typeidx);
    }
}
inline void CAnimSampleMask::SetNonUniformTransformUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    const unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.nutransfs.Set(typeidx);
    else
        masks.nutransfs.Clear(typeidx);
}
inline void CAnimSampleMask::SetSymbolUsage(EAnimChannelUsage usage, unsigned __int64 idx, unsigned int use) {
    const unsigned __int64 typeidx = skeleton->UsageOffset(usage) + idx;
    if (use)
        masks.symbols.Set(typeidx);
    else
        masks.symbols.Clear(typeidx);
}
}

namespace NRadEngine {
inline unsigned int CAnimSampleMask::TransformTUsage(EAnimChannelUsage usage, unsigned __int64 idx) const { return masks.transfts.Get(skeleton->UsageOffset(usage) + idx); }
inline unsigned int CAnimSampleMask::NonUniformTransformUsage(EAnimChannelUsage usage, unsigned __int64 idx) const { return masks.nutransfs.Get(skeleton->UsageOffset(usage) + idx); }
inline unsigned int CAnimSampleMask::TransformRUsage(EAnimChannelUsage usage, unsigned __int64 idx) const { return masks.transfrs.Get(skeleton->UsageOffset(usage) + idx); }
inline unsigned int CAnimSampleMask::TransformSUsage(EAnimChannelUsage usage, unsigned __int64 idx) const { return masks.transfss.Get(skeleton->UsageOffset(usage) + idx); }
}

inline const ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlagsEx> & NRadEngine::CAnimSampleMask::RawMasks() const { return masks; }
inline const ::NRadEngine::CSkeletonData * NRadEngine::CAnimSampleMask::Skeleton() const { return skeleton; }
