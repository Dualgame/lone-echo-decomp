#include "game/r14/r14components/r14scriptnodes/cr14dialoguepoiexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/containers/cfixedtable.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
namespace NRadEngine { const char *TranslateText(const char *); }
namespace NRadEngine { namespace NRadGame {
void CR14DialoguePOIExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14DialoguePOICS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, kEmptySymbol);
    if (comphandle.Valid()) {
        CDialogueSceneCS::MT *dcs = nullptr;
        CncaGameSpace::MT *cgs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
        while (cgs != nullptr && dcs == nullptr) {
            dcs = cgs->FindComponentSystemMT<CDialogueSceneCS>();
            cgs = cgs->ParentMT();
        }
        if (dcs != nullptr) {
            CR14DialoguePOICS::MT *cs = comphandle.ComponentSystem<CR14DialoguePOICS>();
            output.text = cs->Text(comphandle.Component());
            output.text = TranslateText(output.text.Ascii());
            CFixedTable<CSymbol64, 4> reportids;
            reportids.Grow(cs->UnfinishedReportID(comphandle.Component(), 0));
            reportids.Grow(cs->UnfinishedReportID(comphandle.Component(), 1));
            reportids.Grow(cs->UnfinishedReportID(comphandle.Component(), 2));
            reportids.Grow(cs->UnfinishedReportID(comphandle.Component(), 3));
            CFixedTable<const char *, 4> reports;
            reports.Grow(cs->UnfinishedReport(comphandle.Component(), 0));
            reports.Grow(cs->UnfinishedReport(comphandle.Component(), 1));
            reports.Grow(cs->UnfinishedReport(comphandle.Component(), 2));
            reports.Grow(cs->UnfinishedReport(comphandle.Component(), 3));
            RAD_ASSERT(reports.Used() == reportids.Used());
            output.report1 = reports[0];
            output.report2 = reports[1];
            output.report3 = reports[2];
            output.report4 = reports[3];
            output.reportid1 = reportids[0];
            output.reportid2 = reportids[1];
            output.reportid3 = reportids[2];
            output.reportid4 = reportids[3];
            output.hasreports = cs->HasUnfinishedReports(comphandle.Component()) != 0;
            output.viewdot = cs->ViewDot(comphandle.Component());
            output.visible = cs->Visible(comphandle.Component()) != 0;
            output.near = cs->Near(comphandle.Component()) != 0;
            output.active = cs->Active(comphandle.Component()) != 0;
        }
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DialoguePOIExpression couldn't find valid component on actor %s",
                                actor.String());
        } while (0);
    }
}
}}
#include "game/r14/r14utils/cr14damagetypes.h"
