#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CinObjectiveReportPlayFinishedNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CinObjectiveReportPlayFinishedNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14CinObjectiveReportPlayFinishedNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveReportPlayFinishedNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CinObjectiveReportPlayFinishedNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveReportPlayFinishedNode) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveReportPlayFinishedNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CinObjectiveReportPlayFinishedNodeData::SR14CinObjectiveReportPlayFinishedNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CinObjectiveReportPlayFinishedNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
