#include "game/r14/r14components/r14scriptnodes/cr14setscannertextuinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetScannerTextUINode::CR14SetScannerTextUINode() {}

namespace NRadEngine {
void NRadGame::CR14SetScannerTextUINode::Enter(const SR14SetScannerTextUINodeData &data) {
    CComponentHandle<CCanvasUICS> hcanvas;
    SComponentNodeUtils::ComponentHandle(*context, hcanvas, data.actorname, data.componentname);
    if (!hcanvas.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ Scriptnode (SetText2Node) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                                context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode);
        } while (0);
        return;
    }
    CComponentHandle<CR14ScanningToolCS> hscanner;
    SComponentNodeUtils::ComponentHandle(*context, hscanner, RAD_SYM("player"), RAD_SYM("R14ScanningTool"));
    if (hscanner.Valid()) {
        CR14ScanningToolCS::MT *scanner = hscanner.ComponentSystem<CR14ScanningToolCS>();
        SCompactPoolHandle scannerhandle = hscanner.Component();
        CCanvasUICS::MT *canvas = hcanvas.ComponentSystem<CCanvasUICS>();
        canvas->SetText(hcanvas.Component(), data.uiheader, scanner->LastLabel(scannerhandle));
        canvas->SetText(hcanvas.Component(), data.uidescription, scanner->LastDescription(scannerhandle));
    }
}
}

void NRadEngine::NRadGame::CR14SetScannerTextUINode::Exit(const ::NRadEngine::NRadGame::SR14SetScannerTextUINodeData &) {}
__int64 NRadEngine::NRadGame::CR14SetScannerTextUINode::Update(const ::NRadEngine::NRadGame::SR14SetScannerTextUINodeData &) { return 0; }
