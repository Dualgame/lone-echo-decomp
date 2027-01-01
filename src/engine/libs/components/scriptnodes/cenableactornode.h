#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableActorNodeData; }
namespace NRadEngine {
struct SEnableActorNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableActorNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(enable);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableActorNodeData) == 16, "sizeof NRadEngine::SEnableActorNodeData");
static_assert(offsetof(::NRadEngine::SEnableActorNodeData, actor) == 0, "offsetof NRadEngine::SEnableActorNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableActorNodeData, enable) == 8, "offsetof NRadEngine::SEnableActorNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableActorNodeData, pad_) == 12, "offsetof NRadEngine::SEnableActorNodeData::pad_");
namespace NRadEngine {
class CEnableActorNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableActorNode();
    void Enter(const ::NRadEngine::SEnableActorNodeData &);
    void Exit(const ::NRadEngine::SEnableActorNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableActorNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableActorNode) == 8, "sizeof NRadEngine::CEnableActorNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SEnableActorNodeData::SEnableActorNodeData() { actor = ::NRadEngine::kEmptySymbol; enable = 0; }
}
