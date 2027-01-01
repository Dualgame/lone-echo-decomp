#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14LeaveMPGameNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LeaveMPGameNodeData {
public:
    SR14LeaveMPGameNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LeaveMPGameNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14LeaveMPGameNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14LeaveMPGameNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14LeaveMPGameNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LeaveMPGameNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LeaveMPGameNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LeaveMPGameNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LeaveMPGameNode) == 8, "sizeof NRadEngine::NRadGame::CR14LeaveMPGameNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14LeaveMPGameNodeData::SR14LeaveMPGameNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14LeaveMPGameNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
