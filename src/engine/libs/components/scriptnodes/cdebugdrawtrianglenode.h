#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawTriangleNodeData; }
namespace NRadEngine {
struct SDebugDrawTriangleNodeData {
public:
    ::NRadEngine::C3Vector p1;
    ::NRadEngine::C3Vector p2;
    ::NRadEngine::C3Vector p3;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawTriangleNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(p1);
        RAD_INSPECT(p2);
        RAD_INSPECT(p3);
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawTriangleNodeData) == 80, "sizeof NRadEngine::SDebugDrawTriangleNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, p1) == 0, "offsetof NRadEngine::SDebugDrawTriangleNodeData::p1");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, p2) == 12, "offsetof NRadEngine::SDebugDrawTriangleNodeData::p2");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, p3) == 24, "offsetof NRadEngine::SDebugDrawTriangleNodeData::p3");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, position) == 36, "offsetof NRadEngine::SDebugDrawTriangleNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, eulerangles) == 48, "offsetof NRadEngine::SDebugDrawTriangleNodeData::eulerangles");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, solid) == 60, "offsetof NRadEngine::SDebugDrawTriangleNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawTriangleNodeData, color) == 64, "offsetof NRadEngine::SDebugDrawTriangleNodeData::color");
namespace NRadEngine {
class CDebugDrawTriangleNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawTriangleNode();
    void Enter(const ::NRadEngine::SDebugDrawTriangleNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawTriangleNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawTriangleNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawTriangleNode) == 8, "sizeof NRadEngine::CDebugDrawTriangleNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawTriangleNodeData::SDebugDrawTriangleNodeData() : solid(0) {}
}
