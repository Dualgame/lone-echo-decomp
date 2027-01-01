#include "engine/libs/components/scriptnodes/cdebugdrawboxnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDebugDrawBoxNode::CDebugDrawBoxNode() {}

void NRadEngine::CDebugDrawBoxNode::Enter(const ::NRadEngine::SDebugDrawBoxNodeData &) {}
void NRadEngine::CDebugDrawBoxNode::Exit(const ::NRadEngine::SDebugDrawBoxNodeData &) {}
namespace NRadEngine {
__int64 CDebugDrawBoxNode::Update(const ::NRadEngine::SDebugDrawBoxNodeData &) { return 0; }
}
