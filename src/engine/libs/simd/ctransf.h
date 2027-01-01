#pragma once

#include "engine/libs/simd/cquat.h"
#include "engine/libs/simd/creal4.h"
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine { class CQuat; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine {
class CTransf {
public:
    ::NRadEngine::CQuat r;
    ::NRadEngine::CReal4 ts;
    CTransf();
    CTransf(::NRadEngine::ENoInit);
    CTransf(const ::NRadEngine::CQuat &, const ::NRadEngine::CReal4 &);
    CTransf(const float *);
};
}
static_assert(sizeof(::NRadEngine::CTransf) == 32, "sizeof NRadEngine::CTransf");
static_assert(offsetof(::NRadEngine::CTransf, r) == 0, "offsetof NRadEngine::CTransf::r");
static_assert(offsetof(::NRadEngine::CTransf, ts) == 16, "offsetof NRadEngine::CTransf::ts");
