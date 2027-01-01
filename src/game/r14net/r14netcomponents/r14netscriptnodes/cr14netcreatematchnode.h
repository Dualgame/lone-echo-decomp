#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "game/r14net/r14netgame/sr14netmatchsettings.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetCreateMatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetCreateMatchNodeData {
public:
    ::NRadEngine::NRadGame::SR14NetMatchSettings settings;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCreateMatchNodeData) == 64, "sizeof NRadEngine::NRadGame::SR14NetCreateMatchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCreateMatchNodeData, settings) == 0, "offsetof NRadEngine::NRadGame::SR14NetCreateMatchNodeData::settings");
namespace NRadEngine { namespace NRadGame {
class CR14NetCreateMatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetCreateMatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetCreateMatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetCreateMatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetCreateMatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetCreateMatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetCreateMatchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(settings);
    return 0;
}
}}
