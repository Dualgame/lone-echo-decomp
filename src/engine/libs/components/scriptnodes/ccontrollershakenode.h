#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/input/data/scontrollershakedata.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { struct SControllerShakeNodeData; }
namespace NRadEngine {
struct SControllerShakeNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::SControllerShakeData shakedata;
    SControllerShakeNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(shakedata);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SControllerShakeNodeData) == 72, "sizeof NRadEngine::SControllerShakeNodeData");
static_assert(offsetof(::NRadEngine::SControllerShakeNodeData, actorname) == 0, "offsetof NRadEngine::SControllerShakeNodeData::actorname");
static_assert(offsetof(::NRadEngine::SControllerShakeNodeData, componentname) == 8, "offsetof NRadEngine::SControllerShakeNodeData::componentname");
static_assert(offsetof(::NRadEngine::SControllerShakeNodeData, shakedata) == 16, "offsetof NRadEngine::SControllerShakeNodeData::shakedata");
namespace NRadEngine {
class CControllerShakeNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> input;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    CControllerShakeNode();
    void Enter(const ::NRadEngine::SControllerShakeNodeData &);
    void Exit(const ::NRadEngine::SControllerShakeNodeData &);
    unsigned int Update(const ::NRadEngine::SControllerShakeNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CControllerShakeNode) == 104, "sizeof NRadEngine::CControllerShakeNode");
static_assert(offsetof(::NRadEngine::CControllerShakeNode, input) == 8, "offsetof NRadEngine::CControllerShakeNode::input");
static_assert(offsetof(::NRadEngine::CControllerShakeNode, shakeid) == 56, "offsetof NRadEngine::CControllerShakeNode::shakeid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SControllerShakeNodeData::SControllerShakeNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; }
}

inline NRadEngine::CControllerShakeNode::CControllerShakeNode() {}
