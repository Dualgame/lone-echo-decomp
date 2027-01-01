#include "engine/libs/components/scriptnodes/csetfullscreenfoliageanimationintensitynode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

namespace NRadEngine {
void CSetFullScreenFoliageAnimationIntensityNode::Enter(const SSetFullScreenFoliageAnimationIntensityNodeData &data) {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid())
        previntensity = settings->ambient.foliageanimationintensity;
}
void CSetFullScreenFoliageAnimationIntensityNode::Exit(const SSetFullScreenFoliageAnimationIntensityNodeData &data) {
    if (data.restore)
        GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenFoliageAnimationIntensity(previntensity);
}
}

namespace NRadEngine {
__int64 CSetFullScreenFoliageAnimationIntensityNode::Update(const SSetFullScreenFoliageAnimationIntensityNodeData &data) {
    GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenFoliageAnimationIntensity(data.intensity);
    return 0;
}
}
