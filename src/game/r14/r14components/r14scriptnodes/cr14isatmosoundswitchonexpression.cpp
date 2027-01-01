#include "game/r14/r14components/r14scriptnodes/cr14isatmosoundswitchonexpression.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14utils/cr14utils.h"

namespace NRadEngine { namespace NRadGame {
void CR14IsAtmoSoundSwitchOnExpression::operator()(SOutput &output, SScriptThread &context) const
{
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CComponentHandle<CSoundCS> hsound(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hsound.Valid()) {
        CSoundCS::MT *soundcs = hsound.ComponentSystem<CSoundCS>();
        const CSoundSymbol state = soundcs->GetSwitch(hsound.Component(), RAD_SOUND_SYM("Atmosphere"));
        if (state == RAD_SOUND_SYM("On"))
            output.output = 1.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsAtmoSoundSwitchOnExpression couldn't find valid component on actor %s", actor.String()); } while (0);
    }
}
}}
