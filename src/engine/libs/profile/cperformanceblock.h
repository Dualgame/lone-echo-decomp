#pragma once

#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine { enum EPerformanceKeys : int; }
namespace NRadEngine {
enum EPerformanceKeys : int { eGameplayPerfKey = 0, eCamerasPerfKey = 1, eSyncPerfKey = 2, eSoundPerfKey = 3, eAIPerfKey = 4, eAnimationPerfKey = 5, ePhysicsPerfKey = 6, eEnginePerfKey = 7, eRenderingPerfKey = 8, eGPUPerfKey = 9, eCmdBufferPerfKey = 10, eUIPerfKey = 11, eDebugPerfKey = 12, eLoadingPerfKey = 13, eRenderGPUCombinedPerfKey = 14, eTotalPerfKey = 15, eNumPerformanceKeys = 16 };
}
namespace NRadEngine {
class CPerformanceBlock {
public:
    struct SPaddedAtomic {
    public:
        __int64 atom;
        unsigned char pad[56];
    };
protected:
    static volatile ::NRadEngine::CPerformanceBlock::SPaddedAtomic time[16];
    static volatile ::NRadEngine::CPerformanceBlock::SPaddedAtomic mttime[16];
    static volatile ::NRadEngine::CPerformanceBlock::SPaddedAtomic prevtime[16];
    static volatile ::NRadEngine::CPerformanceBlock::SPaddedAtomic prevmttime[16];
    static volatile ::NRadEngine::CPerformanceBlock::SPaddedAtomic isactive[16];
public:
    ::NRadEngine::CProfileTimer timer;
    ::NRadEngine::EPerformanceKeys type;
    unsigned short invert;
    unsigned short commit;
    CPerformanceBlock(::NRadEngine::EPerformanceKeys, unsigned short);
    ~CPerformanceBlock();
    static void Initialize(unsigned int);
    static void Update();
    static __int64 Time(::NRadEngine::EPerformanceKeys);
    static __int64 MTTime(::NRadEngine::EPerformanceKeys);
    static __int64 PrevTime(::NRadEngine::EPerformanceKeys);
    static __int64 PrevMTTime(::NRadEngine::EPerformanceKeys);
    static void SetTime(::NRadEngine::EPerformanceKeys, __int64);
    static void AddTime(::NRadEngine::EPerformanceKeys, __int64);
    static unsigned int Color(::NRadEngine::EPerformanceKeys);
    static unsigned __int64 Budget(::NRadEngine::EPerformanceKeys);
    static void SetBudget(::NRadEngine::EPerformanceKeys, unsigned __int64);
    static const char * Name(::NRadEngine::EPerformanceKeys);
    static unsigned int UpdatePerformanceWhenPaused(::NRadEngine::EPerformanceKeys);
};
}
static_assert(sizeof(::NRadEngine::CPerformanceBlock) == 16, "sizeof NRadEngine::CPerformanceBlock");
static_assert(offsetof(::NRadEngine::CPerformanceBlock, timer) == 0, "offsetof NRadEngine::CPerformanceBlock::timer");
static_assert(offsetof(::NRadEngine::CPerformanceBlock, type) == 8, "offsetof NRadEngine::CPerformanceBlock::type");
static_assert(offsetof(::NRadEngine::CPerformanceBlock, invert) == 12, "offsetof NRadEngine::CPerformanceBlock::invert");
static_assert(offsetof(::NRadEngine::CPerformanceBlock, commit) == 14, "offsetof NRadEngine::CPerformanceBlock::commit");
static_assert(sizeof(::NRadEngine::CPerformanceBlock::SPaddedAtomic) == 64, "sizeof NRadEngine::CPerformanceBlock::SPaddedAtomic");
static_assert(offsetof(::NRadEngine::CPerformanceBlock::SPaddedAtomic, atom) == 0, "offsetof NRadEngine::CPerformanceBlock::SPaddedAtomic::atom");
static_assert(offsetof(::NRadEngine::CPerformanceBlock::SPaddedAtomic, pad) == 8, "offsetof NRadEngine::CPerformanceBlock::SPaddedAtomic::pad");
