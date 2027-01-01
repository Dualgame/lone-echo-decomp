#include "engine/libs/components/scriptnodes/cenabledepthoffieldnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cgrenderconfig.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableDepthOfFieldNode::CEnableDepthOfFieldNode() {}

void NRadEngine::CEnableDepthOfFieldNode::Enter(const ::NRadEngine::SEnableDepthOfFieldNodeData &) {}
void NRadEngine::CEnableDepthOfFieldNode::Exit(const ::NRadEngine::SEnableDepthOfFieldNodeData &) {}
namespace NRadEngine {
unsigned int CEnableDepthOfFieldNode::Update(const SEnableDepthOfFieldNodeData &data) {
    CGRenderConfig::SetEnableDepthOfField(data.enable);
    return 0;
}
}
