#pragma once

#include <stddef.h>
namespace NRadEngine { class CImVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
class __declspec(align(4)) CImVector {
public:
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    static const ::NRadEngine::CImVector kClear;
    static const ::NRadEngine::CImVector kBlack;
    static const ::NRadEngine::CImVector kWhite;
    static const ::NRadEngine::CImVector kGray;
    static const ::NRadEngine::CImVector kRed;
    static const ::NRadEngine::CImVector kGreen;
    static const ::NRadEngine::CImVector kBlue;
    static const ::NRadEngine::CImVector kYellow;
    static const ::NRadEngine::CImVector kCyan;
    static const ::NRadEngine::CImVector kMagenta;
    static const ::NRadEngine::CImVector kOrange;
    static const ::NRadEngine::CImVector kLime;
    static const ::NRadEngine::CImVector kPink;
    static const ::NRadEngine::CImVector kPurple;
    static const ::NRadEngine::CImVector kTeal;
    static const ::NRadEngine::CImVector kSkyBlue;
    CImVector();
    CImVector(unsigned int);
    CImVector(unsigned char, unsigned char, unsigned char, unsigned char);
    CImVector(unsigned char, unsigned char, unsigned char);
    CImVector(const ::NRadEngine::C3Vector &);
    CImVector(const ::NRadEngine::C4Vector &);
    void FromReal(float, float, float, float);
    void FromReal(float, float, float);
    void FromUInt32(unsigned int);
    unsigned int AsUInt32() const;
    ::NRadEngine::C3Vector AsC3Vector() const;
    ::NRadEngine::C4Vector AsC4Vector() const;
    void SetR(float);
    void SetG(float);
    void SetB(float);
    void SetA(float);
    operator unsigned int() const;
    float Hue() const;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(r);
        RAD_INSPECT(g);
        RAD_INSPECT(b);
        RAD_INSPECT(a);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CImVector) == 4, "sizeof NRadEngine::CImVector");
static_assert(offsetof(::NRadEngine::CImVector, r) == 0, "offsetof NRadEngine::CImVector::r");
static_assert(offsetof(::NRadEngine::CImVector, g) == 1, "offsetof NRadEngine::CImVector::g");
static_assert(offsetof(::NRadEngine::CImVector, b) == 2, "offsetof NRadEngine::CImVector::b");
static_assert(offsetof(::NRadEngine::CImVector, a) == 3, "offsetof NRadEngine::CImVector::a");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CImVector::CImVector() : r(0), g(0), b(0), a(255) {}
}

#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
inline C4Vector CImVector::AsC4Vector() const { return C4Vector(r * (1.0f / 255.0f), g * (1.0f / 255.0f), b * (1.0f / 255.0f), a * (1.0f / 255.0f)); }
}

#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
inline void CImVector::SetR(float v) { r = (unsigned char)CMath::Min<unsigned __int64>(CMathUtil::fuint_n(v * 255.5f), 255); }
inline void CImVector::SetG(float v) { g = (unsigned char)CMath::Min<unsigned __int64>(CMathUtil::fuint_n(v * 255.5f), 255); }
inline void CImVector::SetB(float v) { b = (unsigned char)CMath::Min<unsigned __int64>(CMathUtil::fuint_n(v * 255.5f), 255); }
inline void CImVector::SetA(float v) { a = (unsigned char)CMath::Min<unsigned __int64>(CMathUtil::fuint_n(v * 255.5f), 255); }
inline void CImVector::FromReal(float ar, float ag, float ab, float aa)
{
    SetR(ar);
    SetG(ag);
    SetB(ab);
    SetA(aa);
}
inline CImVector::CImVector(const C4Vector &v) { FromReal(v.x, v.y, v.z, v.w); }
inline void CImVector::FromUInt32(unsigned int v) { *(unsigned int *)this = v; }
inline CImVector::CImVector(unsigned int v) { FromUInt32(v); }
inline unsigned int CImVector::AsUInt32() const { return *(const unsigned int *)this; }
inline CImVector::operator unsigned int() const { return AsUInt32(); }
}

inline NRadEngine::CImVector::CImVector(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa) : r(ar), g(ag), b(ab), a(aa) {}
