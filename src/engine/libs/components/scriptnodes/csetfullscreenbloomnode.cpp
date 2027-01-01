#include "engine/libs/components/scriptnodes/csetfullscreenbloomnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

NRadEngine::CSetFullScreenBloomNode::CSetFullScreenBloomNode() {}

namespace NRadEngine {
void CSetFullScreenBloomNode::Enter(const SSetFullScreenBloomNodeData &data) {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid())
        prevbloom = settings->bloom.magnitude;
}
void CSetFullScreenBloomNode::Exit(const SSetFullScreenBloomNodeData &data) {
    if (data.restore)
        GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenBloom(prevbloom);
}
}

namespace NRadEngine {
unsigned int CSetFullScreenBloomNode::Update(const SSetFullScreenBloomNodeData &data) {
    GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenBloom(data.bloom);
    return 0;
}
}
