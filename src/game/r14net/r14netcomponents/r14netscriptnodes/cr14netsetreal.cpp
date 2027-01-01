#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetreal.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSetReal::CR14NetSetReal() {}

namespace NRadEngine {
void NRadGame::CR14NetSetReal::Enter(const SR14NetSetRealData &data) {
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
    netgame->SetReal(name, data.value);
}
}

void NRadEngine::NRadGame::CR14NetSetReal::Exit(const ::NRadEngine::NRadGame::SR14NetSetRealData &) {}
unsigned int NRadEngine::NRadGame::CR14NetSetReal::Update(const ::NRadEngine::NRadGame::SR14NetSetRealData &) { return 0; }
