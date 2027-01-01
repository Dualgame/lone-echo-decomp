#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct STransformSetRotationNodeData; }
namespace NRadEngine {
struct STransformSetRotationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 transform;
    unsigned int space = 0;
    unsigned int mode = 0;
    float yaw = 0.0f;
    float pitch = 0.0f;
    float roll = 0.0f;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::C3Vector axis = ::NRadEngine::C3Vector::unity;
    float angle = 0.0f;
    ::NRadEngine::C4Vector rotation = ::NRadEngine::C4Vector::zero;
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(actor);
        RAD_INSPECT(transform);
        RAD_INSPECT(space);
        RAD_INSPECT(mode);
        RAD_INSPECT(rotation);
        RAD_INSPECT(yaw);
        RAD_INSPECT(pitch);
        RAD_INSPECT(roll);
        RAD_INSPECT(axis);
        RAD_INSPECT(angle);
        RAD_INSPECT(angle);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STransformSetRotationNodeData) == 72, "sizeof NRadEngine::STransformSetRotationNodeData");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, actor) == 0, "offsetof NRadEngine::STransformSetRotationNodeData::actor");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, transform) == 8, "offsetof NRadEngine::STransformSetRotationNodeData::transform");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, space) == 16, "offsetof NRadEngine::STransformSetRotationNodeData::space");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, mode) == 20, "offsetof NRadEngine::STransformSetRotationNodeData::mode");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, yaw) == 24, "offsetof NRadEngine::STransformSetRotationNodeData::yaw");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, pitch) == 28, "offsetof NRadEngine::STransformSetRotationNodeData::pitch");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, roll) == 32, "offsetof NRadEngine::STransformSetRotationNodeData::roll");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, pad) == 36, "offsetof NRadEngine::STransformSetRotationNodeData::pad");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, axis) == 40, "offsetof NRadEngine::STransformSetRotationNodeData::axis");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, angle) == 52, "offsetof NRadEngine::STransformSetRotationNodeData::angle");
static_assert(offsetof(::NRadEngine::STransformSetRotationNodeData, rotation) == 56, "offsetof NRadEngine::STransformSetRotationNodeData::rotation");
namespace NRadEngine {
class CTransformSetRotationNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::STransformSetRotationNodeData &);
    void Exit(const ::NRadEngine::STransformSetRotationNodeData &);
    unsigned int Update(const ::NRadEngine::STransformSetRotationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTransformSetRotationNode) == 8, "sizeof NRadEngine::CTransformSetRotationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
