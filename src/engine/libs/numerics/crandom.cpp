#include "numerics/cmath.h"
#include "numerics/c3vector.h"
#include "numerics/c33matrix.h"
#include "numerics/crandom.h"
#include <stdlib.h>

namespace NRadEngine {
void CRndSeed::Twister() {
    const unsigned int mag01[2] = {0x0u, 0x9908b0dfu};
    unsigned int y;
    int kk;
    for (kk = 0; kk < 624 - 397; kk++) {
        y = (mt[kk] & 0x80000000u) | (mt[kk + 1] & 0x7fffffffu);
        mt[kk] = mt[kk + 397] ^ (y >> 1) ^ mag01[y & 0x1];
    }
    for (; kk < 624 - 1; kk++) {
        y = (mt[kk] & 0x80000000u) | (mt[kk + 1] & 0x7fffffffu);
        mt[kk] = mt[kk + (397 - 624)] ^ (y >> 1) ^ mag01[y & 0x1];
    }
    y = (mt[624 - 1] & 0x80000000u) | (mt[0] & 0x7fffffffu);
    mt[624 - 1] = mt[397 - 1] ^ (y >> 1) ^ mag01[y & 0x1];
    for (kk = 0; kk < 624; kk++) {
        y = mt[kk];
        y ^= (y >> 11);
        y ^= (y << 7) & 0x9d2c5680u;
        y ^= (y << 15) & 0xefc60000u;
        y ^= (y >> 18);
        mt_[kk] = y;
    }
    mti = 0;
}
}
#include "numerics/c2vector.h"
#include "numerics/c22matrix.h"
namespace NRadEngine {
static C2Vector unit2V_(float angle) {
    float s, c;
    CMath::SinCos(angle, s, c);
    return C2Vector(c, s);
}
}
namespace NRadEngine {

static const unsigned int gnoise32_[64] = {
    0x9927148e, 0x08c7aafd, 0x1f3ee6d5, 0xda55bbf6, 0x6a4aa075, 0xff97bde8, 0x9fbc9bde, 0x46a18a81,
    0x63e30b6e, 0x5d6c7a76, 0xca69d388, 0x25b947c3, 0x3fa2ab83, 0xba7c41a6, 0x0195ace5, 0xc109cf7e,
    0x717062d9, 0x0205db8d, 0x54ef8724, 0x3037d4c6, 0x7bcb1bd0, 0xecd8e4b8, 0xdcadce49, 0xc494a913,
    0x0dae398f, 0x0edd5218, 0x85f5fa78, 0x6dafd258, 0x3b53b2a4, 0xbe50a551, 0x11f42dfc, 0xf1169848,
    0x663ddf86, 0x2f2e445e, 0x176b0736, 0xb64c298b, 0xe75f89e2, 0xe121a7cd, 0xed65c94d, 0x239ceefe,
    0x04b77d33, 0x402a9a9e, 0xf35b10b3, 0x921c7782, 0x571e4e20, 0x8c067222, 0xfb732c67, 0xbf0ac259,
    0x0cf95c79, 0x68121a28, 0x42193474, 0xf884c0b1, 0x9d15f038, 0x6f3af260, 0x91eb90b4, 0x61357f1d,
    0x5603325a, 0x932bc5a3, 0x434b0f80, 0x3ce0a8f7, 0x2664d196, 0x4fcc45d7, 0xb5e9b0c8, 0xea31d600,
};
static inline unsigned int lattice__(int x) {
    x ^= _rotl(x, 11) ^ _rotr(x, 11);
    const unsigned char *t = (const unsigned char *)gnoise32_;
    return _rotl(*(const unsigned int *)(t + (((unsigned int)x >> 16) & 0xfc)), 3) ^ _rotl(*(const unsigned int *)(t + (((unsigned int)x >> 10) & 0xfc)), 2) ^
           _rotl(*(const unsigned int *)(t + (((unsigned int)x >> 4) & 0xfc)), 1) ^ *(const unsigned int *)(t + (((unsigned int)x & 63) << 2));
}

}

