#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SH4; }
namespace NRadEngine { struct SH9; }
namespace NRadEngine { struct SH25; }
namespace NRadEngine { struct SH4Color; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SHColor; }
namespace NRadEngine { struct SH25Color; }
namespace NRadEngine { struct SH9Half; }
namespace NRadEngine { struct SH4Half; }
namespace NRadEngine {
struct SH4 {
public:
    float c[4];
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    ::NRadEngine::SH4 & operator+=(const ::NRadEngine::SH4 &);
    ::NRadEngine::SH4 & operator-=(const ::NRadEngine::SH4 &);
    ::NRadEngine::SH4 & operator*=(float);
    unsigned int operator==(const ::NRadEngine::SH4 &) const;
    ::NRadEngine::SH4 operator+(const ::NRadEngine::SH4 &) const;
    ::NRadEngine::SH4 operator-(const ::NRadEngine::SH4 &) const;
    ::NRadEngine::SH4 operator*(float) const;
    float SquaredMag() const;
    float Mag() const;
    static ::NRadEngine::SH4 Unit();
    static ::NRadEngine::SH4 Zero();
    static ::NRadEngine::SH4 One();
    static ::NRadEngine::SH4 HBasisOne();
};
}
static_assert(sizeof(::NRadEngine::SH4) == 16, "sizeof NRadEngine::SH4");
static_assert(offsetof(::NRadEngine::SH4, c) == 0, "offsetof NRadEngine::SH4::c");
namespace NRadEngine {
struct SHL4 {
public:
    double c[4];
    const double & operator[](unsigned __int64) const;
    double & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SHL4) == 32, "sizeof NRadEngine::SHL4");
static_assert(offsetof(::NRadEngine::SHL4, c) == 0, "offsetof NRadEngine::SHL4::c");
namespace NRadEngine {
struct SH9 {
public:
    float c[9];
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    ::NRadEngine::SH9 & operator+=(const ::NRadEngine::SH9 &);
    ::NRadEngine::SH9 & operator-=(const ::NRadEngine::SH9 &);
    ::NRadEngine::SH9 & operator*=(float);
    ::NRadEngine::SH9 operator+(const ::NRadEngine::SH9 &) const;
    ::NRadEngine::SH9 operator-(const ::NRadEngine::SH9 &) const;
    ::NRadEngine::SH9 operator*(float) const;
    float SquaredMag() const;
    float Mag() const;
    operator ::NRadEngine::SH4() const;
    static ::NRadEngine::SH9 Unit();
    static ::NRadEngine::SH9 Zero();
    static ::NRadEngine::SH9 FromSH4(const ::NRadEngine::SH4 &);
};
}
static_assert(sizeof(::NRadEngine::SH9) == 36, "sizeof NRadEngine::SH9");
static_assert(offsetof(::NRadEngine::SH9, c) == 0, "offsetof NRadEngine::SH9::c");
namespace NRadEngine {
struct SHL9 {
public:
    double c[9];
    const double & operator[](unsigned __int64) const;
    double & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SHL9) == 72, "sizeof NRadEngine::SHL9");
