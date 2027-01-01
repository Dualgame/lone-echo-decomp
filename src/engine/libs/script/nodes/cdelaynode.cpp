#include "engine/libs/script/nodes/cdelaynode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDelayNode::CDelayNode() {}

void NRadEngine::CDelayNode::Enter(const ::NRadEngine::SDelayNodeData &) {}
void NRadEngine::CDelayNode::Exit(const ::NRadEngine::SDelayNodeData &) {}
namespace NRadEngine {
unsigned int CDelayNode::Update(const SDelayNodeData &data)
{
    return Time() < data.time;
}
}