namespace NRadEngine {

CRandom::CRandom(unsigned int initseed) : seed(0) {
    seed.SetSeed(initseed);
}

}
namespace NRadEngine {
C3Vector CRandom::C3Vector_(float angle) {
    C3Vector v(0.0f, 0.0f, 0.0f);
    CMath::SinCos(real_() * 6.28318548f, v.x, v.y);
    float s = CMath::Lerp(real_(), 1.0f, CMath::Cos(angle));
    v.z = s;
    s = CMath::Sqrt(CMath::Clamp(1.0f - s * s, 0.0f, 1.0f));
    v.x *= s;
    v.y *= s;
    return v;
}
}
namespace NRadEngine {
C33Matrix CRandom::C33Matrix_(float angle) {
    C3Vector dir = C3Vector_(3.14159274f);
    float xx, xy, xz;
    dir.Get(xx, xy, xz);
    float r2 = xx * xx + xy * xy;
    if (r2 <= 0.0f) {
        xx = 1.0f;
        xy = 0.0f;
        xz = 0.0f;
        r2 = 1.0f;
    }
    float hi = CMath::InvSqrt(r2);
    float yx = xy * hi;
    float yy = -xx * hi;
    float zx = -xz * yy;
    float zy = xz * yx;
    float zz = xx * yy - xy * yx;
    float roll = real_() * angle;
    float s, c;
    CMath::SinCos(roll, s, c);
    return C33Matrix(xx * c + yx * s, xy * c + yy * s, xz * c, yx * c - xx * s, yy * c - xy * s, -xz * s, zx, zy, zz);
}
}
namespace NRadEngine {
float CRandom::noise_(double x) {
    int xi = (int)x;
    if (x < -x) xi--;
    float pct = (float)(x - xi);
    unsigned int n1 = lattice__(xi);
    unsigned int n2 = lattice__(xi + 1);
    unsigned int buf[4];
    buf[0] = ((n1 >> 10) & 0x3fffc0) + 0x40400000;
    buf[1] = ((n1 & 0xffff) + 0x800000) << 7;
    buf[2] = ((n2 >> 10) & 0x3fffc0) - ((n1 >> 10) & 0x3fffc0) + 0x40400000;
    buf[3] = ((n2 & 0xffff) + 0x800000) << 7;
    float pct2 = pct * pct;
    float xx1m = (3.0f - (pct + pct)) * pct2;
    float xx0 = ((float *)buf)[0] - 3.0f;
    float dx0m = (pct - 2.0f) * pct2 + pct;
    float xx1 = ((float *)buf)[2] - 3.0f;
    float val = xx1m * xx1 + xx0;
    float dx0 = ((float *)buf)[1] - 3.0f;
    val += dx0m * dx0;
    float dx1m = pct * pct2 - pct2;
    float dx1 = ((float *)buf)[3] - 3.0f;
    val += dx1m * dx1;
    val = val * 0.75f + 0.125f;
    return (3.0f - (val + val)) * (val * val);
}
}

namespace NRadEngine {
static const float fr5s[31] = {-2.0000f, -1.8667f, -1.7333f, -1.6000f, -1.4667f, -1.3333f, -1.2000f, -1.0667f, -0.9333f, -0.8000f, -0.6667f, -0.5333f, -0.4000f, -0.2667f, -0.1333f, 0.0000f, 0.1333f, 0.2667f, 0.4000f, 0.5333f, 0.6667f, 0.8000f, 0.9333f, 1.0667f, 1.2000f, 1.3333f, 1.4667f, 1.6000f, 1.7333f, 1.8667f, 2.0000f};
static const float fr5u[31] = {-1.0000f, -0.9333f, -0.8667f, -0.8000f, -0.7333f, -0.6667f, -0.6000f, -0.5333f, -0.4667f, -0.4000f, -0.3333f, -0.2667f, -0.2000f, -0.1333f, -0.0667f, 0.0000f, 0.0667f, 0.1333f, 0.2000f, 0.2667f, 0.3333f, 0.4000f, 0.4667f, 0.5333f, 0.6000f, 0.6667f, 0.7333f, 0.8000f, 0.8667f, 0.9333f, 1.0000f};
static const float fr4s[16] = {-1.0000f, -0.8667f, -0.7333f, -0.6000f, -0.4667f, -0.3333f, -0.2000f, -0.0667f, 0.0667f, 0.2000f, 0.3333f, 0.4667f, 0.6000f, 0.7333f, 0.8667f, 1.0000f};
static const float *fr4u = &fr5u[15];
static const float *fr4d = &fr5s[15];
}

