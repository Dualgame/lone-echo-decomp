#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetRequestConnectedObjectTeleportNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetRequestConnectedObjectTeleportNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 teleporttoactor;
    unsigned int teleportremoteplayers;
    unsigned int teleportobjects;
    unsigned int teleportactorsholdingontoself;
    ::NRadEngine::SPad<4> pad;
    SR14NetRequestConnectedObjectTeleportNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(teleporttoactor);
        RAD_INSPECT(teleportremoteplayers);
        RAD_INSPECT(teleportobjects);
        RAD_INSPECT(teleportactorsholdingontoself);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, teleporttoactor) == 8, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::teleporttoactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, teleportremoteplayers) == 16, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::teleportremoteplayers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, teleportobjects) == 20, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::teleportobjects");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, teleportactorsholdingontoself) == 24, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::teleportactorsholdingontoself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData, pad) == 28, "offsetof NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14NetRequestConnectedObjectTeleportNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetRequestConnectedObjectTeleportNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetRequestConnectedObjectTeleportNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetRequestConnectedObjectTeleportNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetRequestConnectedObjectTeleportNodeData::SR14NetRequestConnectedObjectTeleportNodeData() : actorname(::NRadEngine::kEmptySymbol), teleporttoactor(::NRadEngine::kEmptySymbol), teleportremoteplayers(0), teleportobjects(0), teleportactorsholdingontoself(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
