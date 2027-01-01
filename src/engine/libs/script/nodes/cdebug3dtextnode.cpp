#include "engine/libs/script/nodes/cdebug3dtextnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDebug3DTextNode::CDebug3DTextNode() {}

void NRadEngine::CDebug3DTextNode::Enter(const ::NRadEngine::SDebug3DTextNodeData &) {}
void NRadEngine::CDebug3DTextNode::Exit(const ::NRadEngine::SDebug3DTextNodeData &) {}
namespace NRadEngine {
unsigned int CDebug3DTextNode::Update(const ::NRadEngine::SDebug3DTextNodeData &) { return 0; }
}
