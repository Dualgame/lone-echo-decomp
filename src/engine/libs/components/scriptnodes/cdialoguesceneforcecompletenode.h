#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSceneForceCompleteNodeData; }
namespace NRadEngine {
struct SDialogueSceneForceCompleteNodeData {
public:
    ::NRadEngine::CSymbol64 scenename;
    SDialogueSceneForceCompleteNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneForceCompleteNodeData) == 8, "sizeof NRadEngine::SDialogueSceneForceCompleteNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSceneForceCompleteNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueSceneForceCompleteNodeData::scenename");
namespace NRadEngine {
class CDialogueSceneForceCompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDialogueSceneForceCompleteNode();
    void Enter(const ::NRadEngine::SDialogueSceneForceCompleteNodeData &);
    void Exit(const ::NRadEngine::SDialogueSceneForceCompleteNodeData &);
    unsigned int Update(const ::NRadEngine::SDialogueSceneForceCompleteNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneForceCompleteNode) == 8, "sizeof NRadEngine::CDialogueSceneForceCompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueSceneForceCompleteNodeData::SDialogueSceneForceCompleteNodeData() { scenename = ::NRadEngine::kEmptySymbol; }
}
namespace NRadEngine {
template <class I> int SDialogueSceneForceCompleteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
