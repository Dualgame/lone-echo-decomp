#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CinObjectiveInterruptPointNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CinObjectiveInterruptPointNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    SR14CinObjectiveInterruptPointNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData::objectivename");
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveInterruptPointNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CinObjectiveInterruptPointNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveInterruptPointNode) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveInterruptPointNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CinObjectiveInterruptPointNodeData::SR14CinObjectiveInterruptPointNodeData() : objectivename(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CinObjectiveInterruptPointNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
