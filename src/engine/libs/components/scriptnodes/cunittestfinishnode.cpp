#include "engine/libs/components/scriptnodes/cunittestfinishnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CUnitTestFinishNode::CUnitTestFinishNode() {}
namespace NRadEngine {
void CUnitTestFinishNode::Enter(const ::NRadEngine::SUnitTestFinishNodeData &) {}
}

void NRadEngine::CUnitTestFinishNode::Exit(const ::NRadEngine::SUnitTestFinishNodeData &) {}
unsigned int NRadEngine::CUnitTestFinishNode::Update(const ::NRadEngine::SUnitTestFinishNodeData &) { return 0; }
