#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetservicestatustextuinode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSetServiceStatusTextUINode::CR14NetSetServiceStatusTextUINode() {}

namespace NRadEngine { namespace NRadGame {
void CR14NetSetServiceStatusTextUINode::Enter(const SR14NetSetServiceStatusTextUINodeData &data) {
    CComponentHandle<CCanvasUICS> hcanvas;
    SComponentNodeUtils::ComponentHandle(*context, hcanvas, data.actorname, data.componentname);
    if (!hcanvas.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (R14NetSetServiceStatusTextU) can't find canvas ui component~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
    } else {
        CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
        CR14NetGameMT *netgame = gamespace->GameMT<CR14Game>()->NetGameMT();
        const char *message = netgame->ServerMessage();
        if (!*message)
            message = "No server status.";
        CCanvasUICS::MT *canvascs = hcanvas.ComponentSystem<CCanvasUICS>();
        canvascs->SetText(hcanvas.Component(), data.uiitemname, message);
    }
}
}}

void NRadEngine::NRadGame::CR14NetSetServiceStatusTextUINode::Exit(const ::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData &) {}
__int64 NRadEngine::NRadGame::CR14NetSetServiceStatusTextUINode::Update(const ::NRadEngine::NRadGame::SR14NetSetServiceStatusTextUINodeData &) { return 0; }
