#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct STransformSetParentNodeData; }
namespace NRadEngine {
struct STransformSetParentNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 targetactorname;
    ::NRadEngine::CSymbol64 transformcomponentname;
    ::NRadEngine::CSymbol64 jointcomponentname;
    ::NRadEngine::CSymbol64 jointname;
    ::NRadEngine::CSymbol64 refpointcomponentname;
    ::NRadEngine::CSymbol64 refpointname;
    int parenttype;
    int transformoffsettype;
    int jointoffsettype;
    int refpointoffsettype;
    unsigned int ignorephysics;
    ::NRadEngine::SPad<4> pad_;
    STransformSetParentNodeData()
    {
        actorname = RAD_SYM("self");
        componentname = RAD_SYM("ncaTransform");
        targetactorname = kEmptySymbol;
        transformcomponentname = RAD_SYM("ncaTransform");
        jointcomponentname = RAD_SYM("ncaModel");
        jointname = kEmptySymbol;
        refpointcomponentname = RAD_SYM("ncaModel");
        refpointname = kEmptySymbol;
        parenttype = 0;
        transformoffsettype = 0;
        jointoffsettype = 0;
        refpointoffsettype = 0;
        ignorephysics = 1;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(targetactorname);
        RAD_INSPECT(transformcomponentname);
        RAD_INSPECT(jointcomponentname);
        RAD_INSPECT(jointname);
        RAD_INSPECT(refpointcomponentname);
        RAD_INSPECT(refpointname);
        RAD_INSPECT(parenttype);
        RAD_INSPECT(transformoffsettype);
        RAD_INSPECT(jointoffsettype);
        RAD_INSPECT(refpointoffsettype);
        RAD_INSPECT(ignorephysics);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STransformSetParentNodeData) == 88, "sizeof NRadEngine::STransformSetParentNodeData");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, actorname) == 0, "offsetof NRadEngine::STransformSetParentNodeData::actorname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, componentname) == 8, "offsetof NRadEngine::STransformSetParentNodeData::componentname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, targetactorname) == 16, "offsetof NRadEngine::STransformSetParentNodeData::targetactorname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, transformcomponentname) == 24, "offsetof NRadEngine::STransformSetParentNodeData::transformcomponentname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, jointcomponentname) == 32, "offsetof NRadEngine::STransformSetParentNodeData::jointcomponentname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, jointname) == 40, "offsetof NRadEngine::STransformSetParentNodeData::jointname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, refpointcomponentname) == 48, "offsetof NRadEngine::STransformSetParentNodeData::refpointcomponentname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, refpointname) == 56, "offsetof NRadEngine::STransformSetParentNodeData::refpointname");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, parenttype) == 64, "offsetof NRadEngine::STransformSetParentNodeData::parenttype");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, transformoffsettype) == 68, "offsetof NRadEngine::STransformSetParentNodeData::transformoffsettype");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, jointoffsettype) == 72, "offsetof NRadEngine::STransformSetParentNodeData::jointoffsettype");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, refpointoffsettype) == 76, "offsetof NRadEngine::STransformSetParentNodeData::refpointoffsettype");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, ignorephysics) == 80, "offsetof NRadEngine::STransformSetParentNodeData::ignorephysics");
static_assert(offsetof(::NRadEngine::STransformSetParentNodeData, pad_) == 84, "offsetof NRadEngine::STransformSetParentNodeData::pad_");
namespace NRadEngine {
class CTransformSetParentNode : public ::NRadEngine::CComponentScriptNode {
public:
    CTransformSetParentNode();
    void Enter(const ::NRadEngine::STransformSetParentNodeData &);
    void Exit(const ::NRadEngine::STransformSetParentNodeData &);
    unsigned int Update(const ::NRadEngine::STransformSetParentNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTransformSetParentNode) == 8, "sizeof NRadEngine::CTransformSetParentNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
