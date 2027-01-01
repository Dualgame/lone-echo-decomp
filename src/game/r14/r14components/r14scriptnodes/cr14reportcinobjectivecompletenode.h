#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ReportCinObjectiveCompleteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ReportCinObjectiveCompleteNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14ReportCinObjectiveCompleteNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14ReportCinObjectiveCompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ReportCinObjectiveCompleteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ReportCinObjectiveCompleteNode) == 8, "sizeof NRadEngine::NRadGame::CR14ReportCinObjectiveCompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ReportCinObjectiveCompleteNodeData::SR14ReportCinObjectiveCompleteNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ReportCinObjectiveCompleteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
