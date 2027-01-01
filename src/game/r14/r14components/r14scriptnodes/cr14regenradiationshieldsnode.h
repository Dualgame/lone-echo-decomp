#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RegenRadiationShieldsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RegenRadiationShieldsNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float regenrate;
    ::NRadEngine::SPad<4> pad_;
    SR14RegenRadiationShieldsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(regenrate);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData, regenrate) == 16, "offsetof NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData::regenrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14RegenRadiationShieldsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RegenRadiationShieldsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RegenRadiationShieldsNode) == 8, "sizeof NRadEngine::NRadGame::CR14RegenRadiationShieldsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RegenRadiationShieldsNodeData::SR14RegenRadiationShieldsNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14RegenRadiationShieldsNode::CR14RegenRadiationShieldsNode() {}
