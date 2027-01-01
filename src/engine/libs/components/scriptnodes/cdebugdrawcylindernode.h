#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawCylinderNodeData; }
namespace NRadEngine {
struct SDebugDrawCylinderNodeData {
public:
    float radius;
    float height;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawCylinderNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(radius);
        RAD_INSPECT(height);
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawCylinderNodeData) == 52, "sizeof NRadEngine::SDebugDrawCylinderNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, radius) == 0, "offsetof NRadEngine::SDebugDrawCylinderNodeData::radius");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, height) == 4, "offsetof NRadEngine::SDebugDrawCylinderNodeData::height");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, position) == 8, "offsetof NRadEngine::SDebugDrawCylinderNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, eulerangles) == 20, "offsetof NRadEngine::SDebugDrawCylinderNodeData::eulerangles");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, solid) == 32, "offsetof NRadEngine::SDebugDrawCylinderNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawCylinderNodeData, color) == 36, "offsetof NRadEngine::SDebugDrawCylinderNodeData::color");
namespace NRadEngine {
class CDebugDrawCylinderNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawCylinderNode();
    void Enter(const ::NRadEngine::SDebugDrawCylinderNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawCylinderNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawCylinderNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawCylinderNode) == 8, "sizeof NRadEngine::CDebugDrawCylinderNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawCylinderNodeData::SDebugDrawCylinderNodeData() : radius(0.0f), height(0.0f), solid(0) {}
}
