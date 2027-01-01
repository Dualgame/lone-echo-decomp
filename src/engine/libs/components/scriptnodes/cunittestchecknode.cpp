#include "engine/libs/components/scriptnodes/cunittestchecknode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CUnitTestCheckNode::CUnitTestCheckNode() {}
namespace NRadEngine {
void CUnitTestCheckNode::Enter(const ::NRadEngine::SUnitTestCheckNodeData &) {}
}

void NRadEngine::CUnitTestCheckNode::Exit(const ::NRadEngine::SUnitTestCheckNodeData &) {}
unsigned int NRadEngine::CUnitTestCheckNode::Update(const ::NRadEngine::SUnitTestCheckNodeData &) { return 0; }
