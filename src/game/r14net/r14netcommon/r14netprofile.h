#pragma once

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame { namespace NR14Net {
struct SProfile {
public:
    unsigned short teamid = 0xffff;
    ::NRadEngine::CFlagsT<unsigned short,1> flags;
    unsigned int IsCaptain() const;
    void SetIsCaptain(unsigned int);
    unsigned int NoVRDev() const;
    void SetNoVRDev(unsigned int);
    void MinView();
    int ToJson(::NRadEngine::CJson &) const;
    int FromJson(const ::NRadEngine::CJson &);
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::NR14Net::SProfile) == 4, "sizeof NRadEngine::NRadGame::NR14Net::SProfile");
static_assert(offsetof(::NRadEngine::NRadGame::NR14Net::SProfile, teamid) == 0, "offsetof NRadEngine::NRadGame::NR14Net::SProfile::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::NR14Net::SProfile, flags) == 2, "offsetof NRadEngine::NRadGame::NR14Net::SProfile::flags");

inline unsigned int NRadEngine::NRadGame::NR14Net::SProfile::IsCaptain() const { return flags.True(1); }
inline unsigned int NRadEngine::NRadGame::NR14Net::SProfile::NoVRDev() const { return flags.True(2); }
inline void NRadEngine::NRadGame::NR14Net::SProfile::SetIsCaptain(unsigned int a0) { flags.SetTo(1, a0); }
