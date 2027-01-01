#pragma once

#include "engine/libs/animation/data/sanimspecdata.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { struct SPlayAnimationNodeData; }
namespace NRadEngine {
struct SPlayAnimationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::SAnimSpecData animspec;
    ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,4> excludedjoints;
    SPlayAnimationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(animspec);
        RAD_INSPECT_TABLE(excludedjoints, "excludedjoints");
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SPlayAnimationNodeData) == 144, "sizeof NRadEngine::SPlayAnimationNodeData");
static_assert(offsetof(::NRadEngine::SPlayAnimationNodeData, actor) == 0, "offsetof NRadEngine::SPlayAnimationNodeData::actor");
static_assert(offsetof(::NRadEngine::SPlayAnimationNodeData, component) == 8, "offsetof NRadEngine::SPlayAnimationNodeData::component");
static_assert(offsetof(::NRadEngine::SPlayAnimationNodeData, animspec) == 16, "offsetof NRadEngine::SPlayAnimationNodeData::animspec");
static_assert(offsetof(::NRadEngine::SPlayAnimationNodeData, excludedjoints) == 104, "offsetof NRadEngine::SPlayAnimationNodeData::excludedjoints");
namespace NRadEngine {
class CPlayAnimationNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CAnimTreeTarget animtree;
    ::NRadEngine::CDeferredMethodMarker marker;
    ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> hanim;
    CPlayAnimationNode();
    void Enter(const ::NRadEngine::SPlayAnimationNodeData &);
    void Exit(const ::NRadEngine::SPlayAnimationNodeData &);
    unsigned int Update(const ::NRadEngine::SPlayAnimationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPlayAnimationNode) == 88, "sizeof NRadEngine::CPlayAnimationNode");
static_assert(offsetof(::NRadEngine::CPlayAnimationNode, animtree) == 8, "offsetof NRadEngine::CPlayAnimationNode::animtree");
static_assert(offsetof(::NRadEngine::CPlayAnimationNode, marker) == 24, "offsetof NRadEngine::CPlayAnimationNode::marker");
static_assert(offsetof(::NRadEngine::CPlayAnimationNode, hanim) == 40, "offsetof NRadEngine::CPlayAnimationNode::hanim");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SPlayAnimationNodeData::SPlayAnimationNodeData() {}
}
