#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawAxesNodeData; }
namespace NRadEngine {
struct SDebugDrawAxesNodeData {
public:
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector eulerangles;
    SDebugDrawAxesNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(position);
        RAD_INSPECT(eulerangles);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawAxesNodeData) == 24, "sizeof NRadEngine::SDebugDrawAxesNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawAxesNodeData, position) == 0, "offsetof NRadEngine::SDebugDrawAxesNodeData::position");
static_assert(offsetof(::NRadEngine::SDebugDrawAxesNodeData, eulerangles) == 12, "offsetof NRadEngine::SDebugDrawAxesNodeData::eulerangles");
namespace NRadEngine {
class CDebugDrawAxesNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawAxesNode();
    void Enter(const ::NRadEngine::SDebugDrawAxesNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawAxesNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawAxesNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawAxesNode) == 8, "sizeof NRadEngine::CDebugDrawAxesNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawAxesNodeData::SDebugDrawAxesNodeData() {}
}
