#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine {
class SControllerShakeData {
public:
    struct SMotorSetting;
    static const unsigned __int64 kDataVersion;
    struct SMotorSetting {
    public:
        unsigned int application;
        float amplitude;
        SMotorSetting();
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::SControllerShakeData::SMotorSetting heavymotor;
    ::NRadEngine::SControllerShakeData::SMotorSetting lightmotor;
    ::NRadEngine::SControllerShakeData::SMotorSetting leftbuttonmotor;
    ::NRadEngine::SControllerShakeData::SMotorSetting rightbuttonmotor;
    ::NRadEngine::CSymbol64 identifier;
    float seconds;
    unsigned int priority;
    unsigned int insertiontype;
    ::NRadEngine::SPad<4> pad_;
    SControllerShakeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(heavymotor);
        RAD_INSPECT(lightmotor);
        RAD_INSPECT(leftbuttonmotor);
        RAD_INSPECT(rightbuttonmotor);
        RAD_INSPECT(identifier);
        RAD_INSPECT(seconds);
        RAD_INSPECT(priority);
        RAD_INSPECT(insertiontype);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SControllerShakeData) == 56, "sizeof NRadEngine::SControllerShakeData");
static_assert(offsetof(::NRadEngine::SControllerShakeData, heavymotor) == 0, "offsetof NRadEngine::SControllerShakeData::heavymotor");
static_assert(offsetof(::NRadEngine::SControllerShakeData, lightmotor) == 8, "offsetof NRadEngine::SControllerShakeData::lightmotor");
static_assert(offsetof(::NRadEngine::SControllerShakeData, leftbuttonmotor) == 16, "offsetof NRadEngine::SControllerShakeData::leftbuttonmotor");
static_assert(offsetof(::NRadEngine::SControllerShakeData, rightbuttonmotor) == 24, "offsetof NRadEngine::SControllerShakeData::rightbuttonmotor");
static_assert(offsetof(::NRadEngine::SControllerShakeData, identifier) == 32, "offsetof NRadEngine::SControllerShakeData::identifier");
static_assert(offsetof(::NRadEngine::SControllerShakeData, seconds) == 40, "offsetof NRadEngine::SControllerShakeData::seconds");
static_assert(offsetof(::NRadEngine::SControllerShakeData, priority) == 44, "offsetof NRadEngine::SControllerShakeData::priority");
static_assert(offsetof(::NRadEngine::SControllerShakeData, insertiontype) == 48, "offsetof NRadEngine::SControllerShakeData::insertiontype");
static_assert(offsetof(::NRadEngine::SControllerShakeData, pad_) == 52, "offsetof NRadEngine::SControllerShakeData::pad_");
static_assert(sizeof(::NRadEngine::SControllerShakeData::SMotorSetting) == 8, "sizeof NRadEngine::SControllerShakeData::SMotorSetting");
static_assert(offsetof(::NRadEngine::SControllerShakeData::SMotorSetting, application) == 0, "offsetof NRadEngine::SControllerShakeData::SMotorSetting::application");
static_assert(offsetof(::NRadEngine::SControllerShakeData::SMotorSetting, amplitude) == 4, "offsetof NRadEngine::SControllerShakeData::SMotorSetting::amplitude");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SControllerShakeData::SMotorSetting::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(application);
    RAD_INSPECT(amplitude);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SControllerShakeData::SMotorSetting::SMotorSetting() : application(0), amplitude(0.0f) {}
}
namespace NRadEngine {
inline SControllerShakeData::SControllerShakeData() { seconds = 0.0f; priority = 0; identifier = ::NRadEngine::kEmptySymbol; insertiontype = 0; }
}
namespace NRadEngine {
}
