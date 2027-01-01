#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SUnitTestCheckNodeData; }
namespace NRadEngine {
struct SUnitTestCheckNodeData {
public:
    const char * testid;
    unsigned int testresult;
    ::NRadEngine::SPad<4> pad_;
    SUnitTestCheckNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(testid);
        RAD_INSPECT(testresult);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SUnitTestCheckNodeData) == 16, "sizeof NRadEngine::SUnitTestCheckNodeData");
static_assert(offsetof(::NRadEngine::SUnitTestCheckNodeData, testid) == 0, "offsetof NRadEngine::SUnitTestCheckNodeData::testid");
static_assert(offsetof(::NRadEngine::SUnitTestCheckNodeData, testresult) == 8, "offsetof NRadEngine::SUnitTestCheckNodeData::testresult");
static_assert(offsetof(::NRadEngine::SUnitTestCheckNodeData, pad_) == 12, "offsetof NRadEngine::SUnitTestCheckNodeData::pad_");
namespace NRadEngine {
class CUnitTestCheckNode : public ::NRadEngine::CComponentScriptNode {
public:
    CUnitTestCheckNode();
    void Enter(const ::NRadEngine::SUnitTestCheckNodeData &);
    void Exit(const ::NRadEngine::SUnitTestCheckNodeData &);
    unsigned int Update(const ::NRadEngine::SUnitTestCheckNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CUnitTestCheckNode) == 8, "sizeof NRadEngine::CUnitTestCheckNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SUnitTestCheckNodeData::SUnitTestCheckNodeData() : testid(nullptr), testresult(0) {}
}
