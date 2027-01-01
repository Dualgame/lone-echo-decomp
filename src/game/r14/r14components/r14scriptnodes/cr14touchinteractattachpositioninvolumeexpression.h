#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractAttachPositionInVolumeExpression {
public:
    struct SOutput {
    public:
        bool output;
        ::NRadEngine::SPad<7> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 volume;
    void operator()(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression) == 16, "sizeof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression, volume) == 8, "offsetof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::volume");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput::output");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput, pad_) == 1, "offsetof NRadEngine::NRadGame::CR14TouchInteractAttachPositionInVolumeExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchInteractAttachPositionInVolumeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(volume);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchInteractAttachPositionInVolumeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
