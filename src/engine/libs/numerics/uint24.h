#pragma once

#include <stddef.h>
namespace NRadEngine {
struct uint24 {
public:
    unsigned char bytes[3];
    uint24();
    uint24(unsigned int);
    uint24(int);
    uint24(unsigned __int64);
    uint24(__int64);
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine::uint24) == 3, "sizeof NRadEngine::uint24");
static_assert(offsetof(::NRadEngine::uint24, bytes) == 0, "offsetof NRadEngine::uint24::bytes");
namespace NRadEngine {
inline uint24::uint24() { bytes[0] = 0; bytes[1] = 0; bytes[2] = 0; }
inline uint24::uint24(unsigned int value) {
    bytes[0] = ((const unsigned char *)&value)[0];
    bytes[1] = ((const unsigned char *)&value)[1];
    bytes[2] = ((const unsigned char *)&value)[2];
}
inline uint24::uint24(int value) : uint24((unsigned int)value) {}
inline uint24::uint24(unsigned __int64 value) : uint24((unsigned int)value) {}
inline uint24::operator unsigned int() const {
    unsigned int value;
    ((unsigned char *)&value)[0] = bytes[0];
    ((unsigned char *)&value)[1] = bytes[1];
    ((unsigned char *)&value)[2] = bytes[2];
    ((unsigned char *)&value)[3] = 0;
    return value;
}
static const uint24 kUInt24Max(0xFFFFFF);
inline uint24 BFlip_U(uint24 v) { return uint24((((unsigned int)v << 16) & 0xff0000) | ((unsigned int)v & 0xff00) | (((unsigned int)v >> 16) & 0xff)); }
}
