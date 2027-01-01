#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetClearUISwatchNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetClearUISwatchNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 compname;
    ::NRadEngine::CSymbol64 element;
    SR14NetClearUISwatchNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(compname);
        RAD_INSPECT(element);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14NetClearUISwatchNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14NetClearUISwatchNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData, compname) == 8, "offsetof NRadEngine::NRadGame::SR14NetClearUISwatchNodeData::compname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData, element) == 16, "offsetof NRadEngine::NRadGame::SR14NetClearUISwatchNodeData::element");
namespace NRadEngine { namespace NRadGame {
class CR14NetClearUISwatchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetClearUISwatchNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetClearUISwatchNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetClearUISwatchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetClearUISwatchNodeData::SR14NetClearUISwatchNodeData() : actor(::NRadEngine::kEmptySymbol), compname(::NRadEngine::kEmptySymbol), element(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14NetClearUISwatchNode::CR14NetClearUISwatchNode() {}
