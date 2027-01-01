#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14RecalibratePlayerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RecalibratePlayerNodeData {
public:
    SR14RecalibratePlayerNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14RecalibratePlayerNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14RecalibratePlayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RecalibratePlayerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RecalibratePlayerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RecalibratePlayerNode) == 8, "sizeof NRadEngine::NRadGame::CR14RecalibratePlayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RecalibratePlayerNodeData::SR14RecalibratePlayerNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RecalibratePlayerNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
