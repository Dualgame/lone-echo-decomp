#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct STransformSetScaleNodeData; }
namespace NRadEngine {
struct STransformSetScaleNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 transform;
    unsigned int space = 0;
    unsigned int nonuniform = 0;
    float scale = 1.0f;
    ::NRadEngine::C3Vector nuscale = ::NRadEngine::C3Vector::one;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(transform);
        RAD_INSPECT(space);
        RAD_INSPECT(nonuniform);
        RAD_INSPECT(scale);
        RAD_INSPECT(nuscale);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STransformSetScaleNodeData) == 40, "sizeof NRadEngine::STransformSetScaleNodeData");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, actor) == 0, "offsetof NRadEngine::STransformSetScaleNodeData::actor");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, transform) == 8, "offsetof NRadEngine::STransformSetScaleNodeData::transform");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, space) == 16, "offsetof NRadEngine::STransformSetScaleNodeData::space");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, nonuniform) == 20, "offsetof NRadEngine::STransformSetScaleNodeData::nonuniform");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, scale) == 24, "offsetof NRadEngine::STransformSetScaleNodeData::scale");
static_assert(offsetof(::NRadEngine::STransformSetScaleNodeData, nuscale) == 28, "offsetof NRadEngine::STransformSetScaleNodeData::nuscale");
namespace NRadEngine {
class CTransformSetScaleNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::STransformSetScaleNodeData &);
    void Exit(const ::NRadEngine::STransformSetScaleNodeData &);
    unsigned int Update(const ::NRadEngine::STransformSetScaleNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTransformSetScaleNode) == 8, "sizeof NRadEngine::CTransformSetScaleNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
