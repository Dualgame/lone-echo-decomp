#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { struct SLockIKNodeData; }
namespace NRadEngine {
struct SLockIKJointData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 evaluatorname;
    float posweight;
    float oriweight;
    SLockIKJointData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SLockIKJointData) == 24, "sizeof NRadEngine::SLockIKJointData");
static_assert(offsetof(::NRadEngine::SLockIKJointData, name) == 0, "offsetof NRadEngine::SLockIKJointData::name");
static_assert(offsetof(::NRadEngine::SLockIKJointData, evaluatorname) == 8, "offsetof NRadEngine::SLockIKJointData::evaluatorname");
static_assert(offsetof(::NRadEngine::SLockIKJointData, posweight) == 16, "offsetof NRadEngine::SLockIKJointData::posweight");
static_assert(offsetof(::NRadEngine::SLockIKJointData, oriweight) == 20, "offsetof NRadEngine::SLockIKJointData::oriweight");
namespace NRadEngine {
struct SLockIKNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float blendintime;
    float blendouttime;
    ::NRadEngine::CFixedTable<::NRadEngine::SLockIKJointData,8> jointentries;
    SLockIKNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; blendintime = 0.0f; blendouttime = 0.0f; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(blendintime);
        RAD_INSPECT(blendouttime);
        RAD_INSPECT_TABLE(jointentries, "jointentries");
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SLockIKNodeData) == 224, "sizeof NRadEngine::SLockIKNodeData");
static_assert(offsetof(::NRadEngine::SLockIKNodeData, actorname) == 0, "offsetof NRadEngine::SLockIKNodeData::actorname");
static_assert(offsetof(::NRadEngine::SLockIKNodeData, componentname) == 8, "offsetof NRadEngine::SLockIKNodeData::componentname");
static_assert(offsetof(::NRadEngine::SLockIKNodeData, blendintime) == 16, "offsetof NRadEngine::SLockIKNodeData::blendintime");
static_assert(offsetof(::NRadEngine::SLockIKNodeData, blendouttime) == 20, "offsetof NRadEngine::SLockIKNodeData::blendouttime");
static_assert(offsetof(::NRadEngine::SLockIKNodeData, jointentries) == 24, "offsetof NRadEngine::SLockIKNodeData::jointentries");
namespace NRadEngine {
class CLockIKNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CIKCS> ik;
    CLockIKNode();
    void Enter(const ::NRadEngine::SLockIKNodeData &);
    void Exit(const ::NRadEngine::SLockIKNodeData &);
    unsigned int Update(const ::NRadEngine::SLockIKNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CLockIKNode) == 56, "sizeof NRadEngine::CLockIKNode");
static_assert(offsetof(::NRadEngine::CLockIKNode, ik) == 8, "offsetof NRadEngine::CLockIKNode::ik");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SLockIKJointData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(evaluatorname);
    RAD_INSPECT(posweight);
    RAD_INSPECT(oriweight);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
inline SLockIKJointData::SLockIKJointData() { name = ::NRadEngine::kEmptySymbol; evaluatorname = ::NRadEngine::kEmptySymbol; posweight = 0.0f; oriweight = 0.0f; }
}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
inline CLockIKNode::CLockIKNode() {}
}
