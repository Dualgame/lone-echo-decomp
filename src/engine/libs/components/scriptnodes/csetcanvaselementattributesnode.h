#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetCanvasElementAttributesNodeData; }
namespace NRadEngine {
struct SSetCanvasElementAttributesNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 elementname;
    unsigned int useposition;
    ::NRadEngine::C2Vector newposition;
    unsigned int usesize;
    ::NRadEngine::C2Vector newsize;
    unsigned int usepivot;
    ::NRadEngine::C2Vector newpivot;
    unsigned int useanchor;
    ::NRadEngine::C4Vector newanchor;
    SSetCanvasElementAttributesNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(elementname);
        RAD_INSPECT(useposition);
        RAD_INSPECT(newposition);
        RAD_INSPECT(usesize);
        RAD_INSPECT(newsize);
        RAD_INSPECT(usepivot);
        RAD_INSPECT(newpivot);
        RAD_INSPECT(useanchor);
        RAD_INSPECT(newanchor);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetCanvasElementAttributesNodeData) == 80, "sizeof NRadEngine::SSetCanvasElementAttributesNodeData");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, actorname) == 0, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, componentname) == 8, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, elementname) == 16, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::elementname");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, useposition) == 24, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::useposition");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, newposition) == 28, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::newposition");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, usesize) == 36, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::usesize");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, newsize) == 40, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::newsize");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, usepivot) == 48, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::usepivot");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, newpivot) == 52, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::newpivot");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, useanchor) == 60, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::useanchor");
static_assert(offsetof(::NRadEngine::SSetCanvasElementAttributesNodeData, newanchor) == 64, "offsetof NRadEngine::SSetCanvasElementAttributesNodeData::newanchor");
namespace NRadEngine {
class CSetCanvasElementAttributesNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetCanvasElementAttributesNode();
    void Enter(const ::NRadEngine::SSetCanvasElementAttributesNodeData &);
    void Exit(const ::NRadEngine::SSetCanvasElementAttributesNodeData &);
    __int64 Update(const ::NRadEngine::SSetCanvasElementAttributesNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetCanvasElementAttributesNode) == 8, "sizeof NRadEngine::CSetCanvasElementAttributesNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SSetCanvasElementAttributesNodeData::SSetCanvasElementAttributesNodeData() {
    actorname = kEmptySymbol;
    componentname = kEmptySymbol;
    elementname = kEmptySymbol;
    useposition = 0;
    newposition = C2Vector(0.0f, 0.0f);
    usesize = 0;
    newsize = C2Vector(0.0f, 0.0f);
    usepivot = 0;
    newpivot = C2Vector(0.0f, 0.0f);
    useanchor = 0;
    newanchor = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
}
