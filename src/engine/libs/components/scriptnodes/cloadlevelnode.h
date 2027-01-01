#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/game/clevelloadset.h"
#include <stddef.h>
namespace NRadEngine { struct SLoadLevelNodeData; }
namespace NRadEngine {
struct SLoadLevelNodeData {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::SLevelLoad,14> levels;
    unsigned int operation;
    unsigned int waitonload;
    unsigned int waitonactiveonly;
    ::NRadEngine::SPad<4> pad_;
    SLoadLevelNodeData() { operation = 0; waitonload = 1; waitonactiveonly = 0; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT_TABLE(levels, "levels");
        RAD_INSPECT(operation);
        RAD_INSPECT(waitonload);
        RAD_INSPECT(waitonactiveonly);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SLoadLevelNodeData) == 472, "sizeof NRadEngine::SLoadLevelNodeData");
static_assert(offsetof(::NRadEngine::SLoadLevelNodeData, levels) == 0, "offsetof NRadEngine::SLoadLevelNodeData::levels");
static_assert(offsetof(::NRadEngine::SLoadLevelNodeData, operation) == 456, "offsetof NRadEngine::SLoadLevelNodeData::operation");
static_assert(offsetof(::NRadEngine::SLoadLevelNodeData, waitonload) == 460, "offsetof NRadEngine::SLoadLevelNodeData::waitonload");
static_assert(offsetof(::NRadEngine::SLoadLevelNodeData, waitonactiveonly) == 464, "offsetof NRadEngine::SLoadLevelNodeData::waitonactiveonly");
static_assert(offsetof(::NRadEngine::SLoadLevelNodeData, pad_) == 468, "offsetof NRadEngine::SLoadLevelNodeData::pad_");
namespace NRadEngine {
class CLoadLevelNode : public ::NRadEngine::CComponentScriptNode {
public:
    const ::NRadEngine::SLoadLevelNodeData * nodedata;
    unsigned int beganlevelload;
    ::NRadEngine::SPad<4> pad_;
    CLoadLevelNode();
    void Enter(const ::NRadEngine::SLoadLevelNodeData &);
    void Exit(const ::NRadEngine::SLoadLevelNodeData &);
    unsigned int Update(const ::NRadEngine::SLoadLevelNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CLoadLevelNode) == 24, "sizeof NRadEngine::CLoadLevelNode");
static_assert(offsetof(::NRadEngine::CLoadLevelNode, nodedata) == 8, "offsetof NRadEngine::CLoadLevelNode::nodedata");
static_assert(offsetof(::NRadEngine::CLoadLevelNode, beganlevelload) == 16, "offsetof NRadEngine::CLoadLevelNode::beganlevelload");
static_assert(offsetof(::NRadEngine::CLoadLevelNode, pad_) == 20, "offsetof NRadEngine::CLoadLevelNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
