#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGInstanceDrawOffsets; }
namespace NRadEngine {
struct SGInstanceDrawOffsets {
    SGInstanceDrawOffsets();
    const ::NRadEngine::SGBufferInput * inputbuffer;
    unsigned int count;
    unsigned int slot;
};
}
static_assert(sizeof(::NRadEngine::SGInstanceDrawOffsets) == 16, "sizeof NRadEngine::SGInstanceDrawOffsets");
static_assert(offsetof(::NRadEngine::SGInstanceDrawOffsets, inputbuffer) == 0, "offsetof NRadEngine::SGInstanceDrawOffsets::inputbuffer");
static_assert(offsetof(::NRadEngine::SGInstanceDrawOffsets, count) == 8, "offsetof NRadEngine::SGInstanceDrawOffsets::count");
static_assert(offsetof(::NRadEngine::SGInstanceDrawOffsets, slot) == 12, "offsetof NRadEngine::SGInstanceDrawOffsets::slot");
namespace NRadEngine {
struct SGInstanceDrawInfo {
    static const unsigned int kMaxVisBuffers;
    static const unsigned int kMainIndex;
    static const unsigned int kDirLightIndex;
    ::NRadEngine::SGInstanceDrawOffsets offsets[18];
    ::NRadEngine::CTable<unsigned int> shadowprimsetslots;
    SGInstanceDrawInfo();
    void SetSlotCount(unsigned int);
    void SetSlot(unsigned int, unsigned int);
    const ::NRadEngine::SGInstanceDrawOffsets & GetCurrentOffset(unsigned int) const;
    ::NRadEngine::SGInstanceDrawOffsets & GetCurrentOffset(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SGInstanceDrawInfo) == 344, "sizeof NRadEngine::SGInstanceDrawInfo");
static_assert(offsetof(::NRadEngine::SGInstanceDrawInfo, offsets) == 0, "offsetof NRadEngine::SGInstanceDrawInfo::offsets");
static_assert(offsetof(::NRadEngine::SGInstanceDrawInfo, shadowprimsetslots) == 288, "offsetof NRadEngine::SGInstanceDrawInfo::shadowprimsetslots");
