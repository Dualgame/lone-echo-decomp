#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SUnitTestStartNodeData; }
namespace NRadEngine {
struct SUnitTestStartNodeData {
public:
    const char * testid;
    SUnitTestStartNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SUnitTestStartNodeData) == 8, "sizeof NRadEngine::SUnitTestStartNodeData");
static_assert(offsetof(::NRadEngine::SUnitTestStartNodeData, testid) == 0, "offsetof NRadEngine::SUnitTestStartNodeData::testid");
namespace NRadEngine {
class CUnitTestStartNode : public ::NRadEngine::CComponentScriptNode {
public:
    CUnitTestStartNode();
    void Enter(const ::NRadEngine::SUnitTestStartNodeData &);
    void Exit(const ::NRadEngine::SUnitTestStartNodeData &);
    unsigned int Update(const ::NRadEngine::SUnitTestStartNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CUnitTestStartNode) == 8, "sizeof NRadEngine::CUnitTestStartNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SUnitTestStartNodeData::SUnitTestStartNodeData() : testid(nullptr) {}
}
namespace NRadEngine {
template <class I> int SUnitTestStartNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(testid);
    return 0;
}
}
