#pragma once
#include "essentials/utils.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"

namespace NRadEngine {
inline void r16_store(float val, unsigned short *dst) {
    const unsigned int signmask = 0x80000000u;
    const unsigned int absmask = 0x7fffffffu;
    const unsigned int expadjust = 0x38000000u;
    const unsigned int minval = 0x38000000u;
    const unsigned int maxval = 0x47800000u;
    const unsigned int maxhalf = 0x7bff0000u;
    unsigned int bits = bitcast_<unsigned int>(val);
    unsigned int signless = bits & absmask;
    unsigned int rebias = signless - expadjust;
    unsigned int expfix = rebias << 3;
    unsigned int gt = (signless >= maxval) - 1;
    unsigned int sel2 = (expfix & gt) | (~gt & maxhalf);
    unsigned int res = (bits & signmask) | sel2;
    unsigned int out = (signless >= minval) * res;
    *dst = (unsigned short)(out >> 16);
}
}

#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C3HVector; }
namespace NRadEngine {
class CHalf {
public:
    unsigned short x;
    CHalf();
    CHalf(bool);
    CHalf(float);
    operator float() const;
    unsigned short Raw() const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CHalf) == 2, "sizeof NRadEngine::CHalf");
static_assert(offsetof(::NRadEngine::CHalf, x) == 0, "offsetof NRadEngine::CHalf::x");
namespace NRadEngine {
class C2HVector {
public:
    unsigned short x;
    unsigned short y;
    C2HVector();
    C2HVector(float, float);
    C2HVector(bool);
    C2HVector(const ::NRadEngine::C2Vector &);
    operator ::NRadEngine::C2Vector() const;
};
}
static_assert(sizeof(::NRadEngine::C2HVector) == 4, "sizeof NRadEngine::C2HVector");
static_assert(offsetof(::NRadEngine::C2HVector, x) == 0, "offsetof NRadEngine::C2HVector::x");
static_assert(offsetof(::NRadEngine::C2HVector, y) == 2, "offsetof NRadEngine::C2HVector::y");
namespace NRadEngine {
class C3HVector {
public:
    unsigned short x;
    unsigned short y;
    unsigned short z;
    C3HVector();
    C3HVector(float, float, float);
    C3HVector(unsigned short, unsigned short, unsigned short);
    C3HVector(bool);
    C3HVector(const ::NRadEngine::C3Vector &);
    operator ::NRadEngine::C3Vector() const;
    unsigned short XasR16() const;
    unsigned short YasR16() const;
    unsigned short ZasR16() const;
};
}
static_assert(sizeof(::NRadEngine::C3HVector) == 6, "sizeof NRadEngine::C3HVector");
static_assert(offsetof(::NRadEngine::C3HVector, x) == 0, "offsetof NRadEngine::C3HVector::x");
static_assert(offsetof(::NRadEngine::C3HVector, y) == 2, "offsetof NRadEngine::C3HVector::y");
static_assert(offsetof(::NRadEngine::C3HVector, z) == 4, "offsetof NRadEngine::C3HVector::z");
namespace NRadEngine {
class C4HVector {
public:
    unsigned short x;
    unsigned short y;
    unsigned short z;
    unsigned short w;
    C4HVector();
    C4HVector(float, float, float, float);
    C4HVector(bool);
    C4HVector(const ::NRadEngine::C4Vector &);
    C4HVector(const ::NRadEngine::C3HVector &, float);
    operator ::NRadEngine::C4Vector() const;
};
}
static_assert(sizeof(::NRadEngine::C4HVector) == 8, "sizeof NRadEngine::C4HVector");
static_assert(offsetof(::NRadEngine::C4HVector, x) == 0, "offsetof NRadEngine::C4HVector::x");
static_assert(offsetof(::NRadEngine::C4HVector, y) == 2, "offsetof NRadEngine::C4HVector::y");
static_assert(offsetof(::NRadEngine::C4HVector, z) == 4, "offsetof NRadEngine::C4HVector::z");
static_assert(offsetof(::NRadEngine::C4HVector, w) == 6, "offsetof NRadEngine::C4HVector::w");
namespace NRadEngine {
class C4VectorS16N {
public:
    short x;
    short y;
    short z;
    short w;
    C4VectorS16N();
    C4VectorS16N(const ::NRadEngine::C4Vector &);
    ::NRadEngine::C4Vector ToC4Vector() const;
};
}
static_assert(sizeof(::NRadEngine::C4VectorS16N) == 8, "sizeof NRadEngine::C4VectorS16N");
static_assert(offsetof(::NRadEngine::C4VectorS16N, x) == 0, "offsetof NRadEngine::C4VectorS16N::x");
static_assert(offsetof(::NRadEngine::C4VectorS16N, y) == 2, "offsetof NRadEngine::C4VectorS16N::y");
static_assert(offsetof(::NRadEngine::C4VectorS16N, z) == 4, "offsetof NRadEngine::C4VectorS16N::z");
static_assert(offsetof(::NRadEngine::C4VectorS16N, w) == 6, "offsetof NRadEngine::C4VectorS16N::w");

