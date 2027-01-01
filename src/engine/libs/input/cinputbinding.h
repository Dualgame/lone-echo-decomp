#pragma once

#include <stddef.h>
namespace NRadEngine { class CInputBinding; }
namespace NRadEngine {
class CInputBinding {
public:
    unsigned __int64 input;
    unsigned __int64 deviceidx;
    CInputBinding();
    CInputBinding(unsigned __int64, unsigned __int64);
    CInputBinding(const ::NRadEngine::CInputBinding &);
    unsigned int operator==(const ::NRadEngine::CInputBinding &) const;
};
}
static_assert(sizeof(::NRadEngine::CInputBinding) == 16, "sizeof NRadEngine::CInputBinding");
static_assert(offsetof(::NRadEngine::CInputBinding, input) == 0, "offsetof NRadEngine::CInputBinding::input");
static_assert(offsetof(::NRadEngine::CInputBinding, deviceidx) == 8, "offsetof NRadEngine::CInputBinding::deviceidx");

namespace NRadEngine {
inline CInputBinding::CInputBinding() : input(0xffffffffffffffffull), deviceidx(0xffffffffffffffffull) {}
inline CInputBinding::CInputBinding(unsigned __int64 i, unsigned __int64 d) : input(i), deviceidx(d) {}
}
