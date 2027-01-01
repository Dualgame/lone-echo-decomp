#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SUnitTestFinishNodeData; }
namespace NRadEngine {
struct SUnitTestFinishNodeData {
public:
    const char * testid;
    unsigned __int64 positiontype;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 transformcomp;
    ::NRadEngine::CSymbol64 transform;
    ::NRadEngine::CSymbol64 point;
    ::NRadEngine::C3Vector debugprintoffset;
    ::NRadEngine::SPad<4> pad2_;
    SUnitTestFinishNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(testid);
        RAD_INSPECT(positiontype);
        RAD_INSPECT(actor);
        RAD_INSPECT(transformcomp);
        RAD_INSPECT(transform);
        RAD_INSPECT(point);
        RAD_INSPECT_AS(debugprintoffset.x, "debugprintoffsetx");
        RAD_INSPECT_AS(debugprintoffset.y, "debugprintoffsety");
        RAD_INSPECT_AS(debugprintoffset.z, "debugprintoffsetz");
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SUnitTestFinishNodeData) == 64, "sizeof NRadEngine::SUnitTestFinishNodeData");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, testid) == 0, "offsetof NRadEngine::SUnitTestFinishNodeData::testid");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, positiontype) == 8, "offsetof NRadEngine::SUnitTestFinishNodeData::positiontype");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, actor) == 16, "offsetof NRadEngine::SUnitTestFinishNodeData::actor");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, transformcomp) == 24, "offsetof NRadEngine::SUnitTestFinishNodeData::transformcomp");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, transform) == 32, "offsetof NRadEngine::SUnitTestFinishNodeData::transform");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, point) == 40, "offsetof NRadEngine::SUnitTestFinishNodeData::point");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, debugprintoffset) == 48, "offsetof NRadEngine::SUnitTestFinishNodeData::debugprintoffset");
static_assert(offsetof(::NRadEngine::SUnitTestFinishNodeData, pad2_) == 60, "offsetof NRadEngine::SUnitTestFinishNodeData::pad2_");
namespace NRadEngine {
class CUnitTestFinishNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CFixedStringT<256> resultmessage;
    CUnitTestFinishNode();
    void Enter(const ::NRadEngine::SUnitTestFinishNodeData &);
    void Exit(const ::NRadEngine::SUnitTestFinishNodeData &);
    unsigned int Update(const ::NRadEngine::SUnitTestFinishNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CUnitTestFinishNode) == 264, "sizeof NRadEngine::CUnitTestFinishNode");
static_assert(offsetof(::NRadEngine::CUnitTestFinishNode, resultmessage) == 8, "offsetof NRadEngine::CUnitTestFinishNode::resultmessage");
namespace NRadEngine {
inline SUnitTestFinishNodeData::SUnitTestFinishNodeData() : testid(nullptr), positiontype(0), actor(kEmptySymbol), transformcomp(kEmptySymbol), transform(kEmptySymbol), point(kEmptySymbol) { debugprintoffset = C3Vector::zero; }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
