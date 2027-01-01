#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintNodeData; }
namespace NRadEngine {
struct SDebugPrintNodeData {
public:
    const char * message;
    const char * nodeauthor;
    unsigned int loglevel;
    unsigned int verbose;
    SDebugPrintNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(message);
        RAD_INSPECT(nodeauthor);
        RAD_INSPECT(loglevel);
        RAD_INSPECT(verbose);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintNodeData) == 24, "sizeof NRadEngine::SDebugPrintNodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintNodeData, message) == 0, "offsetof NRadEngine::SDebugPrintNodeData::message");
static_assert(offsetof(::NRadEngine::SDebugPrintNodeData, nodeauthor) == 8, "offsetof NRadEngine::SDebugPrintNodeData::nodeauthor");
static_assert(offsetof(::NRadEngine::SDebugPrintNodeData, loglevel) == 16, "offsetof NRadEngine::SDebugPrintNodeData::loglevel");
static_assert(offsetof(::NRadEngine::SDebugPrintNodeData, verbose) == 20, "offsetof NRadEngine::SDebugPrintNodeData::verbose");
namespace NRadEngine {
class CDebugPrintNode : public ::NRadEngine::CScriptNode {
public:
    CDebugPrintNode();
    void Enter(const ::NRadEngine::SDebugPrintNodeData &);
    void Exit(const ::NRadEngine::SDebugPrintNodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintNode) == 8, "sizeof NRadEngine::CDebugPrintNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SDebugPrintNodeData::SDebugPrintNodeData() { message = "empty message"; nodeauthor = "unknown"; loglevel = 0; verbose = 0; }
}
