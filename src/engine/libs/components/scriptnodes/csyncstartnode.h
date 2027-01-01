#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/components/scriptnodes/csyncnode.h"
namespace NRadEngine { struct SSyncNodeData; }
namespace NRadEngine {
struct SSyncStartNodeData : public ::NRadEngine::SSyncNodeData {
public:
    SSyncStartNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSyncStartNodeData) == 128, "sizeof NRadEngine::SSyncStartNodeData");
namespace NRadEngine {
class CSyncStartNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSyncStartNode();
    void Enter(const ::NRadEngine::SSyncNodeData &);
    void Exit(const ::NRadEngine::SSyncNodeData &);
    unsigned int Update(const ::NRadEngine::SSyncNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSyncStartNode) == 8, "sizeof NRadEngine::CSyncStartNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SSyncStartNodeData::SSyncStartNodeData() {}
}
namespace NRadEngine {
template <class I> int SSyncStartNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SSyncNodeData::Inspect(inspector));
    return 0;
}
}
