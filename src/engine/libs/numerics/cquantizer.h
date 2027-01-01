#pragma once
#include "numerics/c2vector.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CRange; }
namespace NRadEngine {
class CQuantizer {
public:
    ::NRadEngine::CTable<::NRadEngine::C2Vector> qfunc;
    ::NRadEngine::CRange qrange;
    float qstpi;
    ::NRadEngine::CFlagsT<unsigned int,1> status;
    CQuantizer();
    int SetupFrom(const ::NRadEngine::CMemBlock &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned int IsReady() const;
    unsigned __int64 Samples() const;
    const ::NRadEngine::CRange & Range() const;
    void SetRange(::NRadEngine::CRange &);
    unsigned int LinearInterpolation() const;
    float GetEntry(float) const;
    float operator[](float) const;
    void SetLinearInterpolation(unsigned int);
    void Reset();
    const ::NRadEngine::CTable<::NRadEngine::C2Vector> & QSamples() const;
    ::NRadEngine::CTable<::NRadEngine::C2Vector> & QSamples();
};
}
static_assert(sizeof(::NRadEngine::CQuantizer) == 72, "sizeof NRadEngine::CQuantizer");
static_assert(offsetof(::NRadEngine::CQuantizer, qfunc) == 0, "offsetof NRadEngine::CQuantizer::qfunc");
static_assert(offsetof(::NRadEngine::CQuantizer, qrange) == 56, "offsetof NRadEngine::CQuantizer::qrange");
static_assert(offsetof(::NRadEngine::CQuantizer, qstpi) == 64, "offsetof NRadEngine::CQuantizer::qstpi");
static_assert(offsetof(::NRadEngine::CQuantizer, status) == 68, "offsetof NRadEngine::CQuantizer::status");
namespace NRadEngine {
class CSinQuantizer {
public:
    static float Quantizer(float, int);
};
}
static_assert(sizeof(::NRadEngine::CSinQuantizer) == 1, "sizeof NRadEngine::CSinQuantizer");
namespace NRadEngine {
class CZeroQuantizer {
public:
    static float Quantizer(float, int);
};
}
static_assert(sizeof(::NRadEngine::CZeroQuantizer) == 1, "sizeof NRadEngine::CZeroQuantizer");
namespace NRadEngine {
class CLinearQuantizer {
public:
    struct SParams {
    public:
        ::NRadEngine::CRange domain;
        ::NRadEngine::CRange range;
        SParams();
    };
    static float Quantizer(float, ::NRadEngine::CLinearQuantizer::SParams &);
};
}
static_assert(sizeof(::NRadEngine::CLinearQuantizer) == 1, "sizeof NRadEngine::CLinearQuantizer");
static_assert(sizeof(::NRadEngine::CLinearQuantizer::SParams) == 16, "sizeof NRadEngine::CLinearQuantizer::SParams");
static_assert(offsetof(::NRadEngine::CLinearQuantizer::SParams, domain) == 0, "offsetof NRadEngine::CLinearQuantizer::SParams::domain");
static_assert(offsetof(::NRadEngine::CLinearQuantizer::SParams, range) == 8, "offsetof NRadEngine::CLinearQuantizer::SParams::range");
namespace NRadEngine {
class CSmoothQuantizer {
public:
    struct SParams {
    public:
        float a;
        float b;
        float c;
        float d;
    };
    static float Quantizer(float, ::NRadEngine::CSmoothQuantizer::SParams &);
};
}
static_assert(sizeof(::NRadEngine::CSmoothQuantizer) == 1, "sizeof NRadEngine::CSmoothQuantizer");
static_assert(sizeof(::NRadEngine::CSmoothQuantizer::SParams) == 16, "sizeof NRadEngine::CSmoothQuantizer::SParams");
static_assert(offsetof(::NRadEngine::CSmoothQuantizer::SParams, a) == 0, "offsetof NRadEngine::CSmoothQuantizer::SParams::a");
static_assert(offsetof(::NRadEngine::CSmoothQuantizer::SParams, b) == 4, "offsetof NRadEngine::CSmoothQuantizer::SParams::b");
static_assert(offsetof(::NRadEngine::CSmoothQuantizer::SParams, c) == 8, "offsetof NRadEngine::CSmoothQuantizer::SParams::c");
static_assert(offsetof(::NRadEngine::CSmoothQuantizer::SParams, d) == 12, "offsetof NRadEngine::CSmoothQuantizer::SParams::d");

namespace NRadEngine {
inline CQuantizer::CQuantizer()
    : qfunc(CMemParmsT<unsigned __int64>(0, 1)),
      qrange(0.0f),
      qstpi(0.0f),
      status(1) {}
}

namespace NRadEngine {
inline unsigned int CQuantizer::IsReady() const { return qfunc.Used() > 1; }
inline float CQuantizer::operator[](float x) const { return GetEntry(x); }
}

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/crange.h"
namespace NRadEngine {
inline float CQuantizer::GetEntry(float x) const
{
    RAD_ASSERT(IsReady());
    if (x < qrange.l + 0.0001f)
        return qfunc[0].y;
    if (x >= qrange.h - 0.0001f)
        return qfunc[qfunc.Last()].y;
    unsigned __int64 idx = (unsigned __int64)-1;
    qfunc.BinarySearch<C2Vector, C2Vector>(C2Vector(x, 0.0f), idx);
    const unsigned __int64 lo = idx != 0 ? idx - 1 : 0;
    const unsigned __int64 hi = lo + 1;
    const C2Vector a = qfunc[lo];
    const C2Vector b = qfunc[hi];
    const float t = LinearInterpolation() ? CMath::Saturate((x - a.x) / (b.x - a.x)) : 0.0f;
    return CMath::Lerp(t, a.y, b.y);
}
}

inline unsigned int NRadEngine::CQuantizer::LinearInterpolation() const { return status.True(1); }
