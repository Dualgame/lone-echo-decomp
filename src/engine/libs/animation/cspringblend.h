#pragma once

#include "engine/libs/animation/cblender.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CSpring; }
namespace NRadEngine {
class CSpringBlend : public ::NRadEngine::CBlender {
public:
    ::NRadEngine::CSpring<float> * watch;
    CSpringBlend(::NRadEngine::CSpring<float> *);
    virtual ~CSpringBlend();
    virtual void AdvanceUTime(__int64);
    virtual float Evaluate() const;
};
}
static_assert(sizeof(::NRadEngine::CSpringBlend) == 16, "sizeof NRadEngine::CSpringBlend");
static_assert(offsetof(::NRadEngine::CSpringBlend, watch) == 8, "offsetof NRadEngine::CSpringBlend::watch");
#include "engine/libs/numerics/cspring.h"

namespace NRadEngine { inline CSpringBlend::CSpringBlend(CSpring<float> *w) : watch(w) {} }

inline NRadEngine::CSpringBlend::~CSpringBlend() {}

#include "engine/libs/numerics/cspring.h"
namespace NRadEngine {
inline void CSpringBlend::AdvanceUTime(__int64) {}
inline float CSpringBlend::Evaluate() const { return watch->Current(); }
}
