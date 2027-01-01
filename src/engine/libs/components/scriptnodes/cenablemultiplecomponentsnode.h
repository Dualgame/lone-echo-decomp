#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableMultipleComponentsNodeData; }
namespace NRadEngine {
struct SEnableMultipleComponentsNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,15> components;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableMultipleComponentsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(type);
        RAD_INSPECT_TABLE(components, "components");
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableMultipleComponentsNodeData) == 152, "sizeof NRadEngine::SEnableMultipleComponentsNodeData");
static_assert(offsetof(::NRadEngine::SEnableMultipleComponentsNodeData, actor) == 0, "offsetof NRadEngine::SEnableMultipleComponentsNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableMultipleComponentsNodeData, type) == 8, "offsetof NRadEngine::SEnableMultipleComponentsNodeData::type");
static_assert(offsetof(::NRadEngine::SEnableMultipleComponentsNodeData, components) == 16, "offsetof NRadEngine::SEnableMultipleComponentsNodeData::components");
static_assert(offsetof(::NRadEngine::SEnableMultipleComponentsNodeData, enable) == 144, "offsetof NRadEngine::SEnableMultipleComponentsNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableMultipleComponentsNodeData, pad_) == 148, "offsetof NRadEngine::SEnableMultipleComponentsNodeData::pad_");
namespace NRadEngine {
class CEnableMultipleComponentsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableMultipleComponentsNode();
    void Enter(const ::NRadEngine::SEnableMultipleComponentsNodeData &);
    void Exit(const ::NRadEngine::SEnableMultipleComponentsNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableMultipleComponentsNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableMultipleComponentsNode) == 8, "sizeof NRadEngine::CEnableMultipleComponentsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SEnableMultipleComponentsNodeData::SEnableMultipleComponentsNodeData() { actor = ::NRadEngine::kEmptySymbol; type = ::NRadEngine::kEmptySymbol; enable = 0; }
}
