#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetAnimBlenderValueNodeData; }
namespace NRadEngine {
struct SSetAnimBlenderValueNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 blendername;
    float blendervalue;
    ::NRadEngine::SPad<4> pad_;
    SSetAnimBlenderValueNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(blendername);
        RAD_INSPECT(blendervalue);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetAnimBlenderValueNodeData) == 32, "sizeof NRadEngine::SSetAnimBlenderValueNodeData");
static_assert(offsetof(::NRadEngine::SSetAnimBlenderValueNodeData, actorname) == 0, "offsetof NRadEngine::SSetAnimBlenderValueNodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetAnimBlenderValueNodeData, componentname) == 8, "offsetof NRadEngine::SSetAnimBlenderValueNodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetAnimBlenderValueNodeData, blendername) == 16, "offsetof NRadEngine::SSetAnimBlenderValueNodeData::blendername");
static_assert(offsetof(::NRadEngine::SSetAnimBlenderValueNodeData, blendervalue) == 24, "offsetof NRadEngine::SSetAnimBlenderValueNodeData::blendervalue");
static_assert(offsetof(::NRadEngine::SSetAnimBlenderValueNodeData, pad_) == 28, "offsetof NRadEngine::SSetAnimBlenderValueNodeData::pad_");
namespace NRadEngine {
class CSetAnimBlenderValueNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetAnimBlenderValueNode();
    void Enter(const ::NRadEngine::SSetAnimBlenderValueNodeData &);
    void Exit(const ::NRadEngine::SSetAnimBlenderValueNodeData &);
    unsigned int Update(const ::NRadEngine::SSetAnimBlenderValueNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetAnimBlenderValueNode) == 8, "sizeof NRadEngine::CSetAnimBlenderValueNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetAnimBlenderValueNodeData::SSetAnimBlenderValueNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; blendername = ::NRadEngine::kEmptySymbol; }
}
