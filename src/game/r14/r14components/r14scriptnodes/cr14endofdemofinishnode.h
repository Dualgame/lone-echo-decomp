#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14EndOfDemoFinishNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EndOfDemoFinishNodeData {
public:
    SR14EndOfDemoFinishNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EndOfDemoFinishNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14EndOfDemoFinishNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14EndOfDemoFinishNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EndOfDemoFinishNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EndOfDemoFinishNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EndOfDemoFinishNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EndOfDemoFinishNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EndOfDemoFinishNode) == 8, "sizeof NRadEngine::NRadGame::CR14EndOfDemoFinishNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EndOfDemoFinishNodeData::SR14EndOfDemoFinishNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14EndOfDemoFinishNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
