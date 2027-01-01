#pragma once
#include <string.h>

namespace NRadEngine {

template <unsigned __int64 N> struct SPad {
    char pad[N];
    SPad(char c = 0) : pad{c} {}
    unsigned int operator==(const SPad &) const;
    unsigned int operator!=(const SPad &) const;
};
template <> struct SPad<0> {
    SPad(char = 0) {}
};

}
