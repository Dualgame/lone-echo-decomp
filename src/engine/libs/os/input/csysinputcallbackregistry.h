#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { enum EInputDeviceType : int; }
namespace NRadEngine { struct SInputCallbackInfo; }
namespace NRadEngine { struct SInputCallbackEntry; }
namespace NRadEngine {
enum EInputDeviceType : int { eGamepad = 0, eMouse = 1, eKeyboard = 2, eTouchPad = 3, eMotion = 4, eMotionController = 5, eInputDeviceTypeCount = 6 };
}
namespace NRadEngine {
struct SInputCallbackInfo {
    SInputCallbackInfo(::NRadEngine::EInputDeviceType, unsigned __int64, unsigned __int64, float, void *);
    ::NRadEngine::EInputDeviceType devicetype;
    float signalval;
    unsigned __int64 port;
    unsigned __int64 inputsignal;
    void *context;
};
}
static_assert(sizeof(::NRadEngine::SInputCallbackInfo) == 32, "sizeof NRadEngine::SInputCallbackInfo");
static_assert(offsetof(::NRadEngine::SInputCallbackInfo, devicetype) == 0, "offsetof NRadEngine::SInputCallbackInfo::devicetype");
static_assert(offsetof(::NRadEngine::SInputCallbackInfo, signalval) == 4, "offsetof NRadEngine::SInputCallbackInfo::signalval");
static_assert(offsetof(::NRadEngine::SInputCallbackInfo, port) == 8, "offsetof NRadEngine::SInputCallbackInfo::port");
static_assert(offsetof(::NRadEngine::SInputCallbackInfo, inputsignal) == 16, "offsetof NRadEngine::SInputCallbackInfo::inputsignal");
static_assert(offsetof(::NRadEngine::SInputCallbackInfo, context) == 24, "offsetof NRadEngine::SInputCallbackInfo::context");
namespace NRadEngine {
struct SInputCallbackEntry {
public:
    void (* cb)(const ::NRadEngine::SInputCallbackInfo &);
    void *context;
    unsigned __int64 port;
};
}
static_assert(sizeof(::NRadEngine::SInputCallbackEntry) == 24, "sizeof NRadEngine::SInputCallbackEntry");
static_assert(offsetof(::NRadEngine::SInputCallbackEntry, cb) == 0, "offsetof NRadEngine::SInputCallbackEntry::cb");
static_assert(offsetof(::NRadEngine::SInputCallbackEntry, context) == 8, "offsetof NRadEngine::SInputCallbackEntry::context");
static_assert(offsetof(::NRadEngine::SInputCallbackEntry, port) == 16, "offsetof NRadEngine::SInputCallbackEntry::port");
namespace NRadEngine {
class CSysInputCallbackRegistry {
public:
    ::NRadEngine::CTable<::NRadEngine::CTable<::NRadEngine::SInputCallbackEntry> *> devicecallbacks;
    CSysInputCallbackRegistry();
    ~CSysInputCallbackRegistry();
    void SendCallback(::NRadEngine::SInputCallbackInfo &) const;
    void AddCallback(void (*)(const ::NRadEngine::SInputCallbackInfo &), ::NRadEngine::SInputCallbackInfo &);
    void RemoveCallback(void (*)(const ::NRadEngine::SInputCallbackInfo &), ::NRadEngine::SInputCallbackInfo &);
};
}
static_assert(sizeof(::NRadEngine::CSysInputCallbackRegistry) == 56, "sizeof NRadEngine::CSysInputCallbackRegistry");
static_assert(offsetof(::NRadEngine::CSysInputCallbackRegistry, devicecallbacks) == 0, "offsetof NRadEngine::CSysInputCallbackRegistry::devicecallbacks");

namespace NRadEngine {
inline SInputCallbackInfo::SInputCallbackInfo(EInputDeviceType type, unsigned __int64 port_, unsigned __int64 input, float value, void *context_)
    : devicetype(type), signalval(value), port(port_), inputsignal(input), context(context_) {}
}
