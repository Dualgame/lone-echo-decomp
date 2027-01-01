#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14RemoveAllRadiationReadoutsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RemoveAllRadiationReadoutsNodeData {
public:
    SR14RemoveAllRadiationReadoutsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14RemoveAllRadiationReadoutsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RemoveAllRadiationReadoutsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RemoveAllRadiationReadoutsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemoveAllRadiationReadoutsNode) == 8, "sizeof NRadEngine::NRadGame::CR14RemoveAllRadiationReadoutsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RemoveAllRadiationReadoutsNodeData::SR14RemoveAllRadiationReadoutsNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RemoveAllRadiationReadoutsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