namespace NRadEngine {
inline short F32ToS16N(float v)
{
    v = v < -1.0f ? -1.0f : v;
    v = v > 1.0f ? 1.0f : v;
    return (short)(v * 32767.0f);
}
inline C4VectorS16N::C4VectorS16N(const C4Vector &v) : x(F32ToS16N(v.x)), y(F32ToS16N(v.y)), z(F32ToS16N(v.z)), w(F32ToS16N(v.w)) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CHalf::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(x);
    return 0;
}
}

namespace NRadEngine {
inline CHalf::CHalf(float val) { r16_store(val, &x); }
}

#include "engine/libs/essentials/utils.h"
namespace NRadEngine {
inline float r16_load(const unsigned short *src) {
    const unsigned int input = *src << 13;
    const unsigned int bias = (input & 0x0fffffff ? 1 : 0) * 0x38000000;
    const unsigned int result = ((input + 0x70000000) & 0x8fffffff) + bias;
    return bitcast_<float>(result);
}
inline CHalf::operator float() const { float r = r16_load(&x); return r; }
inline C3HVector::operator C3Vector() const {
    C3Vector v(0.0f);
    v.x = r16_load(&x);
    v.y = r16_load(&y);
    v.z = r16_load(&z);
    return v;
}
}

inline unsigned short NRadEngine::CHalf::Raw() const { return x; }

namespace NRadEngine {
inline CHalf::CHalf() { r16_store(0.0f, &x); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::C4VectorS16N::C4VectorS16N() : x(0), y(0), z(0), w(0) {}

namespace NRadEngine {
inline C2HVector::C2HVector()
{
    r16_store(0.0f, &x);
    r16_store(0.0f, &y);
}
}
namespace NRadEngine {
inline C3HVector::C3HVector(const C3Vector &vec) {
    r16_store(vec.x, &x);
    r16_store(vec.y, &y);
    r16_store(vec.z, &z);
}
}
namespace NRadEngine {
inline C4HVector::C4HVector() {
    r16_store(0.0f, &x);
    r16_store(0.0f, &y);
    r16_store(0.0f, &z);
    r16_store(0.0f, &w);
}
}
namespace NRadEngine {
inline C4HVector::C4HVector(const C4Vector &vec) {
    r16_store(vec.x, &x);
    r16_store(vec.y, &y);
    r16_store(vec.z, &z);
    r16_store(vec.w, &w);
}
}
namespace NRadEngine {
inline C2HVector::C2HVector(float x_, float y_)
{
    r16_store(x_, &x);
    r16_store(y_, &y);
}
}
namespace NRadEngine {
inline C4HVector::C4HVector(float ax, float ay, float az, float aw) {
    r16_store(ax, &x);
    r16_store(ay, &y);
    r16_store(az, &z);
    r16_store(aw, &w);
}
}
namespace NRadEngine {
inline C3HVector::C3HVector() {
    r16_store(0.0f, &x);
    r16_store(0.0f, &y);
    r16_store(0.0f, &z);
}
}