static_assert(offsetof(::NRadEngine::SHL9, c) == 0, "offsetof NRadEngine::SHL9::c");
namespace NRadEngine {
struct SH25 {
public:
    float c[25];
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    ::NRadEngine::SH25 & operator+=(const ::NRadEngine::SH25 &);
    ::NRadEngine::SH25 & operator-=(const ::NRadEngine::SH25 &);
    ::NRadEngine::SH25 & operator*=(float);
    ::NRadEngine::SH25 operator+(const ::NRadEngine::SH25 &) const;
    ::NRadEngine::SH25 operator-(const ::NRadEngine::SH25 &) const;
    ::NRadEngine::SH25 operator*(float) const;
    float SquaredMag() const;
    float Mag() const;
    operator ::NRadEngine::SH4() const;
    operator ::NRadEngine::SH9() const;
    static ::NRadEngine::SH25 Unit();
    static ::NRadEngine::SH25 Zero();
    static ::NRadEngine::SH25 FromSH4(const ::NRadEngine::SH4 &);
    static ::NRadEngine::SH25 FromSH9(const ::NRadEngine::SH9 &);
};
}
static_assert(sizeof(::NRadEngine::SH25) == 100, "sizeof NRadEngine::SH25");
static_assert(offsetof(::NRadEngine::SH25, c) == 0, "offsetof NRadEngine::SH25::c");
namespace NRadEngine {
struct SH4Color {
public:
    ::NRadEngine::SH4 r;
    ::NRadEngine::SH4 g;
    ::NRadEngine::SH4 b;
    const ::NRadEngine::SH4 & operator[](unsigned __int64) const;
    ::NRadEngine::SH4 & operator[](unsigned __int64);
    ::NRadEngine::SH4Color & operator+=(const ::NRadEngine::SH4Color &);
    ::NRadEngine::SH4Color & operator-=(const ::NRadEngine::SH4Color &);
    ::NRadEngine::SH4Color & operator*=(float);
    ::NRadEngine::SH4Color & operator*=(const ::NRadEngine::C3Vector &);
    unsigned int operator==(const ::NRadEngine::SH4Color &) const;
    ::NRadEngine::SH4Color operator+(const ::NRadEngine::SH4Color &) const;
    ::NRadEngine::SH4Color operator-(const ::NRadEngine::SH4Color &) const;
    ::NRadEngine::SH4Color operator*(float) const;
    ::NRadEngine::SH4Color operator*(const ::NRadEngine::C3Vector &) const;
    float SquaredMag() const;
    float Mag() const;
    static ::NRadEngine::SH4Color Unit();
    static ::NRadEngine::SH4Color Zero();
};
}
static_assert(sizeof(::NRadEngine::SH4Color) == 48, "sizeof NRadEngine::SH4Color");
static_assert(offsetof(::NRadEngine::SH4Color, r) == 0, "offsetof NRadEngine::SH4Color::r");
static_assert(offsetof(::NRadEngine::SH4Color, g) == 16, "offsetof NRadEngine::SH4Color::g");
static_assert(offsetof(::NRadEngine::SH4Color, b) == 32, "offsetof NRadEngine::SH4Color::b");
namespace NRadEngine {
struct SHColor {
public:
    ::NRadEngine::SH9 r;
    ::NRadEngine::SH9 g;
    ::NRadEngine::SH9 b;
    const ::NRadEngine::SH9 & operator[](unsigned __int64) const;
    ::NRadEngine::SH9 & operator[](unsigned __int64);
    ::NRadEngine::SHColor & operator+=(const ::NRadEngine::SHColor &);
    ::NRadEngine::SHColor & operator-=(const ::NRadEngine::SHColor &);
    ::NRadEngine::SHColor & operator*=(float);
    ::NRadEngine::SHColor & operator*=(const ::NRadEngine::C3Vector &);
    ::NRadEngine::SHColor operator+(const ::NRadEngine::SHColor &) const;
    ::NRadEngine::SHColor operator-(const ::NRadEngine::SHColor &) const;
    ::NRadEngine::SHColor operator*(float) const;
    ::NRadEngine::SHColor operator*(const ::NRadEngine::C3Vector &) const;
    float SquaredMag() const;
    float Mag() const;
    operator ::NRadEngine::SH4Color() const;
    static ::NRadEngine::SHColor Unit();
    static ::NRadEngine::SHColor Zero();
    static ::NRadEngine::SHColor FromSH4Color(const ::NRadEngine::SH4Color &);
};
}
static_assert(sizeof(::NRadEngine::SHColor) == 108, "sizeof NRadEngine::SHColor");
static_assert(offsetof(::NRadEngine::SHColor, r) == 0, "offsetof NRadEngine::SHColor::r");
static_assert(offsetof(::NRadEngine::SHColor, g) == 36, "offsetof NRadEngine::SHColor::g");
static_assert(offsetof(::NRadEngine::SHColor, b) == 72, "offsetof NRadEngine::SHColor::b");
namespace NRadEngine {
struct SH25Color {
public:
    ::NRadEngine::SH25 r;
    ::NRadEngine::SH25 g;
    ::NRadEngine::SH25 b;
    const ::NRadEngine::SH25 & operator[](unsigned __int64) const;
    ::NRadEngine::SH25 & operator[](unsigned __int64);
    ::NRadEngine::SH25Color & operator+=(const ::NRadEngine::SH25Color &);
    ::NRadEngine::SH25Color & operator-=(const ::NRadEngine::SH25Color &);
    ::NRadEngine::SH25Color & operator*=(float);
    ::NRadEngine::SH25Color & operator*=(const ::NRadEngine::C3Vector &);
    ::NRadEngine::SH25Color operator+(const ::NRadEngine::SH25Color &) const;
    ::NRadEngine::SH25Color operator-(const ::NRadEngine::SH25Color &) const;
    ::NRadEngine::SH25Color operator*(float) const;
    ::NRadEngine::SH25Color operator*(const ::NRadEngine::C3Vector &) const;
    float SquaredMag() const;
    float Mag() const;
    operator ::NRadEngine::SH4Color() const;
    operator ::NRadEngine::SHColor() const;
    static ::NRadEngine::SH25Color Unit();
    static ::NRadEngine::SH25Color Zero();
    static ::NRadEngine::SH25Color FromSH4Color(const ::NRadEngine::SH4Color &);
    static ::NRadEngine::SH25Color FromSHColor(const ::NRadEngine::SHColor &);
};
}
static_assert(sizeof(::NRadEngine::SH25Color) == 300, "sizeof NRadEngine::SH25Color");
static_assert(offsetof(::NRadEngine::SH25Color, r) == 0, "offsetof NRadEngine::SH25Color::r");
static_assert(offsetof(::NRadEngine::SH25Color, g) == 100, "offsetof NRadEngine::SH25Color::g");
static_assert(offsetof(::NRadEngine::SH25Color, b) == 200, "offsetof NRadEngine::SH25Color::b");
namespace NRadEngine {
struct SH9Half {
public:
    unsigned short c[9];
    SH9Half();
    SH9Half(const ::NRadEngine::SH9 &);
    operator ::NRadEngine::SH9() const;
};
}
static_assert(sizeof(::NRadEngine::SH9Half) == 18, "sizeof NRadEngine::SH9Half");
static_assert(offsetof(::NRadEngine::SH9Half, c) == 0, "offsetof NRadEngine::SH9Half::c");
namespace NRadEngine {
struct SHColorHalf {
public:
    ::NRadEngine::SH9Half r;
    ::NRadEngine::SH9Half g;
    ::NRadEngine::SH9Half b;
    SHColorHalf();
    SHColorHalf(const ::NRadEngine::SHColor &);
    operator ::NRadEngine::SHColor() const;
    const ::NRadEngine::SH9Half & operator[](unsigned __int64) const;
    ::NRadEngine::SH9Half & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SHColorHalf) == 54, "sizeof NRadEngine::SHColorHalf");
