#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SRunScriptNodeData; }
namespace NRadEngine {
struct SRunScriptNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 script;
    SRunScriptNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(script);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SRunScriptNodeData) == 16, "sizeof NRadEngine::SRunScriptNodeData");
static_assert(offsetof(::NRadEngine::SRunScriptNodeData, actor) == 0, "offsetof NRadEngine::SRunScriptNodeData::actor");
static_assert(offsetof(::NRadEngine::SRunScriptNodeData, script) == 8, "offsetof NRadEngine::SRunScriptNodeData::script");
namespace NRadEngine {
class CRunScriptNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRunScriptNode();
    void Enter(const ::NRadEngine::SRunScriptNodeData &);
    void Exit(const ::NRadEngine::SRunScriptNodeData &);
    unsigned int Update(const ::NRadEngine::SRunScriptNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CRunScriptNode) == 8, "sizeof NRadEngine::CRunScriptNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SRunScriptNodeData::SRunScriptNodeData() { actor = ::NRadEngine::kEmptySymbol; script = ::NRadEngine::kEmptySymbol; }
}
