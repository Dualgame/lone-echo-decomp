#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { struct SGameShutdownNodeData; }
namespace NRadEngine {
struct SGameShutdownNodeData {
public:
    SGameShutdownNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGameShutdownNodeData) == 1, "sizeof NRadEngine::SGameShutdownNodeData");
namespace NRadEngine {
class CGameShutdownNode : public ::NRadEngine::CComponentScriptNode {
public:
    CGameShutdownNode();
    void Enter(const ::NRadEngine::SGameShutdownNodeData &);
    void Exit(const ::NRadEngine::SGameShutdownNodeData &);
    unsigned int Update(const ::NRadEngine::SGameShutdownNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CGameShutdownNode) == 8, "sizeof NRadEngine::CGameShutdownNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SGameShutdownNodeData::SGameShutdownNodeData() {}
}
namespace NRadEngine {
template <class I> int SGameShutdownNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