static_assert(offsetof(::NRadEngine::SHColorHalf, r) == 0, "offsetof NRadEngine::SHColorHalf::r");
static_assert(offsetof(::NRadEngine::SHColorHalf, g) == 18, "offsetof NRadEngine::SHColorHalf::g");
static_assert(offsetof(::NRadEngine::SHColorHalf, b) == 36, "offsetof NRadEngine::SHColorHalf::b");
namespace NRadEngine {
struct SH4Half {
public:
    unsigned short c[4];
    SH4Half();
    SH4Half(const ::NRadEngine::SH4 &);
    operator ::NRadEngine::SH4() const;
};
}
static_assert(sizeof(::NRadEngine::SH4Half) == 8, "sizeof NRadEngine::SH4Half");
static_assert(offsetof(::NRadEngine::SH4Half, c) == 0, "offsetof NRadEngine::SH4Half::c");
namespace NRadEngine {
struct SH4ColorHalf {
public:
    ::NRadEngine::SH4Half r;
    ::NRadEngine::SH4Half g;
    ::NRadEngine::SH4Half b;
    SH4ColorHalf();
    SH4ColorHalf(const ::NRadEngine::SH4Color &);
    operator ::NRadEngine::SH4Color() const;
    const ::NRadEngine::SH4Half & operator[](unsigned __int64) const;
    ::NRadEngine::SH4Half & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SH4ColorHalf) == 24, "sizeof NRadEngine::SH4ColorHalf");
