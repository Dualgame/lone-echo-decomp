#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetVoipEnabledNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetVoipEnabledNodeData {
public:
    unsigned __int64 slot;
    unsigned int enabled;
    ::NRadEngine::SPad<4> padding;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(slot);
        RAD_INSPECT(enabled);
        RAD_INSPECT(padding);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData, enabled) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData::enabled");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData, padding) == 12, "offsetof NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData::padding");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetVoipEnabledNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetVoipEnabledNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetSetVoipEnabledNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetVoipEnabledNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetVoipEnabledNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
