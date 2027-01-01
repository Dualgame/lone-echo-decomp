#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14PlayerGripNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerGripNodeData {
public:
    unsigned int arm;
    unsigned int grip;
    unsigned int dynamics;
    unsigned int statics;
    unsigned int level;
    unsigned int touches;
    unsigned int collision;
    unsigned int all;
    unsigned int danger;
    SR14PlayerGripNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(arm);
        RAD_INSPECT(dynamics);
        RAD_INSPECT(statics);
        RAD_INSPECT(level);
        RAD_INSPECT(touches);
        RAD_INSPECT(collision);
        RAD_INSPECT(all);
        RAD_INSPECT(danger);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerGripNodeData) == 36, "sizeof NRadEngine::NRadGame::SR14PlayerGripNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, arm) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::arm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, grip) == 4, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::grip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, dynamics) == 8, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::dynamics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, statics) == 12, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::statics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, level) == 16, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, touches) == 20, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::touches");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, collision) == 24, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::collision");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, all) == 28, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::all");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerGripNodeData, danger) == 32, "offsetof NRadEngine::NRadGame::SR14PlayerGripNodeData::danger");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerGripNode : public ::NRadEngine::CComponentScriptNode {
public:
    unsigned int types;
    ::NRadEngine::SPad<4> pad_;
    CR14PlayerGripNode();
    void Enter(const ::NRadEngine::NRadGame::SR14PlayerGripNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14PlayerGripNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14PlayerGripNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerGripNode) == 16, "sizeof NRadEngine::NRadGame::CR14PlayerGripNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerGripNode, types) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerGripNode::types");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerGripNode, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14PlayerGripNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14PlayerGripNodeData::SR14PlayerGripNodeData() : arm(0), dynamics(0), statics(0), level(0), touches(0), collision(0), all(1), danger(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
