#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SpawnRadiationReadoutNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SpawnRadiationReadoutNodeData {
public:
    unsigned __int64 method;
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::CSymbol64 actornodeid;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::SPad<4> pad_;
    SR14SpawnRadiationReadoutNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(method);
        RAD_INSPECT(gamespace);
        RAD_INSPECT(actornodeid);
        if (int erval = ::NRadEngine::Inspect(inspector, position, RAD_INSPECT_NAME("position")))
            return erval;
        else if (erval)
            ::NRadEngine::ProxyHandleError(erval);
        if (int erval = ::NRadEngine::Inspect(inspector, pad_, RAD_INSPECT_NAME("pad_")))
            return erval;
        else if (erval)
            ::NRadEngine::ProxyHandleError(erval);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData, method) == 0, "offsetof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::method");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData, gamespace) == 8, "offsetof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData, actornodeid) == 16, "offsetof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::actornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData, position) == 24, "offsetof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::position");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SpawnRadiationReadoutNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SpawnRadiationReadoutNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnRadiationReadoutNode) == 8, "sizeof NRadEngine::NRadGame::CR14SpawnRadiationReadoutNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
inline NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData::SR14SpawnRadiationReadoutNodeData() : method(0xffffffffffffffffULL), gamespace(::NRadEngine::kEmptySymbol), actornodeid(::NRadEngine::kEmptySymbol), position(::NRadEngine::C3Vector::zero) {}
