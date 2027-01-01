#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SaveSlotEntryExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> filename;
        ::NRadEngine::CFixedStringT<64> title;
        ::NRadEngine::CFixedStringT<64> timestamp;
        ::NRadEngine::CFixedStringT<64> duration;
        template <class T0> int Inspect(T0 &);
    };
    int slotindex;
    int entryindex;
    void operator()(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression) == 8, "sizeof NRadEngine::NRadGame::CR14SaveSlotEntryExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression, slotindex) == 0, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::slotindex");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression, entryindex) == 4, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::entryindex");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput) == 256, "sizeof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput, filename) == 0, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput::filename");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput, title) == 64, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput, timestamp) == 128, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput::timestamp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput, duration) == 192, "offsetof NRadEngine::NRadGame::CR14SaveSlotEntryExpression::SOutput::duration");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotEntryExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(slotindex);
    RAD_INSPECT(entryindex);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotEntryExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(filename);
    RAD_INSPECT(title);
    RAD_INSPECT(timestamp);
    RAD_INSPECT(duration);
    return 0;
}
}}
