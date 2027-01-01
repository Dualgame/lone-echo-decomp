#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { struct SAdvancedLockIKNodeData; }
namespace NRadEngine {
struct SAdvancedLockIKJointData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 evaluatorname;
    float posweight;
    float oriweight;
    SAdvancedLockIKJointData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(evaluatorname);
        RAD_INSPECT(posweight);
        RAD_INSPECT(oriweight);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SAdvancedLockIKJointData) == 24, "sizeof NRadEngine::SAdvancedLockIKJointData");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKJointData, name) == 0, "offsetof NRadEngine::SAdvancedLockIKJointData::name");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKJointData, evaluatorname) == 8, "offsetof NRadEngine::SAdvancedLockIKJointData::evaluatorname");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKJointData, posweight) == 16, "offsetof NRadEngine::SAdvancedLockIKJointData::posweight");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKJointData, oriweight) == 20, "offsetof NRadEngine::SAdvancedLockIKJointData::oriweight");
namespace NRadEngine {
struct SAdvancedLockIKNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int enable;
    float blendtime;
    ::NRadEngine::CFixedTable<::NRadEngine::SAdvancedLockIKJointData,8> jointentries;
    SAdvancedLockIKNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; enable = 1; blendtime = 0.0f; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(enable);
        RAD_INSPECT(blendtime);
        RAD_INSPECT_TABLE(jointentries, "jointentries");
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SAdvancedLockIKNodeData) == 224, "sizeof NRadEngine::SAdvancedLockIKNodeData");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKNodeData, actorname) == 0, "offsetof NRadEngine::SAdvancedLockIKNodeData::actorname");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKNodeData, componentname) == 8, "offsetof NRadEngine::SAdvancedLockIKNodeData::componentname");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKNodeData, enable) == 16, "offsetof NRadEngine::SAdvancedLockIKNodeData::enable");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKNodeData, blendtime) == 20, "offsetof NRadEngine::SAdvancedLockIKNodeData::blendtime");
static_assert(offsetof(::NRadEngine::SAdvancedLockIKNodeData, jointentries) == 24, "offsetof NRadEngine::SAdvancedLockIKNodeData::jointentries");
namespace NRadEngine {
class CAdvancedLockIKNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CIKCS> ik;
    CAdvancedLockIKNode();
    void Enter(const ::NRadEngine::SAdvancedLockIKNodeData &);
    void Exit(const ::NRadEngine::SAdvancedLockIKNodeData &);
    __int64 Update(const ::NRadEngine::SAdvancedLockIKNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CAdvancedLockIKNode) == 56, "sizeof NRadEngine::CAdvancedLockIKNode");
static_assert(offsetof(::NRadEngine::CAdvancedLockIKNode, ik) == 8, "offsetof NRadEngine::CAdvancedLockIKNode::ik");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
}
namespace NRadEngine {
inline SAdvancedLockIKJointData::SAdvancedLockIKJointData() { name = ::NRadEngine::kEmptySymbol; evaluatorname = ::NRadEngine::kEmptySymbol; posweight = 0.0f; oriweight = 0.0f; }
}

#include "engine/libs/essentials/csymbol64.h"
