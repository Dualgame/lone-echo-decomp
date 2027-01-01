#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableLevelSceneSetNodeData; }
namespace NRadEngine {
struct SEnableLevelSceneSetNodeData {
public:
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CSymbol64 name;
    unsigned int behavior = 0xffffffff;
    unsigned int enable = 0;
    unsigned int exclusive = 0;
    unsigned int viewportmask = 0xffffffff;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(name);
        RAD_INSPECT(behavior);
        RAD_INSPECT(enable);
        RAD_INSPECT(exclusive);
        RAD_INSPECT(viewportmask);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableLevelSceneSetNodeData) == 32, "sizeof NRadEngine::SEnableLevelSceneSetNodeData");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, level) == 0, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::level");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, name) == 8, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::name");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, behavior) == 16, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::behavior");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, enable) == 20, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, exclusive) == 24, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::exclusive");
static_assert(offsetof(::NRadEngine::SEnableLevelSceneSetNodeData, viewportmask) == 28, "offsetof NRadEngine::SEnableLevelSceneSetNodeData::viewportmask");
namespace NRadEngine {
class CEnableLevelSceneSetNode : public ::NRadEngine::CComponentScriptNode {
public:
    int setidx = -1;
    unsigned int lockowner = 0;
    unsigned int isgroup = 0;
    unsigned int prevactivemask = 0;
    unsigned int viewportmask = 0xffffffff;
    ::NRadEngine::SPad<4> _pad0;
protected:
    void PerformSetOperation(::NRadEngine::CncaGameSpace::MT *, unsigned int, unsigned int, unsigned int);
public:
    void Enter(const ::NRadEngine::SEnableLevelSceneSetNodeData &);
    void Exit(const ::NRadEngine::SEnableLevelSceneSetNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableLevelSceneSetNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableLevelSceneSetNode) == 32, "sizeof NRadEngine::CEnableLevelSceneSetNode");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, setidx) == 8, "offsetof NRadEngine::CEnableLevelSceneSetNode::setidx");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, lockowner) == 12, "offsetof NRadEngine::CEnableLevelSceneSetNode::lockowner");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, isgroup) == 16, "offsetof NRadEngine::CEnableLevelSceneSetNode::isgroup");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, prevactivemask) == 20, "offsetof NRadEngine::CEnableLevelSceneSetNode::prevactivemask");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, viewportmask) == 24, "offsetof NRadEngine::CEnableLevelSceneSetNode::viewportmask");
static_assert(offsetof(::NRadEngine::CEnableLevelSceneSetNode, _pad0) == 28, "offsetof NRadEngine::CEnableLevelSceneSetNode::_pad0");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
