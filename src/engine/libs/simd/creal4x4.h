#pragma once

#include "engine/libs/simd/creal4.h"
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine { class CQuat; }
namespace NRadEngine { class CTransf; }
namespace NRadEngine {
class CReal4x4 {
public:
    ::NRadEngine::CReal4 row0;
    ::NRadEngine::CReal4 row1;
    ::NRadEngine::CReal4 row2;
    ::NRadEngine::CReal4 row3;
    CReal4x4();
    CReal4x4(::NRadEngine::ENoInit);
    CReal4x4(float);
    CReal4x4(const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &);
    CReal4x4(const ::NRadEngine::CQuat &);
    CReal4x4(const ::NRadEngine::CTransf &);
    CReal4x4(const float *);
    ::NRadEngine::CReal4 operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CReal4x4) == 64, "sizeof NRadEngine::CReal4x4");
static_assert(offsetof(::NRadEngine::CReal4x4, row0) == 0, "offsetof NRadEngine::CReal4x4::row0");
static_assert(offsetof(::NRadEngine::CReal4x4, row1) == 16, "offsetof NRadEngine::CReal4x4::row1");
static_assert(offsetof(::NRadEngine::CReal4x4, row2) == 32, "offsetof NRadEngine::CReal4x4::row2");
static_assert(offsetof(::NRadEngine::CReal4x4, row3) == 48, "offsetof NRadEngine::CReal4x4::row3");
