#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14standardpoics.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "nodes/ccameranode.h"
#include "engine/libs/game/cncagame.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "essentials/csymbol64.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "components/cbillboardcs.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/ui2/data/suicanvasdata.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccanvasuics.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitPOICI {
public:
    ::NRadEngine::CCanvasUICS::MT * canvascs;
    ::NRadEngine::CBillboardCS::MT * billboardcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitPOICI) == 16, "sizeof NRadEngine::NRadGame::SInitPOICI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPOICI, canvascs) == 0, "offsetof NRadEngine::NRadGame::SInitPOICI::canvascs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPOICI, billboardcs) == 8, "offsetof NRadEngine::NRadGame::SInitPOICI::billboardcs");
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cmodelcs.h"

namespace NRadEngine { namespace NRadGame {
static const C3Vector kStandardColor(0.165f, 0.165f, 0.165f);
static const C3Vector kObjectiveColor(1.0f, 0.486f, 0.0f);
static const CSymbol64 kElementNames[CR14StandardPOICS::eElementCount] = {
    RAD_SYM("Background"),
    RAD_SYM("Label"),
    RAD_SYM("Plaque"),
    RAD_SYM("Triangle"),
    RAD_SYM("Triangle_Top"),
    RAD_SYM("Triangle_Bottom"),
    RAD_SYM("Diamond"),
    RAD_SYM("Diamond_Top"),
    RAD_SYM("Bottom_Edge_Left"),
    RAD_SYM("Bottom_Edge_Right"),
    RAD_SYM("Speech_Bubble"),
    RAD_SYM("Objective_Icon"),
    RAD_SYM("Chin"),
    RAD_SYM("Marker_Dot"),
    RAD_SYM("Helper_Icon"),
    RAD_SYM("Distance"),
    RAD_SYM("Distance_Dropshadow"),
};
static const CSymbol64 kElementClippedNames[CR14StandardPOICS::eElementCount] = {
    RAD_SYM("Background_clipped"),
    RAD_SYM("Label_clipped"),
    RAD_SYM("Plaque_clipped"),
    RAD_SYM("Triangle_clipped"),
    RAD_SYM("Triangle_Top_clipped"),
    RAD_SYM("Triangle_Bottom_clipped"),
    RAD_SYM("Diamond_clipped"),
    RAD_SYM("Diamond_Top_clipped"),
    RAD_SYM("Bottom_Edge_Left_clipped"),
    RAD_SYM("Bottom_Edge_Right_clipped"),
    RAD_SYM("Speech_Bubble_clipped"),
    RAD_SYM("Objective_Icon_clipped"),
    RAD_SYM("Chin_clipped"),
    RAD_SYM("Marker_Dot_clipped"),
    RAD_SYM("Helper_Icon_clipped"),
    RAD_SYM("Distance_clipped"),
    RAD_SYM("Distance_Dropshadow_clipped"),
};
static const CSymbol64 kSmoothAttachName = RAD_SYM("R14SmoothAttacher");
static const CSymbol64 kDockToViewName = RAD_SYM("R14DockToView");
static const CSymbol64 kEventAddReports = RAD_SYM("evt_dialogue_menu_try_to_add_reports");
static const CSymbol64 kEventSetColorStandard = RAD_SYM("evt_poi_set_color_standard");
static const CSymbol64 kEventSetColorObjective = RAD_SYM("evt_poi_set_color_objective");
static const CSymbol64 kDelegateEvents[] = {
    RAD_SYM("delegate_attachhand"),
    RAD_SYM("delegate_Activated"),
    RAD_SYM("delegate_Deactivated"),
    RAD_SYM("delegate_OnVisible"),
    RAD_SYM("delegate_OnInvisible"),
};
static const CFixedStringT<64> kGarbleText("////////////////////////////////////////////////////////////////");
}}

