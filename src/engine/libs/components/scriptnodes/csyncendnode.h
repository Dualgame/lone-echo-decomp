#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSyncCS; }
namespace NRadEngine { struct SSyncEndNodeData; }
namespace NRadEngine {
struct SSyncEndNodeData {
public:
    ::NRadEngine::CSymbol64 groupname;
    ::NRadEngine::CSymbol64 self;
    ::NRadEngine::CSymbol64 target;
    SSyncEndNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(groupname);
        RAD_INSPECT(self);
        RAD_INSPECT(target);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSyncEndNodeData) == 24, "sizeof NRadEngine::SSyncEndNodeData");
static_assert(offsetof(::NRadEngine::SSyncEndNodeData, groupname) == 0, "offsetof NRadEngine::SSyncEndNodeData::groupname");
static_assert(offsetof(::NRadEngine::SSyncEndNodeData, self) == 8, "offsetof NRadEngine::SSyncEndNodeData::self");
static_assert(offsetof(::NRadEngine::SSyncEndNodeData, target) == 16, "offsetof NRadEngine::SSyncEndNodeData::target");
namespace NRadEngine {
class CSyncEndNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CSyncCS> sync;
    CSyncEndNode();
    void Enter(const ::NRadEngine::SSyncEndNodeData &);
    void Exit(const ::NRadEngine::SSyncEndNodeData &);
    unsigned int Update(const ::NRadEngine::SSyncEndNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSyncEndNode) == 56, "sizeof NRadEngine::CSyncEndNode");
static_assert(offsetof(::NRadEngine::CSyncEndNode, sync) == 8, "offsetof NRadEngine::CSyncEndNode::sync");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SSyncEndNodeData::SSyncEndNodeData() {
    groupname = RAD_SYM("Group");
    self = ::NRadEngine::kEmptySymbol;
    target = ::NRadEngine::kEmptySymbol;
}
