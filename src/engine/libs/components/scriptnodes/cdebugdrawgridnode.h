#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SDebugDrawGridNodeData; }
namespace NRadEngine {
struct SDebugDrawGridNodeData {
public:
    ::NRadEngine::C3Vector center;
    ::NRadEngine::C3Vector x;
    ::NRadEngine::C3Vector y;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 iters;
    ::NRadEngine::C4Vector color;
    SDebugDrawGridNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(center);
        RAD_INSPECT(x);
        RAD_INSPECT(y);
        RAD_INSPECT(iters);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebugDrawGridNodeData) == 64, "sizeof NRadEngine::SDebugDrawGridNodeData");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, center) == 0, "offsetof NRadEngine::SDebugDrawGridNodeData::center");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, x) == 12, "offsetof NRadEngine::SDebugDrawGridNodeData::x");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, y) == 24, "offsetof NRadEngine::SDebugDrawGridNodeData::y");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, pad_) == 36, "offsetof NRadEngine::SDebugDrawGridNodeData::pad_");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, iters) == 40, "offsetof NRadEngine::SDebugDrawGridNodeData::iters");
static_assert(offsetof(::NRadEngine::SDebugDrawGridNodeData, color) == 48, "offsetof NRadEngine::SDebugDrawGridNodeData::color");
namespace NRadEngine {
class CDebugDrawGridNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDebugDrawGridNode();
    void Enter(const ::NRadEngine::SDebugDrawGridNodeData &);
    void Exit(const ::NRadEngine::SDebugDrawGridNodeData &);
    __int64 Update(const ::NRadEngine::SDebugDrawGridNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebugDrawGridNode) == 8, "sizeof NRadEngine::CDebugDrawGridNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SDebugDrawGridNodeData::SDebugDrawGridNodeData() : iters(0) {}
}
