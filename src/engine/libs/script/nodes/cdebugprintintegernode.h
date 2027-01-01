#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintIntegerNodeData; }
namespace NRadEngine {
struct SDebugPrintIntegerNodeData {
public:
    int value;
    float duration;
    const char * message;
    SDebugPrintIntegerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintIntegerNodeData) == 16, "sizeof NRadEngine::SDebugPrintIntegerNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintIntegerNodeData, value) == 0, "offsetof NRadEngine::SDebugPrintIntegerNodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintIntegerNodeData, duration) == 4, "offsetof NRadEngine::SDebugPrintIntegerNodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintIntegerNodeData, message) == 8, "offsetof NRadEngine::SDebugPrintIntegerNodeData::message");
namespace NRadEngine {
class CDebugPrintIntegerNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintIntegerNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintIntegerNodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintIntegerNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintIntegerNode) == 8, "sizeof NRadEngine::CDebugPrintIntegerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SDebugPrintIntegerNodeData::SDebugPrintIntegerNodeData() { value = 0; duration = 0.0f; message = ""; }
