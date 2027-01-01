#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include <AK/SoundEngine/Common/AkSoundEngine.h>

namespace NRadEngine {
unsigned int SetWwiseParameter(CSoundSymbol name, unsigned int objectid, float val, float transtime, unsigned int interpolation) {
    if (name == 0u)
        return 0;
    AkGameObjectID gameobjectid = objectid != 0xffffffff ? objectid : AK_INVALID_GAME_OBJECT;
    AKRESULT res = AK::SoundEngine::SetRTPCValue(name, val, gameobjectid, ToWwiseTimeMs(transtime), ToWwiseCurveInterpolation(interpolation), false);
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {
unsigned int ResetWwiseParameter(CSoundSymbol name, unsigned int objectid, float transtime, unsigned int interpolation) {
    if (name == 0u)
        return 0;
    AkGameObjectID gameobjectid = objectid != 0xffffffff ? objectid : AK_INVALID_GAME_OBJECT;
    AKRESULT res = AK::SoundEngine::ResetRTPCValue(name, gameobjectid, ToWwiseTimeMs(transtime), ToWwiseCurveInterpolation(interpolation), false);
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {
int SoundSymbolError(CSoundSymbol identifier, const char *action, const char *type) {
    const char *str = identifier.String();
    if (str) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error %s '%s'. Make sure that there is a %s with that name in wwise and that its bank is loaded.", action, str, type); } while (0);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error %s. It is not a valid wwise identifier or registered sound symbol. Either the debug data for sound symbols id not loaded (like in a final build) or someone is doing something very shady with sound symbols.", action); } while (0);
    }
    return 0;
}
}