namespace NRadEngine { const char *TranslateText(const char *); }
namespace NRadEngine { namespace NRadGame {
int SR14StandardPOICI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle comp)
{
    CncaGame &game = *cs.GameSpaceMT()->GetST()->Game();
    s.Copy(exfunctiondata);
    hpoitf.SaveLoad(s, game);
    hbillboardtf.SaveLoad(s, game);
    hsmoothattach.SaveLoad(s, game);
    hdocktoview.SaveLoad(s, game);
    hparenttf.SaveLoad(s, game);
    hparentphys.SaveLoad(s, game);
    hparentsocketplug.SaveLoad(s, game);
    hdialoguepoi.SaveLoad(s, game);
    hparentbillboard.SaveLoad(s, game);
    hlocalbillboard.SaveLoad(s, game);
    s.Copy(dotprogress);
    s.Copy(dotprogresstarget);
    s.Copy(nametagprogress);
    s.Copy(nametagprogresstarget);
    s.Copy(canvaswidth);
    s.Copy(edgemargin);
    s.Copy(labeltext);
    s.Copy(transitiontext);
    s.Copy(poitext);
    s.Copy(currentcolor);
    s.Copy(flags);
    s.Copy(backgroundmaxsize);
    s.Copy(backgroundminsize);
    s.Copy(plaquemaxsize);
    s.Copy(plaqueminsize);
    s.Copy(trianglemaxsize);
    s.Copy(triangleminsize);
    s.Copy(diamondmaxsize);
    s.Copy(diamondminsize);
    s.Copy(bottomedgemaxsize);
    s.Copy(bottomedgeminsize);
    s.Copy(speechbubblemaxpos);
    s.Copy(speechbubbleminpos);
    s.Copy(speechbubblemaxsize);
    s.Copy(speechbubbleminsize);
    s.Copy(objectiveiconmaxpos);
    s.Copy(objectiveiconminpos);
    s.Copy(objectiveiconmaxsize);
    s.Copy(objectiveiconminsize);
    s.Copy(labelmaxpos);
    s.Copy(labelminpos);
    s.Copy(retextprogress);
    s.Copy(iconfadeprogress);
    s.Copy(iconfadetarget);
    s.Copy(intericonfadeprogress);
    s.Copy(intericonfadetarget);
    s.Copy(objfadeprogress);
    s.Copy(objfadetarget);
    s.Copy(dockingfadeprogress);
    s.Copy(dockingfadetarget);
    s.Copy(triangleprogress);
    s.Copy(bottomedgeprogress);
    s.Copy(backgroundprogress);
    s.Copy(plaqueprogress);
    s.Copy(labelprogress);
    s.Copy(speechbubbleprogress);
    s.Copy(speechbubbleposprogress);
    s.Copy(transtextinitiallength);
    s.Copy(numreports);
    s.Copy(iconwidthplusmargin);
    s.Copy(textwidth);
    s.Copy(objectiveassociation);
    s.Copy(objectivestate);
    s.Copy(dockingstate);
    s.Copy(poiknownstate);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StandardPOICS::InitStandardPOICI(SR14StandardPOICI &ci, const SR14StandardPOICD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitPOICI *compinit = static_cast<SInitPOICI *>(context);
    CCanvasUICS::MT *canvascs = compinit->canvascs;
    ci.dataidx = dataidx;
    ci.hself.Set(GetMT(), comphandle);
    ci.hcanvas.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hcanvas.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), RAD_SYM("(CCanvasUICS)").String()); } while (0);
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    ci.htf.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.htf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), RAD_SYM("(CTransformCS)").String()); } while (0);
    ci.hpoitf.Find(gamespace, cd.poi.NodeID(), kEmptySymbol);
    if (!ci.hpoitf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.poi.NodeID().String(), RAD_SYM("(CTransformCS)").String()); } while (0);
    ci.hbillboardtf.Find(gamespace, cd.billboard.NodeID(), kEmptySymbol);
    if (!ci.hbillboardtf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.billboard.NodeID().String(), RAD_SYM("(CTransformCS)").String()); } while (0);
    ci.hparentphys.Find(gamespace, cd.parent.NodeID(), kEmptySymbol);
    ci.hparentsocketplug.Find(gamespace, cd.parent.NodeID(), kEmptySymbol);
    ci.hdialoguepoi.Find(gamespace, cd.poi.NodeID(), kEmptySymbol);
    if (!ci.hdialoguepoi.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), RAD_SYM("(CR14DialoguePOICS)").String()); } while (0);
    CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
    SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
    ci.hparentbillboard.Find(gamespace, cd.billboard.NodeID(), kEmptySymbol);
    if (!ci.hparentbillboard.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.billboard.NodeID().String(), RAD_SYM("(CBillboardCS)").String()); } while (0);
    else {
        ci.SetParentBillboardDisabledOnInit(!ci.hparentbillboard.ComponentSystem<CBillboardCS>()->Enabled(ci.hparentbillboard.Component(), (EComponentEnableCategory)1));
    }
    ci.hlocalbillboard.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hlocalbillboard.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
            cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), RAD_SYM("(CBillboardCS)").String()); } while (0);
    else {
        ci.SetLocalBillboardDisabledOnInit(!ci.hlocalbillboard.ComponentSystem<CBillboardCS>()->Enabled(ci.hlocalbillboard.Component(), (EComponentEnableCategory)1));
    }
    EnableRelatedComponents(ci, 0);
    ci.dotprogress = 0.0f;
    ci.dotprogresstarget = 0.0f;
    ci.nametagprogress = 0.0f;
    ci.nametagprogresstarget = 0.0f;
    ci.canvaswidth = 512.0f;
    ci.SetObjectiveInteractionReqMet(cd.objectiveinteractionrequirement == 0);
    ci.SetWasObjective(cd.IsObjective());
    ci.SetIsObjective(cd.IsObjective());
    ci.SetUseObjectiveAssociation(cd.UseObjectiveAssociation());
    if (!canvascs)
        return 0;
    C2Vector bgpos = canvascs->ElementPosition(hcanvaspool, kElementNames[eBackground], eCanvasSpace);
    C2Vector bgsize = canvascs->ElementSize(hcanvaspool, kElementNames[eBackground], eCanvasSpace);
    C2Vector labelpos = canvascs->ElementPosition(hcanvaspool, kElementNames[eLabel], eCanvasSpace);
    C2Vector labelsize = canvascs->ElementSize(hcanvaspool, kElementNames[eLabel], eCanvasSpace);
    C2Vector plaquesize = canvascs->ElementSize(hcanvaspool, kElementNames[ePlaque], eCanvasSpace);
    C2Vector trianglesize = canvascs->ElementSize(hcanvaspool, kElementNames[eTriangle], eCanvasSpace);
    C2Vector diamondsize = canvascs->ElementSize(hcanvaspool, kElementNames[eDiamond], eCanvasSpace);
    C2Vector bottomedgepos = canvascs->ElementPosition(hcanvaspool, kElementNames[eBottomEdgeLeft], eCanvasSpace);
    C2Vector bottomedgesize = canvascs->ElementSize(hcanvaspool, kElementNames[eBottomEdgeLeft], eCanvasSpace);
    C2Vector speechbubblepos = canvascs->ElementPosition(hcanvaspool, kElementNames[eSpeechBubble], eCanvasSpace);
    C2Vector speechbubblesize = canvascs->ElementSize(hcanvaspool, kElementNames[eSpeechBubble], eCanvasSpace);
    C2Vector objectiveiconpos = canvascs->ElementPosition(hcanvaspool, kElementNames[eObjectiveIcon], eCanvasSpace);
    C2Vector objectiveiconsize = canvascs->ElementSize(hcanvaspool, kElementNames[eObjectiveIcon], eCanvasSpace);
    ci.edgemargin = bgsize.x * 0.5f - (labelpos.x - bgpos.x + labelsize.x * 0.5f);
    ci.labeltext = "";
    ci.transitiontext = "";
    ci.poitext = poics->Text(hpoipool);
    ci.currentcolor = kStandardColor;
    ci.backgroundmaxsize = bgsize;
    ci.backgroundminsize = C2Vector(0.0f, ci.backgroundmaxsize.y);
    ci.plaquemaxsize = plaquesize;
    ci.plaqueminsize = C2Vector(0.0f, ci.plaquemaxsize.y);
    ci.trianglemaxsize = trianglesize;
    ci.triangleminsize = C2Vector(32.0f, 16.0f);
    ci.diamondmaxsize = diamondsize;
    ci.diamondminsize = C2Vector(38.0f, 38.0f);
    ci.bottomedgemaxsize = bottomedgesize;
    ci.bottomedgeminsize = C2Vector(0.0f, ci.bottomedgemaxsize.y);
    ci.speechbubblemaxpos = speechbubblepos;
    ci.speechbubbleminpos = C2Vector(bgpos.x, ci.speechbubblemaxpos.y);
    ci.speechbubblemaxsize = speechbubblesize;
    ci.speechbubbleminsize = C2Vector(0.0f, 0.0f);
    ci.objectiveiconmaxpos = objectiveiconpos;
    ci.objectiveiconminpos = C2Vector(bgpos.x, ci.objectiveiconmaxpos.y);
    ci.objectiveiconmaxsize = objectiveiconsize;
    ci.objectiveiconminsize = C2Vector(0.0f, 0.0f);
    ci.labelmaxpos = C2Vector(bgpos.x + (ci.speechbubblemaxsize.x + ci.edgemargin) * 0.5f, labelpos.y);
    ci.labelminpos = C2Vector(bgpos.x, ci.labelmaxpos.y);
    ci.retextprogress = 1.0f;
    ci.iconfadeprogress = 0.0f;
    ci.iconfadetarget = 0.0f;
    ci.intericonfadeprogress = 0.0f;
    ci.intericonfadetarget = 0.0f;
    ci.objfadeprogress = 0.0f;
    ci.objfadetarget = 0.0f;
    ci.dockingfadeprogress = 0.0f;
    ci.dockingfadetarget = 0.0f;
    ci.triangleprogress = 0.0f;
    ci.bottomedgeprogress = 0.0f;
    ci.backgroundprogress = 0.0f;
    ci.plaqueprogress = 0.0f;
    ci.labelprogress = 0.0f;
    ci.speechbubbleprogress = 0.0f;
    ci.speechbubbleposprogress = 0.0f;
    ci.transtextinitiallength = 0;
    ci.numreports = poics->NumUnfinishedReports(hpoipool);
    ci.iconwidthplusmargin = 0.0f;
    ci.textwidth = 0.0f;
    ci.objectiveassociation = cd.objectiveassociation;
    ci.objectivestate = cd.UseObjectiveAssociation() && ci.objectiveassociation != kEmptySymbol ? (unsigned short)0 : (unsigned short)3;
    ci.dockingstate = (cd.ObjectiveActsAsMarker() || (cd.ActsAsHelper() && cd.objectiveinteractionrequirement == 1)) && cd.UseObjectiveAssociation() && ci.objectiveassociation != kEmptySymbol ? (unsigned short)0 : (unsigned short)3;
    ci.poiknownstate = cd.HasUnknownState() ? (unsigned short)0 : (unsigned short)1;
    SetTextToNew(ci);
    ci.transitiontext = TranslateText(ci.labeltext.Ascii());
    ci.transtextinitiallength = ci.transitiontext.Length();
    UpdateRetextTrans(ci);
    ComputeIconTarget(ci);
    UpdateInterIconTrans(ci);
    UpdateIconTrans(ci);
    ComputeVisibilityTargets(ci);
    UpdateVisibilityTrans(ci);
    UpdateAlphaElement(ci, eBackground, 1.0f, 1, 0.1875f);
    UpdateAlphaElement(ci, ePlaque, 1.0f, 1, 0.1875f);
    UpdateAlphaElement(ci, eBottomEdgeLeft, 1.0f, 0, 0.0f);
    UpdateAlphaElement(ci, eBottomEdgeRight, 1.0f, 0, 0.0f);
    if (cd.PlaqueOnly()) {
        RepositionElement(ci, eBottomEdgeLeft, C2Vector(bgpos.x, bottomedgepos.y));
        RepositionElement(ci, eBottomEdgeRight, C2Vector(bgpos.x, bottomedgepos.y));
    }
    if (cd.AttachToActor()) {
        ci.hparenttf.Find(gamespace, cd.parent.NodeID(), cd.parenttf);
        if (!ci.hparenttf.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14standardpoics.cpp", 441, RAD_SYM("RAD:DATA ERROR"), "Unable to find POI parent transform for StandardPOI %llu", dataidx);
        ci.hpoitf.ComponentSystem<CTransformCS>()->DeferredAttachToTransform(ci.hpoitf.Component(), ci.hparenttf, eAttachOffsetAuto, C3Vector::zero, 1);
        ci.hbillboardtf.ComponentSystem<CTransformCS>()->DeferredAttachToTransform(ci.hbillboardtf.Component(), ci.hparenttf, eAttachOffsetAuto, C3Vector::zero, 1);
        unsigned int parentphysicsenabled = ci.hparentphys.ComponentSystem<CPhysicsCS>()->Enabled(ci.hparentphys.Component());
        ci.SetParentPhysicsEnabled(parentphysicsenabled);
        if (ci.hparentsocketplug.Valid()) {
            CR14SocketPlugCS::MT *plugcs = ci.hparentsocketplug.ComponentSystem<CR14SocketPlugCS>();
            SCompactPoolHandle hplugpool = ci.hparentsocketplug.Component();
            ci.SetSocketed(plugcs->Linked(hplugpool));
        }
    } else {
        ci.hparenttf.Find(ci.hself, kEmptySymbol);
        if (!ci.hparenttf.Valid())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
                cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), RAD_SYM("(CTransformCS)").String()); } while (0);
        ci.SetParentPhysicsEnabled(0);
    }
    if (!cd.UseCustomScale())
        canvascs->SetCanvasScale(hcanvaspool, 0.5f, 64.0f);
    else if (!cd.UseLegacyScale()) {
        CComponentHandle<CTransformCS> hscalemintf;
        hscalemintf.Find(gamespace, cd.scalemin.NodeID(), kEmptySymbol);
        if (!hscalemintf.Valid())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
                cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.scalemin.NodeID().String(), RAD_SYM("(CTransformCS)").String()); } while (0);
        CComponentHandle<CTransformCS> hscalemaxtf;
        hscalemaxtf.Find(gamespace, cd.scalemax.NodeID(), kEmptySymbol);
        if (!hscalemaxtf.Valid())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
                cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.scalemax.NodeID().String(), RAD_SYM("(CTransformCS)").String()); } while (0);
        float scalemin = hscalemintf.ComponentSystem<CTransformCS>()->LocalScale(hscalemintf.Component()) * 2.0f;
        float scalemax = hscalemaxtf.ComponentSystem<CTransformCS>()->LocalScale(hscalemaxtf.Component()) * 2.0f;
        canvascs->SetCanvasScale(hcanvaspool, scalemin, scalemax);
    }
    return 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateAlphaElement(SR14StandardPOICI &ci, ECanvasElement element, float alpha, unsigned int override, float multiplier)
{
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    float clippedalpha = alpha * (override ? multiplier : 0.375f);
    canvascs->SetAlpha(hcanvaspool, kElementNames[element], alpha);
    canvascs->SetAlpha(hcanvaspool, kElementClippedNames[element], clippedalpha);
}
}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14StandardPOICS::ComputeIconTarget(::NRadEngine::NRadGame::SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];

    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14DialoguePOICS> &h = ci.hdialoguepoi;

    ::NRadEngine::NRadGame::CR14DialoguePOICS::MT *poics = h.ComponentSystem<::NRadEngine::NRadGame::CR14DialoguePOICS>();

    ::NRadEngine::SCompactPoolHandle hpoipool = h.Component();

    unsigned int unfinished = poics->HasUnfinishedReports(hpoipool);
    if ((ci.flags.True(0x1000) && cd.flags.True(0x10)) || unfinished) {
        ci.iconfadetarget = 1.0f;
        ci.intericonfadetarget = unfinished ? 1.0f : 0.0f;
    } else {
        ci.iconfadetarget = 0.0f;
    }
}
}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14StandardPOICS::ComputeObjectiveState(::NRadEngine::NRadGame::SR14StandardPOICI &ci, unsigned int forcestate, unsigned int newstate)
{
    SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];

    ci.flags.SetTo(0x800, ci.flags.True(0x1000));

    if (forcestate) {
        ci.flags.SetTo(0x1000, newstate);
    } else {
        CR14ObjectiveTrackerCS::MT *objtrackercs = hobjtracker.ComponentSystem<CR14ObjectiveTrackerCS>();

        CR14ObjectiveTrackerCS::SExpressionData exprdata;
        objtrackercs->FillExpression(exprdata, ci.objectiveassociation);

        ci.flags.SetTo(0x1000,
            ci.flags.True(0x8000) &&
            ci.objectiveassociation != kEmptySymbol &&
            ci.flags.True(4) &&
            exprdata.active &&
            (!cd.flags.True(0x80) || exprdata.uivisible));
    }

    ci.objfadetarget = ci.flags.True(0x1000) ? 1.0f : 0.0f;

    UpdatePOIState(ci, 0);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::ComputeVisibilityTargets(SR14StandardPOICI &ci)
{
    CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
    SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
    unsigned int poiactive = poics->Active(hpoipool);
    unsigned int shouldshow = (ci.ViewDocking() && poics->Enabled(hpoipool)) || poics->Visible(hpoipool) || poiactive;
    ci.nametagprogresstarget = 0.0f;
    if (shouldshow) {
        ci.dotprogresstarget = 1.0f;
        if (poiactive)
            ci.nametagprogresstarget = 1.0f;
    } else {
        ci.dotprogresstarget = 0.0f;
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::RepositionElement(SR14StandardPOICI &ci, ECanvasElement element, C2Vector newpos)
{
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    canvascs->SetElementPosition(hcanvaspool, kElementNames[element], newpos, eCanvasSpace);
    canvascs->SetElementPosition(hcanvaspool, kElementClippedNames[element], newpos, eCanvasSpace);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::ResizeElement(SR14StandardPOICI &ci, ECanvasElement element, C2Vector newsize)
{
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    canvascs->SetElementSize(hcanvaspool, kElementNames[element], newsize, eCanvasSpace);
    canvascs->SetElementSize(hcanvaspool, kElementClippedNames[element], newsize, eCanvasSpace);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::SetTextToNew(SR14StandardPOICI &ci)
{
    CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
    SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
    ci.transitiontext = TranslateText(ci.labeltext.Ascii());
    ci.labeltext = TranslateText(poics->Text(hpoipool));
    ci.transtextinitiallength = ci.transitiontext.Length();
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateActiveReportState(SR14StandardPOICI &ci)
{
    CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
    SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
    unsigned int unfinished = poics->HasUnfinishedReports(hpoipool);
    unsigned int active = poics->Active(hpoipool);
    if (ci.ActiveReports() != (unsigned int)(active && unfinished)) {
        ci.SetActiveReports(unfinished && active);
        if (ci.ActiveReports()) {
            SActor actor = ComponentOwner(ci.hself.Component());
            SComponentEvent compevent;
            compevent.name = kEventAddReports;
            compevent.gamespace = gamespace->LevelName();
            compevent.actor = gamespace->ActorName(actor);
            compevent.nodeid = gamespace->ActorNodeID(actor);
            compevent.poolidx = actor.poolidx;
            deferredevents.Push(compevent);
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::UpdateArt(SR14StandardPOICI &ci) {
    if (ci.NeedSizeUpdate()) {
        ci.SetNeedSizeUpdate(0);
        UpdateArtSize(ci);
    }
    if (ci.NeedPosUpdate()) {
        ci.SetNeedPosUpdate(0);
        UpdateArtPos(ci);
    }
    if (ci.NeedAlphaUpdate()) {
        ci.SetNeedAlphaUpdate(0);
        UpdateArtAlpha(ci);
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateArtAlpha(SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
    float unlerp;
    UpdateAlphaElement(ci, eLabel, ci.labelprogress, 1, 0.5f);
    {
        CMath::Unlerp(0.5f, 1.0f, CMath::Clamp(ci.intericonfadeprogress, 0.5f, 1.0f), unlerp);
        float alpha = ci.speechbubbleprogress * CMath::ExpBlend(ci.iconfadeprogress, 1.0f, 0.75f);
        UpdateAlphaElement(ci, eSpeechBubble, alpha * unlerp, 1, 0.5f);
    }
    {
        CMath::Unlerp(0.5f, 1.0f, CMath::Clamp(ci.intericonfadeprogress, 0.5f, 1.0f), unlerp);
        float alpha = ci.speechbubbleprogress * CMath::ExpBlend(ci.iconfadeprogress, 1.0f, 0.75f);
        UpdateAlphaElement(ci, eObjectiveIcon, alpha * (1.0f - unlerp), 1, 0.5f);
    }
    if (!cd.PlaqueOnly()) {
        {
            float alpha = CMath::Clamp(1.0f - ci.objfadeprogress, 0.0f, 0.5f);
            CMath::Unlerp(0.0f, 0.5f, alpha, unlerp);
            UpdateAlphaElement(ci, eTriangle, ci.dotprogress * CMath::Max(unlerp, ci.triangleprogress), 1, 0.1875f);
        }
        UpdateAlphaElement(ci, eTriangleBottom, ci.dotprogress, 0, 0.0f);
        UpdateAlphaElement(ci, eTriangleTop, (1.0f - ci.triangleprogress) * (1.0f - ci.objfadeprogress) * ci.dotprogress, 0, 0.0f);
        CMath::Unlerp(0.0f, 0.5f, CMath::Clamp(ci.objfadeprogress, 0.0f, 0.5f), unlerp);
        UpdateAlphaElement(ci, eDiamond, ci.dotprogress * unlerp, 1, 0.1875f);
        UpdateAlphaElement(ci, eDiamondTop, ci.dotprogress * ci.objfadeprogress * (1.0f - ci.triangleprogress), 0, 0.0f);
        UpdateAlphaElement(ci, eChin, cd.ObjectiveActsAsMarker() ? ci.dotprogress * ci.objfadeprogress : 0.0f, 0, 0.0f);
        {
            CMath::Unlerp(0.0f, 0.5f, CMath::Clamp(ci.triangleprogress, 0.0f, 0.5f), unlerp);
            float alpha = cd.ObjectiveActsAsMarker() ? ci.dotprogress * ci.objfadeprogress : 0.0f;
            alpha *= 1.0f - unlerp;
            UpdateAlphaElement(ci, eMarkerDot, alpha, 0, 0.0f);
        }
        {
            CMath::Unlerp(0.0f, 0.5f, CMath::Clamp(ci.triangleprogress, 0.0f, 0.5f), unlerp);
            float alpha = 0.0f;
            if (cd.ActsAsHelper() && cd.objectiveinteractionrequirement == 1)
                alpha = ci.dotprogress * ci.objfadeprogress * (1.0f - unlerp);
            else
                alpha = 0.0f;
            UpdateAlphaElement(ci, eHelperIcon, alpha, 0, 0.0f);
        }
        CMath::Unlerp(0.0f, 0.5f, CMath::Clamp(ci.triangleprogress, 0.0f, 0.5f), unlerp);
        UpdateAlphaElement(ci, eDistance, ci.dotprogress * ci.objfadeprogress * ci.dockingfadeprogress * (1.0f - unlerp), 1, 0.5f);
        CMath::Unlerp(0.0f, 0.5f, CMath::Clamp(ci.triangleprogress, 0.0f, 0.5f), unlerp);
        UpdateAlphaElement(ci, eDistanceDropShadow, ci.dotprogress * ci.objfadeprogress * ci.dockingfadeprogress * 0.5f * (1.0f - unlerp), 0, 0.0f);
        if (ci.ViewDocking() && ci.triangleprogress < 0.5f)
            ci.SetEventUpdateDistance(1);
    }
}
}

namespace NRadEngine {

void ::NRadEngine::NRadGame::CR14StandardPOICS::UpdateArtPos(::NRadEngine::NRadGame::SR14StandardPOICI &ci)
{
    RepositionElement(ci, eLabel, ::NRadEngine::CMath::Lerp(ci.iconfadeprogress, ci.labelminpos, ci.labelmaxpos));
    RepositionElement(ci, eSpeechBubble, ::NRadEngine::CMath::Lerp(ci.speechbubbleposprogress, ci.speechbubbleminpos, ci.speechbubblemaxpos));
    RepositionElement(ci, eObjectiveIcon, ::NRadEngine::CMath::Lerp(ci.speechbubbleposprogress, ci.objectiveiconminpos, ci.objectiveiconmaxpos));
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateArtSize(SR14StandardPOICI &ci)
{
    ResizeElement(ci, eTriangle, CMath::Lerp(ci.triangleprogress, ci.triangleminsize, ci.trianglemaxsize));
    ResizeElement(ci, eDiamond, CMath::Lerp(ci.triangleprogress, ci.diamondminsize, ci.diamondmaxsize));
    ResizeElement(ci, eBackground, CMath::Lerp(ci.backgroundprogress, ci.backgroundminsize, ci.backgroundmaxsize));
    ResizeElement(ci, ePlaque, CMath::Lerp(ci.plaqueprogress, ci.plaqueminsize, ci.plaquemaxsize));
    ResizeElement(ci, eSpeechBubble, CMath::Lerp(ci.speechbubbleprogress, ci.speechbubbleminsize, ci.speechbubblemaxsize));
    ResizeElement(ci, eObjectiveIcon, CMath::Lerp(ci.speechbubbleprogress, ci.objectiveiconminsize, ci.objectiveiconmaxsize));
    ResizeElement(ci, eBottomEdgeLeft, CMath::Lerp(ci.bottomedgeprogress, ci.bottomedgeminsize, ci.bottomedgemaxsize));
    ResizeElement(ci, eBottomEdgeRight, CMath::Lerp(ci.bottomedgeprogress, ci.bottomedgeminsize, ci.bottomedgemaxsize));
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateCanvas(SR14StandardPOICI &ci, unsigned int enable)
{
    if (ci.CanvasEnabled() != enable) {
        ci.SetCanvasEnabled(enable);
        if (enable)
            ci.hcanvas.ComponentSystem<CCanvasUICS>()->DeferredEnableComponent(ci.hcanvas.Component(), eEnableComponent);
        else
            ci.hcanvas.ComponentSystem<CCanvasUICS>()->DeferredDisableComponent(ci.hcanvas.Component(), eEnableComponent);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateCanvasWidth(SR14StandardPOICI &ci)
{
    ci.canvaswidth = 512.0f;
    CScriptCS::MT *scriptcs = ci.hdocktoview.ComponentSystem<CScriptCS>();
    SCompactPoolHandle hscriptpool = ci.hdocktoview.Component();
    if (scriptcs->Enabled(hscriptpool)) {
        float mindistblend = scriptcs->Real(hscriptpool, RAD_SYM("min_dist_blend"));
        float attachprogress = scriptcs->Real(hscriptpool, RAD_SYM("attach_progress"));
        float blend = CMath::ExpBlend(mindistblend * attachprogress, 0.0f, 0.5f);
        ci.canvaswidth = CMath::Lerp(blend, ci.canvaswidth, 768.0f);
    }
    ci.hcanvas.ComponentSystem<CCanvasUICS>()->SetCanvasPixelSize(ci.hcanvas.Component(), ci.canvaswidth);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateDockingState(SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
    unsigned int isdocking = (cd.ActsAsHelper() && cd.objectiveinteractionrequirement == 1 && ci.IsObjective()) ||
        (cd.ObjectiveActsAsMarker() && ci.IsObjective() && hobjtracker.Valid() &&
         hobjtracker.ComponentSystem<CR14ObjectiveTrackerCS>()->MarkerVisible(ci.objectiveassociation, 0xffffffffffffffffULL));
    ci.SetViewDocking(isdocking);
    if (ci.ViewDocking() != ci.WasViewDocking()) {
        ci.SetWasViewDocking(ci.ViewDocking());
        ci.dockingfadetarget = ci.ViewDocking() ? 1.0f : 0.0f;
        ci.SetEventUpdateDocking(1);
        UpdateVisibilityStates(ci);
        CScriptCS::MT *scriptcs = ci.hdocktoview.ComponentSystem<CScriptCS>();
        SCompactPoolHandle hscriptpool = ci.hdocktoview.Component();
        if (ci.ViewDocking()) {
            scriptcs->DeferredEnableComponent(hscriptpool, eEnableComponent);
            if (ci.exfunctiondata.sentinel == 0)
                scriptcs->DeferredFunctionCall(hscriptpool, RAD_SYM("Enable"), &ci.exfunctiondata, &ci.exfunctiondata.mem, kEmptySymbol, kEmptySymbol, 0);
        } else {
            if (ci.exfunctiondata.sentinel == 0)
                scriptcs->DeferredFunctionCall(hscriptpool, RAD_SYM("Disable"), &ci.exfunctiondata, &ci.exfunctiondata.mem, kEmptySymbol, kEmptySymbol, 0);
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::UpdateDockingTrans(SR14StandardPOICI &ci) {
    if (CMath::FuzzyCmpEQ(ci.dotprogress, 0.0f, 4.76837158e-07f)) {
        ci.dockingfadeprogress = ci.dockingfadetarget;
    } else {
        float dt = gamespace->Clock()->TimeDelta();
        ci.dockingfadeprogress = StepToTarget(ci.dockingfadeprogress, ci.dockingfadetarget, dt * 2.66666675f, 1.0f);
    }
    ci.SetNeedAlphaUpdate(1);
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateIconState(SR14StandardPOICI &ci)
{
    ComputeIconTarget(ci);
    ci.SetEventUpdateIconFade(1);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateIconTrans(SR14StandardPOICI &ci)
{
    if (CMath::FuzzyCmpNE(ci.iconfadeprogress, ci.iconfadetarget, 4.76837158e-07f)) {
        if (CMath::FuzzyCmpEQ(ci.dotprogress, 0.0f, 4.76837158e-07f))
            ci.iconfadeprogress = ci.iconfadetarget;
        else
            ci.iconfadeprogress = StepToTarget(ci.iconfadeprogress, ci.iconfadetarget, 2.0f * gamespace->Clock()->TimeDelta(), 1.0f);
        ci.iconwidthplusmargin = (ci.speechbubblemaxsize.x + ci.edgemargin) * CMath::ExpBlend(ci.iconfadeprogress, 0.5f, 0.5f);
        UpdateSizeTrans(ci);
        ci.SetNeedAlphaUpdate(1);
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14StandardPOICS::UpdateInterIconTrans(SR14StandardPOICI &ci) {
    if (CMath::FuzzyCmpNE(ci.intericonfadeprogress, ci.intericonfadetarget, 4.76837158e-07f)) {
        if (CMath::FuzzyCmpEQ(ci.dotprogress, 0.0f, 4.76837158e-07f) || CMath::FuzzyCmpEQ(ci.iconfadeprogress, 0.0f, 4.76837158e-07f)) {
            ci.intericonfadeprogress = ci.intericonfadetarget;
        } else {
            float dt = gamespace->Clock()->TimeDelta();
            ci.intericonfadeprogress = StepToTarget(ci.intericonfadeprogress, ci.intericonfadetarget, dt * 2.66666675f, 1.0f);
        }
        ci.SetNeedAlphaUpdate(1);
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateObjectiveState(SR14StandardPOICI &ci, unsigned int forcestate, unsigned int newstate)
{
    unsigned int wasobjective = ci.IsObjective();
    ComputeObjectiveState(ci, forcestate, newstate);
    UpdateObjectiveTrans(ci);
    if (wasobjective != ci.IsObjective()) {
        UpdateIconState(ci);
        ci.SetEventUpdateObjFade(1);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateObjectiveTrans(SR14StandardPOICI &ci)
{
    if (CMath::FuzzyCmpEQ(ci.dotprogress, 0.0f, 4.76837158e-07f)) {
        ci.objfadeprogress = ci.objfadetarget;
    } else if (!(CMath::FuzzyCmpEQ(ci.objfadetarget, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(ci.objfadeprogress, 0.0f, 4.76837158e-07f) &&
                 CMath::FuzzyCmpEQ(ci.dotprogresstarget, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(ci.nametagprogress, 0.0f, 4.76837158e-07f))) {
        ci.objfadeprogress = StepToTarget(ci.objfadeprogress, ci.objfadetarget, 2.66666675f * gamespace->Clock()->TimeDelta(), 1.0f);
    }
    ci.currentcolor = CMath::Lerp(ci.objfadeprogress, kStandardColor, kObjectiveColor);
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    canvascs->SetColor(hcanvaspool, kElementNames[eBackground], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementClippedNames[eBackground], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementNames[eTriangle], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementClippedNames[eTriangle], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementNames[eDiamond], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementClippedNames[eDiamond], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementNames[ePlaque], ci.currentcolor);
    canvascs->SetColor(hcanvaspool, kElementClippedNames[ePlaque], ci.currentcolor);
    ci.SetNeedAlphaUpdate(1);
}
}

namespace NRadEngine { namespace NRadGame {

void CR14StandardPOICS::UpdatePOIState(SR14StandardPOICI &ci, unsigned int init)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];

    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14DialoguePOICS> &h = ci.hdialoguepoi;

    ::NRadEngine::NRadGame::CR14DialoguePOICS::MT *poics = h.ComponentSystem<::NRadEngine::NRadGame::CR14DialoguePOICS>();

    ::NRadEngine::SCompactPoolHandle hpoipool = h.Component();

    if (cd.flags.True(0x800)) {
        if (!ci.flags.True(0x400) && (ci.flags.True(0x200) || ci.flags.True(0x1000))) {
            if (!init)
                poics->DeferredEnableComponent(hpoipool, ::NRadEngine::eEnableComponent);
        } else {
            h.ComponentSystem<::NRadEngine::NRadGame::CR14DialoguePOICS>()->DeferredDisableComponent(h.Component(), ::NRadEngine::eEnableComponent);
        }
    }
}

}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateRetextTrans(SR14StandardPOICI &ci)
{
    if (CMath::FuzzyCmpEQ(ci.dotprogress, 0.0f, 4.76837158e-07f))
        ci.retextprogress = 1.0f;
    else
        ci.retextprogress = StepToTarget(ci.retextprogress, 1.0f, 2.0f * gamespace->Clock()->TimeDelta(), 1.0f);
    __int64 transitionlength = ci.transitiontext.Length();
    unsigned __int64 labellength = ci.labeltext.Length();
    __int64 initiallength = ci.transtextinitiallength;
    __int64 phase3 = labellength;
    __int64 phase1 = CMath::Abs(initiallength - phase3);
    float totalduration = (float)(initiallength + phase1 + phase3);
    float phase1percentage = (float)initiallength / totalduration;
    float phase2percentage = (float)(initiallength + phase1) / totalduration;
    if (ci.retextprogress <= phase1percentage) {
        float stringend = CMath::Clamp(ci.retextprogress, 0.0f, phase1percentage) / phase1percentage * (float)transitionlength;
        unsigned __int64 rounded = (unsigned __int64)CMath::Ceil(stringend);
        CFixedStringT<64> leftstr = kGarbleText.SubStringUTF8(0, rounded);
        float stringend2 = (float)transitionlength - stringend;
        CFixedStringT<64> rightstr = ci.transitiontext.SubStringUTF8(rounded, (unsigned __int64)CMath::Floor(stringend2) + rounded);
        ci.transitiontext = leftstr.Append(rightstr);
    } else if (ci.retextprogress <= phase2percentage) {
        float lerp;
        CMath::Unlerp(phase1percentage, phase2percentage, CMath::Clamp(ci.retextprogress, phase1percentage, phase2percentage), lerp);
        float stringend = CMath::Lerp(lerp, (float)transitionlength, (float)phase3);
        ci.transitiontext = kGarbleText.SubStringUTF8(0, (unsigned __int64)CMath::Round(stringend));
    } else {
        float lerp;
        CMath::Unlerp(phase2percentage, 1.0f, CMath::Clamp(ci.retextprogress, phase2percentage, 1.0f), lerp);
        float stringend = lerp * (float)transitionlength;
        unsigned __int64 rounded = (unsigned __int64)CMath::Ceil(stringend);
        CFixedStringT<64> leftstr = ci.labeltext.SubStringUTF8(0, rounded);
        float stringend2 = (float)transitionlength - stringend;
        CFixedStringT<64> rightstr = ci.transitiontext.SubStringUTF8(rounded, (unsigned __int64)CMath::Floor(stringend2) + rounded);
        ci.transitiontext = leftstr.Append(rightstr);
    }
    float lerp;
    CMath::Unlerp(phase1percentage, phase2percentage, CMath::Clamp(ci.retextprogress, phase1percentage, phase2percentage), lerp);
    float blend = CMath::ExpBlend(lerp, 0.0f, 0.5f);
    ci.textwidth = CMath::Lerp(blend, (float)ci.transtextinitiallength, (float)phase3) * 30.0f;
    UpdateSizeTrans(ci);
    ci.SetNeedAlphaUpdate(1);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateSizeTrans(SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
    float x = ci.textwidth + ci.edgemargin * 2.0f + ci.iconwidthplusmargin;
    ci.backgroundmaxsize.x = x;
    ci.plaquemaxsize.x = x;
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    float edgeleftpos = canvascs->ElementPosition(hcanvaspool, kElementNames[eBottomEdgeLeft], eCanvasSpace).x;
    float bgpos = canvascs->ElementPosition(hcanvaspool, kElementNames[eBackground], eCanvasSpace).x;
    ci.bottomedgemaxsize.x = ci.backgroundmaxsize.x * 0.5f - CMath::Abs(edgeleftpos - bgpos) * (!cd.PlaqueOnly() ? 1.0f : 0.0f);
    ci.speechbubblemaxpos.x = ci.speechbubblemaxsize.x * 0.5f + (bgpos - ci.backgroundmaxsize.x * 0.5f) + ci.edgemargin;
    ci.objectiveiconmaxpos = C2Vector(ci.speechbubblemaxpos.x, ci.objectiveiconmaxpos.y);
    ci.SetNeedSizeUpdate(1);
    ci.SetNeedPosUpdate(1);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateTextState(NRadGame::SR14StandardPOICI &ci)
{
    const NRadGame::CR14DialoguePOICS::MT *dialogue = ci.hdialoguepoi.ComponentSystem<NRadGame::CR14DialoguePOICS>();
    if (ci.labeltext.Compare(dialogue->Text(ci.hdialoguepoi.Component()), 1)) {
        SetTextToNew(ci);
        ci.retextprogress = 0.0f;
        ci.SetEventUpdateRetext(1);
        ci.SetEventUpdateText(1);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateVisibilityStates(SR14StandardPOICI &ci)
{
    ComputeVisibilityTargets(ci);
    EnableRelatedComponents(ci, 1);
    ci.SetEventUpdateVisibility(1);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::UpdateVisibilityTrans(SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
    float dt = GameSpaceClock()->TimeDelta();
    unsigned int dotdone = CMath::FuzzyCmpEQ(ci.dotprogress, ci.dotprogresstarget, 4.76837158e-07f);
    unsigned int nametagdone = CMath::FuzzyCmpEQ(ci.nametagprogress, ci.nametagprogresstarget, 4.76837158e-07f);
    if (dotdone && nametagdone)
        return;
    if (cd.PlaqueOnly() && CMath::FuzzyCmpEQ(ci.nametagprogress, 0.0f, 4.76837158e-07f)) {
        ci.dotprogress = ci.dotprogresstarget;
    } else {
        float b = CMath::FuzzyCmpEQ(ci.nametagprogress, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(ci.dotprogresstarget, 0.0f, 4.76837158e-07f) ? 1.5f : 0.0f;
        float a = CMath::FuzzyCmpEQ(ci.dotprogresstarget, 1.0f, 4.76837158e-07f) ? 1.0f : 0.0f;
        float stepchange = dt * 2.66666675f * CMath::Max(b, a);
        ci.dotprogress = StepToTarget(ci.dotprogress, ci.dotprogresstarget, stepchange, 1.0f);
    }
    {
        float b = CMath::FuzzyCmpEQ(ci.nametagprogresstarget, 1.0f, 4.76837158e-07f) && CMath::FuzzyCmpEQ(ci.dotprogress, 1.0f, 4.76837158e-07f) ? 1.0f : 0.0f;
        float a = CMath::FuzzyCmpEQ(ci.nametagprogresstarget, 0.0f, 4.76837158e-07f) ? 1.5f : 0.0f;
        float stepchange = dt * 1.0f * CMath::Max(b, a);
        ci.nametagprogress = StepToTarget(ci.nametagprogress, ci.nametagprogresstarget, stepchange, 1.0f);
    }
    {
        float unlerp;
        CMath::Unlerp(0.15f, 0.4f, CMath::Clamp(ci.nametagprogress, 0.15f, 0.4f), unlerp);
        ci.triangleprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
    }
    {
        float unlerp;
        CMath::Unlerp(0.4f, 0.65f, CMath::Clamp(ci.nametagprogress, 0.4f, 0.65f), unlerp);
        ci.bottomedgeprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
        ci.backgroundprogress = ci.bottomedgeprogress;
    }
    {
        float unlerp;
        CMath::Unlerp(0.5f, 0.75f, CMath::Clamp(ci.nametagprogress, 0.5f, 0.75f), unlerp);
        ci.plaqueprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
    }
    {
        float unlerp;
        CMath::Unlerp(0.5f, 0.65f, CMath::Clamp(ci.nametagprogress, 0.5f, 0.65f), unlerp);
        ci.labelprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
    }
    {
        float unlerp;
        CMath::Unlerp(0.25f, 0.4f, CMath::Clamp(ci.nametagprogress, 0.25f, 0.4f), unlerp);
        ci.speechbubbleprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
    }
    {
        float unlerp;
        CMath::Unlerp(0.45f, 0.7f, CMath::Clamp(ci.nametagprogress, 0.45f, 0.7f), unlerp);
        ci.speechbubbleposprogress = CMath::ExpBlend(unlerp, 0.5f, 0.5f);
    }
    ci.SetNeedSizeUpdate(1);
    ci.SetNeedPosUpdate(1);
    ci.SetNeedAlphaUpdate(1);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateDistance(SR14StandardPOICI &ci)
{
    const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
    if (!(((cd.ActsAsHelper() && cd.objectiveinteractionrequirement == 1) || cd.ObjectiveActsAsMarker()) && ci.IsObjective() && ci.triangleprogress < 0.5f))
        ci.SetEventUpdateDistance(0);
    C3Vector playerpos = hplayertf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(hplayertf.Component()).T();
    C3Vector poipos = ci.hbillboardtf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.hbillboardtf.Component()).T();
    unsigned __int64 dist = (unsigned __int64)CMath::Ceil((playerpos - poipos).Mag());
    CFixedStringT<64> distancestring;
    distancestring.SPrintF("%llum", dist);
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    canvascs->SetText(hcanvaspool, kElementNames[eDistance], distancestring.Ascii());
    canvascs->SetText(hcanvaspool, kElementClippedNames[eDistance], distancestring.Ascii());
    float x = distancestring.Length() * 15.0f + 10.0f;
    ResizeElement(ci, eDistanceDropShadow, C2Vector(x, canvascs->ElementSize(hcanvaspool, kElementNames[eDistanceDropShadow], eCanvasSpace).y));
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateDocking(SR14StandardPOICI &ci)
{
    if (ci.dockingfadeprogress == ci.dockingfadetarget)
        ci.SetEventUpdateDocking(0);
    UpdateDockingTrans(ci);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateIconFade(SR14StandardPOICI &ci)
{
    unsigned int icondone = ci.iconfadeprogress == ci.iconfadetarget;
    unsigned int intericondone = ci.intericonfadeprogress == ci.intericonfadetarget;
    if (icondone && intericondone)
        ci.SetEventUpdateIconFade(0);
    UpdateInterIconTrans(ci);
    UpdateIconTrans(ci);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateObjFade(SR14StandardPOICI &ci)
{
    if (ci.objfadeprogress == ci.objfadetarget)
        ci.SetEventUpdateObjFade(0);
    UpdateObjectiveTrans(ci);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateRetext(SR14StandardPOICI &ci)
{
    if (ci.retextprogress >= 1.0f)
        ci.SetEventUpdateRetext(0);
    UpdateRetextTrans(ci);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventInternalUpdateText(SR14StandardPOICI &ci)
{
    if (ci.retextprogress >= 1.0f && ci.labelprogress >= 1.0f)
        ci.SetEventUpdateText(0);
    CFixedStringT<64> str;
    if (CMath::FuzzyCmpEQ(ci.retextprogress, 1.0f, 4.76837158e-07f)) {
        unsigned __int64 endindex = (unsigned __int64)CMath::Round(ci.labeltext.Length() * ci.labelprogress);
        str = ci.labeltext.SubStringUTF8(0, endindex);
    } else {
        str = ci.transitiontext;
    }
    CCanvasUICS::MT *canvascs = ci.hcanvas.ComponentSystem<CCanvasUICS>();
    SCompactPoolHandle hcanvaspool = ci.hcanvas.Component();
    canvascs->SetText(hcanvaspool, kElementNames[eLabel], str.Ascii());
    canvascs->SetText(hcanvaspool, kElementClippedNames[eLabel], str.Ascii());
}
}

namespace NRadEngine {

void NRadGame::CR14StandardPOICS::EventInternalUpdateVisibility(SR14StandardPOICI &ci)
{
    CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
    SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
    unsigned int reqmet = (ci.ViewDocking() && poics->Enabled(hpoipool)) || poics->Visible(hpoipool) || poics->Active(hpoipool) || ci.dotprogress > 0.0f;
    UpdateCanvas(ci, reqmet);
    UpdateVisibilityTrans(ci);
    UpdateCanvasWidth(ci);
    UpdateArt(ci);
    if (!reqmet) {
        ci.SetEventUpdateVisibility(0);
        EnableRelatedComponents(ci, 0);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventPOISetColorObjective(SR14StandardPOICI &ci)
{
    UpdateObjectiveState(ci, 1, 1);
    ci.SetEventPOISetColorObjective(0);
}
}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::EventPOISetColorStandard(SR14StandardPOICI &ci)
{
    UpdateObjectiveState(ci, 1, 0);
    ci.SetEventPOISetColorStandard(0);
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14StandardPOICS::EventCB(const SComponentEvent &e)
{
    if (e.name == kDelegateEvents[0]) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14StandardPOICI &ci = components.entries[i];
            const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
            unsigned int needsinteraction = cd.objectiveinteractionrequirement == 1 && !ci.ObjectiveInteractionReqMet();
            if (needsinteraction && e.nodeid == cd.parent.NodeID() && e.component == cd.parenttouch) {
                ci.SetObjectiveInteractionReqMet(1);
                UpdateObjectiveState(ci, 0, 0);
            }
        }
    } else if (e.name == kDelegateEvents[1] || e.name == kDelegateEvents[2]) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14StandardPOICI &ci = components.entries[i];
            const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
            if (e.nodeid == cd.poi.NodeID() && e.component == RAD_SYM("R14DialoguePOI")) {
                UpdateActiveReportState(ci);
                if (cd.objectiveinteractionrequirement == 2 && !ci.ObjectiveInteractionReqMet()) {
                    ci.SetObjectiveInteractionReqMet(1);
                    UpdateObjectiveState(ci, 0, 0);
                }
            }
            UpdateVisibilityStates(ci);
            ci.SetEventUpdateText(1);
        }
    } else if (e.name == kDelegateEvents[3] || e.name == kDelegateEvents[4]) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14StandardPOICI &ci = components.entries[i];
            const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
            if (e.nodeid == cd.poi.NodeID() && e.component == RAD_SYM("R14DialoguePOI")) {
                UpdateVisibilityStates(ci);
                ci.SetEventUpdateText(1);
            }
        }
    } else if (e.name == kEventSetColorStandard) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14StandardPOICI &ci = components.entries[i];
            const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
            if (e.nodeid == cd.poi.NodeID())
                UpdateObjectiveState(ci, 1, 0);
        }
    } else if (e.name == kEventSetColorObjective) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SR14StandardPOICI &ci = components.entries[i];
            const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
            if (e.nodeid == cd.poi.NodeID())
                UpdateObjectiveState(ci, 1, 1);
        }
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14StandardPOICS::SaveLoadInternal(CGameSaveStream &s) {
    CncaGame &game = *gamespace->GetST()->Game();
    int erval = SaveLoadComponentInstances(s, components);
    if (erval != 0)
        return erval;
    hobjtracker.SaveLoad(s, game);
    hplayertf.SaveLoad(s, game);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StandardPOICS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14StandardPOICS::EnableRelatedComponents(::NRadEngine::NRadGame::SR14StandardPOICI &ci, unsigned int enable)
{
    if (enable) {
        if (!ci.flags.True(0x2000)) {
            ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> &handle = ci.hparentbillboard;
            ::NRadEngine::SCompactPoolHandle h = handle.comp;
            if (handle.transerable) {
                ::NRadEngine::CBillboardCS::MT *cs = handle.ComponentSystem<::NRadEngine::CBillboardCS>();
                if (cs) {
                    ::NRadEngine::SActorGUID actor(handle.gamespace, handle.actor);
                    ::NRadEngine::SActorGUID current = handle.game->CurrentActorGUID(actor);
                    h = cs->Component(current.actor, handle.compname);
                }
            }
            handle.ComponentSystem<::NRadEngine::CBillboardCS>()->DeferredEnableComponent(h, ::NRadEngine::eEnableComponent);
        }
        if (!ci.flags.True(0x4000)) {
            ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> &handle = ci.hlocalbillboard;
            ::NRadEngine::SCompactPoolHandle h = handle.comp;
            if (handle.transerable) {
                ::NRadEngine::CBillboardCS::MT *cs = handle.ComponentSystem<::NRadEngine::CBillboardCS>();
                if (cs) {
                    ::NRadEngine::SActorGUID actor(handle.gamespace, handle.actor);
                    ::NRadEngine::SActorGUID current = handle.game->CurrentActorGUID(actor);
                    h = cs->Component(current.actor, handle.compname);
                }
            }
            handle.ComponentSystem<::NRadEngine::CBillboardCS>()->DeferredEnableComponent(h, ::NRadEngine::eEnableComponent);
        }
    } else {
        if (!ci.flags.True(0x2000)) {
            ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> &handle = ci.hparentbillboard;
            ::NRadEngine::SCompactPoolHandle h = handle.comp;
            if (handle.transerable) {
                ::NRadEngine::CBillboardCS::MT *cs = handle.ComponentSystem<::NRadEngine::CBillboardCS>();
                if (cs) {
                    ::NRadEngine::SActorGUID actor(handle.gamespace, handle.actor);
                    ::NRadEngine::SActorGUID current = handle.game->CurrentActorGUID(actor);
                    h = cs->Component(current.actor, handle.compname);
                }
            }
            handle.ComponentSystem<::NRadEngine::CBillboardCS>()->DeferredDisableComponent(h, ::NRadEngine::eEnableComponent);
        }
        if (!ci.flags.True(0x4000)) {
            ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> &handle = ci.hlocalbillboard;
            ::NRadEngine::SCompactPoolHandle h = handle.comp;
            if (handle.transerable) {
                ::NRadEngine::CBillboardCS::MT *cs = handle.ComponentSystem<::NRadEngine::CBillboardCS>();
                if (cs) {
                    ::NRadEngine::SActorGUID actor(handle.gamespace, handle.actor);
                    ::NRadEngine::SActorGUID current = handle.game->CurrentActorGUID(actor);
                    h = cs->Component(current.actor, handle.compname);
                }
            }
            handle.ComponentSystem<::NRadEngine::CBillboardCS>()->DeferredDisableComponent(h, ::NRadEngine::eEnableComponent);
        }
    }
}
}

namespace NRadEngine {
NRadGame::CR14StandardPOICS::CR14StandardPOICS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0), eventcbhandle(0xffffffffffffffffULL) {}
}

namespace NRadEngine { namespace NRadGame {
CR14StandardPOICS::~CR14StandardPOICS() {}
}}

namespace NRadEngine {
int NRadGame::CR14StandardPOICS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    deferredevents.Initialize(datatable->Used() + 1);
    if (!CGlobal<CR14Game>(nullptr)->Multiplayer()) {
        hobjtracker.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
        if (!hobjtracker.Valid())
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOI in gamespace '%s' unable to find player objectivetracker.", gamespace->LevelNameStr()); } while (0);
    }
    hplayertf.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayertf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOI in gamespace '%s' unable to find player transform.", gamespace->LevelNameStr()); } while (0);
    SInitPOICI compinit;
    compinit.canvascs = gamespace->FindComponentSystemMT<CCanvasUICS>();
    if (!compinit.canvascs)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No canvases detected in level '%s', so StandardPOI won't work", gamespace->LevelNameStr()); } while (0);
    compinit.billboardcs = gamespace->FindComponentSystemMT<CBillboardCS>();
    if (!compinit.billboardcs)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No billboards detected in level '%s', so StandardPOI won't work", gamespace->LevelNameStr()); } while (0);
    erval = InitializeComponentsFromData(datatable, components, &CR14StandardPOICS::InitStandardPOICI, &compinit);
    if (erval != 0)
        return erval;
    eventcbhandle = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14StandardPOICS, &CR14StandardPOICS::EventCB>(this, kEmptySymbol);
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14StandardPOICS::InitializePostScript()
{
    CR14SmoothAttacherCS::MT *attachercs = gamespace->FindComponentSystemMT<CR14SmoothAttacherCS>();
    if (!attachercs)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SmoothAttacherCS not found in gamespace '%s' for R14StandardPOI.", gamespace->LevelNameStr()); } while (0);
    for (unsigned short compidx = 0; compidx < components.numitems; ++compidx) {
        SR14StandardPOICI &ci = components.entries[compidx];
        const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.hdocktoview.Find(gamespace, cd.lookup.actornodeid, kDockToViewName);
        if (!ci.hdocktoview.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
                cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.lookup.actornodeid.String(), kDockToViewName.String()); } while (0);
            continue;
        }
        ci.hsmoothattach.Find(gamespace, cd.billboard.NodeID(), kSmoothAttachName);
        if (!ci.hsmoothattach.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14StandardPOICI cannot find another actor/component:\n\tSource Actor: %s\n\tSource Component: %s\n\tTarget Actor: %s\n\tTarget Component: %s",
                cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.billboard.NodeID().String(), kSmoothAttachName.String()); } while (0);
            continue;
        }
        UpdateCanvasWidth(ci);
        if (cd.AttachToActor()) {
            SCompactPoolHandle hattacherpool = ci.hsmoothattach.Component();
            attachercs->DeferredEnableComponent(hattacherpool, eEnableComponent);
            attachercs->DeferredSetParent(hattacherpool, cd.parent.NodeID(), cd.parentphys, cd.parenttf);
        }
        UpdatePOIState(ci, 1);
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14StandardPOICS::Shutdown()
{
    if (eventcbhandle != (unsigned __int64)-1) {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventcbhandle);
        eventcbhandle = (unsigned __int64)-1;
    }
    deferredevents.Shutdown();
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
void NRadGame::CR14StandardPOICS::Update()
{
    TaskedUpdate(&CR14StandardPOICS::UpdatePOIMT, components.numenabled, 1, "CR14StandardPOICS");
    SComponentEvent compevent;
    while (deferredevents.Pop(compevent))
        gamespace->SendComponentEventGlobal(compevent);
}
}

namespace NRadEngine {

void NRadGame::CR14StandardPOICS::UpdatePOIMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        CR14ObjectiveTrackerCS::MT *trackercs = hobjtracker.ComponentSystem<CR14ObjectiveTrackerCS>();
        SR14StandardPOICI &ci = components.entries[i];
        const SR14StandardPOICD::SProperties &cd = (*datatable)[ci.dataidx];
        CR14DialoguePOICS::MT *poics = ci.hdialoguepoi.ComponentSystem<CR14DialoguePOICS>();
        SCompactPoolHandle hpoipool = ci.hdialoguepoi.Component();
        if (ci.hparentsocketplug.Valid()) {
            CR14SocketPlugCS::MT *plugcs = ci.hparentsocketplug.ComponentSystem<CR14SocketPlugCS>();
            SCompactPoolHandle hplugpool = ci.hparentsocketplug.Component();
            unsigned int linked = plugcs->Linked(hplugpool);
            if (ci.Socketed() != linked) {
                ci.SetSocketed(linked);
                UpdatePOIState(ci, 0);
            }
        }
        {
            unsigned __int64 numreports = poics->NumUnfinishedReports(hpoipool);
            CFixedStringT<64> poitext(poics->Text(hpoipool));
            if (numreports != ci.numreports || poitext.Compare(ci.poitext.Ascii(), 1) != 0) {
                ci.numreports = numreports;
                ci.poitext = poitext;
                UpdateActiveReportState(ci);
                UpdateIconState(ci);
                UpdateTextState(ci);
            }
        }
        if (ci.objectivestate != 3 && poics->Enabled(hpoipool) && trackercs) {
            unsigned int useassociation = ci.UseObjectiveAssociation() && ci.objectiveassociation != kEmptySymbol;
            CR14ObjectiveTrackerCS::SExpressionData exprdata;
            trackercs->FillExpression(exprdata, ci.objectiveassociation);
            unsigned int isobjective = useassociation && exprdata.active && (exprdata.uivisible || !cd.RequiresVisibleInArmComputer());
            switch (ci.objectivestate) {
            case 0:
                if (useassociation)
                    ci.objectivestate = 1;
                else
                    ci.objectivestate = 3;
                break;
            case 1:
                if (isobjective) {
                    ci.objectivestate = 2;
                    UpdateObjectiveState(ci, 0, 0);
                }
                break;
            case 2:
                if (!isobjective) {
                    ci.objectivestate = 0;
                    UpdateObjectiveState(ci, 0, 0);
                }
                break;
            }
        }
        if (ci.dockingstate != 3) {
            unsigned int useassociation = ci.UseObjectiveAssociation() && ci.objectiveassociation != kEmptySymbol;
            unsigned int ishelper = cd.ActsAsHelper() && cd.objectiveinteractionrequirement == 1;
            unsigned int candock = (cd.ObjectiveActsAsMarker() || ishelper) && useassociation;
            if (trackercs) {
                CR14ObjectiveTrackerCS::SExpressionData exprdata;
                trackercs->FillExpression(exprdata, ci.objectiveassociation);
                unsigned int isdocking = (ci.IsObjective() && exprdata.markervisible && cd.ObjectiveActsAsMarker()) || (ishelper && ci.IsObjective());
                switch (ci.dockingstate) {
                case 0:
                    if (candock)
                        ci.dockingstate = 1;
                    else
                        ci.dockingstate = 3;
                    break;
                case 1:
                    if (isdocking) {
                        ci.dockingstate = 2;
                        UpdateDockingState(ci);
                    }
                    break;
                case 2:
                    if (!isdocking) {
                        ci.dockingstate = 0;
                        UpdateDockingState(ci);
                    }
                    break;
                }
            }
        }
        if (ci.poiknownstate != 1 && trackercs) {
            CR14ObjectiveTrackerCS::SExpressionData exprdata;
            trackercs->FillExpression(exprdata, cd.knownstateobjective);
            if (exprdata.complete) {
                ci.poiknownstate = 1;
                if (cd.ClearReportsOnKnown())
                    poics->DeferredRemoveAllReports(hpoipool);
                poics->DeferredSetText(hpoipool, cd.knownstatelabel.Ascii());
                UpdateTextState(ci);
                for (unsigned __int64 reportidx = 0; reportidx < cd.reportdata.Used(); ++reportidx) {
                    const SR14StandardPOICD::SR14KnownReportData &report = cd.reportdata[reportidx];
                    if (report.idtext.Length() > 0)
                        poics->DeferredAddReport(hpoipool, report.scenename, report.idtext.Ascii());
                }
            }
        }
        if (cd.AttachToActor()) {
            CPhysicsCS::MT *physcs = ci.hparentphys.ComponentSystem<CPhysicsCS>();
            SCompactPoolHandle hphyspool = ci.hparentphys.Component();
            unsigned int enabled = physcs->Enabled(hphyspool);
            if (enabled != ci.ParentPhysicsEnabled()) {
                ci.SetParentPhysicsEnabled(enabled);
                UpdatePOIState(ci, 0);
            }
        }
        if (ci.EventUpdateDistance())
            EventInternalUpdateDistance(ci);
        if (ci.EventUpdateDocking())
            EventInternalUpdateDocking(ci);
        if (ci.EventUpdateIconFade())
            EventInternalUpdateIconFade(ci);
        if (ci.EventUpdateObjFade())
            EventInternalUpdateObjFade(ci);
        if (ci.EventUpdateRetext())
            EventInternalUpdateRetext(ci);
        if (ci.EventUpdateText())
            EventInternalUpdateText(ci);
        if (ci.EventUpdateVisibility())
            EventInternalUpdateVisibility(ci);
        if (ci.EventPOISetColorObjective())
            EventPOISetColorObjective(ci);
        if (ci.EventPOISetColorStandard())
            EventPOISetColorStandard(ci);
    }
}
}

namespace NRadEngine {
void ::NRadEngine::NRadGame::CR14StandardPOICS::EnableObjectiveAssociation(::NRadEngine::SCompactPoolHandle hpool, unsigned int enable, ::NRadEngine::CSymbol64 objective)
{
    ::NRadEngine::NRadGame::SR14StandardPOICI &ci = components.Get(hpool);
    ci.flags.SetTo(0x8000, enable);
    if (enable && objective != kEmptySymbol)
        ci.objectiveassociation = objective;
}
}
