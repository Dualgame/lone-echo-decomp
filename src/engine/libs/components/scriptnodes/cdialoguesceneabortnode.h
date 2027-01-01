#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSceneAbortNodeData; }
namespace NRadEngine {
struct SDialogueSceneAbortNodeData {
public:
    ::NRadEngine::CSymbol64 scenename;
    SDialogueSceneAbortNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneAbortNodeData) == 8, "sizeof NRadEngine::SDialogueSceneAbortNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSceneAbortNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueSceneAbortNodeData::scenename");
namespace NRadEngine {
class CDialogueSceneAbortNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CDialogueSceneAbortNode();
    void Enter(const ::NRadEngine::SDialogueSceneAbortNodeData &);
    void Exit(const ::NRadEngine::SDialogueSceneAbortNodeData &);
    __int64 Update(const ::NRadEngine::SDialogueSceneAbortNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneAbortNode) == 24, "sizeof NRadEngine::CDialogueSceneAbortNode");
static_assert(offsetof(::NRadEngine::CDialogueSceneAbortNode, marker) == 8, "offsetof NRadEngine::CDialogueSceneAbortNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueSceneAbortNodeData::SDialogueSceneAbortNodeData() { scenename = ::NRadEngine::kEmptySymbol; }
}
namespace NRadEngine {
template <class I> int SDialogueSceneAbortNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
