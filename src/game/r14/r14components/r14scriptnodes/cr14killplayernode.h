#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14KillPlayerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14KillPlayerNodeData {
public:
    unsigned int damagetype = 10;
    unsigned int limb = 0;
    ::NRadEngine::CSymbol64 gamespace = ::NRadEngine::kEmptySymbol;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(damagetype);
        RAD_INSPECT(limb);
        RAD_INSPECT(gamespace);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillPlayerNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14KillPlayerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillPlayerNodeData, damagetype) == 0, "offsetof NRadEngine::NRadGame::SR14KillPlayerNodeData::damagetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillPlayerNodeData, limb) == 4, "offsetof NRadEngine::NRadGame::SR14KillPlayerNodeData::limb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillPlayerNodeData, gamespace) == 8, "offsetof NRadEngine::NRadGame::SR14KillPlayerNodeData::gamespace");
namespace NRadEngine { namespace NRadGame {
class CR14KillPlayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14KillPlayerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14KillPlayerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14KillPlayerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14KillPlayerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillPlayerNode) == 8, "sizeof NRadEngine::NRadGame::CR14KillPlayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
