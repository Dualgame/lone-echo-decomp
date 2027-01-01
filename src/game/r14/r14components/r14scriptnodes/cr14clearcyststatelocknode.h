#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ClearCystStateLockNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ClearCystStateLockNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    SR14ClearCystStateLockNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14ClearCystStateLockNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ClearCystStateLockNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14ClearCystStateLockNodeData::componentname");
namespace NRadEngine { namespace NRadGame {
class CR14ClearCystStateLockNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ClearCystStateLockNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ClearCystStateLockNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ClearCystStateLockNode) == 8, "sizeof NRadEngine::NRadGame::CR14ClearCystStateLockNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ClearCystStateLockNodeData::SR14ClearCystStateLockNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ClearCystStateLockNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    return 0;
}
}}
