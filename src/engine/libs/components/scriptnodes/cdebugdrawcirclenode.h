#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawCircleNodeData; }
namespace NRadEngine {
struct SDebugDrawCircleNodeData {
public:
    float radius;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawCircleNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(radius);
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawCircleNodeData) == 48, "sizeof NRadEngine::SDebugDrawCircleNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawCircleNodeData, radius) == 0, "offsetof NRadEngine::SDebugDrawCircleNodeData::radius");
static_assert(offsetof(::NRadEngine::SDebugDrawCircleNodeData, position) == 4, "offsetof NRadEngine::SDebugDrawCircleNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawCircleNodeData, eulerangles) == 16, "offsetof NRadEngine::SDebugDrawCircleNodeData::eulerangles");
static_assert(offsetof(::NRadEngine::SDebugDrawCircleNodeData, solid) == 28, "offsetof NRadEngine::SDebugDrawCircleNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawCircleNodeData, color) == 32, "offsetof NRadEngine::SDebugDrawCircleNodeData::color");
namespace NRadEngine {
class CDebugDrawCircleNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawCircleNode();
    void Enter(const ::NRadEngine::SDebugDrawCircleNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawCircleNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawCircleNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawCircleNode) == 8, "sizeof NRadEngine::CDebugDrawCircleNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawCircleNodeData::SDebugDrawCircleNodeData() : radius(0.0f), solid(0) {}
}
