#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { struct SSoundSwitch; }
namespace NRadEngine {
struct SSoundSwitch {
public:
    ::NRadEngine::CSoundSymbol group;
    ::NRadEngine::CSoundSymbol value;
    SSoundSwitch();
};
}
static_assert(sizeof(::NRadEngine::SSoundSwitch) == 8, "sizeof NRadEngine::SSoundSwitch");
static_assert(offsetof(::NRadEngine::SSoundSwitch, group) == 0, "offsetof NRadEngine::SSoundSwitch::group");
static_assert(offsetof(::NRadEngine::SSoundSwitch, value) == 4, "offsetof NRadEngine::SSoundSwitch::value");
namespace NRadEngine {
struct SSoundState {
public:
    ::NRadEngine::CSoundSymbol group;
    ::NRadEngine::CSoundSymbol value;
    SSoundState();
};
}
static_assert(sizeof(::NRadEngine::SSoundState) == 8, "sizeof NRadEngine::SSoundState");
static_assert(offsetof(::NRadEngine::SSoundState, group) == 0, "offsetof NRadEngine::SSoundState::group");
static_assert(offsetof(::NRadEngine::SSoundState, value) == 4, "offsetof NRadEngine::SSoundState::value");
namespace NRadEngine {
struct SSoundParameter {
public:
    ::NRadEngine::CSoundSymbol param;
    float value;
    SSoundParameter();
};
}
static_assert(sizeof(::NRadEngine::SSoundParameter) == 8, "sizeof NRadEngine::SSoundParameter");
static_assert(offsetof(::NRadEngine::SSoundParameter, param) == 0, "offsetof NRadEngine::SSoundParameter::param");
static_assert(offsetof(::NRadEngine::SSoundParameter, value) == 4, "offsetof NRadEngine::SSoundParameter::value");
namespace NRadEngine {
struct SSoundAuxSend {
public:
    ::NRadEngine::CSoundSymbol bus;
    float controlvalue;
    float blendedcontrolvalue;
    SSoundAuxSend();
};
}
static_assert(sizeof(::NRadEngine::SSoundAuxSend) == 12, "sizeof NRadEngine::SSoundAuxSend");
static_assert(offsetof(::NRadEngine::SSoundAuxSend, bus) == 0, "offsetof NRadEngine::SSoundAuxSend::bus");
static_assert(offsetof(::NRadEngine::SSoundAuxSend, controlvalue) == 4, "offsetof NRadEngine::SSoundAuxSend::controlvalue");
static_assert(offsetof(::NRadEngine::SSoundAuxSend, blendedcontrolvalue) == 8, "offsetof NRadEngine::SSoundAuxSend::blendedcontrolvalue");
namespace NRadEngine {
struct SSoundAmbientInfo {
public:
    ::NRadEngine::CSoundEmitter * emitter;
    ::NRadEngine::CSoundSymbol ambient;
    float quadambientvolume;
    ::NRadEngine::CTable<::NRadEngine::SSoundSwitch> overrideswitches;
    SSoundAmbientInfo()
        : overrideswitches(CMemParmsT<unsigned __int64>(0, 0x20)) {
        emitter = 0;
        ambient = 0;
        quadambientvolume = 1.0f;
    }
};
}
static_assert(sizeof(::NRadEngine::SSoundAmbientInfo) == 72, "sizeof NRadEngine::SSoundAmbientInfo");
static_assert(offsetof(::NRadEngine::SSoundAmbientInfo, emitter) == 0, "offsetof NRadEngine::SSoundAmbientInfo::emitter");
static_assert(offsetof(::NRadEngine::SSoundAmbientInfo, ambient) == 8, "offsetof NRadEngine::SSoundAmbientInfo::ambient");
static_assert(offsetof(::NRadEngine::SSoundAmbientInfo, quadambientvolume) == 12, "offsetof NRadEngine::SSoundAmbientInfo::quadambientvolume");
static_assert(offsetof(::NRadEngine::SSoundAmbientInfo, overrideswitches) == 16, "offsetof NRadEngine::SSoundAmbientInfo::overrideswitches");
namespace NRadEngine {
struct TParamRequestHandle {
public:
    unsigned int index = 0xffffffff;
    unsigned int gen = 0;
};
}
static_assert(sizeof(::NRadEngine::TParamRequestHandle) == 8, "sizeof NRadEngine::TParamRequestHandle");
static_assert(offsetof(::NRadEngine::TParamRequestHandle, index) == 0, "offsetof NRadEngine::TParamRequestHandle::index");
static_assert(offsetof(::NRadEngine::TParamRequestHandle, gen) == 4, "offsetof NRadEngine::TParamRequestHandle::gen");

namespace NRadEngine {
}

inline NRadEngine::SSoundSwitch::SSoundSwitch() { group = 0; value = 0; }
inline NRadEngine::SSoundAuxSend::SSoundAuxSend() { bus = 0; controlvalue = 0.0f; blendedcontrolvalue = 0.0f; }
