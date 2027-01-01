#pragma once

#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/sr14netprofilestats.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include <stddef.h>
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerProfile {
public:
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::NRadGame::SR14NetProfileStats profstats;
    ::NRadEngine::NRadGame::SR14NetMatchStats matchstats;
    unsigned int Valid() const {
        return userid.providerid != kEmptySymbol && userid.accountid != UserAccountID(0);
    }
    void From(const ::NRadEngine::CJson &);
    void To(::NRadEngine::CJson &);
    void Reset();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerProfile) == 3368, "sizeof NRadEngine::NRadGame::SR14NetPlayerProfile");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerProfile, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerProfile::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerProfile, profstats) == 16, "offsetof NRadEngine::NRadGame::SR14NetPlayerProfile::profstats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerProfile, matchstats) == 2232, "offsetof NRadEngine::NRadGame::SR14NetPlayerProfile::matchstats");

inline void NRadEngine::NRadGame::SR14NetPlayerProfile::Reset() {
    profstats.Reset();
    matchstats.Reset();
}
