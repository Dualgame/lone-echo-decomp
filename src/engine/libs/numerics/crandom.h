#pragma once

#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CRndSeed; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C22Matrix; }
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine {
class CRndSeed {
public:
    unsigned int mt[624];
    unsigned int mt_[624];
    unsigned int mti;
    friend class CRandom;
protected:
    void Init(unsigned int);
    void Twister();
public:
    CRndSeed(unsigned int);
    void SetSeed(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CRndSeed) == 4996, "sizeof NRadEngine::CRndSeed");
static_assert(offsetof(::NRadEngine::CRndSeed, mt) == 0, "offsetof NRadEngine::CRndSeed::mt");
static_assert(offsetof(::NRadEngine::CRndSeed, mt_) == 2496, "offsetof NRadEngine::CRndSeed::mt_");
static_assert(offsetof(::NRadEngine::CRndSeed, mti) == 4992, "offsetof NRadEngine::CRndSeed::mti");
namespace NRadEngine {
class CRandom {
public:
    ::NRadEngine::CRndSeed seed;
    CRandom(unsigned int);
    static ::NRadEngine::CSymbol64 ID();
    ::NRadEngine::CRndSeed & Seed();
    void SetSeed(unsigned int);
    unsigned int uint32_();
    int int32_();
    unsigned short uint16_()
    {
        return (unsigned short)(uint32_() >> 16);
    }
    short int16_();
    float real_() {
        const unsigned int rnd = uint32_();
        float rcbuf[1];
        *(unsigned int *)rcbuf = (rnd & 0x7fffff) | 0x3f800000;
        return *(float *)rcbuf - 1.0f;
    }
    double lreal_();
    float realp_();
    double lrealp_();
    float reals_() {
        unsigned int rnd = uint32_();
        float rcbuf[1];
        *(unsigned int*)rcbuf = (rnd & 0x7fffff) | 0x3f800000;
        float rval = *(float *)rcbuf;
        return (int)rnd < 0 ? 2.f - rval : rval - 2.f;
    }
    double lreals_();
    float reale_();
    float reale_(float);
    double lreale_();
    double lreale_(double);
    float realg_();
    float realg_(float, float);
    double lrealg_();
    double lrealg_(double, double);
    ::NRadEngine::C2Vector C2Vector_(float);
    ::NRadEngine::C3Vector C3Vector_(float);
    ::NRadEngine::C3Vector C3Vector_g();
    ::NRadEngine::C22Matrix C22Matrix_(float);
    ::NRadEngine::C33Matrix C33Matrix_(float);
    ::NRadEngine::C2Vector disc_(float);
    unsigned int dice_(unsigned int);
    unsigned int dice_(unsigned int, unsigned int);
    unsigned int coin_();
    unsigned int coin_(unsigned int);
    unsigned int coin_(unsigned int, unsigned int);
    unsigned int coin_(float);
    void shuffle_(char *);
    void shuffle_(char *, unsigned int);
    void shuffle_(unsigned char *, unsigned int);
    void shuffle_(short *, unsigned int);
    void shuffle_(unsigned short *, unsigned int);
    void shuffle_(int *, unsigned int);
    void shuffle_(unsigned int *, unsigned int);
    void shuffle_(float *, unsigned int);
    void shuffle_(double *, unsigned int);
    unsigned int lattice_(int);
    unsigned int lattice_(int, int);
    unsigned int lattice_(int, int, int);
    unsigned int lattice_(int, int, int, int);
    void lattice2_(int, unsigned int *);
    void lattice4_(int, int, unsigned int *);
    void lattice8_(int, int, int, unsigned int *);
    void lattice3_(int, unsigned int *);
    void lattice9_(int, int, unsigned int *);
    void lattice27_(int, int, int, unsigned int *);
    float noise_(double);
    float noise_(double, double);
    float noise_(double, double, double);
    float noise_(double, double, double, ::NRadEngine::C3Vector &);
    float turbulence_(double, double, double, ::NRadEngine::C3Vector &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CRandom) == 4996, "sizeof NRadEngine::CRandom");
static_assert(offsetof(::NRadEngine::CRandom, seed) == 0, "offsetof NRadEngine::CRandom::seed");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline unsigned int CRandom::uint32_() {
    if (seed.mti == 624) {
        seed.Twister();
        RAD_ASSERT(seed.mti == 0);
    }
    return seed.mt_[seed.mti++];
}
inline unsigned int CRandom::dice_(unsigned int sides) { RAD_ASSERT(sides > 0); return (sides * uint16_()) >> 16; }
}

namespace NRadEngine {
inline void CRndSeed::Init(unsigned int initseed)
{
    mt[0] = initseed;
    for (mti = 1; mti < 624; mti++)
        mt[mti] = 1812433253U * (mt[mti - 1] ^ (mt[mti - 1] >> 30)) + mti;
}
inline void CRndSeed::SetSeed(unsigned int initseed) { Init(initseed); }
inline CRndSeed::CRndSeed(unsigned int initseed) { SetSeed(initseed); }
}
inline int NRadEngine::CRandom::int32_() { return (int)uint32_(); }

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CRandom::ID() { return RAD_SYM("CRandom"); }

namespace NRadEngine {
}
