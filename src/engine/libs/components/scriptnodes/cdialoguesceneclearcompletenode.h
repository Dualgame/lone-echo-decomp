#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSceneClearCompleteNodeData; }
namespace NRadEngine {
struct SDialogueSceneClearCompleteNodeData {
public:
    ::NRadEngine::CSymbol64 scenename;
    SDialogueSceneClearCompleteNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneClearCompleteNodeData) == 8, "sizeof NRadEngine::SDialogueSceneClearCompleteNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSceneClearCompleteNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueSceneClearCompleteNodeData::scenename");
namespace NRadEngine {
class CDialogueSceneClearCompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDialogueSceneClearCompleteNode();
    void Enter(const ::NRadEngine::SDialogueSceneClearCompleteNodeData &);
    void Exit(const ::NRadEngine::SDialogueSceneClearCompleteNodeData &);
    unsigned int Update(const ::NRadEngine::SDialogueSceneClearCompleteNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneClearCompleteNode) == 8, "sizeof NRadEngine::CDialogueSceneClearCompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueSceneClearCompleteNodeData::SDialogueSceneClearCompleteNodeData() { scenename = ::NRadEngine::kEmptySymbol; }
}
namespace NRadEngine {
template <class I> int SDialogueSceneClearCompleteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    return 0;
}
}
