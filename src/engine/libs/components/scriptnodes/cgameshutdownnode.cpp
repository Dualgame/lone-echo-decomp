#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/components/scriptnodes/cgameshutdownnode.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CGameShutdownNode::CGameShutdownNode() {}

namespace NRadEngine {
void CGameShutdownNode::Enter(const SGameShutdownNodeData &) { RegisterExclusiveUpdate(&CGameShutdownNode::UpdateExclusive, eExclusiveUpdatePriorityNormal); }
}

void NRadEngine::CGameShutdownNode::Exit(const ::NRadEngine::SGameShutdownNodeData &) {}
unsigned int NRadEngine::CGameShutdownNode::Update(const ::NRadEngine::SGameShutdownNodeData &) { return 0; }

namespace NRadEngine {
void CGameShutdownNode::UpdateExclusive() {
    CGlobal<CEngine> engine(0);
    engine->SetShouldExit(1);
}
}
