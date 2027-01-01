#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14POIRemoveReportsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14POIRemoveReportsNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14POIRemoveReportsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14POIRemoveReportsNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14POIRemoveReportsNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14POIRemoveReportsNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14POIRemoveReportsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14POIRemoveReportsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14POIRemoveReportsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14POIRemoveReportsNode) == 8, "sizeof NRadEngine::NRadGame::CR14POIRemoveReportsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14POIRemoveReportsNodeData::SR14POIRemoveReportsNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14POIRemoveReportsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
