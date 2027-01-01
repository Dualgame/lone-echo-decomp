#pragma once

#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine {
class CTimerBlock {
public:
    const char * name;
    ::NRadEngine::CProfileTimer timer;
    CTimerBlock(const char *);
    ~CTimerBlock();
};
}
static_assert(sizeof(::NRadEngine::CTimerBlock) == 16, "sizeof NRadEngine::CTimerBlock");
static_assert(offsetof(::NRadEngine::CTimerBlock, name) == 0, "offsetof NRadEngine::CTimerBlock::name");
static_assert(offsetof(::NRadEngine::CTimerBlock, timer) == 8, "offsetof NRadEngine::CTimerBlock::timer");
