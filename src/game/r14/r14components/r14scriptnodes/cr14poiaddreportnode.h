#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14POIAddReportNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14POIAddReportNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 scenename;
    ::NRadEngine::CFixedStringT<64> text;
    SR14POIAddReportNodeData() {
        actorname = kEmptySymbol;
        componentname = kEmptySymbol;
        scenename = kEmptySymbol;
        text = "";
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(scenename);
        RAD_INSPECT(text);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14POIAddReportNodeData) == 88, "sizeof NRadEngine::NRadGame::SR14POIAddReportNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIAddReportNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14POIAddReportNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIAddReportNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14POIAddReportNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIAddReportNodeData, scenename) == 16, "offsetof NRadEngine::NRadGame::SR14POIAddReportNodeData::scenename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIAddReportNodeData, text) == 24, "offsetof NRadEngine::NRadGame::SR14POIAddReportNodeData::text");
namespace NRadEngine { namespace NRadGame {
class CR14POIAddReportNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CR14POIAddReportNode();
    void Enter(const ::NRadEngine::NRadGame::SR14POIAddReportNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14POIAddReportNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14POIAddReportNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14POIAddReportNode) == 24, "sizeof NRadEngine::NRadGame::CR14POIAddReportNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14POIAddReportNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14POIAddReportNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}
