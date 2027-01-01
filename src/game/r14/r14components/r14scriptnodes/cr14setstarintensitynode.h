#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetStarIntensityNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetStarIntensityNodeData {
public:
    float intensity;
    SR14SetStarIntensityNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetStarIntensityNodeData) == 4, "sizeof NRadEngine::NRadGame::SR14SetStarIntensityNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetStarIntensityNodeData, intensity) == 0, "offsetof NRadEngine::NRadGame::SR14SetStarIntensityNodeData::intensity");
namespace NRadEngine { namespace NRadGame {
class CR14SetStarIntensityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetStarIntensityNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetStarIntensityNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetStarIntensityNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetStarIntensityNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetStarIntensityNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetStarIntensityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetStarIntensityNodeData::SR14SetStarIntensityNodeData() : intensity(1.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetStarIntensityNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intensity);
    return 0;
}
}}
