#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetChangeTeamNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetChangeTeamNodeData {
public:
    unsigned short newteamidx;
    template <class T0> int Inspect(T0 &);
    SR14NetChangeTeamNodeData();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetChangeTeamNodeData) == 2, "sizeof NRadEngine::NRadGame::SR14NetChangeTeamNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetChangeTeamNodeData, newteamidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetChangeTeamNodeData::newteamidx");
namespace NRadEngine { namespace NRadGame {
class CR14NetChangeTeamNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetChangeTeamNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetChangeTeamNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetChangeTeamNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetChangeTeamNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetChangeTeamNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetChangeTeamNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetChangeTeamNodeData::SR14NetChangeTeamNodeData() : newteamidx(0xffff) {}
template <class I> int SR14NetChangeTeamNodeData::Inspect(I &inspector) {
    RAD_INSPECT(newteamidx);
    return 0;
}
}}
