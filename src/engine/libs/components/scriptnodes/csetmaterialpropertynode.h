#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetMaterialPropertyNodeData; }
namespace NRadEngine {
struct SSetMaterialPropertyNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 materialname;
    ::NRadEngine::CSymbol64 propertyname;
    unsigned int type;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::C4Vector val;
    SSetMaterialPropertyNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(materialname);
        RAD_INSPECT(propertyname);
        RAD_INSPECT(type);
        RAD_INSPECT(val);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetMaterialPropertyNodeData) == 56, "sizeof NRadEngine::SSetMaterialPropertyNodeData");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, actor) == 0, "offsetof NRadEngine::SSetMaterialPropertyNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, model) == 8, "offsetof NRadEngine::SSetMaterialPropertyNodeData::model");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, materialname) == 16, "offsetof NRadEngine::SSetMaterialPropertyNodeData::materialname");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, propertyname) == 24, "offsetof NRadEngine::SSetMaterialPropertyNodeData::propertyname");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, type) == 32, "offsetof NRadEngine::SSetMaterialPropertyNodeData::type");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, pad_) == 36, "offsetof NRadEngine::SSetMaterialPropertyNodeData::pad_");
static_assert(offsetof(::NRadEngine::SSetMaterialPropertyNodeData, val) == 40, "offsetof NRadEngine::SSetMaterialPropertyNodeData::val");
namespace NRadEngine {
class CSetMaterialPropertyNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetMaterialPropertyNode();
    void Enter(const ::NRadEngine::SSetMaterialPropertyNodeData &);
    void Exit(const ::NRadEngine::SSetMaterialPropertyNodeData &);
    unsigned int Update(const ::NRadEngine::SSetMaterialPropertyNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetMaterialPropertyNode) == 8, "sizeof NRadEngine::CSetMaterialPropertyNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c4vector.h"
inline NRadEngine::SSetMaterialPropertyNodeData::SSetMaterialPropertyNodeData() {
    actor = model = materialname = propertyname = ::NRadEngine::kEmptySymbol;
    val = ::NRadEngine::C4Vector(0.0f);
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetMaterialPropertyNode::CSetMaterialPropertyNode() : ::NRadEngine::CComponentScriptNode() {}
