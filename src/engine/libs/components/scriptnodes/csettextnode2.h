#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetText2NodeData; }
namespace NRadEngine {
struct SSetText2NodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 uiitemname;
    ::NRadEngine::CFixedStringT<64> text;
    SSetText2NodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSetText2NodeData) == 88, "sizeof NRadEngine::SSetText2NodeData");
static_assert(offsetof(::NRadEngine::SSetText2NodeData, actorname) == 0, "offsetof NRadEngine::SSetText2NodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetText2NodeData, componentname) == 8, "offsetof NRadEngine::SSetText2NodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetText2NodeData, uiitemname) == 16, "offsetof NRadEngine::SSetText2NodeData::uiitemname");
static_assert(offsetof(::NRadEngine::SSetText2NodeData, text) == 24, "offsetof NRadEngine::SSetText2NodeData::text");
namespace NRadEngine {
class CSetText2Node : public ::NRadEngine::CComponentScriptNode {
public:
    CSetText2Node();
    void Enter(const ::NRadEngine::SSetText2NodeData &);
    void Exit(const ::NRadEngine::SSetText2NodeData &);
    unsigned int Update(const ::NRadEngine::SSetText2NodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetText2Node) == 8, "sizeof NRadEngine::CSetText2Node");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSetText2NodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(uiitemname);
    RAD_INSPECT(text);
    return 0;
}
}

inline NRadEngine::SSetText2NodeData::SSetText2NodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), uiitemname(::NRadEngine::kEmptySymbol) {}
