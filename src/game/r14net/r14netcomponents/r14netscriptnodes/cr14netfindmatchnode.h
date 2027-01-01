#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "game/r14net/r14netgame/sr14netmatchsettings.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetFindMatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetFindMatchNodeData {
public:
    ::NRadEngine::NRadGame::SR14NetMatchSettings settings;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetFindMatchNodeData) == 64, "sizeof NRadEngine::NRadGame::SR14NetFindMatchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetFindMatchNodeData, settings) == 0, "offsetof NRadEngine::NRadGame::SR14NetFindMatchNodeData::settings");
namespace NRadEngine { namespace NRadGame {
class CR14NetFindMatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    void Enter(const ::NRadEngine::NRadGame::SR14NetFindMatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetFindMatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetFindMatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFindMatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetFindMatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetFindMatchNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(settings);
    return 0;
}
}}
