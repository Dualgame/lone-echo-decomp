#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14scriptnodes/cr14playergripnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14PlayerGripNode::CR14PlayerGripNode() : types(0) {}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerGripNode::Enter(const SR14PlayerGripNodeData &data) {
    if (data.all) {
        types = 0xf;
        return;
    }
    if (data.collision) {
        types = 7;
        return;
    }
    if (data.dynamics)
        types |= 1;
    if (data.statics)
        types |= 2;
    if (data.level)
        types |= 4;
    if (data.touches)
        types |= 8;
    if (data.danger)
        types |= 0x10;
}
}}

void NRadEngine::NRadGame::CR14PlayerGripNode::Exit(const ::NRadEngine::NRadGame::SR14PlayerGripNodeData &) {}
namespace NRadEngine {
unsigned int NRadGame::CR14PlayerGripNode::Update(const SR14PlayerGripNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        if (data.grip)
            playercs->DeferredForceGrab(hplayer.Component(), (EArm)data.arm, (EGrabTarget)types, 1);
        else
            playercs->DeferredForceReleaseHeldObject(hplayer.Component(), (EArm)data.arm, 0);
    }
    return 0;
}
}
