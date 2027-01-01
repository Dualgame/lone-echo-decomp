#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSceneFinishNodeData; }
namespace NRadEngine {
struct SDialogueSceneFinishNodeData {
public:
    ::NRadEngine::CSymbol64 scenename;
    SDialogueSceneFinishNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneFinishNodeData) == 8, "sizeof NRadEngine::SDialogueSceneFinishNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSceneFinishNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueSceneFinishNodeData::scenename");
namespace NRadEngine {
class CDialogueSceneFinishNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CDialogueSceneFinishNode();
    void Enter(const ::NRadEngine::SDialogueSceneFinishNodeData &);
    void Exit(const ::NRadEngine::SDialogueSceneFinishNodeData &);
    __int64 Update(const ::NRadEngine::SDialogueSceneFinishNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneFinishNode) == 24, "sizeof NRadEngine::CDialogueSceneFinishNode");
static_assert(offsetof(::NRadEngine::CDialogueSceneFinishNode, marker) == 8, "offsetof NRadEngine::CDialogueSceneFinishNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueSceneFinishNodeData::SDialogueSceneFinishNodeData() { scenename = ::NRadEngine::kEmptySymbol; }
}
namespace NRadEngine {
template <class I> int SDialogueSceneFinishNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
