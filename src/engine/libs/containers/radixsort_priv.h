#pragma once
#include <xmmintrin.h>

namespace NRadEngine {

inline void Prefetch(const void *p) { _mm_prefetch((const char *)p, _MM_HINT_NTA); }

inline unsigned int Radix0(const unsigned int val) { return val & 0x7ff; }
inline unsigned int Radix1(const unsigned int val) { return (val >> 11) & 0x7ff; }
inline unsigned int Radix2(const unsigned int val) { return val >> 22; }

template <typename T> class ModifyBitsForSign {
public:
    unsigned int val;
    ModifyBitsForSign(unsigned int v) : val(v) {}
    operator unsigned int() const { return val; }
};
template <> inline ModifyBitsForSign<int>::operator unsigned int() const { return val ^ 0x80000000; }
template <> inline ModifyBitsForSign<float>::operator unsigned int() const
{
    const unsigned int mask = -(int)(val >> 31) | 0x80000000;
    return val ^ mask;
}

template <typename T> class RestoreBits {
public:
    unsigned int val;
    RestoreBits(unsigned int v) : val(v) {}
    operator unsigned int() const { return val; }
};
template <> inline RestoreBits<int>::operator unsigned int() const { return val ^ 0x80000000; }
template <> inline RestoreBits<float>::operator unsigned int() const
{
    const unsigned int mask = ((val >> 31) - 1) | 0x80000000;
    return val ^ mask;
}

}
