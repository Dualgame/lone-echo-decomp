#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14UnlockActivePOINodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14UnlockActivePOINodeData {
public:
    SR14UnlockActivePOINodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14UnlockActivePOINodeData) == 1, "sizeof NRadEngine::NRadGame::SR14UnlockActivePOINodeData");
namespace NRadEngine { namespace NRadGame {
class CR14UnlockActivePOINode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14UnlockActivePOINode();
    void Enter(const ::NRadEngine::NRadGame::SR14UnlockActivePOINodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14UnlockActivePOINodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14UnlockActivePOINodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14UnlockActivePOINode) == 8, "sizeof NRadEngine::NRadGame::CR14UnlockActivePOINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14UnlockActivePOINodeData::SR14UnlockActivePOINodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14UnlockActivePOINodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
