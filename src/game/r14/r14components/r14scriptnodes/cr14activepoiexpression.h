#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ActivePOIExpression {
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
        bool active;
        ::NRadEngine::SPad<3> pad_;
        ::NRadEngine::C3Vector pos;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActivePOIExpression) == 1, "sizeof NRadEngine::NRadGame::CR14ActivePOIExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput) == 368, "sizeof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, text) == 0, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::text");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, report1) == 64, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::report1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, report2) == 128, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::report2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, report3) == 192, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::report3");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, report4) == 256, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::report4");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, reportid1) == 320, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::reportid1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, reportid2) == 328, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::reportid2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, reportid3) == 336, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::reportid3");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, reportid4) == 344, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::reportid4");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, active) == 352, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::active");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, pad_) == 353, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput, pos) == 356, "offsetof NRadEngine::NRadGame::CR14ActivePOIExpression::SOutput::pos");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActivePOIExpression::SOutput::Inspect(I &inspector) {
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
    RAD_INSPECT(active);
    RAD_INSPECT(pos);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActivePOIExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
