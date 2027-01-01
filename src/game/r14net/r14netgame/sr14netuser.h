#pragma once

#include "engine/libs/components/sactor.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14PingStats {
public:
    float est;
    float min;
    float max;
    float std;
    float median;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PingStats) == 20, "sizeof NRadEngine::NRadGame::SR14PingStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PingStats, est) == 0, "offsetof NRadEngine::NRadGame::SR14PingStats::est");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PingStats, min) == 4, "offsetof NRadEngine::NRadGame::SR14PingStats::min");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PingStats, max) == 8, "offsetof NRadEngine::NRadGame::SR14PingStats::max");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PingStats, std) == 12, "offsetof NRadEngine::NRadGame::SR14PingStats::std");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PingStats, median) == 16, "offsetof NRadEngine::NRadGame::SR14PingStats::median");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUser {
public:
    unsigned short userslot : 4;
    unsigned short teamslot : 4;
    unsigned short teamid : 2;
    unsigned short iscaptain : 1;
    unsigned short isghost : 1;
    unsigned short isready : 1;
    unsigned short unused : 3;
    ::NRadEngine::SPad<2> pad;
    unsigned int inputstate;
    ::NRadEngine::SActorGUID actor;
    unsigned __int64 entrantslot;
    SR14NetUser();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUser) == 32, "sizeof NRadEngine::NRadGame::SR14NetUser");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUser, pad) == 2, "offsetof NRadEngine::NRadGame::SR14NetUser::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUser, inputstate) == 4, "offsetof NRadEngine::NRadGame::SR14NetUser::inputstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUser, actor) == 8, "offsetof NRadEngine::NRadGame::SR14NetUser::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUser, entrantslot) == 24, "offsetof NRadEngine::NRadGame::SR14NetUser::entrantslot");
#include "game/r14net/r14netcommon/r14netconfig.h"

inline NRadEngine::NRadGame::SR14NetUser::SR14NetUser()
    : teamslot(15), teamid(3),
      iscaptain(0), isghost(0), isready(1), unused(0), inputstate(0), entrantslot((unsigned __int64)-1) {}
