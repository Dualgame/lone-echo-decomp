#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SPhysicsSetLocalAngularVelocityNodeData; }
namespace NRadEngine {
struct SPhysicsSetLocalAngularVelocityNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::C3Vector axis = ::NRadEngine::C3Vector::unitz;
    float angledegrees = 0.0f;
    unsigned int useradians = 0;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT_AS(actor, "actorname");
        RAD_INSPECT(component);
        RAD_INSPECT(axis);
        RAD_INSPECT_AS(angledegrees, "angle");
        RAD_INSPECT(useradians);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData) == 40, "sizeof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, actor) == 0, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::actor");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, component) == 8, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::component");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, axis) == 16, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::axis");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, angledegrees) == 28, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::angledegrees");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, useradians) == 32, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::useradians");
static_assert(offsetof(::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData, pad) == 36, "offsetof NRadEngine::SPhysicsSetLocalAngularVelocityNodeData::pad");
namespace NRadEngine {
class CPhysicsSetLocalAngularVelocityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CPhysicsSetLocalAngularVelocityNode();
    void Enter(const ::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData &);
    void Exit(const ::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData &);
    unsigned int Update(const ::NRadEngine::SPhysicsSetLocalAngularVelocityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsSetLocalAngularVelocityNode) == 8, "sizeof NRadEngine::CPhysicsSetLocalAngularVelocityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
