#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCanvasUIExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 canvasname;
        unsigned __int64 resolutionwidth;
        unsigned __int64 resolutionheight;
        float scale;
        ::NRadEngine::C3Vector position;
        bool pointerinrangeofcanvas;
        bool pointerinrangeofelement;
        bool onpressed;
        bool onreleased;
        bool onstarthovering;
        bool hovering;
        bool onexithover;
        ::NRadEngine::SPad<1> pad;
        ::NRadEngine::C2Vector pointerdelta;
        ::NRadEngine::C2Vector pointerspeed;
        ::NRadEngine::C3Vector pointerposition;
        ::NRadEngine::C3Vector pointerprojectedpositionworld;
        ::NRadEngine::C2Vector pointerprojectedpositioncanvas;
        float pointerdistance;
        ::NRadEngine::SPad<4> pad2;
        ::NRadEngine::CSymbol64 closestelementnamesymbol;
        ::NRadEngine::CFixedStringT<64> closestelementnamestring;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 elementname;
    void operator()(::NRadEngine::CCanvasUIExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCanvasUIExpression) == 24, "sizeof NRadEngine::CCanvasUIExpression");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression, actor) == 0, "offsetof NRadEngine::CCanvasUIExpression::actor");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression, component) == 8, "offsetof NRadEngine::CCanvasUIExpression::component");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression, elementname) == 16, "offsetof NRadEngine::CCanvasUIExpression::elementname");
static_assert(sizeof(::NRadEngine::CCanvasUIExpression::SOutput) == 176, "sizeof NRadEngine::CCanvasUIExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, canvasname) == 0, "offsetof NRadEngine::CCanvasUIExpression::SOutput::canvasname");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, resolutionwidth) == 8, "offsetof NRadEngine::CCanvasUIExpression::SOutput::resolutionwidth");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, resolutionheight) == 16, "offsetof NRadEngine::CCanvasUIExpression::SOutput::resolutionheight");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, scale) == 24, "offsetof NRadEngine::CCanvasUIExpression::SOutput::scale");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, position) == 28, "offsetof NRadEngine::CCanvasUIExpression::SOutput::position");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerinrangeofcanvas) == 40, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerinrangeofcanvas");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerinrangeofelement) == 41, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerinrangeofelement");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, onpressed) == 42, "offsetof NRadEngine::CCanvasUIExpression::SOutput::onpressed");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, onreleased) == 43, "offsetof NRadEngine::CCanvasUIExpression::SOutput::onreleased");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, onstarthovering) == 44, "offsetof NRadEngine::CCanvasUIExpression::SOutput::onstarthovering");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, hovering) == 45, "offsetof NRadEngine::CCanvasUIExpression::SOutput::hovering");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, onexithover) == 46, "offsetof NRadEngine::CCanvasUIExpression::SOutput::onexithover");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pad) == 47, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerdelta) == 48, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerdelta");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerspeed) == 56, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerspeed");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerposition) == 64, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerposition");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerprojectedpositionworld) == 76, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerprojectedpositionworld");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerprojectedpositioncanvas) == 88, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerprojectedpositioncanvas");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pointerdistance) == 96, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pointerdistance");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, pad2) == 100, "offsetof NRadEngine::CCanvasUIExpression::SOutput::pad2");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, closestelementnamesymbol) == 104, "offsetof NRadEngine::CCanvasUIExpression::SOutput::closestelementnamesymbol");
static_assert(offsetof(::NRadEngine::CCanvasUIExpression::SOutput, closestelementnamestring) == 112, "offsetof NRadEngine::CCanvasUIExpression::SOutput::closestelementnamestring");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCanvasUIExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(canvasname);
    RAD_INSPECT(resolutionwidth);
    RAD_INSPECT(resolutionheight);
    RAD_INSPECT(scale);
    RAD_INSPECT(position);
    RAD_INSPECT(position);
    RAD_INSPECT(pointerinrangeofcanvas);
    RAD_INSPECT(pointerinrangeofelement);
    RAD_INSPECT(onpressed);
    RAD_INSPECT(onreleased);
    RAD_INSPECT(onstarthovering);
    RAD_INSPECT(hovering);
    RAD_INSPECT(onexithover);
    RAD_INSPECT(pointerdelta);
    RAD_INSPECT(pointerspeed);
    RAD_INSPECT(pointerposition);
    RAD_INSPECT(pointerprojectedpositionworld);
    RAD_INSPECT(pointerprojectedpositioncanvas);
    RAD_INSPECT(pointerdistance);
    RAD_INSPECT(closestelementnamesymbol);
    RAD_INSPECT(closestelementnamestring);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCanvasUIExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(elementname);
    return 0;
}
}
