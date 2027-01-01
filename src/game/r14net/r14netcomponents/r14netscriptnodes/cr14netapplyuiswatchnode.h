#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetApplyUISwatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetApplyUISwatchNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 compname;
    ::NRadEngine::CSymbol64 element;
    ::NRadEngine::CSymbol64 category;
    int index;
    ::NRadEngine::SPad<4> pad_;
    SR14NetApplyUISwatchNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(compname);
        RAD_INSPECT(element);
        RAD_INSPECT(category);
        RAD_INSPECT(index);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, compname) == 8, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::compname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, element) == 16, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::element");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, category) == 24, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, index) == 32, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::index");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14NetApplyUISwatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetApplyUISwatchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetApplyUISwatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetApplyUISwatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetApplyUISwatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetApplyUISwatchNodeData::SR14NetApplyUISwatchNodeData() : actor(::NRadEngine::kEmptySymbol), compname(::NRadEngine::kEmptySymbol), element(::NRadEngine::kEmptySymbol), category(::NRadEngine::kEmptySymbol), index(-1) {}
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14NetApplyUISwatchNode::CR14NetApplyUISwatchNode() {}
