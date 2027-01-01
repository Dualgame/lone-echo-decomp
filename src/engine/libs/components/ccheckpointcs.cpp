#include "components/ccheckpointcs.h"
#include "components/ceventcs.h"
#include "containers/ccompactpool.h"
#include "events/cevent.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
CCheckpointCS::CCheckpointCS(const CComponentSystemInit &init) : CEventCS(init) {}
}

namespace NRadEngine {
CCheckpointCS::~CCheckpointCS() {}
}
namespace NRadEngine {
int CCheckpointCS::Initialize()
{
    RAD_CHECK_RETURN(CEventCS::Initialize());
    CncaGame *game = gamespace->GetST()->Game();
    CSymbol64 activecheckpoint = game->ActiveCheckpoint();
    if (activecheckpoint == kEmptySymbol && checkpointdata->primarycheckpoint != kEmptySymbol) {
        activecheckpoint = checkpointdata->primarycheckpoint;
        gamespace->SetActiveCheckpoint(checkpointdata->primarycheckpoint);
        game->SetActiveCheckpoint(gamespace->LevelName(), checkpointdata->primarycheckpoint);
    }
    if (activecheckpoint != kEmptySymbol && gamespace->LevelName() == game->ActiveCheckpointGamespace()) {
        unsigned int found = 0;
        unsigned int enabled = 0;
        for (unsigned __int64 i = 0; i < components.numitems; ++i) {
            CSymbol64 name = data->eventdatatable[components.entries[i].dataidx].lookup.name;
            if (name == activecheckpoint) {
                found = 1;
                enabled = i < components.numenabled ? 1 : 0;
                break;
            }
        }
        if (!found)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Attempting to load checkpoint '%s' from level '%s', but there is no checkpoint with than name in the level.", activecheckpoint.String(), gamespace->LevelName().String()); } while (0);
        else if (!enabled)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Attempting to load checkpoint '%s' from level '%s', but that checkpoint is disabled.", activecheckpoint.String(), gamespace->LevelName().String()); } while (0);
    }
    return 0;
}
}

namespace NRadEngine {
void CCheckpointCS::OnEnter(SCompactPoolHandle handle, const SPhRegionEventRecord &record)
{
    CEventCS::OnEnter(handle, record);
    gamespace->SetActiveCheckpoint(components.Owner(handle).componentname);
}
}
