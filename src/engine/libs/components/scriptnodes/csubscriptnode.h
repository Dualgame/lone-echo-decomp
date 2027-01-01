#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SSubScriptNodeData; }
namespace NRadEngine {
struct SSubScriptNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    unsigned int condition;
    ::NRadEngine::SPad<4> pad_;
    SSubScriptNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(condition);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSubScriptNodeData) == 16, "sizeof NRadEngine::SSubScriptNodeData");
static_assert(offsetof(::NRadEngine::SSubScriptNodeData, actorname) == 0, "offsetof NRadEngine::SSubScriptNodeData::actorname");
static_assert(offsetof(::NRadEngine::SSubScriptNodeData, condition) == 8, "offsetof NRadEngine::SSubScriptNodeData::condition");
static_assert(offsetof(::NRadEngine::SSubScriptNodeData, pad_) == 12, "offsetof NRadEngine::SSubScriptNodeData::pad_");
namespace NRadEngine {
class CSubScriptNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CDeferredMethodMarker marker;
    CSubScriptNode();
    void Enter(const ::NRadEngine::SSubScriptNodeData &);
    void Exit(const ::NRadEngine::SSubScriptNodeData &);
    unsigned int Update(const ::NRadEngine::SSubScriptNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSubScriptNode) == 32, "sizeof NRadEngine::CSubScriptNode");
static_assert(offsetof(::NRadEngine::CSubScriptNode, component) == 8, "offsetof NRadEngine::CSubScriptNode::component");
static_assert(offsetof(::NRadEngine::CSubScriptNode, marker) == 16, "offsetof NRadEngine::CSubScriptNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSubScriptNodeData::SSubScriptNodeData() { actorname = ::NRadEngine::kEmptySymbol; condition = 1; }
}
