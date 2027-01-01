#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/input/data/scontrollershakedata.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
class SR14RumbleData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SControllerShakeData::SMotorSetting lefttouchmotor;
    ::NRadEngine::SControllerShakeData::SMotorSetting righttouchmotor;
    ::NRadEngine::CSymbol64 identifier;
    float seconds;
    unsigned int priority;
    unsigned __int64 insertiontype;
    SR14RumbleData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(lefttouchmotor);
        RAD_INSPECT(righttouchmotor);
        RAD_INSPECT(identifier);
        RAD_INSPECT(seconds);
        RAD_INSPECT(priority);
        RAD_INSPECT(insertiontype);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleData) == 40, "sizeof NRadEngine::NRadGame::SR14RumbleData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, lefttouchmotor) == 0, "offsetof NRadEngine::NRadGame::SR14RumbleData::lefttouchmotor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, righttouchmotor) == 8, "offsetof NRadEngine::NRadGame::SR14RumbleData::righttouchmotor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, identifier) == 16, "offsetof NRadEngine::NRadGame::SR14RumbleData::identifier");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, seconds) == 24, "offsetof NRadEngine::NRadGame::SR14RumbleData::seconds");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, priority) == 28, "offsetof NRadEngine::NRadGame::SR14RumbleData::priority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleData, insertiontype) == 32, "offsetof NRadEngine::NRadGame::SR14RumbleData::insertiontype");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RumbleData::SR14RumbleData() : seconds(-1.0f), priority(0) { identifier = ::NRadEngine::kEmptySymbol; insertiontype = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
