#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintReal3NodeData; }
namespace NRadEngine {
struct SDebugPrintReal3NodeData {
public:
    ::NRadEngine::C3Vector value;
    float duration;
    const char * message;
    SDebugPrintReal3NodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintReal3NodeData) == 24, "sizeof NRadEngine::SDebugPrintReal3NodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintReal3NodeData, value) == 0, "offsetof NRadEngine::SDebugPrintReal3NodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintReal3NodeData, duration) == 12, "offsetof NRadEngine::SDebugPrintReal3NodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintReal3NodeData, message) == 16, "offsetof NRadEngine::SDebugPrintReal3NodeData::message");
namespace NRadEngine {
class CDebugPrintReal3Node : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintReal3NodeData &);
    void Exit(const ::NRadEngine::SDebugPrintReal3NodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintReal3NodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintReal3Node) == 8, "sizeof NRadEngine::CDebugPrintReal3Node");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugPrintReal3NodeData::SDebugPrintReal3NodeData() {}
}
