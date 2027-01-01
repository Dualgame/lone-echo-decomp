#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { struct SEnableModelSceneSetNodeData; }
namespace NRadEngine {
struct SEnableModelSceneSetNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 name;
    unsigned int behavior = 0xffffffff;
    unsigned int enable = 0;
    unsigned int exclusive = 0;
    unsigned int viewportmask = 0xffffffff;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(name);
        RAD_INSPECT(behavior);
        RAD_INSPECT(enable);
        RAD_INSPECT(exclusive);
        RAD_INSPECT(viewportmask);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableModelSceneSetNodeData) == 40, "sizeof NRadEngine::SEnableModelSceneSetNodeData");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, actor) == 0, "offsetof NRadEngine::SEnableModelSceneSetNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, model) == 8, "offsetof NRadEngine::SEnableModelSceneSetNodeData::model");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, name) == 16, "offsetof NRadEngine::SEnableModelSceneSetNodeData::name");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, behavior) == 24, "offsetof NRadEngine::SEnableModelSceneSetNodeData::behavior");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, enable) == 28, "offsetof NRadEngine::SEnableModelSceneSetNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, exclusive) == 32, "offsetof NRadEngine::SEnableModelSceneSetNodeData::exclusive");
static_assert(offsetof(::NRadEngine::SEnableModelSceneSetNodeData, viewportmask) == 36, "offsetof NRadEngine::SEnableModelSceneSetNodeData::viewportmask");
namespace NRadEngine {
class CEnableModelSceneSetNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> hmodel;
    int setidx = -1;
    unsigned int lockowner = 0;
    unsigned int isgroup = 0;
    unsigned int prevactivemask = 0;
    unsigned int viewportmask = 0xffffffff;
    ::NRadEngine::SPad<4> _pad0;
protected:
    void PerformSetOperation(unsigned int, unsigned int, unsigned int);
public:
    void Enter(const ::NRadEngine::SEnableModelSceneSetNodeData &);
    void Exit(const ::NRadEngine::SEnableModelSceneSetNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableModelSceneSetNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableModelSceneSetNode) == 80, "sizeof NRadEngine::CEnableModelSceneSetNode");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, hmodel) == 8, "offsetof NRadEngine::CEnableModelSceneSetNode::hmodel");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, setidx) == 56, "offsetof NRadEngine::CEnableModelSceneSetNode::setidx");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, lockowner) == 60, "offsetof NRadEngine::CEnableModelSceneSetNode::lockowner");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, isgroup) == 64, "offsetof NRadEngine::CEnableModelSceneSetNode::isgroup");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, prevactivemask) == 68, "offsetof NRadEngine::CEnableModelSceneSetNode::prevactivemask");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, viewportmask) == 72, "offsetof NRadEngine::CEnableModelSceneSetNode::viewportmask");
static_assert(offsetof(::NRadEngine::CEnableModelSceneSetNode, _pad0) == 76, "offsetof NRadEngine::CEnableModelSceneSetNode::_pad0");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
