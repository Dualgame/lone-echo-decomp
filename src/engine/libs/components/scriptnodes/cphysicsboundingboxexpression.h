#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CPhysicsBoundingBoxExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector center = ::NRadEngine::C3Vector::zero;
        float width = 0.0f;
        float height = 0.0f;
        float depth = 0.0f;
        float volume = 0.0f;
        float surfacearea = 0.0f;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsBoundingBoxExpression) == 16, "sizeof NRadEngine::CPhysicsBoundingBoxExpression");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression, actor) == 0, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::actor");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression, component) == 8, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::component");
static_assert(sizeof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput) == 32, "sizeof NRadEngine::CPhysicsBoundingBoxExpression::SOutput");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, center) == 0, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::center");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, width) == 12, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::width");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, height) == 16, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::height");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, depth) == 20, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::depth");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, volume) == 24, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::volume");
static_assert(offsetof(::NRadEngine::CPhysicsBoundingBoxExpression::SOutput, surfacearea) == 28, "offsetof NRadEngine::CPhysicsBoundingBoxExpression::SOutput::surfacearea");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CPhysicsBoundingBoxExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CPhysicsBoundingBoxExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(center);
    RAD_INSPECT(width);
    RAD_INSPECT(height);
    RAD_INSPECT(depth);
    RAD_INSPECT(volume);
    RAD_INSPECT(surfacearea);
    return 0;
}
}
