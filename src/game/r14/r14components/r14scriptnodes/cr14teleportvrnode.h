#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14TeleportVRNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14TeleportVRNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::C3Vector targetposition;
    ::NRadEngine::CQuaternion targetrotation;
    SR14TeleportVRNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(targetposition);
        RAD_INSPECT(targetrotation);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TeleportVRNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14TeleportVRNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TeleportVRNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14TeleportVRNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TeleportVRNodeData, pad) == 8, "offsetof NRadEngine::NRadGame::SR14TeleportVRNodeData::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TeleportVRNodeData, targetposition) == 12, "offsetof NRadEngine::NRadGame::SR14TeleportVRNodeData::targetposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TeleportVRNodeData, targetrotation) == 24, "offsetof NRadEngine::NRadGame::SR14TeleportVRNodeData::targetrotation");
namespace NRadEngine { namespace NRadGame {
class CR14TeleportVRNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14TeleportVRNode();
    void Enter(const ::NRadEngine::NRadGame::SR14TeleportVRNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14TeleportVRNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14TeleportVRNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TeleportVRNode) == 8, "sizeof NRadEngine::NRadGame::CR14TeleportVRNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14TeleportVRNodeData::SR14TeleportVRNodeData() { actor = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
