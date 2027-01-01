#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SStopScriptNodeData; }
namespace NRadEngine {
struct SStopScriptNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 script;
    SStopScriptNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SStopScriptNodeData) == 16, "sizeof NRadEngine::SStopScriptNodeData");
static_assert(offsetof(::NRadEngine::SStopScriptNodeData, actor) == 0, "offsetof NRadEngine::SStopScriptNodeData::actor");
static_assert(offsetof(::NRadEngine::SStopScriptNodeData, script) == 8, "offsetof NRadEngine::SStopScriptNodeData::script");
namespace NRadEngine {
class CStopScriptNode : public ::NRadEngine::CComponentScriptNode {
public:
    CStopScriptNode();
    void Enter(const ::NRadEngine::SStopScriptNodeData &);
    void Exit(const ::NRadEngine::SStopScriptNodeData &);
    unsigned int Update(const ::NRadEngine::SStopScriptNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CStopScriptNode) == 8, "sizeof NRadEngine::CStopScriptNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SStopScriptNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(script);
    return 0;
}
}
namespace NRadEngine {
inline SStopScriptNodeData::SStopScriptNodeData() { actor = ::NRadEngine::kEmptySymbol; script = ::NRadEngine::kEmptySymbol; }
}
