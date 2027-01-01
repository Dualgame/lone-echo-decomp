#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct STeleportNodeData; }
namespace NRadEngine {
struct STeleportNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    unsigned int mode;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 targetgamespace;
    ::NRadEngine::CSymbol64 targetlocator;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targettransform;
    ::NRadEngine::C3Vector targetpos;
    ::NRadEngine::C3Vector targetori;
    STeleportNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(mode);
        RAD_INSPECT(targetgamespace);
        RAD_INSPECT(targetlocator);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targettransform);
        RAD_INSPECT(targetpos);
        RAD_INSPECT(targetori);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STeleportNodeData) == 72, "sizeof NRadEngine::STeleportNodeData");
static_assert(offsetof(::NRadEngine::STeleportNodeData, actor) == 0, "offsetof NRadEngine::STeleportNodeData::actor");
static_assert(offsetof(::NRadEngine::STeleportNodeData, mode) == 8, "offsetof NRadEngine::STeleportNodeData::mode");
static_assert(offsetof(::NRadEngine::STeleportNodeData, pad_) == 12, "offsetof NRadEngine::STeleportNodeData::pad_");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targetgamespace) == 16, "offsetof NRadEngine::STeleportNodeData::targetgamespace");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targetlocator) == 24, "offsetof NRadEngine::STeleportNodeData::targetlocator");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targetactor) == 32, "offsetof NRadEngine::STeleportNodeData::targetactor");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targettransform) == 40, "offsetof NRadEngine::STeleportNodeData::targettransform");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targetpos) == 48, "offsetof NRadEngine::STeleportNodeData::targetpos");
static_assert(offsetof(::NRadEngine::STeleportNodeData, targetori) == 60, "offsetof NRadEngine::STeleportNodeData::targetori");
namespace NRadEngine {
class CTeleportNode : public ::NRadEngine::CComponentScriptNode {
public:
    CTeleportNode();
    void Enter(const ::NRadEngine::STeleportNodeData &);
    void Exit(const ::NRadEngine::STeleportNodeData &);
    unsigned int Update(const ::NRadEngine::STeleportNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTeleportNode) == 8, "sizeof NRadEngine::CTeleportNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline STeleportNodeData::STeleportNodeData() : mode(0), targetgamespace(::NRadEngine::kEmptySymbol) {}
}
