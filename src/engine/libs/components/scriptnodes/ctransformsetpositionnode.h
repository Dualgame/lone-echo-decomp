#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct STransformSetPositionNodeData; }
namespace NRadEngine {
struct STransformSetPositionNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 transform;
    unsigned int space = 0;
    ::NRadEngine::C3Vector position = ::NRadEngine::C3Vector::zero;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(transform);
        RAD_INSPECT(space);
        RAD_INSPECT(position);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STransformSetPositionNodeData) == 32, "sizeof NRadEngine::STransformSetPositionNodeData");
static_assert(offsetof(::NRadEngine::STransformSetPositionNodeData, actor) == 0, "offsetof NRadEngine::STransformSetPositionNodeData::actor");
static_assert(offsetof(::NRadEngine::STransformSetPositionNodeData, transform) == 8, "offsetof NRadEngine::STransformSetPositionNodeData::transform");
static_assert(offsetof(::NRadEngine::STransformSetPositionNodeData, space) == 16, "offsetof NRadEngine::STransformSetPositionNodeData::space");
static_assert(offsetof(::NRadEngine::STransformSetPositionNodeData, position) == 20, "offsetof NRadEngine::STransformSetPositionNodeData::position");
namespace NRadEngine {
class CTransformSetPositionNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::STransformSetPositionNodeData &);
    void Exit(const ::NRadEngine::STransformSetPositionNodeData &);
    unsigned int Update(const ::NRadEngine::STransformSetPositionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTransformSetPositionNode) == 8, "sizeof NRadEngine::CTransformSetPositionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
