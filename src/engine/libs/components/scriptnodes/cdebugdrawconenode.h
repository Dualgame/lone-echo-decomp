#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawConeNodeData; }
namespace NRadEngine {
struct SDebugDrawConeNodeData {
public:
    float radius;
    float length;
    ::NRadEngine::C3Vector direction;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawConeNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(radius);
        RAD_INSPECT(length);
        RAD_INSPECT(direction);
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawConeNodeData) == 64, "sizeof NRadEngine::SDebugDrawConeNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, radius) == 0, "offsetof NRadEngine::SDebugDrawConeNodeData::radius");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, length) == 4, "offsetof NRadEngine::SDebugDrawConeNodeData::length");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, direction) == 8, "offsetof NRadEngine::SDebugDrawConeNodeData::direction");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, position) == 20, "offsetof NRadEngine::SDebugDrawConeNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, eulerangles) == 32, "offsetof NRadEngine::SDebugDrawConeNodeData::eulerangles");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, solid) == 44, "offsetof NRadEngine::SDebugDrawConeNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawConeNodeData, color) == 48, "offsetof NRadEngine::SDebugDrawConeNodeData::color");
namespace NRadEngine {
class CDebugDrawConeNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawConeNode();
    void Enter(const ::NRadEngine::SDebugDrawConeNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawConeNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawConeNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawConeNode) == 8, "sizeof NRadEngine::CDebugDrawConeNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawConeNodeData::SDebugDrawConeNodeData() : radius(0.0f), length(0.0f), solid(0) {}
}
