#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetFullScreenExposureNodeData; }
namespace NRadEngine {
struct SSetFullScreenExposureNodeData {
public:
    float exposure;
    unsigned int restore;
    SSetFullScreenExposureNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(exposure);
        RAD_INSPECT(restore);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetFullScreenExposureNodeData) == 8, "sizeof NRadEngine::SSetFullScreenExposureNodeData");
static_assert(offsetof(::NRadEngine::SSetFullScreenExposureNodeData, exposure) == 0, "offsetof NRadEngine::SSetFullScreenExposureNodeData::exposure");
static_assert(offsetof(::NRadEngine::SSetFullScreenExposureNodeData, restore) == 4, "offsetof NRadEngine::SSetFullScreenExposureNodeData::restore");
namespace NRadEngine {
class CSetFullScreenExposureNode : public ::NRadEngine::CComponentScriptNode {
public:
    float prevexposure;
    ::NRadEngine::SPad<4> pad_;
    CSetFullScreenExposureNode();
    void Enter(const ::NRadEngine::SSetFullScreenExposureNodeData &);
    void Exit(const ::NRadEngine::SSetFullScreenExposureNodeData &);
    unsigned int Update(const ::NRadEngine::SSetFullScreenExposureNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetFullScreenExposureNode) == 16, "sizeof NRadEngine::CSetFullScreenExposureNode");
static_assert(offsetof(::NRadEngine::CSetFullScreenExposureNode, prevexposure) == 8, "offsetof NRadEngine::CSetFullScreenExposureNode::prevexposure");
static_assert(offsetof(::NRadEngine::CSetFullScreenExposureNode, pad_) == 12, "offsetof NRadEngine::CSetFullScreenExposureNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetFullScreenExposureNodeData::SSetFullScreenExposureNodeData() {}
}
