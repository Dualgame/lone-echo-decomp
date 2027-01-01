#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cbvhtree.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SMeshHit {
public:
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::SDynRayQueryResults phhitresult;
    ::NRadEngine::CBVHHitUserData bvhuserdata;
    SMeshHit();
    unsigned int HitStaticGeo() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SMeshHit) == 96, "sizeof NRadEngine::NRadGame::SMeshHit");
static_assert(offsetof(::NRadEngine::NRadGame::SMeshHit, gamespace) == 0, "offsetof NRadEngine::NRadGame::SMeshHit::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SMeshHit, phhitresult) == 8, "offsetof NRadEngine::NRadGame::SMeshHit::phhitresult");
static_assert(offsetof(::NRadEngine::NRadGame::SMeshHit, bvhuserdata) == 88, "offsetof NRadEngine::NRadGame::SMeshHit::bvhuserdata");

inline unsigned int NRadEngine::NRadGame::SMeshHit::HitStaticGeo() const { return phhitresult.hit == 0; }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SMeshHit::SMeshHit() : gamespace(::NRadEngine::kEmptySymbol) {}
