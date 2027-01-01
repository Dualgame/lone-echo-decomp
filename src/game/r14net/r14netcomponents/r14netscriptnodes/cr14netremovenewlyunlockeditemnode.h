#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetRemoveNewlyUnlockedItemNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetRemoveNewlyUnlockedItemNodeData {
public:
    ::NRadEngine::CSymbol64 name;
    SR14NetRemoveNewlyUnlockedItemNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData::name");
namespace NRadEngine { namespace NRadGame {
class CR14NetRemoveNewlyUnlockedItemNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetRemoveNewlyUnlockedItemNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRemoveNewlyUnlockedItemNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetRemoveNewlyUnlockedItemNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetRemoveNewlyUnlockedItemNodeData::SR14NetRemoveNewlyUnlockedItemNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetRemoveNewlyUnlockedItemNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetRemoveNewlyUnlockedItemNode::CR14NetRemoveNewlyUnlockedItemNode() {}
