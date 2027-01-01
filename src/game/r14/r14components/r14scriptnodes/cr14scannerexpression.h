#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ScannerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> lastscanlabel;
        ::NRadEngine::CFixedStringT<64> lastscandescription;
        ::NRadEngine::CSymbol64 lastactornodeid;
        ::NRadEngine::CSymbol64 lastactorgamespace;
        float lastradiation;
        float progress;
        ::NRadEngine::C3Vector targetws;
        ::NRadEngine::C3Vector targetoffsetls;
        bool leftequipped;
        bool rightequipped;
        ::NRadEngine::SPad<6> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScannerExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ScannerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput) == 184, "sizeof NRadEngine::NRadGame::CR14ScannerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, lastscanlabel) == 0, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::lastscanlabel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, lastscandescription) == 64, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::lastscandescription");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, lastactornodeid) == 128, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::lastactornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, lastactorgamespace) == 136, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::lastactorgamespace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, lastradiation) == 144, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::lastradiation");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, progress) == 148, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::progress");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, targetws) == 152, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::targetws");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, targetoffsetls) == 164, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::targetoffsetls");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, leftequipped) == 176, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::leftequipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, rightequipped) == 177, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::rightequipped");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScannerExpression::SOutput, pad_) == 178, "offsetof NRadEngine::NRadGame::CR14ScannerExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ScannerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(lastscanlabel);
    RAD_INSPECT(lastscandescription);
    RAD_INSPECT(lastactornodeid);
    RAD_INSPECT(lastactorgamespace);
    RAD_INSPECT(lastradiation);
    RAD_INSPECT(progress);
    RAD_INSPECT(targetws);
    RAD_INSPECT(targetoffsetls);
    RAD_INSPECT(leftequipped);
    RAD_INSPECT(rightequipped);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ScannerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
