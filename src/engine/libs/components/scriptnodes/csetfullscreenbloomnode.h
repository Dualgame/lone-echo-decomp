#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetFullScreenBloomNodeData; }
namespace NRadEngine {
struct SSetFullScreenBloomNodeData {
public:
    float bloom;
    unsigned int restore;
    SSetFullScreenBloomNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(bloom);
        RAD_INSPECT(restore);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetFullScreenBloomNodeData) == 8, "sizeof NRadEngine::SSetFullScreenBloomNodeData");
static_assert(offsetof(::NRadEngine::SSetFullScreenBloomNodeData, bloom) == 0, "offsetof NRadEngine::SSetFullScreenBloomNodeData::bloom");
static_assert(offsetof(::NRadEngine::SSetFullScreenBloomNodeData, restore) == 4, "offsetof NRadEngine::SSetFullScreenBloomNodeData::restore");
namespace NRadEngine {
class CSetFullScreenBloomNode : public ::NRadEngine::CComponentScriptNode {
public:
    float prevbloom;
    ::NRadEngine::SPad<4> pad_;
    CSetFullScreenBloomNode();
    void Enter(const ::NRadEngine::SSetFullScreenBloomNodeData &);
    void Exit(const ::NRadEngine::SSetFullScreenBloomNodeData &);
    unsigned int Update(const ::NRadEngine::SSetFullScreenBloomNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetFullScreenBloomNode) == 16, "sizeof NRadEngine::CSetFullScreenBloomNode");
static_assert(offsetof(::NRadEngine::CSetFullScreenBloomNode, prevbloom) == 8, "offsetof NRadEngine::CSetFullScreenBloomNode::prevbloom");
static_assert(offsetof(::NRadEngine::CSetFullScreenBloomNode, pad_) == 12, "offsetof NRadEngine::CSetFullScreenBloomNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetFullScreenBloomNodeData::SSetFullScreenBloomNodeData() {}
}
