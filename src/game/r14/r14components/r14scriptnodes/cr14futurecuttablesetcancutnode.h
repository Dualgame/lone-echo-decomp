#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14FutureCuttableSetCanCutNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14FutureCuttableSetCanCutNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    unsigned int cancut;
    ::NRadEngine::SPad<4> pad;
    SR14FutureCuttableSetCanCutNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(cancut);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData, component) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData, cancut) == 16, "offsetof NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData::cancut");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData, pad) == 20, "offsetof NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableSetCanCutNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14FutureCuttableSetCanCutNode();
    void Enter(const ::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14FutureCuttableSetCanCutNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableSetCanCutNode) == 8, "sizeof NRadEngine::NRadGame::CR14FutureCuttableSetCanCutNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14FutureCuttableSetCanCutNodeData::SR14FutureCuttableSetCanCutNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
}}
