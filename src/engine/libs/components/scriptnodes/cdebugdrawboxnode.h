#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawBoxNodeData; }
namespace NRadEngine {
struct SDebugDrawBoxNodeData {
public:
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    ::NRadEngine::C3Vector halfdims;
    unsigned int solid;
    ::NRadEngine::C4Vector color;
    SDebugDrawBoxNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        RAD_INSPECT(halfdims);
        RAD_INSPECT(solid);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawBoxNodeData) == 56, "sizeof NRadEngine::SDebugDrawBoxNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawBoxNodeData, position) == 0, "offsetof NRadEngine::SDebugDrawBoxNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawBoxNodeData, eulerangles) == 12, "offsetof NRadEngine::SDebugDrawBoxNodeData::eulerangles");
static_assert(offsetof(::NRadEngine::SDebugDrawBoxNodeData, halfdims) == 24, "offsetof NRadEngine::SDebugDrawBoxNodeData::halfdims");
static_assert(offsetof(::NRadEngine::SDebugDrawBoxNodeData, solid) == 36, "offsetof NRadEngine::SDebugDrawBoxNodeData::solid");
static_assert(offsetof(::NRadEngine::SDebugDrawBoxNodeData, color) == 40, "offsetof NRadEngine::SDebugDrawBoxNodeData::color");
namespace NRadEngine {
class CDebugDrawBoxNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawBoxNode();
    void Enter(const ::NRadEngine::SDebugDrawBoxNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawBoxNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawBoxNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawBoxNode) == 8, "sizeof NRadEngine::CDebugDrawBoxNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawBoxNodeData::SDebugDrawBoxNodeData() : solid(0) {}
}
