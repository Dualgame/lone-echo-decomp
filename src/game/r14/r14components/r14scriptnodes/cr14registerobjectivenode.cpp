#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/script/scriptutils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/r14scriptnodes/cr14registerobjectivenode.h"
#include "game/r14/r14utils/cr14utils.h"
#include <limits>
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RegisterObjectiveNode::CR14RegisterObjectiveNode() {}
namespace NRadEngine {
namespace NRadGame {
void CR14RegisterObjectiveNode::Enter(const SR14RegisterObjectiveNodeData &data)
{
    CComponentHandle<CR14ObjectiveTrackerCS> objtracker;
    objtracker.Find(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!objtracker.Valid()) {
        do {
            CFixedStringT<256> actorname_(RAD_SYM("player").String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14RegisterObjectiveNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("R14ObjectiveTracker").String());
            } while (0);
        } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *objtrackercs = objtracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    CR14ObjectiveTrackerCS::SObjectiveFixedData newobj;
    newobj.flags = 0;
    newobj.name = data.objectivename;
    newobj.uipriority = (unsigned int)data.uipriority;
    newobj.type = (CR14ObjectiveTrackerCS::EObjectiveType)data.objectivetype;
    newobj.parentprimary = newobj.type == CR14ObjectiveTrackerCS::eSecondary ? data.parent : kEmptySymbol;
    newobj.flags.SetTo(1u, data.haslegacyid, 0);
    newobj.legacyid = (unsigned int)data.legacyid;
    newobj.flags.SetTo(4u, data.showincomputer, 0);
    newobj.flags.SetTo(0x800u, data.armcomputerrequiresnode, 0);
    newobj.flags.SetTo(2u, data.reversible, 0);
    newobj.flags.SetTo(8u, data.requirecompleteexpression, 0);
    newobj.flags.SetTo(0x10u, data.requiredependencies, 0);
    newobj.flags.SetTo(0x20u, data.requirecompletenode, 0);
    newobj.flags.SetTo(0x40u, data.requireactive, 0);
    newobj.flags.SetTo(0x80u, data.showwhennode, 0);
    if (data.showwhenparentshown && data.objectivetype != CR14ObjectiveTrackerCS::eSecondary)
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ CR14RegisterObjectiveNode: Objective requires parent to be active, but is not a secondary! ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tScript Level:     %s\n\tObjective:        %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.objectivename.String());
        } while (0);
    if (data.showwhenparentshown && data.parent == kEmptySymbol)
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ CR14RegisterObjectiveNode: Objective requires parent to be active, but has no parent set! ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tScript Level:     %s\n\tObjective:        %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.objectivename.String());
        } while (0);
    newobj.flags.SetTo(0x200u, data.showmarkerbydefault, 0);
    newobj.flags.SetTo(0x400u, data.onlyshowifincomputer, 0);
    switch (data.markerlod) {
    case 0:
        newobj.markerlodrange = std::numeric_limits<float>::infinity();
        break;
    case 1:
        newobj.markerlodrange = 5.0f;
        break;
    case 2:
        newobj.markerlodrange = 25.0f;
        break;
    case 3:
        newobj.markerlodrange = 50.0f;
        break;
    case 4:
        newobj.markerlodrange = data.markerlodrange;
        break;
    }
    CFixedTable<CSymbol64, 10> symbolcompletedeps;
    if (data.requiredependencies) {
        for (unsigned __int64 i = 0, used = data.completedependencies.Used(); i < used; ++i)
            symbolcompletedeps.Grow(data.completedependencies[i].objectivename);
    }
    CFixedTable<CSymbol64, 10> symbolactiverequirescomplete;
    if (data.showwhendependencies) {
        for (unsigned __int64 i = 0, used = data.showdependencies.Used(); i < used; ++i)
            symbolactiverequirescomplete.Grow(data.showdependencies[i].objectivename);
    }
    CFixedTable<CSymbol64, 11> symbolactiverequiresactive;
    for (unsigned __int64 i = 0, used = data.activerequiresactive.Used(); i < used; ++i)
        symbolactiverequiresactive.Grow(data.activerequiresactive[i].objectivename);
    if (data.showwhenparentshown)
        symbolactiverequiresactive.Grow(newobj.parentprimary);
    objtrackercs->GetST()->RegisterObjective(newobj, data.title, data.description, symbolcompletedeps, symbolactiverequirescomplete, symbolactiverequiresactive);
    const CR14ObjectiveTrackerCS::EMarkerType markertype = (CR14ObjectiveTrackerCS::EMarkerType)data.defaultmarkertarget;
    if (markertype == CR14ObjectiveTrackerCS::eMarkerActorTransform) {
        CComponentHandle<CTransformCS> targettransform;
        targettransform.Find(GameSpaceMT(kEmptySymbol), data.defaultmarkeractor, data.defaultmarkercompname);
        if (targettransform.Valid())
            objtrackercs->GetST()->SetMarker(newobj.name, (unsigned __int64)-1, markertype, targettransform);
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ CR14RegisterObjectiveNode set marker to invalid transform ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tScript Level:     %s\n\tObjective:        %s\n\tTransform:        %s\n\tActor:            %s\n",
                                    context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), newobj.name.String(), data.defaultmarkercompname.String(), data.defaultmarkeractor.String());
            } while (0);
    }
}
}
}

void NRadEngine::NRadGame::CR14RegisterObjectiveNode::Exit(const ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14RegisterObjectiveNode::Update(const ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData &) { return 0; }
