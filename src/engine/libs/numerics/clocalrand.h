#pragma once

#include <stddef.h>
namespace NRadEngine {
class CRandom64 {
public:
    unsigned __int64 s;
    CRandom64();
    CRandom64(unsigned __int64);
    unsigned __int64 Next();
};
}
static_assert(sizeof(::NRadEngine::CRandom64) == 8, "sizeof NRadEngine::CRandom64");
static_assert(offsetof(::NRadEngine::CRandom64, s) == 0, "offsetof NRadEngine::CRandom64::s");
namespace NRadEngine {
class CRandom128 {
public:
    unsigned __int64 s[2];
    CRandom128();
    CRandom128(unsigned __int64);
    unsigned __int64 Next();
};
}
static_assert(sizeof(::NRadEngine::CRandom128) == 16, "sizeof NRadEngine::CRandom128");
static_assert(offsetof(::NRadEngine::CRandom128, s) == 0, "offsetof NRadEngine::CRandom128::s");
namespace NRadEngine {
class CRandom1024 {
public:
    unsigned __int64 s[16];
    unsigned __int64 p;
    CRandom1024();
    CRandom1024(unsigned __int64);
    unsigned __int64 Next();
};
}
static_assert(sizeof(::NRadEngine::CRandom1024) == 136, "sizeof NRadEngine::CRandom1024");
static_assert(offsetof(::NRadEngine::CRandom1024, s) == 0, "offsetof NRadEngine::CRandom1024::s");
static_assert(offsetof(::NRadEngine::CRandom1024, p) == 128, "offsetof NRadEngine::CRandom1024::p");
namespace NRadEngine {
class CRandom1600 {
public:
    unsigned __int64 s[25];
    CRandom1600() {
        CRandom1024 seed;
        for (unsigned __int64 i = 0; i < 25; ++i)
            s[i] = seed.Next();
        Next((unsigned __int64)0);
    }
    CRandom1600(unsigned __int64);
    CRandom1600(const unsigned __int64 *key, unsigned __int64 count) : CRandom1600() { Next(key, count); }
    CRandom1600(const void *, unsigned __int64);
    unsigned __int64 Next(unsigned __int64 seed) {
        static const unsigned __int64 rndc[24] = {
            0x1, 0x8082, 0x800000000000808a, 0x8000000080008000,
            0x808b, 0x80000001, 0x8000000080008081, 0x8000000000008009,
            0x8a, 0x88, 0x80008009, 0x8000000a,
            0x8000808b, 0x800000000000008b, 0x8000000000008089, 0x8000000000008003,
            0x8000000000008002, 0x8000000000000080, 0x800a, 0x800000008000000a,
            0x8000000080008081, 0x8000000000008080, 0x80000001, 0x8000000080008008
        };
        static const unsigned char rotc[24] = {1, 3, 6, 10, 15, 21, 28, 36, 45, 55, 2, 14, 27, 41, 56, 8, 25, 43, 62, 18, 39, 61, 20, 44};
        static const unsigned char piln[24] = {10, 7, 11, 17, 18, 3, 5, 16, 8, 21, 24, 4, 15, 23, 19, 13, 12, 2, 20, 14, 22, 9, 6, 1};
        s[0] ^= seed;
        for (unsigned __int64 round = 0; round < 24; ++round) {
            unsigned __int64 bc[5];
            for (unsigned __int64 i = 0; i < 5; ++i)
                bc[i] = s[i] ^ s[i + 5] ^ s[i + 10] ^ s[i + 15] ^ s[i + 20];
            for (unsigned __int64 i = 0; i < 5; ++i) {
                const unsigned __int64 t = bc[(i + 4) % 5] ^ CMath::RotateL<unsigned __int64>(bc[(i + 1) % 5], 1);
                for (unsigned __int64 k = 0; k < 25; k += 5)
                    s[k + i] ^= t;
            }
            unsigned __int64 t = s[1];
            for (unsigned __int64 i = 0; i < 24; ++i) {
                const unsigned __int64 k = piln[i];
                bc[0] = s[k];
                s[k] = CMath::RotateL<unsigned __int64>(t, rotc[i]);
                t = bc[0];
            }
            for (unsigned __int64 k = 0; k < 25; k += 5) {
                for (unsigned __int64 i = 0; i < 5; ++i)
                    bc[i] = s[k + i];
                for (unsigned __int64 i = 0; i < 5; ++i)
                    s[k + i] ^= ~bc[(i + 1) % 5] & bc[(i + 2) % 5];
            }
            s[0] ^= rndc[round];
        }
        return s[0];
    }
    unsigned __int64 Next(const unsigned __int64 *data, unsigned __int64 count) {
        const unsigned __int64 *end = data + count;
        while (data != end) {
            const unsigned __int64 value = *data;
            Next(value);
            ++data;
        }
        return s[0];
    }
    unsigned __int64 Next(const void *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CRandom1600) == 200, "sizeof NRadEngine::CRandom1600");
static_assert(offsetof(::NRadEngine::CRandom1600, s) == 0, "offsetof NRadEngine::CRandom1600::s");

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned __int64 CRandom64::Next() {
    s ^= s >> 12;
    s ^= s << 25;
    s ^= s >> 27;
    return s * 0x2545f4914f6cdd1d;
}
inline CRandom1024::CRandom1024() {
    CRandom64 seed;
    for (unsigned __int64 i = 0; i < 16; ++i)
        s[i] = seed.Next();
    p = seed.Next() & 15;
}
inline unsigned __int64 CRandom1024::Next() {
    const unsigned __int64 next = (p + 1) & 15;
    unsigned __int64 s0 = s[p];
    unsigned __int64 s1 = s[next];
    p = next;
    s0 ^= s0 >> 30;
    s1 ^= s1 << 31;
    s1 ^= s1 >> 11;
    s[p] = s0 ^ s1;
    return s[p] * 0x106689d45497fdb5;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CRandom64::CRandom64() : s(0x3130fc21c86552e6) {}
