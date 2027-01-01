#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrequestconnectedobjectteleportnode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetRequestConnectedObjectTeleportNode::CR14NetRequestConnectedObjectTeleportNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetRequestConnectedObjectTeleportNode::Enter(const SR14NetRequestConnectedObjectTeleportNodeData &data) {
    CComponentHandle<CR14NetPhysicsCS> hphysics;
    ComponentHandle(hphysics, data.actorname, kEmptySymbol);
    CComponentHandle<CR14NetTeleportGroupCS> hgroup;
    ComponentHandle(hgroup, data.teleporttoactor, kEmptySymbol);
    if (!hgroup.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14NetRequestConnectedObjectTeleportNode couldn't find actor %s with R14NetTeleportGroup component on it",
                                data.teleporttoactor.String());
        } while (0);
        return;
    }
    if (hphysics.Valid() || data.actorname == RAD_SYM("player")) {
        CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
        CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
        CR14NetGameplayMT &gameplay = netgame->GameplayMT();
        unsigned int teleportopts = 1;
        if (data.teleportremoteplayers)
            teleportopts |= 2;
        if (data.teleportobjects)
            teleportopts |= 4;
        if (data.teleportactorsholdingontoself)
            teleportopts |= 8;
        if (data.actorname == RAD_SYM("player"))
            gameplay.DeferredRequestTeleportLocalPlayer(hgroup, teleportopts);
        else
            gameplay.DeferredRequestTeleport(hphysics, hgroup, teleportopts);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14NetRequestConnectedObjectTeleportNode couldn't find actor %s\n\t(check if the name is correct and check to see if it has a netphysics component or is the player)",
                                data.actorname.String());
        } while (0);
    }
}
}}

void NRadEngine::NRadGame::CR14NetRequestConnectedObjectTeleportNode::Exit(const ::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetRequestConnectedObjectTeleportNode::Update(const ::NRadEngine::NRadGame::SR14NetRequestConnectedObjectTeleportNodeData &) { return 0; }
