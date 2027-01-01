#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14DisplayRecalibrationScreenNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14DisplayRecalibrationScreenNodeData {
public:
    SR14DisplayRecalibrationScreenNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DisplayRecalibrationScreenNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14DisplayRecalibrationScreenNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14DisplayRecalibrationScreenNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14DisplayRecalibrationScreenNode();
    void Enter(const ::NRadEngine::NRadGame::SR14DisplayRecalibrationScreenNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14DisplayRecalibrationScreenNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14DisplayRecalibrationScreenNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DisplayRecalibrationScreenNode) == 8, "sizeof NRadEngine::NRadGame::CR14DisplayRecalibrationScreenNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14DisplayRecalibrationScreenNodeData::SR14DisplayRecalibrationScreenNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14DisplayRecalibrationScreenNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
