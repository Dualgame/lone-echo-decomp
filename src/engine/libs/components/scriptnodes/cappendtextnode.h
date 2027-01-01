#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SAppendTextNodeData; }
namespace NRadEngine {
struct SAppendTextNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 uiitemname;
    ::NRadEngine::CFixedStringT<64> text;
    SAppendTextNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SAppendTextNodeData) == 88, "sizeof NRadEngine::SAppendTextNodeData");
static_assert(offsetof(::NRadEngine::SAppendTextNodeData, actorname) == 0, "offsetof NRadEngine::SAppendTextNodeData::actorname");
static_assert(offsetof(::NRadEngine::SAppendTextNodeData, componentname) == 8, "offsetof NRadEngine::SAppendTextNodeData::componentname");
static_assert(offsetof(::NRadEngine::SAppendTextNodeData, uiitemname) == 16, "offsetof NRadEngine::SAppendTextNodeData::uiitemname");
static_assert(offsetof(::NRadEngine::SAppendTextNodeData, text) == 24, "offsetof NRadEngine::SAppendTextNodeData::text");
namespace NRadEngine {
class CAppendTextNode : public ::NRadEngine::CComponentScriptNode {
public:
    CAppendTextNode();
    void Enter(const ::NRadEngine::SAppendTextNodeData &);
    void Exit(const ::NRadEngine::SAppendTextNodeData &);
    __int64 Update(const ::NRadEngine::SAppendTextNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CAppendTextNode) == 8, "sizeof NRadEngine::CAppendTextNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAppendTextNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    RAD_INSPECT(componentname);
    RAD_INSPECT(uiitemname);
    RAD_INSPECT(text);
    return 0;
}
}

inline NRadEngine::SAppendTextNodeData::SAppendTextNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; uiitemname = ::NRadEngine::kEmptySymbol; }
