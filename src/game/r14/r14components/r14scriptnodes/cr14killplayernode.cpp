#include "game/r14/r14components/r14scriptnodes/cr14killplayernode.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14KillPlayerNode::CR14KillPlayerNode() {}
void NRadEngine::NRadGame::CR14KillPlayerNode::Enter(const ::NRadEngine::NRadGame::SR14KillPlayerNodeData &) {}

void NRadEngine::NRadGame::CR14KillPlayerNode::Exit(const ::NRadEngine::NRadGame::SR14KillPlayerNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14KillPlayerNode::Update(const SR14KillPlayerNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (data.gamespace == kEmptySymbol) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CR14KillPlayerNode needs to have a gamespace set! ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr());
        } while (0);
    }
    const CSymbol64 gamespace = data.gamespace == kEmptySymbol ? GameSpaceMT(kEmptySymbol)->LevelName() : data.gamespace;
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *navcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        navcs->DeferredKillPlayer(hplayer.Component(), (ER14DamageType)data.damagetype, (ER14DamageLimb)data.limb, gamespace);
    } else {
        do {
            CFixedStringT<256> actorname_(CR14Utils::kActorIDPlayer.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14KillPlayerNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CR14PlayerNavCS::Identity_().String());
            } while (0);
        } while (0);
    }
    return 0;
}
}}
