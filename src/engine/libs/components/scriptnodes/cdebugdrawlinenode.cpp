#include "engine/libs/components/scriptnodes/cdebugdrawlinenode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDebugDrawLineNode::CDebugDrawLineNode() {}

void NRadEngine::CDebugDrawLineNode::Enter(const ::NRadEngine::SDebugDrawLineNodeData &) {}
void NRadEngine::CDebugDrawLineNode::Exit(const ::NRadEngine::SDebugDrawLineNodeData &) {}
namespace NRadEngine {
__int64 CDebugDrawLineNode::Update(const ::NRadEngine::SDebugDrawLineNodeData &) { return 0; }
}
