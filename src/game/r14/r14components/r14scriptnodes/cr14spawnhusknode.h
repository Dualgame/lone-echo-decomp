#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14SpawnHuskNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SpawnHuskNodeData {
public:
    SR14SpawnHuskNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpawnHuskNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14SpawnHuskNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14SpawnHuskNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SpawnHuskNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SpawnHuskNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SpawnHuskNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SpawnHuskNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnHuskNode) == 8, "sizeof NRadEngine::NRadGame::CR14SpawnHuskNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SpawnHuskNodeData::SR14SpawnHuskNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SpawnHuskNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
