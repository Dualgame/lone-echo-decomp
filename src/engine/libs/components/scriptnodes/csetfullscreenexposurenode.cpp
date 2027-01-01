#include "engine/libs/components/scriptnodes/csetfullscreenexposurenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

NRadEngine::CSetFullScreenExposureNode::CSetFullScreenExposureNode() {}

namespace NRadEngine {
void CSetFullScreenExposureNode::Enter(const SSetFullScreenExposureNodeData &data) {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid())
        prevexposure = settings->exposure.exposure;
}
void CSetFullScreenExposureNode::Exit(const SSetFullScreenExposureNodeData &data) {
    if (data.restore)
        GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenExposure(prevexposure);
}
}

namespace NRadEngine {
unsigned int CSetFullScreenExposureNode::Update(const SSetFullScreenExposureNodeData &data) {
    GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenExposure(data.exposure);
    return 0;
}
}
