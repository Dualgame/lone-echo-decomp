#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetServiceStatusTextUINodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetServiceStatusTextUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 uiitemname;
    SR14NetSetServiceStatusTextUINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(uiitemname);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData) == 24, "sizeof NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData, uiitemname) == 16, "offsetof NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData::uiitemname");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetServiceStatusTextUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetServiceStatusTextUINode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetServiceStatusTextUINode) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetServiceStatusTextUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetSetServiceStatusTextUINodeData::SR14NetSetServiceStatusTextUINodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; uiitemname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
