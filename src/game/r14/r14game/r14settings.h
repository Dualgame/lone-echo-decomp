#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14MovementSettings {
public:
    float pushmaxspeedtouch;
    float ironmanpowercostpersecond;
    float ironmansinglehandmaxvel;
    float ironmantwohandsmaxvel;
    float ironmanaccel;
    float boostaccel;
    float boostpowercost;
    float boosttime;
    float boostrechargetime;
    float boostmaxvel;
    float brakepowerdrainrate;
    float brakeminforceaccel;
    float brakeforceaccelpercentage;
    float firstslowdownspeed;
    float secondslowdownspeed;
    float startslowdownafter;
    float timetoslowdown;
    unsigned int enablebigchinbounce;
    unsigned int enablebigchinraise;
    float discreterotateyawamt;
    float discreterotatepitchamt;
    float discreterotatetime;
    ::NRadEngine::SPad<4> pad_;
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_AS(pushmaxspeedtouch, "push_max_speed");
        {
            CJsonReadContext c_(inspector, "boost");
            if (c_) {
                RAD_INSPECT_AS(boostaccel, "accel");
                RAD_INSPECT_AS(boostpowercost, "power_cost");
                RAD_INSPECT_AS(boosttime, "time");
                RAD_INSPECT_AS(boostrechargetime, "recharge_time");
                RAD_INSPECT_AS(boostmaxvel, "max_vel");
            }
        }
        {
            CJsonReadContext c_(inspector, "brake");
            if (c_) {
                RAD_INSPECT_AS(brakepowerdrainrate, "power_drain_rate");
                RAD_INSPECT_AS(brakeminforceaccel, "min_force_accel");
                RAD_INSPECT_AS(brakeforceaccelpercentage, "force_accel_percentage");
            }
        }
        {
            CJsonReadContext c_(inspector, "slow_down");
            if (c_) {
                RAD_INSPECT_AS(firstslowdownspeed, "first_slow_down_speed");
                RAD_INSPECT_AS(secondslowdownspeed, "second_slow_down_speed");
                RAD_INSPECT_AS(startslowdownafter, "start_slow_down_after");
                RAD_INSPECT_AS(timetoslowdown, "time_to_slow_down");
            }
        }
        {
            CJsonReadContext c_(inspector, "big_chin");
            if (c_) {
                RAD_INSPECT_AS(enablebigchinbounce, "in_bounce");
                RAD_INSPECT_AS(enablebigchinraise, "in_raise");
            }
        }
        {
            CJsonReadContext c_(inspector, "iron_man");
            if (c_) {
                RAD_INSPECT_AS(ironmanpowercostpersecond, "cost_per_second");
                RAD_INSPECT_AS(ironmansinglehandmaxvel, "single_hand_max_vel");
                RAD_INSPECT_AS(ironmantwohandsmaxvel, "two_hands_max_vel");
                RAD_INSPECT_AS(ironmanaccel, "accel");
            }
        }
        {
            CJsonReadContext c_(inspector, "rotation");
            if (c_) {
                RAD_INSPECT_AS(discreterotateyawamt, "discrete_rotate_yaw_amt");
                RAD_INSPECT_AS(discreterotatepitchamt, "discrete_rotate_pitch_amt");
                RAD_INSPECT_AS(discreterotatetime, "discrete_rotate_time");
            }
        }
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MovementSettings) == 92, "sizeof NRadEngine::NRadGame::SR14MovementSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, pushmaxspeedtouch) == 0, "offsetof NRadEngine::NRadGame::SR14MovementSettings::pushmaxspeedtouch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, ironmanpowercostpersecond) == 4, "offsetof NRadEngine::NRadGame::SR14MovementSettings::ironmanpowercostpersecond");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, ironmansinglehandmaxvel) == 8, "offsetof NRadEngine::NRadGame::SR14MovementSettings::ironmansinglehandmaxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, ironmantwohandsmaxvel) == 12, "offsetof NRadEngine::NRadGame::SR14MovementSettings::ironmantwohandsmaxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, ironmanaccel) == 16, "offsetof NRadEngine::NRadGame::SR14MovementSettings::ironmanaccel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, boostaccel) == 20, "offsetof NRadEngine::NRadGame::SR14MovementSettings::boostaccel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, boostpowercost) == 24, "offsetof NRadEngine::NRadGame::SR14MovementSettings::boostpowercost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, boosttime) == 28, "offsetof NRadEngine::NRadGame::SR14MovementSettings::boosttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, boostrechargetime) == 32, "offsetof NRadEngine::NRadGame::SR14MovementSettings::boostrechargetime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, boostmaxvel) == 36, "offsetof NRadEngine::NRadGame::SR14MovementSettings::boostmaxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, brakepowerdrainrate) == 40, "offsetof NRadEngine::NRadGame::SR14MovementSettings::brakepowerdrainrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, brakeminforceaccel) == 44, "offsetof NRadEngine::NRadGame::SR14MovementSettings::brakeminforceaccel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, brakeforceaccelpercentage) == 48, "offsetof NRadEngine::NRadGame::SR14MovementSettings::brakeforceaccelpercentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, firstslowdownspeed) == 52, "offsetof NRadEngine::NRadGame::SR14MovementSettings::firstslowdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, secondslowdownspeed) == 56, "offsetof NRadEngine::NRadGame::SR14MovementSettings::secondslowdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, startslowdownafter) == 60, "offsetof NRadEngine::NRadGame::SR14MovementSettings::startslowdownafter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, timetoslowdown) == 64, "offsetof NRadEngine::NRadGame::SR14MovementSettings::timetoslowdown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, enablebigchinbounce) == 68, "offsetof NRadEngine::NRadGame::SR14MovementSettings::enablebigchinbounce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, enablebigchinraise) == 72, "offsetof NRadEngine::NRadGame::SR14MovementSettings::enablebigchinraise");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, discreterotateyawamt) == 76, "offsetof NRadEngine::NRadGame::SR14MovementSettings::discreterotateyawamt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, discreterotatepitchamt) == 80, "offsetof NRadEngine::NRadGame::SR14MovementSettings::discreterotatepitchamt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, discreterotatetime) == 84, "offsetof NRadEngine::NRadGame::SR14MovementSettings::discreterotatetime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MovementSettings, pad_) == 88, "offsetof NRadEngine::NRadGame::SR14MovementSettings::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/json/cjsoninspectorread.h"
namespace NRadEngine { namespace NRadGame {
}}
