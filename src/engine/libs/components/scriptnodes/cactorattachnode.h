#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { struct SActorAttachNodeData; }
namespace NRadEngine {
enum EAttachType : int { eTransform = 0, eJoint = 1, eRefPoint = 2 };
}
namespace NRadEngine {
struct SActorAttachNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 targetactorname;
    ::NRadEngine::CSymbol64 targetcomponentname;
    unsigned __int64 attachtype;
    ::NRadEngine::C3Vector offset;
    unsigned int enable;
    SActorAttachNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(targetactorname);
        RAD_INSPECT(targetcomponentname);
        RAD_INSPECT(attachtype);
        RAD_INSPECT(offset);
        RAD_INSPECT(enable);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SActorAttachNodeData) == 56, "sizeof NRadEngine::SActorAttachNodeData");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, actorname) == 0, "offsetof NRadEngine::SActorAttachNodeData::actorname");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, componentname) == 8, "offsetof NRadEngine::SActorAttachNodeData::componentname");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, targetactorname) == 16, "offsetof NRadEngine::SActorAttachNodeData::targetactorname");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, targetcomponentname) == 24, "offsetof NRadEngine::SActorAttachNodeData::targetcomponentname");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, attachtype) == 32, "offsetof NRadEngine::SActorAttachNodeData::attachtype");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, offset) == 40, "offsetof NRadEngine::SActorAttachNodeData::offset");
static_assert(offsetof(::NRadEngine::SActorAttachNodeData, enable) == 52, "offsetof NRadEngine::SActorAttachNodeData::enable");
namespace NRadEngine {
class CActorAttachNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> xformhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> targetxformhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> modelhandle;
    CActorAttachNode();
    void Enter(const ::NRadEngine::SActorAttachNodeData &);
    void Exit(const ::NRadEngine::SActorAttachNodeData &);
    __int64 Update(const ::NRadEngine::SActorAttachNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CActorAttachNode) == 152, "sizeof NRadEngine::CActorAttachNode");
static_assert(offsetof(::NRadEngine::CActorAttachNode, xformhandle) == 8, "offsetof NRadEngine::CActorAttachNode::xformhandle");
static_assert(offsetof(::NRadEngine::CActorAttachNode, targetxformhandle) == 56, "offsetof NRadEngine::CActorAttachNode::targetxformhandle");
static_assert(offsetof(::NRadEngine::CActorAttachNode, modelhandle) == 104, "offsetof NRadEngine::CActorAttachNode::modelhandle");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SActorAttachNodeData::SActorAttachNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; targetactorname = ::NRadEngine::kEmptySymbol; targetcomponentname = ::NRadEngine::kEmptySymbol; enable = 1; attachtype = 0; }
}
