#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14POIRenameReportNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14POIRenameReportNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 scenename;
    ::NRadEngine::CFixedStringT<64> text;
    SR14POIRenameReportNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14POIRenameReportNodeData) == 88, "sizeof NRadEngine::NRadGame::SR14POIRenameReportNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRenameReportNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14POIRenameReportNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRenameReportNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14POIRenameReportNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRenameReportNodeData, scenename) == 16, "offsetof NRadEngine::NRadGame::SR14POIRenameReportNodeData::scenename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14POIRenameReportNodeData, text) == 24, "offsetof NRadEngine::NRadGame::SR14POIRenameReportNodeData::text");
namespace NRadEngine { namespace NRadGame {
class CR14POIRenameReportNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CR14POIRenameReportNode();
    void Enter(const ::NRadEngine::NRadGame::SR14POIRenameReportNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14POIRenameReportNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14POIRenameReportNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14POIRenameReportNode) == 24, "sizeof NRadEngine::NRadGame::CR14POIRenameReportNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14POIRenameReportNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14POIRenameReportNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14POIRenameReportNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(scenename);
    RAD_INSPECT(text);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14POIRenameReportNodeData::SR14POIRenameReportNodeData() {
    actorname = kEmptySymbol;
    componentname = kEmptySymbol;
    scenename = kEmptySymbol;
    text = "";
}
}}
