#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CPhysicsExpression {
public:
    struct SOutput {
    public:
        bool isstatic = false;
        bool dynamic = false;
        bool integrates = false;
        bool anywarppending = false;
        float mass = 1.0f;
        float priority = 0.0f;
        ::NRadEngine::C3Vector linearvelocity = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector angularvelocity = ::NRadEngine::C3Vector::zero;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 tfcomponent;
    unsigned int space = 2;
    unsigned int angvelrep = 1;
    void operator()(::NRadEngine::CPhysicsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsExpression) == 32, "sizeof NRadEngine::CPhysicsExpression");
static_assert(offsetof(::NRadEngine::CPhysicsExpression, actor) == 0, "offsetof NRadEngine::CPhysicsExpression::actor");
static_assert(offsetof(::NRadEngine::CPhysicsExpression, component) == 8, "offsetof NRadEngine::CPhysicsExpression::component");
static_assert(offsetof(::NRadEngine::CPhysicsExpression, tfcomponent) == 16, "offsetof NRadEngine::CPhysicsExpression::tfcomponent");
static_assert(offsetof(::NRadEngine::CPhysicsExpression, space) == 24, "offsetof NRadEngine::CPhysicsExpression::space");
static_assert(offsetof(::NRadEngine::CPhysicsExpression, angvelrep) == 28, "offsetof NRadEngine::CPhysicsExpression::angvelrep");
static_assert(sizeof(::NRadEngine::CPhysicsExpression::SOutput) == 36, "sizeof NRadEngine::CPhysicsExpression::SOutput");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, isstatic) == 0, "offsetof NRadEngine::CPhysicsExpression::SOutput::isstatic");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, dynamic) == 1, "offsetof NRadEngine::CPhysicsExpression::SOutput::dynamic");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, integrates) == 2, "offsetof NRadEngine::CPhysicsExpression::SOutput::integrates");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, anywarppending) == 3, "offsetof NRadEngine::CPhysicsExpression::SOutput::anywarppending");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, mass) == 4, "offsetof NRadEngine::CPhysicsExpression::SOutput::mass");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, priority) == 8, "offsetof NRadEngine::CPhysicsExpression::SOutput::priority");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, linearvelocity) == 12, "offsetof NRadEngine::CPhysicsExpression::SOutput::linearvelocity");
static_assert(offsetof(::NRadEngine::CPhysicsExpression::SOutput, angularvelocity) == 24, "offsetof NRadEngine::CPhysicsExpression::SOutput::angularvelocity");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CPhysicsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(tfcomponent);
    RAD_INSPECT(space);
    RAD_INSPECT(angvelrep);
    return 0;
}
}

namespace NRadEngine {
template <class I> int CPhysicsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(isstatic);
    RAD_INSPECT(dynamic);
    RAD_INSPECT(integrates);
    RAD_INSPECT(anywarppending);
    RAD_INSPECT(mass);
    RAD_INSPECT(priority);
    RAD_INSPECT(linearvelocity);
    RAD_INSPECT(angularvelocity);
    return 0;
}
}
