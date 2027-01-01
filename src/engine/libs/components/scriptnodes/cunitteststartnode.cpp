#include "engine/libs/components/scriptnodes/cunitteststartnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CUnitTestStartNode::CUnitTestStartNode() {}
namespace NRadEngine {
void CUnitTestStartNode::Enter(const ::NRadEngine::SUnitTestStartNodeData &) {}
}

void NRadEngine::CUnitTestStartNode::Exit(const ::NRadEngine::SUnitTestStartNodeData &) {}
unsigned int NRadEngine::CUnitTestStartNode::Update(const ::NRadEngine::SUnitTestStartNodeData &) { return 0; }
