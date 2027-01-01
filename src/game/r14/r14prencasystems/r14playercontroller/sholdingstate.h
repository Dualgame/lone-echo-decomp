#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SHoldingState {
public:
    ::NRadEngine::C3Vector armcolor;
    ::NRadEngine::C3Vector trinormal;
    ::NRadEngine::C3Vector deltacampos;
    float holdtriggertime;
    float holdwalltime;
    unsigned int hasstopped;
    unsigned int attachlocked;
    ::NRadEngine::C3Vector prevhandposvr;
    ::NRadEngine::C3Vector prevhandvelvr;
    SHoldingState();
    ::NRadEngine::C3Vector UpdateState(float, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, float, float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SHoldingState) == 76, "sizeof NRadEngine::NRadGame::SHoldingState");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, armcolor) == 0, "offsetof NRadEngine::NRadGame::SHoldingState::armcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, trinormal) == 12, "offsetof NRadEngine::NRadGame::SHoldingState::trinormal");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, deltacampos) == 24, "offsetof NRadEngine::NRadGame::SHoldingState::deltacampos");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, holdtriggertime) == 36, "offsetof NRadEngine::NRadGame::SHoldingState::holdtriggertime");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, holdwalltime) == 40, "offsetof NRadEngine::NRadGame::SHoldingState::holdwalltime");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, hasstopped) == 44, "offsetof NRadEngine::NRadGame::SHoldingState::hasstopped");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, attachlocked) == 48, "offsetof NRadEngine::NRadGame::SHoldingState::attachlocked");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, prevhandposvr) == 52, "offsetof NRadEngine::NRadGame::SHoldingState::prevhandposvr");
static_assert(offsetof(::NRadEngine::NRadGame::SHoldingState, prevhandvelvr) == 64, "offsetof NRadEngine::NRadGame::SHoldingState::prevhandvelvr");
