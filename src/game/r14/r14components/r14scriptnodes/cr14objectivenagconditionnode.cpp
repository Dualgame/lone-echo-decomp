#include "game/r14/r14components/r14scriptnodes/cr14objectivenagconditionnode.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "engine/libs/components/cdialoguecs2.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/simulation/cclock.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ObjectiveNagConditionNode::CR14ObjectiveNagConditionNode() {}
void NRadEngine::NRadGame::CR14ObjectiveNagConditionNode::Enter(const ::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData &) {}

void NRadEngine::NRadGame::CR14ObjectiveNagConditionNode::Exit(const ::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14ObjectiveNagConditionNode::Update(const SR14ObjectiveNagConditionNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ObjectiveNagConditionNode can't find objective tracker on the player!");
        } while (0);
        return -1;
    }
    CR14ObjectiveTrackerCS::MT *tracker = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    unsigned int nag = 1;
    nag = nag && tracker->ObjectiveActive(data.objectivename, (unsigned __int64)-1);
    nag = nag && !tracker->ObjectiveComplete(data.objectivename, (unsigned __int64)-1);
    const unsigned __int64 timesnagged = tracker->TimesNagged(data.objectivename);
    nag = nag && (data.maxnags == 0 || timesnagged < data.maxnags);
    const float timeactive = tracker->TimeActive(data.objectivename);
    if (timesnagged == 0) {
        nag = nag && timeactive > data.initialdelay;
    } else {
        const float timesincenag = tracker->TimeSinceNag(data.objectivename);
        const float nagdelay = data.timebetweennags + timesnagged * data.timebetweengrowth;
        nag = nag && timesincenag >= nagdelay;
    }
    if (nag && data.requiretimesincedialogue) {
        CComponentHandle<CDialogue2CS> hdialogue;
        hdialogue.Find(GameSpaceMT(kEmptySymbol), data.dialogueactor, kEmptySymbol);
        if (hdialogue.Valid()) {
            CDialogue2CS::MT *dialoguecs = hdialogue.ComponentSystem<CDialogue2CS>();
            const unsigned __int64 lastdialogue = dialoguecs->TimeSinceLastDialogue(hdialogue.Component());
            const unsigned __int64 now = dialoguecs->GameSpaceClock()->TotalUnpausedTime();
            const float timesincedialogue = lastdialogue == 0 ? 0.0f : (now - lastdialogue) * 0.000001f;
            nag = timesincedialogue >= data.timesincedialogue;
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ObjectiveNagConditionNode couldn't find valid dialogue component on actor %s",
                                    data.dialogueactor.String());
            } while (0);
        }
    }
    nag = nag && data.nagcondition;
    if (nag) {
        tracker->DeferredIncreaseTimesNagged(data.objectivename);
        return 0;
    }
    return -1;
}
}}
