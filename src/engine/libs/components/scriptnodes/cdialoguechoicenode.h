#pragma once

#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SDialogueChoiceNodeData; }
namespace NRadEngine {
struct SDialogueChoiceNodeData {
    struct SDialogueChoice {
    public:
        const char * choice;
        unsigned int enabled;
        unsigned int pad_;
        SDialogueChoice();
    template <class T0> int Inspect(T0 &);
    };
public:
    ::NRadEngine::CSymbol64 scenename;
    float timer;
    float pad_;
    ::NRadEngine::CFixedTable<::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice,5> choices;
    SDialogueChoiceNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice) == 16, "sizeof ::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice, choice) == 0, "offsetof ::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice::choice");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice, enabled) == 8, "offsetof ::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice::enabled");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice, pad_) == 12, "offsetof ::NRadEngine::SDialogueChoiceNodeData::SDialogueChoice::pad_");
static_assert(sizeof(::NRadEngine::SDialogueChoiceNodeData) == 104, "sizeof NRadEngine::SDialogueChoiceNodeData");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData, scenename) == 0, "offsetof NRadEngine::SDialogueChoiceNodeData::scenename");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData, timer) == 8, "offsetof NRadEngine::SDialogueChoiceNodeData::timer");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData, pad_) == 12, "offsetof NRadEngine::SDialogueChoiceNodeData::pad_");
static_assert(offsetof(::NRadEngine::SDialogueChoiceNodeData, choices) == 16, "offsetof NRadEngine::SDialogueChoiceNodeData::choices");
namespace NRadEngine {
class CDialogueChoiceNode : public ::NRadEngine::CComponentScriptNode {
public:
    struct SChoice {
    public:
        ::NRadEngine::CFuture<unsigned __int64> id;
        unsigned __int64 index;
    };
public:
    ::NRadEngine::CFixedTable<::NRadEngine::CDialogueChoiceNode::SChoice,5> choiceids;
    ::NRadEngine::CDialogueSceneCS::MT * dcs;
    CDialogueChoiceNode();
    void Enter(const ::NRadEngine::SDialogueChoiceNodeData &);
    void Exit(const ::NRadEngine::SDialogueChoiceNodeData &);
    __int64 Update(const ::NRadEngine::SDialogueChoiceNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueChoiceNode::SChoice) == 56, "sizeof ::NRadEngine::CDialogueChoiceNode::SChoice");
static_assert(offsetof(::NRadEngine::CDialogueChoiceNode::SChoice, id) == 0, "offsetof ::NRadEngine::CDialogueChoiceNode::SChoice::id");
static_assert(offsetof(::NRadEngine::CDialogueChoiceNode::SChoice, index) == 48, "offsetof ::NRadEngine::CDialogueChoiceNode::SChoice::index");
static_assert(sizeof(::NRadEngine::CDialogueChoiceNode) == 304, "sizeof NRadEngine::CDialogueChoiceNode");
static_assert(offsetof(::NRadEngine::CDialogueChoiceNode, choiceids) == 8, "offsetof NRadEngine::CDialogueChoiceNode::choiceids");
static_assert(offsetof(::NRadEngine::CDialogueChoiceNode, dcs) == 296, "offsetof NRadEngine::CDialogueChoiceNode::dcs");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SDialogueChoiceNodeData::SDialogueChoice::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(choice);
    RAD_INSPECT(enabled);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SDialogueChoiceNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scenename);
    RAD_INSPECT(timer);
    RAD_INSPECT_TABLE(choices, "choices");
    return 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SDialogueChoiceNodeData::SDialogueChoice::SDialogueChoice() : choice(""), enabled(1), pad_(0) {}
inline NRadEngine::SDialogueChoiceNodeData::SDialogueChoiceNodeData() {
    scenename = kEmptySymbol;
    timer = -1.0f;
}
