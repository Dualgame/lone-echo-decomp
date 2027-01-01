#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpeer.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetPeer::CR14NetPeer() : actorname(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetPeer::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT &net = *SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    output.invalid = CSymbol64(SPeer::kInvalidPeer);
    output.self = CSymbol64(SPeer::kSelf);
    output.allpeers = CSymbol64(SPeer::kAllPeers);
    output.selfandallpeers = CSymbol64(SPeer::kSelfAndAllPeers);
    output.server = CSymbol64(net.Server());
    output.sender = CSymbol64(context.threaddata->userdata);
    output.actor = CSymbol64(SPeer::kInvalidPeer);
    if (net.IsServer()) {
        SActor actor;
        CncaGameSpace::MT *gs;
        if (SComponentNodeUtils::Actor(context, actorname, gs, actor)) {
            output.actor = CSymbol64(net.Peer(SActorGUID(gs->LevelName(), actor)));
        } else {
            do {
                CFixedStringT<256> actorname_(actorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                        context.script->name.String(), "R14NetPeer", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
                } while (0);
            } while (0);
        }
    }
}
}}
