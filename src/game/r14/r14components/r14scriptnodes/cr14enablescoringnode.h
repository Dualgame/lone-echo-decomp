#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableScoringNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableScoringNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 level;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad;
    SR14EnableScoringNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(level);
        RAD_INSPECT(enable);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableScoringNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14EnableScoringNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableScoringNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14EnableScoringNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableScoringNodeData, level) == 8, "offsetof NRadEngine::NRadGame::SR14EnableScoringNodeData::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableScoringNodeData, enable) == 16, "offsetof NRadEngine::NRadGame::SR14EnableScoringNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableScoringNodeData, pad) == 20, "offsetof NRadEngine::NRadGame::SR14EnableScoringNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14EnableScoringNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableScoringNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableScoringNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableScoringNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableScoringNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableScoringNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableScoringNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableScoringNodeData::SR14EnableScoringNodeData() : actor(::NRadEngine::kEmptySymbol), level(::NRadEngine::kEmptySymbol), enable(1) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
