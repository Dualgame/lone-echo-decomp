#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RemoveTagNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RemoveTagNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 tag;
    SR14RemoveTagNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemoveTagNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14RemoveTagNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemoveTagNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14RemoveTagNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemoveTagNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14RemoveTagNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemoveTagNodeData, tag) == 16, "offsetof NRadEngine::NRadGame::SR14RemoveTagNodeData::tag");
namespace NRadEngine { namespace NRadGame {
class CR14RemoveTagNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RemoveTagNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RemoveTagNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RemoveTagNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RemoveTagNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemoveTagNode) == 8, "sizeof NRadEngine::NRadGame::CR14RemoveTagNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RemoveTagNodeData::SR14RemoveTagNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; tag = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RemoveTagNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(tag);
    return 0;
}
}}
