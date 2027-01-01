#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetsymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSetSymbol::CR14NetSetSymbol() {}

namespace NRadEngine {
void NRadGame::CR14NetSetSymbol::Enter(const SR14NetSetSymbolData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
    CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
    if (!netgame->IsServer())
        return;
    const SComponentID scriptid = ScriptComponentID();
    CSymbol64 name = data.name;
    if (data.instanced) {
        CFixedStringT<64> instancedname;
        instancedname.SPrintF("%llx|%llu|%llx|%llx", (unsigned __int64)gs->LevelName(), (unsigned __int64)scriptid.actor, (unsigned __int64)scriptid.componentname,
                              (unsigned __int64)name);
        name = instancedname.ToSymbol(1, 0);
    }
    netgame->SetSymbol(name, data.value, data.lifetime);
}
}

void NRadEngine::NRadGame::CR14NetSetSymbol::Exit(const ::NRadEngine::NRadGame::SR14NetSetSymbolData &) {}
unsigned int NRadEngine::NRadGame::CR14NetSetSymbol::Update(const ::NRadEngine::NRadGame::SR14NetSetSymbolData &) { return 0; }
