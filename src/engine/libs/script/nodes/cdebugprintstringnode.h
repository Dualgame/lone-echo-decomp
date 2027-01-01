#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintStringNodeData; }
namespace NRadEngine {
struct SDebugPrintStringNodeData {
public:
    ::NRadEngine::CFixedStringT<64> value = "";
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
static_assert(sizeof(::NRadEngine::SDebugPrintStringNodeData) == 80, "sizeof NRadEngine::SDebugPrintStringNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintStringNodeData, value) == 0, "offsetof NRadEngine::SDebugPrintStringNodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintStringNodeData, duration) == 64, "offsetof NRadEngine::SDebugPrintStringNodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintStringNodeData, loglevel) == 68, "offsetof NRadEngine::SDebugPrintStringNodeData::loglevel");
static_assert(offsetof(::NRadEngine::SDebugPrintStringNodeData, message) == 72, "offsetof NRadEngine::SDebugPrintStringNodeData::message");
namespace NRadEngine {
class CDebugPrintStringNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintStringNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintStringNodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintStringNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintStringNode) == 8, "sizeof NRadEngine::CDebugPrintStringNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
