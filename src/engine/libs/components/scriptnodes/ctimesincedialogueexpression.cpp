#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/scriptnodes/ctimesincedialogueexpression.h"
#include "components/cdialoguecs2.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CTimeSinceDialogueExpression::operator()(SOutput &output, SScriptThread &context) const
{
    CComponentHandle<CDialogue2CS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (!comphandle.GamespaceMT())
        output.output = 0.0f;
    else if (comphandle.GamespaceMT()->ShuttingDown())
        output.output = 0.0f;
    else if (comphandle.Valid()) {
        CDialogue2CS::MT *cs = comphandle.ComponentSystem<CDialogue2CS>();
        unsigned __int64 lasttime = cs->TimeSinceLastDialogue(comphandle.Component());
        const CClock *clock = cs->GameSpaceMT()->GlobalClock();
        output.output = lasttime == 0 ? 0.0f : static_cast<float>(clock->TotalUnpausedTime() - lasttime) * 9.99999997e-07f;
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "TimeSinceDialogueExpression couldn't find valid dialogue component on actor %s", actor.String()); } while (0);
}
}