namespace NRadEngine {
C22Matrix CRandom::C22Matrix_(float angle) {
    float s = 0.0f, c = 0.0f;
    CMath::SinCos(real_() * angle, s, c);
    return C22Matrix(c, s, -s, c);
}
C2Vector CRandom::C2Vector_(float angle) { return unit2V_(real_() * angle); }
C3Vector CRandom::C3Vector_g() {
    do {
        C3Vector v(realg_(), realg_(), realg_());
        if (v.Mag() > FLT_EPSILON)
            return v.Normalized();
    } while (true);
}
C2Vector CRandom::disc_(float angle) {
    float s, c;
    CMath::SinCos(angle * real_(), s, c);
    return C2Vector(c, s) * CMath::Sqrt(real_());
}
static inline unsigned int lattice__(int x, int y) {
    unsigned int h = lattice__(y);
    h = _rotl(h, 4);
    return lattice__(x ^ h);
}
static inline unsigned int lattice__(int x, int y, int z) {
    unsigned int h = lattice__(z);
    h = _rotl(h, 4);
    h = lattice__(y ^ h);
    h = _rotl(h, 4);
    return lattice__(x ^ h);
}
void CRandom::lattice27_(int x, int y, int z, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    for (int k = z - 1; k <= z + 1; k++) {
        unsigned int hz = lattice__(k);
        hz = _rotl(hz, 4);
        unsigned int h0 = lattice__((y - 1) ^ hz);
        h0 = _rotl(h0, 4);
        unsigned int h1 = lattice__(y ^ hz);
        h1 = _rotl(h1, 4);
        unsigned int h2 = lattice__((y + 1) ^ hz);
        h2 = _rotl(h2, 4);
        vtx[0] = lattice__((x - 1) ^ h0);
        vtx[1] = lattice__(x ^ h0);
        vtx[2] = lattice__((x + 1) ^ h0);
        vtx[3] = lattice__((x - 1) ^ h1);
        vtx[4] = lattice__(x ^ h1);
        vtx[5] = lattice__((x + 1) ^ h1);
        vtx[6] = lattice__((x - 1) ^ h2);
        vtx[7] = lattice__(x ^ h2);
        vtx[8] = lattice__((x + 1) ^ h2);
        vtx += 9;
    }
}
void CRandom::lattice2_(int x, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    vtx[0] = lattice__(x);
    vtx[1] = lattice__(x + 1);
}
void CRandom::lattice3_(int x, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    vtx[0] = lattice__(x - 1);
    vtx[1] = lattice__(x);
    vtx[2] = lattice__(x + 1);
}
void CRandom::lattice4_(int x, int y, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    unsigned int h0 = lattice__(y);
    h0 = _rotl(h0, 4);
    unsigned int h1 = lattice__(y + 1);
    h1 = _rotl(h1, 4);
    vtx[0] = lattice__(x ^ h0);
    vtx[1] = lattice__((x + 1) ^ h0);
    vtx[2] = lattice__(x ^ h1);
    vtx[3] = lattice__((x + 1) ^ h1);
}
void CRandom::lattice8_(int x, int y, int z, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    unsigned int h0 = lattice__(z);
    h0 = _rotl(h0, 4);
    unsigned int h1 = lattice__(z + 1);
    h1 = _rotl(h1, 4);
    unsigned int h00 = lattice__(y ^ h0);
    h00 = _rotl(h00, 4);
    unsigned int h10 = lattice__((y + 1) ^ h0);
    h10 = _rotl(h10, 4);
    unsigned int h01 = lattice__(y ^ h1);
    h01 = _rotl(h01, 4);
    unsigned int h11 = lattice__((y + 1) ^ h1);
    h11 = _rotl(h11, 4);
    vtx[0] = lattice__(x ^ h00);
    vtx[1] = lattice__((x + 1) ^ h00);
    vtx[2] = lattice__(x ^ h10);
    vtx[3] = lattice__((x + 1) ^ h10);
    vtx[4] = lattice__(x ^ h01);
    vtx[5] = lattice__((x + 1) ^ h01);
    vtx[6] = lattice__(x ^ h11);
    vtx[7] = lattice__((x + 1) ^ h11);
}
void CRandom::lattice9_(int x, int y, unsigned int *vtx) {
    RAD_ASSERT(vtx != 0);
    unsigned int h0 = lattice__(y - 1);
    h0 = _rotl(h0, 4);
    unsigned int h1 = lattice__(y);
    h1 = _rotl(h1, 4);
    unsigned int h2 = lattice__(y + 1);
    h2 = _rotl(h2, 4);
    vtx[0] = lattice__((x - 1) ^ h0);
    vtx[1] = lattice__(x ^ h0);
    vtx[2] = lattice__((x + 1) ^ h0);
    vtx[3] = lattice__((x - 1) ^ h1);
    vtx[4] = lattice__(x ^ h1);
    vtx[5] = lattice__((x + 1) ^ h1);
    vtx[6] = lattice__((x - 1) ^ h2);
    vtx[7] = lattice__(x ^ h2);
    vtx[8] = lattice__((x + 1) ^ h2);
}
unsigned int CRandom::lattice_(int x) { return lattice__(x); }
unsigned int CRandom::lattice_(int x, int y) { return lattice__(x, y); }
unsigned int CRandom::lattice_(int x, int y, int z) { return lattice__(x, y, z); }
unsigned int CRandom::lattice_(int x, int y, int z, int w) {
    unsigned int h = lattice__(w);
    h = _rotl(h, 4);
    h = lattice__(z ^ h);
    h = _rotl(h, 4);
    h = lattice__(y ^ h);
    h = _rotl(h, 4);
    return lattice__(x ^ h);
}
double CRandom::lreal_() {
    const unsigned int rnd0 = uint32_();
    const unsigned int rnd1 = uint32_();
    unsigned int rcbuf[2];
    rcbuf[1] = (rnd0 & 0xfffff) | 0x3ff00000;
    rcbuf[0] = rnd1;
    return ((double *)rcbuf)[0] - 1.0;
}
double CRandom::lreale_(double mean) {
    const double p = lrealp_();
    return -CMath::Log(p) * mean;
}
double CRandom::lreale_() {
    const double p = lrealp_();
    return -CMath::Log(p);
}
double CRandom::lrealg_(double mean, double dev) { return lrealg_() * dev + mean; }
double CRandom::lrealg_() {
    static double next = 0.0;
    if (next != 0.0) {
        const double r = next;
        next = 0.0;
        return r;
    }
    const double p = lrealp_();
    const double phi = lreal_() * 6.283185307179586;
    const double s = CMath::Sin(phi);
    const double c = CMath::Cos(phi);
    const double r = CMath::Sqrt(-2.0 * CMath::Log(p));
    const double x = c * r;
    const double y = s * r;
    next = y;
    return x;
}
double CRandom::lrealp_() {
    const unsigned int rnd0 = uint32_();
    const unsigned int rnd1 = uint32_();
    unsigned int rcbuf[2];
    rcbuf[1] = (rnd0 & 0xfffff) | 0x3ff00000;
    rcbuf[0] = rnd1;
    return 2.0 - ((double *)rcbuf)[0];
}
float CRandom::noise_(double x, double y) {
    int xi = (int)x;
    int yi = (int)y;
    if (x < -x) xi--;
    if (y < -y) yi--;
    float fx = (float)(x - xi);
    float fy = (float)(y - yi);
    unsigned int vtx[4];
    lattice4_(xi, yi, vtx);
    unsigned int n0 = vtx[0];
    unsigned int n1 = vtx[1];
    unsigned int n2 = vtx[2];
    unsigned int n3 = vtx[3];
    unsigned int buf[16];
    buf[0] = ((n0 >> 10) & 0x3ff800) | 0x40400000;
    buf[1] = ((n0 << 2) & 0x7f0000) | 0x40000000;
    buf[2] = ((n0 << 9) & 0x7f0000) | 0x40000000;
    buf[3] = ((n0 << 16) & 0x7f0000) | 0x40000000;
    float two = 2.0f;
    float three = 3.0f;
    buf[4] = ((n1 >> 10) & 0x3ff800) | 0x40400000;
    buf[5] = ((n1 << 2) & 0x7f0000) | 0x40000000;
    buf[6] = ((n1 << 9) & 0x7f0000) | 0x40000000;
    buf[7] = ((n1 << 16) & 0x7f0000) | 0x40000000;
    const float xx = fx * fx;
    const float yy = fy * fy;
    buf[8] = ((n2 >> 10) & 0x3ff800) | 0x40400000;
    buf[9] = ((n2 << 2) & 0x7f0000) | 0x40000000;
    buf[10] = ((n2 << 9) & 0x7f0000) | 0x40000000;
    buf[11] = ((n2 << 16) & 0x7f0000) | 0x40000000;
    const float sx = xx * (three - two * fx);
    const float sy = yy * (three - two * fy);
    buf[12] = ((n3 >> 10) & 0x3ff800) | 0x40400000;
    buf[13] = ((n3 << 2) & 0x7f0000) | 0x40000000;
    buf[14] = ((n3 << 9) & 0x7f0000) | 0x40000000;
    buf[15] = ((n3 << 16) & 0x7f0000) | 0x40000000;
    const float dx1 = xx * fx - xx;
    const float dy1 = yy * fy - yy;
    const float a0 = ((float *)buf)[0];
    const float a1 = ((float *)buf)[1];
    const float a2 = ((float *)buf)[2];
    const float a3 = ((float *)buf)[3];
    const float dx0 = xx * (fx - two) + fx;
    const float dy0 = yy * (fy - two) + fy;
    const float b0 = ((float *)buf)[4];
    const float b1 = ((float *)buf)[5];
    const float b2 = ((float *)buf)[6];
    const float b3 = ((float *)buf)[7];
    float bias = three * (dx0 + dx1) + three;
    const float c0 = ((float *)buf)[8];
    const float c1 = ((float *)buf)[9];
    const float c2 = ((float *)buf)[10];
    const float c3 = ((float *)buf)[11];
    const float v0 = a0 + (b0 - a0) * sx + a2 * dx0 + b2 * dx1;
    const float d0 = a1 + (b1 - a1) * sx + a3 * dx0 + b3 * dx1;
    const float e0 = ((float *)buf)[12];
    const float e1 = ((float *)buf)[13];
    const float e2 = ((float *)buf)[14];
    const float e3 = ((float *)buf)[15];
    const float v1 = c0 + (e0 - c0) * sx + c2 * dx0 + e2 * dx1;
    const float d1 = c1 + (e1 - c1) * sx + c3 * dx0 + e3 * dx1;
    bias = bias * (dy0 + dy1) + bias - 0.3f;
    const float val = v0 - bias + (v1 - v0) * sy + d0 * dy0 + d1 * dy1;
    float k0 = 1.17188f;
    float k1 = 0.48828f;
    return val * val * (k0 - k1 * val);
}
float CRandom::noise_(double x, double y, double z) {
    float zero = 0.0f;
    int xi = (int)x;
    int yi = (int)y;
    int zi = (int)z;
    if (x < zero) xi--;
    if (y < zero) yi--;
    if (z < zero) zi--;
    float fx = (float)(x - xi);
    float fy = (float)(y - yi);
    float fz = (float)(z - zi);
    unsigned int vtx[8];
    lattice8_(xi, yi, zi, vtx);
    float two = 2.0f;
    float three = 3.0f;
    const float xx = fx * fx;
    const float yy = fy * fy;
    const float zz = fz * fz;
    float s0 = xx * (3.0f - 2.0f * fx);
    const float sy = yy * (3.0f - 2.0f * fy);
    const float sz = zz * (3.0f - 2.0f * fz);
    float s2 = xx * fx - xx;
    const float dy1 = yy * fy - yy;
    const float dz1 = zz * fz - zz;
    float s1 = xx * (fx - 2.0f) + fx;
    const float dy0 = yy * (fy - 2.0f) + fy;
    const float dz0 = zz * (fz - 2.0f) + fz;
    float hy[3];
    hy[0] = sy;
    hy[1] = dy0;
    hy[2] = dy1;
    float hz[3];
    hz[0] = sz;
    hz[1] = dz0;
    hz[2] = dz1;
    float row[4][4];
    const unsigned int *src = vtx;
    float *dst = row[0];
    for (unsigned int i = 0; i < 4; i++) {
        const unsigned int n0 = src[0];
        const unsigned int n1 = src[1];
        const float v0 = fr4u[(n0 >> 28) & 15];
        const float w0 = fr4u[((n1 >> 28) & 15) - ((n0 >> 28) & 15)];
        const float v1 = fr4s[(n0 >> 20) & 15];
        const float w1 = fr4d[((n1 >> 20) & 15) - ((n0 >> 20) & 15)];
        const float v2 = fr4s[(n0 >> 12) & 15];
        const float w2 = fr4d[((n1 >> 12) & 15) - ((n0 >> 12) & 15)];
        const float v3 = fr4s[(n0 >> 4) & 15];
        const float w3 = fr4d[((n1 >> 4) & 15) - ((n0 >> 4) & 15)];
        const float p0 = fr4s[(n0 >> 24) & 15];
        const float q0 = fr4s[(n1 >> 24) & 15];
        const float p1 = fr4s[(n0 >> 16) & 15];
        const float q1 = fr4s[(n1 >> 16) & 15];
        const float p2 = fr4s[(n0 >> 8) & 15];
        const float q2 = fr4s[(n1 >> 8) & 15];
        const float p3 = fr4s[n0 & 15];
        const float q3 = fr4s[n1 & 15];
        dst[0] = v0 + w0 * s0 + p0 * s1 + q0 * s2;
        dst[1] = v1 + w1 * s0 + p1 * s1 + q1 * s2;
        dst[2] = v2 + w2 * s0 + p2 * s1 + q2 * s2;
        dst[3] = v3 + w3 * s0 + p3 * s1 + q3 * s2;
        src += 2;
        dst += 4;
    }
    s0 = hz[0];
    s1 = hz[1];
    s2 = hz[2];
    const float d1 = row[1][1] + (row[3][1] - row[1][1]) * s0 + row[1][3] * s1 + row[3][3] * s2;
    const float d0 = row[0][1] + (row[2][1] - row[0][1]) * s0 + row[0][3] * s1 + row[2][3] * s2;
    const float v1 = row[1][0] + (row[3][0] - row[1][0]) * s0 + row[1][2] * s1 + row[3][2] * s2;
    const float v0 = row[0][0] + (row[2][0] - row[0][0]) * s0 + row[0][2] * s1 + row[2][2] * s2;
    float val = v0 + (v1 - v0) * hy[0] + d0 * hy[1] + d1 * hy[2];
    float k0 = 0.625f;
    float k1 = 0.1875f;
    val = val * k0 + k1;
    val = val * val * (3.0f - 2.0f * val);
    return val;
}
float CRandom::noise_(double x, double y, double z, C3Vector &grad) {
    float two = 2.0f;
    float three = 3.0f;
    const double zero = x - x;
    int xi = (int)x;
    int yi = (int)y;
    int zi = (int)z;
    if (x < zero) xi--;
    if (y < zero) yi--;
    if (z < zero) zi--;
    float fx = (float)(x - xi);
    float fy = (float)(y - yi);
    float fz = (float)(z - zi);
    unsigned int vtx[8];
    lattice8_(xi, yi, zi, vtx);
    const float xx = fx * fx;
    const float yy = fy * fy;
    const float zz = fz * fz;
    float s1 = xx * fx - xx;
    const float dy1 = yy * fy - yy;
    const float dz1 = zz * fz - zz;
    float s0 = xx * (fx - 2.0f) + fx;
    const float dy0 = yy * (fy - 2.0f) + fy;
    const float dz0 = zz * (fz - 2.0f) + fz;
    fx = xx * (3.0f - 2.0f * fx);
    fy = yy * (3.0f - 2.0f * fy);
    fz = zz * (3.0f - 2.0f * fz);
    float hy[2];
    hy[0] = dy0;
    hy[1] = dy1;
    float hz[2];
    hz[0] = dz0;
    hz[1] = dz1;
    float row[8][4];
    const unsigned int *src = vtx;
    float *dst = row[0];
    for (unsigned int i = 0; i < 4; i++) {
        const unsigned int n0 = src[0];
        const unsigned int n1 = src[1];
        const float v0 = fr4u[(n0 >> 28) & 15];
        const float w0 = fr4u[((n1 >> 28) & 15) - ((n0 >> 28) & 15)];
        const float v1 = fr4s[(n0 >> 20) & 15];
        const float w1 = fr4d[((n1 >> 20) & 15) - ((n0 >> 20) & 15)];
        const float v2 = fr4s[(n0 >> 12) & 15];
        const float w2 = fr4d[((n1 >> 12) & 15) - ((n0 >> 12) & 15)];
        const float v3 = fr4s[(n0 >> 4) & 15];
        const float w3 = fr4d[((n1 >> 4) & 15) - ((n0 >> 4) & 15)];
        const float p0 = fr4s[(n0 >> 24) & 15];
        const float q0 = fr4s[(n1 >> 24) & 15];
        const float p1 = fr4s[(n0 >> 16) & 15];
        const float q1 = fr4s[(n1 >> 16) & 15];
        const float p2 = fr4s[(n0 >> 8) & 15];
        const float q2 = fr4s[(n1 >> 8) & 15];
        const float p3 = fr4s[n0 & 15];
        const float q3 = fr4s[n1 & 15];
        dst[0] = v0 + w0 * fx + p0 * s0 + q0 * s1;
        dst[1] = v1 + w1 * fx + p1 * s0 + q1 * s1;
        dst[2] = v2 + w2 * fx + p2 * s0 + q2 * s1;
        dst[3] = v3 + w3 * fx + p3 * s0 + q3 * s1;
        src += 2;
        dst += 4;
    }
    s0 = hz[0];
    s1 = hz[1];
    src = vtx;
    for (unsigned int i = 0; i < 4; i++) {
        const unsigned int n0 = src[0];
        const unsigned int n1 = src[4];
        const float v0 = fr4u[(n0 >> 28) & 15];
        const float w0 = fr4u[((n1 >> 28) & 15) - ((n0 >> 28) & 15)];
        const float v1 = fr4s[(n0 >> 20) & 15];
        const float w1 = fr4d[((n1 >> 20) & 15) - ((n0 >> 20) & 15)];
        const float v2 = fr4s[(n0 >> 24) & 15];
        const float w2 = fr4d[((n1 >> 24) & 15) - ((n0 >> 24) & 15)];
        const float v3 = fr4s[(n0 >> 16) & 15];
        const float w3 = fr4d[((n1 >> 16) & 15) - ((n0 >> 16) & 15)];
        const float p0 = fr4s[(n0 >> 12) & 15];
        const float q0 = fr4s[(n1 >> 12) & 15];
        const float p1 = fr4s[(n0 >> 4) & 15];
        const float q1 = fr4s[(n1 >> 4) & 15];
        const float p2 = fr4s[(n0 >> 8) & 15];
        const float q2 = fr4s[(n1 >> 8) & 15];
        const float p3 = fr4s[n0 & 15];
        const float q3 = fr4s[n1 & 15];
        dst[0] = v0 + w0 * fz + p0 * s0 + q0 * s1;
        dst[1] = v2 + w2 * fz + p2 * s0 + q2 * s1;
        dst[2] = v1 + w1 * fz + p1 * s0 + q1 * s1;
        dst[3] = v3 + w3 * fz + p3 * s0 + q3 * s1;
        src += 1;
        dst += 4;
    }
    const float d1 = row[1][1] + (row[3][1] - row[1][1]) * fz + row[1][3] * s0 + row[3][3] * s1;
    const float d0 = row[0][1] + (row[2][1] - row[0][1]) * fz + row[0][3] * s0 + row[2][3] * s1;
    const float v1 = row[1][0] + (row[3][0] - row[1][0]) * fz + row[1][2] * s0 + row[3][2] * s1;
    const float v0 = row[0][0] + (row[2][0] - row[0][0]) * fz + row[0][2] * s0 + row[2][2] * s1;
    float gy = v1 - v0;
    s0 = hy[0];
    s1 = hy[1];
    float val = v0 + gy * fy + d0 * s0 + d1 * s1;
    const float z1 = row[2][2] + (row[3][2] - row[2][2]) * fy + row[2][3] * s0 + row[3][3] * s1;
    const float z0 = row[0][2] + (row[1][2] - row[0][2]) * fy + row[0][3] * s0 + row[1][3] * s1;
    float gz = row[2][0] + (row[3][0] - row[2][0]) * fy + row[2][1] * s0 + row[3][1] * s1 - row[0][0] - (row[1][0] - row[0][0]) * fy - row[0][1] * s0 - row[1][1] * s1;
    const float x1 = row[5][2] + (row[7][2] - row[5][2]) * fy + row[5][3] * s0 + row[7][3] * s1;
    const float x0 = row[4][2] + (row[6][2] - row[4][2]) * fy + row[4][3] * s0 + row[6][3] * s1;
    float gx = row[5][0] + (row[7][0] - row[5][0]) * fy + row[5][1] * s0 + row[7][1] * s1 - row[4][0] - (row[6][0] - row[4][0]) * fy - row[4][1] * s0 - row[6][1] * s1;
    float six = 6.0f;
    gz *= 6.0f;
    gy *= 6.0f;
    gx *= 6.0f;
    const float tx = fx - fx * fx;
    const float ty = fy - fy * fy;
    const float tz = fz - fz * fz;
    const float ux = fx - 3.0f * tx;
    const float uy = fy - 3.0f * ty;
    const float uz = fz - 3.0f * tz;
    const float wx = ux - 2.0f * fx;
    const float wy = uy - 2.0f * fy;
    const float wz = uz - 2.0f * fz;
    grad.x = gx * tx + x1 * ux + (x0 * wx + x0);
    grad.y = gy * ty + d1 * uy + (d0 * wy + d0);
    grad.z = gz * tz + z1 * uz + (z0 * wz + z0);
    float k0 = 0.625f;
    float k1 = 0.1875f;
    val = val * k0 + k1;
    val = val * val * (3.0f - 2.0f * val);
    return val;
}
float CRandom::reale_(float mean) {
    const float p = realp_();
    return -CMath::Log(p) * mean;
}
float CRandom::realp_() {
    const unsigned int rnd = uint32_();
    float rcbuf;
    *(unsigned int *)&rcbuf = (rnd & 0x7fffff) | 0x3f800000;
    return 2.0f - rcbuf;
}
float CRandom::reale_() {
    const float p = realp_();
    return -CMath::Log(p);
}
float CRandom::realg_(float mean, float dev) { return realg_() * dev + mean; }
float CRandom::realg_() {
    static float next = 0.0f;
    if (next != 0.0f) {
        const float r = next;
        next = 0.0f;
        return r;
    }
    const float p = realp_();
    const float phi = real_() * 6.28318548f;
    float s, c;
    CMath::SinCos(phi, s, c);
    const float r = CMath::Sqrt(-2.0f * CMath::Log(p));
    const float x = c * r;
    const float y = s * r;
    next = y;
    return x;
}
void CRandom::shuffle_(char *buf) {
    RAD_ASSERT(buf != 0);
    unsigned int n = 0;
next:
    const int c = buf[n];
    n++;
    if (c != 0)
        goto next;
    shuffle_((unsigned char *)buf, n);
}
void CRandom::shuffle_(unsigned char *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    if (n == 0)
        return;
    for (unsigned int i = 1; i < n; i++) {
        const unsigned int a = buf[i];
        const unsigned int j = dice_(i + 1);
        const unsigned int b = buf[j];
        buf[i] = (unsigned char)b;
        buf[j] = (unsigned char)a;
    }
}
void CRandom::shuffle_(char *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    shuffle_((unsigned char *)buf, n);
}
void CRandom::shuffle_(short *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    shuffle_((unsigned short *)buf, n);
}
void CRandom::shuffle_(unsigned short *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    if (n == 0)
        return;
    for (unsigned int i = 1; i < n; i++) {
        const unsigned int a = buf[i];
        const unsigned int j = dice_(i + 1);
        const unsigned int b = buf[j];
        buf[i] = (unsigned char)b;
        buf[j] = (unsigned char)a;
    }
}
void CRandom::shuffle_(int *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    shuffle_((unsigned int *)buf, n);
}
void CRandom::shuffle_(unsigned int *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    if (n == 0)
        return;
    for (unsigned int i = 1; i < n; i++) {
        const unsigned int a = buf[i];
        const unsigned int j = dice_(i + 1);
        const unsigned int b = buf[j];
        buf[i] = b;
        buf[j] = a;
    }
}
void CRandom::shuffle_(float *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    if (n == 0)
        return;
    for (unsigned int i = 1; i < n; i++) {
        const float a = buf[i];
        const unsigned int j = dice_(i + 1);
        const float b = buf[j];
        buf[i] = b;
        buf[j] = a;
    }
}
void CRandom::shuffle_(double *buf, unsigned int n) {
    RAD_ASSERT(buf != 0);
    if (n == 0)
        return;
    for (unsigned int i = 1; i < n; i++) {
        const double a = buf[i];
        const unsigned int j = dice_(i + 1);
        const double b = buf[j];
        buf[i] = b;
        buf[j] = a;
    }
}
float CRandom::turbulence_(double x, double y, double z, C3Vector &grad, unsigned int) {
    C3Vector g(0.0f);
    float val = noise_(x, y, z, grad);
    val += noise_(x * 2.0, y * 2.0, z * 2.0, g) / 2.0f;
    grad += g;
    val += noise_(x * 4.0, y * 4.0, z * 4.0, g) / 4.0f;
    grad += g;
    val += noise_(x * 8.0, y * 8.0, z * 8.0, g) / 8.0f;
    grad += g;
    val += noise_(x * 16.0, y * 16.0, z * 16.0, g) / 16.0f;
    grad += g;
    return val * 0.516129017f;
}
}
