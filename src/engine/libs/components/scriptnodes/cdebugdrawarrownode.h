#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawArrowNodeData; }
namespace NRadEngine {
struct SDebugDrawArrowNodeData {
public:
    ::NRadEngine::C3Vector start;
    ::NRadEngine::C3Vector end;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawArrowNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(start);
        RAD_INSPECT(end);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawArrowNodeData) == 44, "sizeof NRadEngine::SDebugDrawArrowNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawArrowNodeData, start) == 0, "offsetof NRadEngine::SDebugDrawArrowNodeData::start");
static_assert(offsetof(::NRadEngine::SDebugDrawArrowNodeData, end) == 12, "offsetof NRadEngine::SDebugDrawArrowNodeData::end");
static_assert(offsetof(::NRadEngine::SDebugDrawArrowNodeData, solid) == 24, "offsetof NRadEngine::SDebugDrawArrowNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawArrowNodeData, color) == 28, "offsetof NRadEngine::SDebugDrawArrowNodeData::color");
namespace NRadEngine {
class CDebugDrawArrowNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawArrowNode();
    void Enter(const ::NRadEngine::SDebugDrawArrowNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawArrowNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawArrowNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawArrowNode) == 8, "sizeof NRadEngine::CDebugDrawArrowNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawArrowNodeData::SDebugDrawArrowNodeData() : solid(0) {}
}
