#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawLineNodeData; }
namespace NRadEngine {
struct SDebugDrawLineNodeData {
public:
    ::NRadEngine::C3Vector start;
    ::NRadEngine::C3Vector end;
    float radius;
    ::NRadEngine::C4Vector color;
    SDebugDrawLineNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(start);
        RAD_INSPECT(end);
        RAD_INSPECT(radius);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawLineNodeData) == 44, "sizeof NRadEngine::SDebugDrawLineNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawLineNodeData, start) == 0, "offsetof NRadEngine::SDebugDrawLineNodeData::start");
static_assert(offsetof(::NRadEngine::SDebugDrawLineNodeData, end) == 12, "offsetof NRadEngine::SDebugDrawLineNodeData::end");
static_assert(offsetof(::NRadEngine::SDebugDrawLineNodeData, radius) == 24, "offsetof NRadEngine::SDebugDrawLineNodeData::radius");
static_assert(offsetof(::NRadEngine::SDebugDrawLineNodeData, color) == 28, "offsetof NRadEngine::SDebugDrawLineNodeData::color");
namespace NRadEngine {
class CDebugDrawLineNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawLineNode();
    void Enter(const ::NRadEngine::SDebugDrawLineNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawLineNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawLineNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawLineNode) == 8, "sizeof NRadEngine::CDebugDrawLineNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawLineNodeData::SDebugDrawLineNodeData() : radius(0.1f) {}
}
