#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SInputContextDeviceData; }
namespace NRadEngine {
struct SInputContextDeviceData {
public:
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> inputs;
    ::NRadEngine::CSymbol64 devicetype;
    SInputContextDeviceData() { devicetype = ::NRadEngine::kEmptySymbol; }
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SInputContextDeviceData) == 64, "sizeof NRadEngine::SInputContextDeviceData");
static_assert(offsetof(::NRadEngine::SInputContextDeviceData, inputs) == 0, "offsetof NRadEngine::SInputContextDeviceData::inputs");
static_assert(offsetof(::NRadEngine::SInputContextDeviceData, devicetype) == 56, "offsetof NRadEngine::SInputContextDeviceData::devicetype");
namespace NRadEngine {
struct SInputContextData {
public:
    ::NRadEngine::CTableXT<::NRadEngine::SInputContextDeviceData> devicedata;
    ::NRadEngine::CSymbol64 name;
    unsigned int maskispassthrough;
    ::NRadEngine::SPad<4> pad_;
    SInputContextData() { name = ::NRadEngine::kEmptySymbol; maskispassthrough = 0; }
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_TABLE(devicedata, "devicedata");
        RAD_INSPECT(name);
        RAD_INSPECT(maskispassthrough);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SInputContextData) == 72, "sizeof NRadEngine::SInputContextData");
static_assert(offsetof(::NRadEngine::SInputContextData, devicedata) == 0, "offsetof NRadEngine::SInputContextData::devicedata");
static_assert(offsetof(::NRadEngine::SInputContextData, name) == 56, "offsetof NRadEngine::SInputContextData::name");
static_assert(offsetof(::NRadEngine::SInputContextData, maskispassthrough) == 64, "offsetof NRadEngine::SInputContextData::maskispassthrough");
static_assert(offsetof(::NRadEngine::SInputContextData, pad_) == 68, "offsetof NRadEngine::SInputContextData::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SInputContextDeviceData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(inputs, "inputs");
    RAD_INSPECT(devicetype);
    return 0;
}
}
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
