#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/components/scriptnodes/ccurrentfsfxsettingsexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
namespace NRadEngine {
void CCurrentFSFXSettingsExpression::operator()(SOutput &output, SScriptThread &context) const {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid()) {
        output.tint = settings->screentint.tint;
        output.saturation = settings->screentint.saturation;
        output.bloom = settings->bloom.magnitude;
        output.exposure = settings->exposure.exposure;
    }
}
}
