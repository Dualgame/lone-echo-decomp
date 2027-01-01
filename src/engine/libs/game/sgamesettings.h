#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CJson; }
namespace NRadEngine {
struct SGameSettings {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    unsigned int HighPropDensity() const;
    void SetHighPropDensity(unsigned int);
    int FromJson(const ::NRadEngine::CJson &, const char *);
    int ToJson(::NRadEngine::CJson &, const char *);
    void Apply();
};
}
static_assert(sizeof(::NRadEngine::SGameSettings) == 8, "sizeof NRadEngine::SGameSettings");
static_assert(offsetof(::NRadEngine::SGameSettings, flags) == 0, "offsetof NRadEngine::SGameSettings::flags");
static_assert(offsetof(::NRadEngine::SGameSettings, pad_) == 4, "offsetof NRadEngine::SGameSettings::pad_");

inline void NRadEngine::SGameSettings::SetHighPropDensity(unsigned int high) { flags.SetTo(1, high); }

inline unsigned int NRadEngine::SGameSettings::HighPropDensity() const { return flags.True(1); }
