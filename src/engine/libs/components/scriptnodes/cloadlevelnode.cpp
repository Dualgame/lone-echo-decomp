#include "engine/libs/components/scriptnodes/cloadlevelnode.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/game/clevelloadset.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CLoadLevelNode::CLoadLevelNode() : beganlevelload(0) {}

namespace NRadEngine {
void CLoadLevelNode::Enter(const SLoadLevelNodeData &data) {
    beganlevelload = 0;
    nodedata = &data;
    for (unsigned __int64 ilevel = 0, iused = data.levels.Used(); ilevel < iused; ++ilevel) {
        if (data.levels[ilevel].levelname == kEmptySymbol) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "LoadLevelNode loading a level with empty name\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                                context->script->name.String(), context->currentnode); } while (0);
        }
    }
    RegisterExclusiveUpdate(&CLoadLevelNode::UpdateExclusive, eExclusiveUpdatePriorityLevelLoad);
}
}

void NRadEngine::CLoadLevelNode::Exit(const ::NRadEngine::SLoadLevelNodeData &) {}

namespace NRadEngine {
unsigned int CLoadLevelNode::Update(const SLoadLevelNodeData &data) {
    unsigned int running = 0;
    if (GameSpaceMT(kEmptySymbol)->ShuttingDown())
        return 0;
    if (!beganlevelload) {
        running = 1;
    } else if (data.waitonload) {
        if (data.waitonactiveonly)
            running = GameSpaceMT(kEmptySymbol)->LoadingActiveLevels();
        else
            running = GameSpaceMT(kEmptySymbol)->LoadingLevels();
    }
    return running;
}
}

namespace NRadEngine {
void CLoadLevelNode::UpdateExclusive() {
    beganlevelload = 1;
    CLevelLoadSet loadset;
    loadset.CFixedTable<SLevelLoad, 32>::Append(nodedata->levels);
    CncaGameSpace *gamespace = GameSpaceMT(kEmptySymbol)->GetST();
    if (nodedata->operation == 0)
        gamespace->LoadLevelSet(loadset);
    else if (nodedata->operation == 1)
        gamespace->PushLevelSet(loadset);
    else if (nodedata->operation == 2)
        gamespace->PopLevelSet();
}
}
