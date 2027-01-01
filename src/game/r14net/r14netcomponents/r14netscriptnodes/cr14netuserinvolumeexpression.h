#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUserInVolumeExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 userid;
    ::NRadEngine::CSymbol64 volume;
    CR14NetUserInVolumeExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetUserInVolumeExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserInVolumeExpression::userid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression, volume) == 8, "offsetof NRadEngine::NRadGame::CR14NetUserInVolumeExpression::volume");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetUserInVolumeExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserInVolumeExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserInVolumeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserInVolumeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    RAD_INSPECT(volume);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserInVolumeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
