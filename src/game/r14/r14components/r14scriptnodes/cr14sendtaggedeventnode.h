#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SendTaggedEventNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SendTaggedEventNodeData {
public:
    ::NRadEngine::CSymbol64 event;
    ::NRadEngine::CSymbol64 tag;
    SR14SendTaggedEventNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(event);
        RAD_INSPECT(tag);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SendTaggedEventNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SendTaggedEventNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SendTaggedEventNodeData, event) == 0, "offsetof NRadEngine::NRadGame::SR14SendTaggedEventNodeData::event");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SendTaggedEventNodeData, tag) == 8, "offsetof NRadEngine::NRadGame::SR14SendTaggedEventNodeData::tag");
namespace NRadEngine { namespace NRadGame {
class CR14SendTaggedEventNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SendTaggedEventNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SendTaggedEventNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SendTaggedEventNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SendTaggedEventNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SendTaggedEventNode) == 8, "sizeof NRadEngine::NRadGame::CR14SendTaggedEventNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SendTaggedEventNodeData::SR14SendTaggedEventNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
}}
