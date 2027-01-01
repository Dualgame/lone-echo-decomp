#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14OverrideTouchBlenderNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14OverrideTouchBlenderNodeData {
public:
    unsigned int enable;
    unsigned int leftthumb;
    unsigned int leftindex;
    unsigned int lefttrigger;
    unsigned int rightthumb;
    unsigned int rightindex;
    unsigned int righttrigger;
    float leftthumbval;
    float leftindexval;
    float lefttriggerval;
    float rightthumbval;
    float rightindexval;
    float righttriggerval;
    ::NRadEngine::SPad<4> pad_;
    SR14OverrideTouchBlenderNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(enable);
        RAD_INSPECT(leftthumb);
        RAD_INSPECT(leftindex);
        RAD_INSPECT(lefttrigger);
        RAD_INSPECT(rightthumb);
        RAD_INSPECT(rightindex);
        RAD_INSPECT(righttrigger);
        RAD_INSPECT(leftthumbval);
        RAD_INSPECT(leftindexval);
        RAD_INSPECT(lefttriggerval);
        RAD_INSPECT(rightthumbval);
        RAD_INSPECT(rightindexval);
        RAD_INSPECT(righttriggerval);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData) == 56, "sizeof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, enable) == 0, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, leftthumb) == 4, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::leftthumb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, leftindex) == 8, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::leftindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, lefttrigger) == 12, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::lefttrigger");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, rightthumb) == 16, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::rightthumb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, rightindex) == 20, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::rightindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, righttrigger) == 24, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::righttrigger");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, leftthumbval) == 28, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::leftthumbval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, leftindexval) == 32, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::leftindexval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, lefttriggerval) == 36, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::lefttriggerval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, rightthumbval) == 40, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::rightthumbval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, rightindexval) == 44, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::rightindexval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, righttriggerval) == 48, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::righttriggerval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14OverrideTouchBlenderNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS> hblender;
    ::NRadEngine::NRadGame::SBlendOverride ovr;
    ::NRadEngine::SPad<4> pad_;
    CR14OverrideTouchBlenderNode();
    void Enter(const ::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14OverrideTouchBlenderNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OverrideTouchBlenderNode) == 96, "sizeof NRadEngine::NRadGame::CR14OverrideTouchBlenderNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OverrideTouchBlenderNode, hblender) == 8, "offsetof NRadEngine::NRadGame::CR14OverrideTouchBlenderNode::hblender");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OverrideTouchBlenderNode, ovr) == 56, "offsetof NRadEngine::NRadGame::CR14OverrideTouchBlenderNode::ovr");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OverrideTouchBlenderNode, pad_) == 92, "offsetof NRadEngine::NRadGame::CR14OverrideTouchBlenderNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14OverrideTouchBlenderNodeData::SR14OverrideTouchBlenderNodeData() : enable(0), leftthumb(0), leftindex(0), lefttrigger(0), rightthumb(0), righttrigger(0), leftthumbval(0.0f), leftindexval(0.0f), lefttriggerval(0.0f), rightthumbval(0.0f), righttriggerval(0.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
