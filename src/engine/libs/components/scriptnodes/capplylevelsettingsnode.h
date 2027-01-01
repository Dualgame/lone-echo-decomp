#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SApplyLevelSettingsNodeData; }
namespace NRadEngine {
struct SApplyLevelSettingsNodeData {
public:
    ::NRadEngine::CSymbol64 levelname;
    float blendtime;
    unsigned int restoremostrecentlevelsettings;
    unsigned int keepoutline;
    ::NRadEngine::SPad<4> pad_;
    SApplyLevelSettingsNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(levelname);
        RAD_INSPECT(blendtime);
        RAD_INSPECT(restoremostrecentlevelsettings);
        RAD_INSPECT(keepoutline);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SApplyLevelSettingsNodeData) == 24, "sizeof NRadEngine::SApplyLevelSettingsNodeData");
static_assert(offsetof(::NRadEngine::SApplyLevelSettingsNodeData, levelname) == 0, "offsetof NRadEngine::SApplyLevelSettingsNodeData::levelname");
static_assert(offsetof(::NRadEngine::SApplyLevelSettingsNodeData, blendtime) == 8, "offsetof NRadEngine::SApplyLevelSettingsNodeData::blendtime");
static_assert(offsetof(::NRadEngine::SApplyLevelSettingsNodeData, restoremostrecentlevelsettings) == 12, "offsetof NRadEngine::SApplyLevelSettingsNodeData::restoremostrecentlevelsettings");
static_assert(offsetof(::NRadEngine::SApplyLevelSettingsNodeData, keepoutline) == 16, "offsetof NRadEngine::SApplyLevelSettingsNodeData::keepoutline");
static_assert(offsetof(::NRadEngine::SApplyLevelSettingsNodeData, pad_) == 20, "offsetof NRadEngine::SApplyLevelSettingsNodeData::pad_");
namespace NRadEngine {
class CApplyLevelSettingsNode : public ::NRadEngine::CComponentScriptNode {
public:
    const ::NRadEngine::SApplyLevelSettingsNodeData * nodedata;
    unsigned int runupdate;
    float currenttime;
    unsigned int keepoutline;
    ::NRadEngine::SPad<4> pad_;
    __int64 lockid;
    ::NRadEngine::CSymbol64 gamespacename;
    CApplyLevelSettingsNode();
    void Enter(const ::NRadEngine::SApplyLevelSettingsNodeData &);
    void Exit(const ::NRadEngine::SApplyLevelSettingsNodeData &);
    unsigned int Update(const ::NRadEngine::SApplyLevelSettingsNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CApplyLevelSettingsNode) == 48, "sizeof NRadEngine::CApplyLevelSettingsNode");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, nodedata) == 8, "offsetof NRadEngine::CApplyLevelSettingsNode::nodedata");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, runupdate) == 16, "offsetof NRadEngine::CApplyLevelSettingsNode::runupdate");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, currenttime) == 20, "offsetof NRadEngine::CApplyLevelSettingsNode::currenttime");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, keepoutline) == 24, "offsetof NRadEngine::CApplyLevelSettingsNode::keepoutline");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, pad_) == 28, "offsetof NRadEngine::CApplyLevelSettingsNode::pad_");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, lockid) == 32, "offsetof NRadEngine::CApplyLevelSettingsNode::lockid");
static_assert(offsetof(::NRadEngine::CApplyLevelSettingsNode, gamespacename) == 40, "offsetof NRadEngine::CApplyLevelSettingsNode::gamespacename");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SApplyLevelSettingsNodeData::SApplyLevelSettingsNodeData() { levelname = ::NRadEngine::kEmptySymbol; blendtime = 0.0f; restoremostrecentlevelsettings = 0; }
}
