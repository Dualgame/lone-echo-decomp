#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableDepthOfFieldNodeData; }
namespace NRadEngine {
struct SEnableDepthOfFieldNodeData {
public:
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SEnableDepthOfFieldNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SEnableDepthOfFieldNodeData) == 8, "sizeof NRadEngine::SEnableDepthOfFieldNodeData");
static_assert(offsetof(::NRadEngine::SEnableDepthOfFieldNodeData, enable) == 0, "offsetof NRadEngine::SEnableDepthOfFieldNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableDepthOfFieldNodeData, pad_) == 4, "offsetof NRadEngine::SEnableDepthOfFieldNodeData::pad_");
namespace NRadEngine {
class CEnableDepthOfFieldNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableDepthOfFieldNode();
    void Enter(const ::NRadEngine::SEnableDepthOfFieldNodeData &);
    void Exit(const ::NRadEngine::SEnableDepthOfFieldNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableDepthOfFieldNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableDepthOfFieldNode) == 8, "sizeof NRadEngine::CEnableDepthOfFieldNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SEnableDepthOfFieldNodeData::SEnableDepthOfFieldNodeData() : enable(1) {}
}
namespace NRadEngine {
template <class I> int SEnableDepthOfFieldNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(enable);
    RAD_INSPECT(pad_);
    return 0;
}
}
