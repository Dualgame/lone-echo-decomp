#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueSelectChoiceNodeData; }
namespace NRadEngine {
struct SDialogueSelectChoiceNodeData {
public:
    ::NRadEngine::CSymbol64 choice;
    SDialogueSelectChoiceNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueSelectChoiceNodeData) == 8, "sizeof NRadEngine::SDialogueSelectChoiceNodeData");
static_assert(offsetof(::NRadEngine::SDialogueSelectChoiceNodeData, choice) == 0, "offsetof NRadEngine::SDialogueSelectChoiceNodeData::choice");
namespace NRadEngine {
class CDialogueSelectChoiceNode : public ::NRadEngine::CComponentScriptNode {
public:
    CDialogueSelectChoiceNode();
    void Enter(const ::NRadEngine::SDialogueSelectChoiceNodeData &);
    void Exit(const ::NRadEngine::SDialogueSelectChoiceNodeData &);
    __int64 Update(const ::NRadEngine::SDialogueSelectChoiceNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSelectChoiceNode) == 8, "sizeof NRadEngine::CDialogueSelectChoiceNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueSelectChoiceNodeData::SDialogueSelectChoiceNodeData() {}
}
namespace NRadEngine {
template <class I> int SDialogueSelectChoiceNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(choice);
    return 0;
}
}
