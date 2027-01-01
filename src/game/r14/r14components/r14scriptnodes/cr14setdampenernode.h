#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14DampenerCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14SetDampenerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetDampenerNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int setlinear;
    unsigned int setangular;
    float linear;
    float angular;
    SR14SetDampenerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(setlinear);
        RAD_INSPECT(setangular);
        RAD_INSPECT(linear);
        RAD_INSPECT(angular);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetDampenerNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14SetDampenerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, setlinear) == 16, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::setlinear");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, setangular) == 20, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::setangular");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, linear) == 24, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::linear");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetDampenerNodeData, angular) == 28, "offsetof NRadEngine::NRadGame::SR14SetDampenerNodeData::angular");
namespace NRadEngine { namespace NRadGame {
class CR14SetDampenerNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14DampenerCS> hdampener;
    CR14SetDampenerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetDampenerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetDampenerNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetDampenerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetDampenerNode) == 56, "sizeof NRadEngine::NRadGame::CR14SetDampenerNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SetDampenerNode, hdampener) == 8, "offsetof NRadEngine::NRadGame::CR14SetDampenerNode::hdampener");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetDampenerNodeData::SR14SetDampenerNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), setlinear(0), setangular(0), linear(0.0f), angular(0.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
