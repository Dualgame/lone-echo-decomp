#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintFlagNodeData; }
namespace NRadEngine {
struct SDebugPrintFlagNodeData {
public:
    unsigned int value = 1;
    float duration = 0.0f;
    unsigned int loglevel = 1;
    ::NRadEngine::SPad<4> pad_;
    const char * message = "";
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(loglevel);
        RAD_INSPECT(pad_);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintFlagNodeData) == 24, "sizeof NRadEngine::SDebugPrintFlagNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintFlagNodeData, value) == 0, "offsetof NRadEngine::SDebugPrintFlagNodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintFlagNodeData, duration) == 4, "offsetof NRadEngine::SDebugPrintFlagNodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintFlagNodeData, loglevel) == 8, "offsetof NRadEngine::SDebugPrintFlagNodeData::loglevel");
static_assert(offsetof(::NRadEngine::SDebugPrintFlagNodeData, pad_) == 12, "offsetof NRadEngine::SDebugPrintFlagNodeData::pad_");
static_assert(offsetof(::NRadEngine::SDebugPrintFlagNodeData, message) == 16, "offsetof NRadEngine::SDebugPrintFlagNodeData::message");
namespace NRadEngine {
class CDebugPrintFlagNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugPrintFlagNode();
    void Enter(const ::NRadEngine::SDebugPrintFlagNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintFlagNodeData &);
    __int64 Update(const ::NRadEngine::SDebugPrintFlagNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintFlagNode) == 8, "sizeof NRadEngine::CDebugPrintFlagNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
