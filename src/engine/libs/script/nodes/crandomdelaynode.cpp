#include "engine/libs/script/nodes/crandomdelaynode.h"

namespace NRadEngine {
void CRandomDelayNode::Enter(const SRandomDelayNodeData &data)
{
    time = data.time.Value();
}
}

void NRadEngine::CRandomDelayNode::Exit(const ::NRadEngine::SRandomDelayNodeData &) {}
namespace NRadEngine {
unsigned int CRandomDelayNode::Update(const SRandomDelayNodeData &data)
{
    return Time() < time;
}
}
