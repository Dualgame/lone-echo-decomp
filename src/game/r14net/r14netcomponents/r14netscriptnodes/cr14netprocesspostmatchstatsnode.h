#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetProcessPostMatchStatsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetProcessPostMatchStatsNodeData {
public:
    SR14NetProcessPostMatchStatsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14NetProcessPostMatchStatsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetProcessPostMatchStatsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetProcessPostMatchStatsNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetProcessPostMatchStatsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetProcessPostMatchStatsNodeData::SR14NetProcessPostMatchStatsNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetProcessPostMatchStatsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetProcessPostMatchStatsNode::CR14NetProcessPostMatchStatsNode() {}
