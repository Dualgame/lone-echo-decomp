#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/components/scriptnodes/cgetmostrecentlysetlevelfsfxexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
namespace NRadEngine {
void CGetMostRecentlySetLevelFSFXExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameMT *game = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT();
    CGFullScreenEffectSettings mostrecentlevelfsfx = game->MostRecentLevelFSSettings();
    output.tint = mostrecentlevelfsfx.screentint.tint;
    output.saturation = mostrecentlevelfsfx.screentint.saturation;
    output.bloom = mostrecentlevelfsfx.bloom.magnitude;
    output.exposure = mostrecentlevelfsfx.exposure.exposure;
}
}
