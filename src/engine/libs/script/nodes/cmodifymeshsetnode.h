#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SModifyMeshSetNodeData; }
namespace NRadEngine {
struct SModifyMeshSetNodeData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int deactivate;
    unsigned int exclusive;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 attachment;
    SModifyMeshSetNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(deactivate);
        RAD_INSPECT(exclusive);
        RAD_INSPECT(actor);
        RAD_INSPECT(attachment);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SModifyMeshSetNodeData) == 32, "sizeof NRadEngine::SModifyMeshSetNodeData");
static_assert(offsetof(::NRadEngine::SModifyMeshSetNodeData, name) == 0, "offsetof NRadEngine::SModifyMeshSetNodeData::name");
static_assert(offsetof(::NRadEngine::SModifyMeshSetNodeData, deactivate) == 8, "offsetof NRadEngine::SModifyMeshSetNodeData::deactivate");
static_assert(offsetof(::NRadEngine::SModifyMeshSetNodeData, exclusive) == 12, "offsetof NRadEngine::SModifyMeshSetNodeData::exclusive");
static_assert(offsetof(::NRadEngine::SModifyMeshSetNodeData, actor) == 16, "offsetof NRadEngine::SModifyMeshSetNodeData::actor");
static_assert(offsetof(::NRadEngine::SModifyMeshSetNodeData, attachment) == 24, "offsetof NRadEngine::SModifyMeshSetNodeData::attachment");
namespace NRadEngine {
class CModifyMeshSetNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::SModifyMeshSetNodeData &);
    void Exit(const ::NRadEngine::SModifyMeshSetNodeData &);
    unsigned int Update(const ::NRadEngine::SModifyMeshSetNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CModifyMeshSetNode) == 8, "sizeof NRadEngine::CModifyMeshSetNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SModifyMeshSetNodeData::SModifyMeshSetNodeData() : name(::NRadEngine::kEmptySymbol), deactivate(0), exclusive(0), actor(::NRadEngine::kEmptySymbol), attachment(::NRadEngine::kEmptySymbol) {}
}

inline void NRadEngine::CModifyMeshSetNode::Exit(const ::NRadEngine::SModifyMeshSetNodeData &) {}
inline unsigned int NRadEngine::CModifyMeshSetNode::Update(const ::NRadEngine::SModifyMeshSetNodeData &) { return 0; }