static_assert(offsetof(::NRadEngine::SH4ColorHalf, r) == 0, "offsetof NRadEngine::SH4ColorHalf::r");
static_assert(offsetof(::NRadEngine::SH4ColorHalf, g) == 8, "offsetof NRadEngine::SH4ColorHalf::g");
static_assert(offsetof(::NRadEngine::SH4ColorHalf, b) == 16, "offsetof NRadEngine::SH4ColorHalf::b");
namespace NRadEngine {
struct SHSample {
public:
    ::NRadEngine::C3Vector sphc;
    ::NRadEngine::C3Vector dir;
    ::NRadEngine::SH9 coeff;
};
}
static_assert(sizeof(::NRadEngine::SHSample) == 60, "sizeof NRadEngine::SHSample");
static_assert(offsetof(::NRadEngine::SHSample, sphc) == 0, "offsetof NRadEngine::SHSample::sphc");
static_assert(offsetof(::NRadEngine::SHSample, dir) == 12, "offsetof NRadEngine::SHSample::dir");
static_assert(offsetof(::NRadEngine::SHSample, coeff) == 24, "offsetof NRadEngine::SHSample::coeff");
namespace NRadEngine {
struct SUnitSphericalPoint {
public:
    float theta;
    float phi;
};
}
static_assert(sizeof(::NRadEngine::SUnitSphericalPoint) == 8, "sizeof NRadEngine::SUnitSphericalPoint");
static_assert(offsetof(::NRadEngine::SUnitSphericalPoint, theta) == 0, "offsetof NRadEngine::SUnitSphericalPoint::theta");
static_assert(offsetof(::NRadEngine::SUnitSphericalPoint, phi) == 4, "offsetof NRadEngine::SUnitSphericalPoint::phi");
namespace NRadEngine { class C3Vector; void GenerateJitteredCosHemisphere(C3Vector *, unsigned __int64); }

#include "engine/libs/numerics/halfvectors.h"
namespace NRadEngine {
inline SH4 SH4::Zero()
{
    SH4 result = { { 0.0f, 0.0f, 0.0f, 0.0f } };
    return result;
}
inline SH4 SH4::HBasisOne()
{
    SH4 result = Zero();
    result.c[0] = 2.50662732f;
    return result;
}
inline const float &SH4::operator[](unsigned __int64 i) const { RAD_ASSERT(i < 4); return c[i]; }
inline float &SH4::operator[](unsigned __int64 i) { RAD_ASSERT(i < 4); return c[i]; }
inline const double &SHL4::operator[](unsigned __int64 i) const { RAD_ASSERT(i < 4); return c[i]; }
inline double &SHL4::operator[](unsigned __int64 i) { RAD_ASSERT(i < 4); return c[i]; }
inline const double &SHL9::operator[](unsigned __int64 i) const { RAD_ASSERT(i < 9); return c[i]; }
inline double &SHL9::operator[](unsigned __int64 i) { RAD_ASSERT(i < 9); return c[i]; }
inline const float &SH25::operator[](unsigned __int64 i) const { RAD_ASSERT(i < 25); return c[i]; }
inline float &SH25::operator[](unsigned __int64 i) { RAD_ASSERT(i < 25); return c[i]; }
inline const float &SH9::operator[](unsigned __int64 i) const { RAD_ASSERT(i < 9); return c[i]; }
inline float &SH9::operator[](unsigned __int64 i) { RAD_ASSERT(i < 9); return c[i]; }
inline SH9 &SH9::operator+=(const SH9 &sh)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
        c[i] += sh[i];
    return *this;
}
inline SH9 &SH9::operator*=(float s)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
        c[i] *= s;
    return *this;
}
inline SH9 SH9::Zero()
{
    SH9 result = { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return result;
}
inline SHColor &SHColor::operator+=(const SHColor &sh) { r += sh.r; g += sh.g; b += sh.b; return *this; }
inline SHColor &SHColor::operator*=(float s) { r *= s; g *= s; b *= s; return *this; }
inline SHColor SHColor::Zero()
{
    SHColor result = { SH9::Zero(), SH9::Zero(), SH9::Zero() };
    return result;
}
inline SH4Half::SH4Half(const SH4 &sh)
{
    for (unsigned __int64 i = 0; i < 4; ++i)
        r16_store(sh.c[i], &c[i]);
}
}
