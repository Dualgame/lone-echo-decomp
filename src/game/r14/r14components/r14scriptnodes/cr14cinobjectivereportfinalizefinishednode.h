#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CinObjectiveReportFinalizeFinishedNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CinObjectiveReportFinalizeFinishedNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14CinObjectiveReportFinalizeFinishedNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveReportFinalizeFinishedNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CinObjectiveReportFinalizeFinishedNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveReportFinalizeFinishedNode) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveReportFinalizeFinishedNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CinObjectiveReportFinalizeFinishedNodeData::SR14CinObjectiveReportFinalizeFinishedNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CinObjectiveReportFinalizeFinishedNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
