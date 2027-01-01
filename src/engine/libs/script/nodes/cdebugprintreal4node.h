#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintReal4NodeData; }
namespace NRadEngine {
struct SDebugPrintReal4NodeData {
public:
    ::NRadEngine::C4Vector value;
    float duration;
    ::NRadEngine::SPad<4> pad_;
    const char * message;
    SDebugPrintReal4NodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintReal4NodeData) == 32, "sizeof NRadEngine::SDebugPrintReal4NodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintReal4NodeData, value) == 0, "offsetof NRadEngine::SDebugPrintReal4NodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintReal4NodeData, duration) == 16, "offsetof NRadEngine::SDebugPrintReal4NodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintReal4NodeData, pad_) == 20, "offsetof NRadEngine::SDebugPrintReal4NodeData::pad_");
static_assert(offsetof(::NRadEngine::SDebugPrintReal4NodeData, message) == 24, "offsetof NRadEngine::SDebugPrintReal4NodeData::message");
namespace NRadEngine {
class CDebugPrintReal4Node : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintReal4NodeData &);
    void Exit(const ::NRadEngine::SDebugPrintReal4NodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintReal4NodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintReal4Node) == 8, "sizeof NRadEngine::CDebugPrintReal4Node");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugPrintReal4NodeData::SDebugPrintReal4NodeData() {}
}
