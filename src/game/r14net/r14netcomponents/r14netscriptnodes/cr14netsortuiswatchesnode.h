#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetSortUISwatchesNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetSortUISwatchesNodeData {
public:
    ::NRadEngine::CSymbol64 categoryname;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData, categoryname) == 0, "offsetof NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData::categoryname");
namespace NRadEngine { namespace NRadGame {
class CR14NetSortUISwatchesNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    void Enter(const ::NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetSortUISwatchesNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSortUISwatchesNode) == 24, "sizeof NRadEngine::NRadGame::CR14NetSortUISwatchesNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSortUISwatchesNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14NetSortUISwatchesNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetSortUISwatchesNodeData::Inspect(I &inspector) {
    RAD_INSPECT(categoryname);
    return 0;
}
}}
