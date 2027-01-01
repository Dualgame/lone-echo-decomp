#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14EndOfDemoBeginNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EndOfDemoBeginNodeData {
public:
    SR14EndOfDemoBeginNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EndOfDemoBeginNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14EndOfDemoBeginNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14EndOfDemoBeginNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EndOfDemoBeginNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EndOfDemoBeginNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EndOfDemoBeginNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EndOfDemoBeginNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EndOfDemoBeginNode) == 8, "sizeof NRadEngine::NRadGame::CR14EndOfDemoBeginNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EndOfDemoBeginNodeData::SR14EndOfDemoBeginNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14EndOfDemoBeginNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
