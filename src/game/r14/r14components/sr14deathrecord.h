#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14DeathRecord {
public:
    ::NRadEngine::CSymbol64 husknodeid;
    ::NRadEngine::NRadGame::ER14DamageType reason;
    ::NRadEngine::NRadGame::ER14DamageLimb limb;
    ::NRadEngine::CTransfQS headworldtf;
    ::NRadEngine::CTransfQS handworldtf[2];
    ::NRadEngine::NRadGame::SMeshHit hit;
    ::NRadEngine::CSymbol64 gamespace;
    float creepsize;
    ::NRadEngine::C3Vector worldvelocity;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DeathRecord) == 280, "sizeof NRadEngine::NRadGame::SR14DeathRecord");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, husknodeid) == 0, "offsetof NRadEngine::NRadGame::SR14DeathRecord::husknodeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, reason) == 8, "offsetof NRadEngine::NRadGame::SR14DeathRecord::reason");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, limb) == 12, "offsetof NRadEngine::NRadGame::SR14DeathRecord::limb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, headworldtf) == 16, "offsetof NRadEngine::NRadGame::SR14DeathRecord::headworldtf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, handworldtf) == 64, "offsetof NRadEngine::NRadGame::SR14DeathRecord::handworldtf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, hit) == 160, "offsetof NRadEngine::NRadGame::SR14DeathRecord::hit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, gamespace) == 256, "offsetof NRadEngine::NRadGame::SR14DeathRecord::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, creepsize) == 264, "offsetof NRadEngine::NRadGame::SR14DeathRecord::creepsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DeathRecord, worldvelocity) == 268, "offsetof NRadEngine::NRadGame::SR14DeathRecord::worldvelocity");
