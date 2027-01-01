#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintRealNodeData; }
namespace NRadEngine {
struct SDebugPrintRealNodeData {
public:
    float value;
    float duration;
    const char * message;
    SDebugPrintRealNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintRealNodeData) == 16, "sizeof NRadEngine::SDebugPrintRealNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintRealNodeData, value) == 0, "offsetof NRadEngine::SDebugPrintRealNodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintRealNodeData, duration) == 4, "offsetof NRadEngine::SDebugPrintRealNodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintRealNodeData, message) == 8, "offsetof NRadEngine::SDebugPrintRealNodeData::message");
namespace NRadEngine {
class CDebugPrintRealNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintRealNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintRealNodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintRealNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintRealNode) == 8, "sizeof NRadEngine::CDebugPrintRealNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SDebugPrintRealNodeData::SDebugPrintRealNodeData() { value = 0.0f; duration = 0.0f; message = ""; }
