#pragma once

#include <stddef.h>
namespace NRadEngine { struct mmhash128; }
namespace NRadEngine {
struct mmhash128 {
public:
    unsigned __int64 a;
    unsigned __int64 b;
    mmhash128();
    unsigned int operator==(const ::NRadEngine::mmhash128 &) const;
    unsigned int operator!=(const ::NRadEngine::mmhash128 &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::mmhash128) == 16, "sizeof NRadEngine::mmhash128");
static_assert(offsetof(::NRadEngine::mmhash128, a) == 0, "offsetof NRadEngine::mmhash128::a");
static_assert(offsetof(::NRadEngine::mmhash128, b) == 8, "offsetof NRadEngine::mmhash128::b");

namespace NRadEngine {
inline mmhash128::mmhash128() : a(0xffffffffffffffffULL), b(0xffffffffffffffffULL) {}
}
namespace NRadEngine {
template <class I> int mmhash128::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(a);
    RAD_INSPECT(b);
    return 0;
}
}
