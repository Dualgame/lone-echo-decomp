#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ApplyVelocityTowardPlayerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ApplyVelocityTowardPlayerNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    float duration;
    ::NRadEngine::SPad<4> pad_;
    SR14ApplyVelocityTowardPlayerNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(duration);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData, duration) == 8, "offsetof NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData::duration");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ApplyVelocityTowardPlayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ApplyVelocityTowardPlayerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApplyVelocityTowardPlayerNode) == 8, "sizeof NRadEngine::NRadGame::CR14ApplyVelocityTowardPlayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ApplyVelocityTowardPlayerNodeData::SR14ApplyVelocityTowardPlayerNodeData() { actorname = ::NRadEngine::kEmptySymbol; duration = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
}}
