#include "engine/libs/json/cjsoninspectorwrite.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/sgamesettings.h"
#include "engine/libs/numerics/cmath.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine { namespace NRadGame {
SR14GameSettings::SR14GameSettings(CR14Game *game) : game(game), flags(0x45), announcer(100.0f), music(100.0f), sfx(100.0f), voip(100.0f), smoothrotationspeed(5.0f), languagetextid(0), languageaudioid(0) {}
}}

namespace NRadEngine { namespace NRadGame {
int SR14GameSettings::FromJson(const CJson &json, const char *path) {
    CJsonInspectorRead inspector(json, 0, CMemoryContext::System());
    if (path) {
        CJsonReadContext context = inspector.PushContext(path);
        Inspect(inspector);
    } else
        Inspect(inspector);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int SR14GameSettings::ToJson(CJson &json, const char *path)
{
    CJsonInspectorWrite inspector(json, CMemoryContext::System());
    if (path) {
        CJsonWriteContext context = inspector.PushContext(path);
        RAD_RETURN_ON_ERROR(Inspect(inspector));
    } else {
        RAD_RETURN_ON_ERROR(Inspect(inspector));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14GameSettings::Apply()
{
    CEngine *engine = CGlobal<CEngine>::Instance();
    if (engine) {
        CSoundPlayer *audio = engine->SoundSystem();
        if (audio) {
            audio->SetParameter(RAD_SOUND_SYM("r14_mp_slider_announcer"), announcer * 0.01f, 0.0f);
            audio->SetParameter(RAD_SOUND_SYM("r14_mp_slider_music"), music * 0.01f, 0.0f);
            audio->SetParameter(RAD_SOUND_SYM("r14_mp_slider_sfx"), sfx * 0.01f, 0.0f);
            audio->SetParameter(RAD_SOUND_SYM("r14_mp_slider_voip"), voip * 0.01f, 0.0f);
        }
    }
    CR14PlayerNavCS::OverrideMovementControls(EnableYaw(), EnablePitch(), EnableRoll());
    CR14PlayerNavCS::SetSmoothRotationNoAccel(EnableSmoothRotation());
    smoothrotationspeed = CMath::Clamp(smoothrotationspeed, 0.0f, 10.0f);
    CR14PlayerNavCS::SetSmoothRotationSpeed(smoothrotationspeed);
    SGameSettings &settings = game->CncaGame::GameSettings();
    settings.SetHighPropDensity(HighPerformanceMode());
    settings.Apply();
}
}}
