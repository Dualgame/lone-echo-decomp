#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawSphereNodeData; }
namespace NRadEngine {
struct SDebugDrawSphereNodeData {
public:
    ::NRadEngine::C3Vector position;
    float radius;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawSphereNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(position);
        RAD_INSPECT(radius);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawSphereNodeData) == 36, "sizeof NRadEngine::SDebugDrawSphereNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawSphereNodeData, position) == 0, "offsetof NRadEngine::SDebugDrawSphereNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawSphereNodeData, radius) == 12, "offsetof NRadEngine::SDebugDrawSphereNodeData::radius");
static_assert(offsetof(::NRadEngine::SDebugDrawSphereNodeData, solid) == 16, "offsetof NRadEngine::SDebugDrawSphereNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawSphereNodeData, color) == 20, "offsetof NRadEngine::SDebugDrawSphereNodeData::color");
namespace NRadEngine {
class CDebugDrawSphereNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawSphereNode();
    void Enter(const ::NRadEngine::SDebugDrawSphereNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawSphereNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawSphereNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawSphereNode) == 8, "sizeof NRadEngine::CDebugDrawSphereNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawSphereNodeData::SDebugDrawSphereNodeData() : radius(0.0f), solid(0) {}
}
