#pragma once

namespace NRadEngine {
struct SInvalidIndex {
public:
    operator unsigned char() const;
    operator unsigned short() const;
    operator unsigned int() const;
    operator unsigned __int64() const;
    operator __int64() const;
};
}
static_assert(sizeof(::NRadEngine::SInvalidIndex) == 1, "sizeof NRadEngine::SInvalidIndex");

namespace NRadEngine {
inline unsigned int operator!=(unsigned int value, SInvalidIndex) { return ~value != 0; }
}
