#pragma once

#include "engine/libs/animation/cblender.h"
#include <stddef.h>
namespace NRadEngine {
class CLinearBlend : public ::NRadEngine::CBlender {
public:
    const float * watch;
    CLinearBlend(const float *);
    virtual ~CLinearBlend() {
    }
    virtual void AdvanceUTime(__int64);
    virtual float Evaluate() const { return *watch; }
    void SetWatch(float *);
    virtual const float * RealWatch() const;
};
}
static_assert(sizeof(::NRadEngine::CLinearBlend) == 16, "sizeof NRadEngine::CLinearBlend");
static_assert(offsetof(::NRadEngine::CLinearBlend, watch) == 8, "offsetof NRadEngine::CLinearBlend::watch");
namespace NRadEngine {
}

namespace NRadEngine {
inline CLinearBlend::CLinearBlend(const float *w) : watch(w) {}
}

namespace NRadEngine {
inline const float *CLinearBlend::RealWatch() const { return watch; }
}

namespace NRadEngine {
inline void CLinearBlend::AdvanceUTime(__int64) {}
}
