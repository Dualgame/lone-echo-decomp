#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSetLoadoutNumberNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSetLoadoutNumberNodeData {
public:
    ::NRadEngine::CFixedStringT<64> number;
    ::NRadEngine::CSymbol64 actorname;
    SR14NetSetLoadoutNumberNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(number);
        RAD_INSPECT(actorname);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData) == 72, "sizeof NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData, number) == 0, "offsetof NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData::number");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData, actorname) == 64, "offsetof NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData::actorname");
namespace NRadEngine { namespace NRadGame {
class CR14NetSetLoadoutNumberNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSetLoadoutNumberNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSetLoadoutNumberNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetSetLoadoutNumberNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetSetLoadoutNumberNodeData::SR14NetSetLoadoutNumberNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetSetLoadoutNumberNode::CR14NetSetLoadoutNumberNode() {}
