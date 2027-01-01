#include "engine/libs/components/scriptnodes/cdebugdrawgridnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDebugDrawGridNode::CDebugDrawGridNode() {}

void NRadEngine::CDebugDrawGridNode::Enter(const ::NRadEngine::SDebugDrawGridNodeData &) {}
void NRadEngine::CDebugDrawGridNode::Exit(const ::NRadEngine::SDebugDrawGridNodeData &) {}
namespace NRadEngine {
__int64 CDebugDrawGridNode::Update(const ::NRadEngine::SDebugDrawGridNodeData &) { return 0; }
}
