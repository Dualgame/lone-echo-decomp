#pragma once

#include <stddef.h>
namespace NRadEngine {
class CSimpleRandom {
public:
    unsigned int seed;
    CSimpleRandom(unsigned int);
    unsigned int & Seed();
    unsigned int Seed() const;
    void SetSeed(unsigned int);
    unsigned int uint32_();
    int int32_();
    unsigned short uint16_();
    short int16_();
    float real_();
    double lreal_();
    float realp_();
    double lrealp_();
    float reals_() {
        unsigned int u = uint32_();
        union { unsigned int i; float f; } v;
        v.i = (u & 0x7fffff) | 0x3f800000;
        if ((int)u < 0)
            return 2.0f - v.f;
        return v.f - 2.0f;
    }
    double lreals_();
};
}
static_assert(sizeof(::NRadEngine::CSimpleRandom) == 4, "sizeof NRadEngine::CSimpleRandom");
static_assert(offsetof(::NRadEngine::CSimpleRandom, seed) == 0, "offsetof NRadEngine::CSimpleRandom::seed");
namespace NRadEngine {
inline unsigned int CSimpleRandom::uint32_() {
    seed = (seed ^ 0xbc602f) * 0x9e3779b9u;
    seed ^= (seed << 6) ^ (seed >> 26);
    unsigned int i = seed * 0x9e3779b9u;
    i += (i << 5) ^ (i >> 12);
    return i;
}
}

inline NRadEngine::CSimpleRandom::CSimpleRandom(unsigned int a0) : seed(a0) {}

inline void NRadEngine::CSimpleRandom::SetSeed(unsigned int a0) { seed = a0; }
