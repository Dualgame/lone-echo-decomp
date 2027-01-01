#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SPhysicsSetWorldAngularVelocityNodeData; }
namespace NRadEngine {
struct SPhysicsSetWorldAngularVelocityNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::C3Vector axis = ::NRadEngine::C3Vector::unitz;
    float angledegrees = 0.0f;
    unsigned int useradians = 0;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData) == 40, "sizeof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, actor) == 0, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::actor");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, component) == 8, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::component");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, axis) == 16, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::axis");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, angledegrees) == 28, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::angledegrees");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, useradians) == 32, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::useradians");
static_assert(offsetof(::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData, pad) == 36, "offsetof NRadEngine::SPhysicsSetWorldAngularVelocityNodeData::pad");
namespace NRadEngine {
class CPhysicsSetWorldAngularVelocityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CPhysicsSetWorldAngularVelocityNode();
    void Enter(const ::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData &);
    void Exit(const ::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData &);
    unsigned int Update(const ::NRadEngine::SPhysicsSetWorldAngularVelocityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsSetWorldAngularVelocityNode) == 8, "sizeof NRadEngine::CPhysicsSetWorldAngularVelocityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SPhysicsSetWorldAngularVelocityNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(actor, "actorname");
    RAD_INSPECT(component);
    RAD_INSPECT(axis);
    RAD_INSPECT_AS(angledegrees, "angle");
    RAD_INSPECT(useradians);
    return 0;
}
}
