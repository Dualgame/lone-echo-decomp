#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableMovementNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableMovementNodeData {
public:
    unsigned __int64 disablecategory;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14EnableMovementNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(disablecategory);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableMovementNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14EnableMovementNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableMovementNodeData, disablecategory) == 0, "offsetof NRadEngine::NRadGame::SR14EnableMovementNodeData::disablecategory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableMovementNodeData, enable) == 8, "offsetof NRadEngine::NRadGame::SR14EnableMovementNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableMovementNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14EnableMovementNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14EnableMovementNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableMovementNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableMovementNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableMovementNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableMovementNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableMovementNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableMovementNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableMovementNodeData::SR14EnableMovementNodeData() : disablecategory(1), enable(1) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
