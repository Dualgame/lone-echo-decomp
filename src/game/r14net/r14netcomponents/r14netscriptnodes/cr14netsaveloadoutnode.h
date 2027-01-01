#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetSaveLoadoutNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSaveLoadoutNodeData {
public:
    SR14NetSaveLoadoutNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetSaveLoadoutNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetSaveLoadoutNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetSaveLoadoutNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSaveLoadoutNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetSaveLoadoutNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetSaveLoadoutNodeData::SR14NetSaveLoadoutNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetSaveLoadoutNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetSaveLoadoutNode::CR14NetSaveLoadoutNode() {}
