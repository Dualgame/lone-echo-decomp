#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetCanvasUINodeData; }
namespace NRadEngine {
struct SSetCanvasUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 componentname = ::NRadEngine::kEmptySymbol;
    unsigned int setscale = 0;
    float scalemin = 1.0f;
    float scalemax = 1.0f;
    unsigned int setpixels = 0;
    float pixels = 1.5e+02f;
    ::NRadEngine::SPad<4> pad_;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(setscale);
        RAD_INSPECT(scalemin);
        RAD_INSPECT(scalemax);
        RAD_INSPECT(setpixels);
        RAD_INSPECT(pixels);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetCanvasUINodeData) == 40, "sizeof NRadEngine::SSetCanvasUINodeData");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, actorname) == 0, "offsetof NRadEngine::SSetCanvasUINodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, componentname) == 8, "offsetof NRadEngine::SSetCanvasUINodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, setscale) == 16, "offsetof NRadEngine::SSetCanvasUINodeData::setscale");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, scalemin) == 20, "offsetof NRadEngine::SSetCanvasUINodeData::scalemin");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, scalemax) == 24, "offsetof NRadEngine::SSetCanvasUINodeData::scalemax");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, setpixels) == 28, "offsetof NRadEngine::SSetCanvasUINodeData::setpixels");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, pixels) == 32, "offsetof NRadEngine::SSetCanvasUINodeData::pixels");
static_assert(offsetof(::NRadEngine::SSetCanvasUINodeData, pad_) == 36, "offsetof NRadEngine::SSetCanvasUINodeData::pad_");
namespace NRadEngine {
class CSetCanvasUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetCanvasUINode();
    void Enter(const ::NRadEngine::SSetCanvasUINodeData &);
    void Exit(const ::NRadEngine::SSetCanvasUINodeData &);
    __int64 Update(const ::NRadEngine::SSetCanvasUINodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetCanvasUINode) == 8, "sizeof NRadEngine::CSetCanvasUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
