#include "game/r14/r14components/r14scriptnodes/cr14activepoiexpression.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "game/cncagame.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
namespace NRadEngine { namespace NRadGame {
static unsigned __int64 MapIndex(CDialogueSceneCS::MT *dcs, unsigned __int64 idx) {
    if (dcs == nullptr)
        return idx;
    const CTable<SR14DialogueReport> &reports = CR14DialoguePOICS::ActiveReports();
    for (unsigned __int64 i = idx, count = reports.Used(); i < count; ++i) {
        const CSymbol64 name = reports[i].name;
        if (name == kEmptySymbol)
            continue;
        if (dcs->UnsafeGetST()->HasSceneFinished(name))
            continue;
        if (dcs->UnsafeGetST()->IsSceneActive(name))
            continue;
        return i;
    }
    return (unsigned __int64)-1;
}
static unsigned __int64 NextIndex(CDialogueSceneCS::MT *dcs, unsigned __int64 idx) {
    if (idx == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    return MapIndex(dcs, ++idx);
}
static const char *ReportText(unsigned __int64 idx) {
    const CTable<SR14DialogueReport> &reports = CR14DialoguePOICS::ActiveReports();
    if (reports.Used() <= idx)
        return "";
    return reports[idx].text.Ascii();
}
static CSymbol64 ReportID(unsigned __int64 idx) {
    const CTable<SR14DialogueReport> &reports = CR14DialoguePOICS::ActiveReports();
    if (reports.Used() <= idx)
        return kEmptySymbol;
    return reports[idx].name;
}
static unsigned int GlobalActorSearch(CSymbol64 actorid, CncaGameSpace *&gamespace, SActor &actor) {
    CncaGame *game = gamespace->GameMT()->UnsafeGetST();
    for (unsigned __int64 i = 0, count = game->NumGameSpaces(); i < count; ++i) {
        gamespace = game->GameSpace(i);
        if (gamespace == nullptr || !gamespace->Enabled())
            continue;
        if (gamespace->LocalActor(actorid, actor))
            return 1;
    }
    return 0;
}
}}
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
template <class T> static void GlobalComponentHandleSearch(CComponentHandle<T> &handle, CncaGameSpace *gamespace, CSymbol64 actorid, CSymbol64 name) {
    SActor actor;
    typename T::MT *cs = nullptr;
    SCompactPoolHandle comp;
    if (GlobalActorSearch(actorid, gamespace, actor)) {
        const CTable<CComponentSystem *> *systems = gamespace->FindComponentSystemsOfTypeMT(T::Identity_());
        if (systems) {
            for (unsigned __int64 i = 0; i < systems->Used(); ++i) {
                cs = static_cast<T *>((*systems)[i])->GetMT();
                comp = cs->Component(actor, name);
                if (cs->IsComponentValid(comp))
                    break;
                cs = nullptr;
            }
        }
    }
    handle.Set(cs, comp);
}
}}

#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
namespace NRadEngine { namespace NRadGame {
void CR14ActivePOIExpression::operator()(SOutput &output, SScriptThread &context) const {
    if (!CR14DialoguePOICS::HasActivePOI()) {
        output.active = false;
        output.text = "";
        output.report1 = "";
        output.report2 = "";
        output.report3 = "";
        output.report4 = "";
        output.reportid1 = kEmptySymbol;
        output.reportid2 = kEmptySymbol;
        output.reportid3 = kEmptySymbol;
        output.reportid4 = kEmptySymbol;
    } else {
        CDialogueSceneCS::MT *dcs = nullptr;
        CncaGameSpace::MT *cgs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
        while (cgs != nullptr && dcs == nullptr) {
            dcs = cgs->FindComponentSystemMT<CDialogueSceneCS>();
            cgs = cgs->ParentMT();
        }
        if (dcs != nullptr) {
            output.active = true;
            output.text = CR14DialoguePOICS::ActivePOIText().Ascii();
            unsigned __int64 idx = MapIndex(dcs, 0);
            output.report1 = ReportText(idx);
            output.reportid1 = ReportID(idx);
            idx = NextIndex(dcs, idx);
            output.report2 = ReportText(idx);
            output.reportid2 = ReportID(idx);
            idx = NextIndex(dcs, idx);
            output.report3 = ReportText(idx);
            output.reportid3 = ReportID(idx);
            idx = NextIndex(dcs, idx);
            output.report4 = ReportText(idx);
            output.reportid4 = ReportID(idx);
            CComponentHandle<CTransformCS> hcomponent;
            GlobalComponentHandleSearch<CTransformCS>(hcomponent, SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), CR14DialoguePOICS::ActivePOIActorID(), kEmptySymbol);
            if (hcomponent.Valid()) {
                CTransformCS::MT *tcs = hcomponent.ComponentSystem<CTransformCS>();
                if (tcs != nullptr)
                    output.pos = tcs->ComputeLocalToWorldTransfQ(hcomponent.Component()).T();
            }
        }
    }
}
}}
