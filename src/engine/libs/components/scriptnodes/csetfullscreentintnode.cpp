#include "engine/libs/components/scriptnodes/csetfullscreentintnode.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

NRadEngine::CSetFullScreenTintNode::CSetFullScreenTintNode() : prevtint(0.0f) {}

namespace NRadEngine {
void CSetFullScreenTintNode::Enter(const SSetFullScreenTintNodeData &data) {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid()) {
        prevtint = settings->screentint.tint;
        prevsaturation = settings->screentint.saturation;
    }
}
void CSetFullScreenTintNode::Exit(const SSetFullScreenTintNodeData &data) {
    if (data.restore)
        GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenTint(prevtint, prevsaturation);
}
}

namespace NRadEngine {
unsigned int CSetFullScreenTintNode::Update(const SSetFullScreenTintNodeData &data) {
    GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenTint(data.tint, data.saturation);
    return 0;
}
}
