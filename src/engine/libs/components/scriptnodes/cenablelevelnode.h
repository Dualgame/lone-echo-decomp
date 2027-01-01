#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableLevelNodeData; }
namespace NRadEngine {
struct SEnableLevelNodeData {
public:
    ::NRadEngine::CSymbol64 levelname;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableLevelNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(levelname);
        RAD_INSPECT(enable);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableLevelNodeData) == 16, "sizeof NRadEngine::SEnableLevelNodeData");
static_assert(offsetof(::NRadEngine::SEnableLevelNodeData, levelname) == 0, "offsetof NRadEngine::SEnableLevelNodeData::levelname");
static_assert(offsetof(::NRadEngine::SEnableLevelNodeData, enable) == 8, "offsetof NRadEngine::SEnableLevelNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableLevelNodeData, pad_) == 12, "offsetof NRadEngine::SEnableLevelNodeData::pad_");
namespace NRadEngine {
class CEnableLevelNode : public ::NRadEngine::CComponentScriptNode {
public:
    const ::NRadEngine::SEnableLevelNodeData * nodedata;
    unsigned int setlevelenabled;
    ::NRadEngine::SPad<4> pad_;
    CEnableLevelNode();
    void Enter(const ::NRadEngine::SEnableLevelNodeData &);
    void Exit(const ::NRadEngine::SEnableLevelNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableLevelNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CEnableLevelNode) == 24, "sizeof NRadEngine::CEnableLevelNode");
static_assert(offsetof(::NRadEngine::CEnableLevelNode, nodedata) == 8, "offsetof NRadEngine::CEnableLevelNode::nodedata");
static_assert(offsetof(::NRadEngine::CEnableLevelNode, setlevelenabled) == 16, "offsetof NRadEngine::CEnableLevelNode::setlevelenabled");
static_assert(offsetof(::NRadEngine::CEnableLevelNode, pad_) == 20, "offsetof NRadEngine::CEnableLevelNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SEnableLevelNodeData::SEnableLevelNodeData() { levelname = ::NRadEngine::kEmptySymbol; enable = 1; }
}
