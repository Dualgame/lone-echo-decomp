#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14LockActivePOINodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LockActivePOINodeData {
public:
    SR14LockActivePOINodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LockActivePOINodeData) == 1, "sizeof NRadEngine::NRadGame::SR14LockActivePOINodeData");
namespace NRadEngine { namespace NRadGame {
class CR14LockActivePOINode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14LockActivePOINode();
    void Enter(const ::NRadEngine::NRadGame::SR14LockActivePOINodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LockActivePOINodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LockActivePOINodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LockActivePOINode) == 8, "sizeof NRadEngine::NRadGame::CR14LockActivePOINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14LockActivePOINodeData::SR14LockActivePOINodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14LockActivePOINodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
