#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableIntegrationNodeData; }
namespace NRadEngine {
struct SEnableIntegrationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableIntegrationNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SEnableIntegrationNodeData) == 16, "sizeof NRadEngine::SEnableIntegrationNodeData");
static_assert(offsetof(::NRadEngine::SEnableIntegrationNodeData, actor) == 0, "offsetof NRadEngine::SEnableIntegrationNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableIntegrationNodeData, enable) == 8, "offsetof NRadEngine::SEnableIntegrationNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableIntegrationNodeData, pad_) == 12, "offsetof NRadEngine::SEnableIntegrationNodeData::pad_");
namespace NRadEngine {
class CEnableIntegrationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableIntegrationNode();
    void Enter(const ::NRadEngine::SEnableIntegrationNodeData &);
    void Exit(const ::NRadEngine::SEnableIntegrationNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableIntegrationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableIntegrationNode) == 8, "sizeof NRadEngine::CEnableIntegrationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SEnableIntegrationNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(enable);
    return 0;
}
}
namespace NRadEngine {
inline SEnableIntegrationNodeData::SEnableIntegrationNodeData() { actor = ::NRadEngine::kEmptySymbol; enable = 0; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CEnableIntegrationNode::CEnableIntegrationNode() : ::NRadEngine::CComponentScriptNode() {}
