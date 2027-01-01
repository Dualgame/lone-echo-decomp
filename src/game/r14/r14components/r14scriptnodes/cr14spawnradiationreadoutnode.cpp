#include "game/r14/r14components/r14scriptnodes/cr14spawnradiationreadoutnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SpawnRadiationReadoutNode::CR14SpawnRadiationReadoutNode() {}
void NRadEngine::NRadGame::CR14SpawnRadiationReadoutNode::Enter(const ::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData &) {}

void NRadEngine::NRadGame::CR14SpawnRadiationReadoutNode::Exit(const ::NRadEngine::NRadGame::SR14SpawnRadiationReadoutNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14SpawnRadiationReadoutNode::Update(const SR14SpawnRadiationReadoutNodeData &data) {
    CR14RadiationReadoutCS::MT *cs = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT()->FindComponentSystemMT<CR14RadiationReadoutCS>();
    RAD_ASSERT(cs);
    if (data.method == 0) {
        CncaGameSpace::MT *gs = GameSpaceMT(data.gamespace);
        if (gs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CR14SpawnRadiationReadoutNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tGamespace:        %s\n",
                                    context->script->name.String(), context->currentnode, data.gamespace.String());
            } while (0);
            return 0;
        }
        CComponentHandle<CTransformCS> hxf(gs, data.actornodeid, kEmptySymbol);
        if (!hxf.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.actornodeid.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CR14SpawnRadiationReadoutNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("CTransformCS").String());
                } while (0);
            } while (0);
            return 0;
        }
        cs->DeferredSpawn(hxf, data.position);
    } else if (data.method == 1) {
        cs->DeferredSpawn(data.position);
    }
    return 0;
}
}}
