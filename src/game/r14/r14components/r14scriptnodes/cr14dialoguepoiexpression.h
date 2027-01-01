#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DialoguePOIExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> text;
        ::NRadEngine::CFixedStringT<64> report1;
        ::NRadEngine::CFixedStringT<64> report2;
        ::NRadEngine::CFixedStringT<64> report3;
        ::NRadEngine::CFixedStringT<64> report4;
        ::NRadEngine::CSymbol64 reportid1;
        ::NRadEngine::CSymbol64 reportid2;
        ::NRadEngine::CSymbol64 reportid3;
        ::NRadEngine::CSymbol64 reportid4;
        float viewdot;
        bool visible;
        bool near;
        bool active;
        bool hasreports;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOIExpression) == 16, "sizeof NRadEngine::NRadGame::CR14DialoguePOIExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput) == 360, "sizeof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, text) == 0, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::text");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, report1) == 64, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::report1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, report2) == 128, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::report2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, report3) == 192, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::report3");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, report4) == 256, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::report4");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, reportid1) == 320, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::reportid1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, reportid2) == 328, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::reportid2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, reportid3) == 336, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::reportid3");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, reportid4) == 344, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::reportid4");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, viewdot) == 352, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::viewdot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, visible) == 356, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::visible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, near) == 357, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::near");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, active) == 358, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::active");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput, hasreports) == 359, "offsetof NRadEngine::NRadGame::CR14DialoguePOIExpression::SOutput::hasreports");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DialoguePOIExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(text);
    RAD_INSPECT(report1);
    RAD_INSPECT(report2);
    RAD_INSPECT(report3);
    RAD_INSPECT(report4);
    RAD_INSPECT(reportid1);
    RAD_INSPECT(reportid2);
    RAD_INSPECT(reportid3);
    RAD_INSPECT(reportid4);
    RAD_INSPECT(viewdot);
    RAD_INSPECT(visible);
    RAD_INSPECT(near);
    RAD_INSPECT(active);
    RAD_INSPECT(hasreports);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DialoguePOIExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
