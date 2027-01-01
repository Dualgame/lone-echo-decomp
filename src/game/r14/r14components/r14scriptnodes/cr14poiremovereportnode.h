#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14POIRemoveReportNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14POIRemoveReportNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 scenename;
    SR14POIRemoveReportNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(scenename);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14POIRemoveReportNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14POIRemoveReportNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRemoveReportNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14POIRemoveReportNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRemoveReportNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14POIRemoveReportNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRemoveReportNodeData, scenename) == 16, "offsetof NRadEngine::NRadGame::SR14POIRemoveReportNodeData::scenename");
namespace NRadEngine { namespace NRadGame {
class CR14POIRemoveReportNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14POIRemoveReportNode();
    void Enter(const ::NRadEngine::NRadGame::SR14POIRemoveReportNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14POIRemoveReportNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14POIRemoveReportNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14POIRemoveReportNode) == 8, "sizeof NRadEngine::NRadGame::CR14POIRemoveReportNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14POIRemoveReportNodeData::SR14POIRemoveReportNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; scenename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
