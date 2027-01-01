#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ResetGameNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ResetGameNodeData {
public:
    unsigned int uselastcheckpoint;
    SR14ResetGameNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ResetGameNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14ResetGameNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ResetGameNodeData, uselastcheckpoint) == 0, "offsetof NRadEngine::NRadGame::SR14ResetGameNodeData::uselastcheckpoint");
namespace NRadEngine { namespace NRadGame {
class CR14ResetGameNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ResetGameNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ResetGameNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ResetGameNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ResetGameNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResetGameNode) == 8, "sizeof NRadEngine::NRadGame::CR14ResetGameNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ResetGameNodeData::SR14ResetGameNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ResetGameNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(uselastcheckpoint);
    return 0;
}
}}
