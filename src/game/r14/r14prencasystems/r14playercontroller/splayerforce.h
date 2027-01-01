#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SPlayerForce {
public:
    enum EState : unsigned int { eNone = 0, eStart = 1 };
    ::NRadEngine::C3Vector dir;
    ::NRadEngine::C3Vector perpaxis;
    float maxvel;
    float accel;
    float remainingtime;
    ::NRadEngine::NRadGame::SPlayerForce::EState state;
    SPlayerForce();
    ::NRadEngine::C3Vector Integrate(float, ::NRadEngine::C3Vector, float);
    unsigned int AtMaxVelocity(float, const ::NRadEngine::C3Vector &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SPlayerForce) == 40, "sizeof NRadEngine::NRadGame::SPlayerForce");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, dir) == 0, "offsetof NRadEngine::NRadGame::SPlayerForce::dir");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, perpaxis) == 12, "offsetof NRadEngine::NRadGame::SPlayerForce::perpaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, maxvel) == 24, "offsetof NRadEngine::NRadGame::SPlayerForce::maxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, accel) == 28, "offsetof NRadEngine::NRadGame::SPlayerForce::accel");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, remainingtime) == 32, "offsetof NRadEngine::NRadGame::SPlayerForce::remainingtime");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerForce, state) == 36, "offsetof NRadEngine::NRadGame::SPlayerForce::state");
namespace NRadEngine { namespace NRadGame {
inline SPlayerForce::SPlayerForce() : dir(0.0f), perpaxis(0.0f), maxvel(0.0f), accel(0.0f), remainingtime(3.402823466e+38f), state(eNone) {}
}}
