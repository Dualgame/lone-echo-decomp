#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableMultipleActorsNodeData; }
namespace NRadEngine {
struct SEnableMultipleActorsNodeData {
public:
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,10> actors;
    SEnableMultipleActorsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        RAD_INSPECT_TABLE(actors, "actors");
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableMultipleActorsNodeData) == 96, "sizeof NRadEngine::SEnableMultipleActorsNodeData");
static_assert(offsetof(::NRadEngine::SEnableMultipleActorsNodeData, enable) == 0, "offsetof NRadEngine::SEnableMultipleActorsNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableMultipleActorsNodeData, pad_) == 4, "offsetof NRadEngine::SEnableMultipleActorsNodeData::pad_");
static_assert(offsetof(::NRadEngine::SEnableMultipleActorsNodeData, actors) == 8, "offsetof NRadEngine::SEnableMultipleActorsNodeData::actors");
namespace NRadEngine {
class CEnableMultipleActorsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableMultipleActorsNode();
    void Enter(const ::NRadEngine::SEnableMultipleActorsNodeData &);
    void Exit(const ::NRadEngine::SEnableMultipleActorsNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableMultipleActorsNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableMultipleActorsNode) == 8, "sizeof NRadEngine::CEnableMultipleActorsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

inline NRadEngine::SEnableMultipleActorsNodeData::SEnableMultipleActorsNodeData() { enable = 0; }
