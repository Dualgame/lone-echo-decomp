#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SnapshotCaptureNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SnapshotCaptureNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14SnapshotCaptureNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SnapshotCaptureNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SnapshotCaptureNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SnapshotCaptureNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotCaptureNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SnapshotCaptureNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SnapshotCaptureNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotCaptureNode) == 8, "sizeof NRadEngine::NRadGame::CR14SnapshotCaptureNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SnapshotCaptureNodeData::SR14SnapshotCaptureNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SnapshotCaptureNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14SnapshotCaptureNode::CR14SnapshotCaptureNode() {}
