#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugPrintReal2NodeData; }
namespace NRadEngine {
struct SDebugPrintReal2NodeData {
public:
    ::NRadEngine::C2Vector value;
    float duration;
    ::NRadEngine::SPad<4> pad_;
    const char * message;
    SDebugPrintReal2NodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(value);
        RAD_INSPECT(duration);
        RAD_INSPECT(message);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugPrintReal2NodeData) == 24, "sizeof NRadEngine::SDebugPrintReal2NodeData");
static_assert(offsetof(::NRadEngine::SDebugPrintReal2NodeData, value) == 0, "offsetof NRadEngine::SDebugPrintReal2NodeData::value");
static_assert(offsetof(::NRadEngine::SDebugPrintReal2NodeData, duration) == 8, "offsetof NRadEngine::SDebugPrintReal2NodeData::duration");
static_assert(offsetof(::NRadEngine::SDebugPrintReal2NodeData, pad_) == 12, "offsetof NRadEngine::SDebugPrintReal2NodeData::pad_");
static_assert(offsetof(::NRadEngine::SDebugPrintReal2NodeData, message) == 16, "offsetof NRadEngine::SDebugPrintReal2NodeData::message");
namespace NRadEngine {
class CDebugPrintReal2Node : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SDebugPrintReal2NodeData &);
    void Exit(const ::NRadEngine::SDebugPrintReal2NodeData &);
    unsigned int Update(const ::NRadEngine::SDebugPrintReal2NodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugPrintReal2Node) == 8, "sizeof NRadEngine::CDebugPrintReal2Node");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugPrintReal2NodeData::SDebugPrintReal2NodeData() {}
}
