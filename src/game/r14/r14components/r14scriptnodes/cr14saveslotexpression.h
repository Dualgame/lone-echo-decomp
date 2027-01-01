#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SaveSlotExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> name;
        int numentries;
        template <class T0> int Inspect(T0 &);
    };
    int index;
    void operator()(::NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotExpression) == 4, "sizeof NRadEngine::NRadGame::CR14SaveSlotExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14SaveSlotExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput) == 68, "sizeof NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput, name) == 0, "offsetof NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput, numentries) == 64, "offsetof NRadEngine::NRadGame::CR14SaveSlotExpression::SOutput::numentries");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(numentries);
    return 0;
}
}}
