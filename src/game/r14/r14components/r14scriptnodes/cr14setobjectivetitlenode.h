#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveTitleNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveTitleNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    ::NRadEngine::CFixedStringT<64> newtitle;
    SR14SetObjectiveTitleNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(newtitle);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData) == 72, "sizeof NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData, newtitle) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData::newtitle");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveTitleNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveTitleNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveTitleNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveTitleNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveTitleNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveTitleNodeData::SR14SetObjectiveTitleNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
