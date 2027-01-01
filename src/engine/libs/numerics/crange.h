#pragma once
#include <stddef.h>
#ifndef RAD_TYPES_H_DEFINES_CRANGE
#define RAD_TYPES_H_DEFINES_CRANGE
namespace NRadEngine {
class CRange {
protected:
    float _rnd(float) const;
public:
    float l;
    float h;
    CRange(float = 0.0f);
    CRange(float, float);
    void Get(float &, float &) const;
    void Set(float, float);
    float Low() const;
    float High() const;
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    ::NRadEngine::CRange & operator+=(const ::NRadEngine::CRange &);
    ::NRadEngine::CRange & operator+=(float);
    ::NRadEngine::CRange & operator-=(const ::NRadEngine::CRange &);
    ::NRadEngine::CRange & operator-=(float);
    ::NRadEngine::CRange & operator*=(const ::NRadEngine::CRange &);
    ::NRadEngine::CRange & operator*=(float);
    ::NRadEngine::CRange & operator/=(const ::NRadEngine::CRange &);
    ::NRadEngine::CRange & operator/=(float);
    ::NRadEngine::CRange operator-() const;
    void SwapBytes();
    unsigned int Empty() const;
    unsigned int NotEmpty() const;
    unsigned int Invalid() const;
    unsigned int Valid() const;
    unsigned int Encloses(const ::NRadEngine::CRange &) const;
    unsigned int Contains(const ::NRadEngine::CRange &) const;
    unsigned int Overlaps(const ::NRadEngine::CRange &) const;
    unsigned int InClosedRange(float) const;
    unsigned int InOpenRange(float) const;
    float Magnitude() const { return h - l; }
    float Center() const;
    void Center(const ::NRadEngine::CRange &);
    void Stretch(float);
    void Offset(float);
    void Include(float);
    float MapFrom(float) const;
    float MapTo(float) const;
    void AlignLow(const ::NRadEngine::CRange &);
    void AlignHigh(const ::NRadEngine::CRange &);
    float ClampClosed(float) const;
    float ClampOpen(float) const;
    static ::NRadEngine::CRange Lerp(const ::NRadEngine::CRange &, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &);
    static ::NRadEngine::CRange Intersection(const ::NRadEngine::CRange &, const ::NRadEngine::CRange &);
    static ::NRadEngine::CRange Union(const ::NRadEngine::CRange &, const ::NRadEngine::CRange &);
    ::NRadEngine::CRange Intersect(const ::NRadEngine::CRange &);
    ::NRadEngine::CRange Unite(const ::NRadEngine::CRange &);
    float Value() const;
    static unsigned int InRange(float, float, float);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRange) == 8, "sizeof NRadEngine::CRange");
static_assert(offsetof(::NRadEngine::CRange, l) == 0, "offsetof NRadEngine::CRange::l");
static_assert(offsetof(::NRadEngine::CRange, h) == 4, "offsetof NRadEngine::CRange::h");
#endif

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CRange::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(l);
    RAD_INSPECT(h);
    return 0;
}
}

namespace NRadEngine {
inline CRange::CRange(float v) : l(v), h(v) {}
inline CRange::CRange(float l_, float h_) : l(l_), h(h_) {}
inline CRange operator+(const CRange &a, const CRange &b) { return CRange(a.l + b.l, a.h + b.h); }
inline CRange operator*(const CRange &a, const CRange &b) { return CRange(a.l * b.l, a.h * b.h); }
}

inline unsigned int NRadEngine::CRange::NotEmpty() const { return l < h; }

inline float NRadEngine::CRange::Center() const { return l + (h - l) * 0.5f; }

inline unsigned int NRadEngine::CRange::Invalid() const { return h < l; }

inline float NRadEngine::CRange::Low() const { return l; }

inline void NRadEngine::CRange::Set(float l_, float h_) { l = l_; h = h_; }

inline unsigned int NRadEngine::CRange::InClosedRange(float v) const { return v >= l && v <= h; }
