#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintSymbolNodeData; }
namespace NRadEngine {
struct SDebugPrintSymbolNodeData {
public:
    ::NRadEngine::CSymbol64 value = ::NRadEngine::kEmptySymbol;
    float duration = 0.0f;
    unsigned int loglevel = 1;
    const char * message = "";
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(loglevel);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintSymbolNodeData) == 24, "sizeof NRadEngine::SDebugPrintSymbolNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintSymbolNodeData, value) == 0, "offsetof NRadEngine::SDebugPrintSymbolNodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintSymbolNodeData, duration) == 8, "offsetof NRadEngine::SDebugPrintSymbolNodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintSymbolNodeData, loglevel) == 12, "offsetof NRadEngine::SDebugPrintSymbolNodeData::loglevel");
static_assert(offsetof(::NRadEngine::SDebugPrintSymbolNodeData, message) == 16, "offsetof NRadEngine::SDebugPrintSymbolNodeData::message");
namespace NRadEngine {
class CDebugPrintSymbolNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintSymbolNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintSymbolNodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintSymbolNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintSymbolNode) == 8, "sizeof NRadEngine::CDebugPrintSymbolNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
