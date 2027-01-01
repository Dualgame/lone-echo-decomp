#include "engine/libs/script/nodes/ctimelineabortnode.h"
void NRadEngine::CTimelineAbortNode::Enter(const ::NRadEngine::STimelineAbortNodeData &) {}
void NRadEngine::CTimelineAbortNode::Exit(const ::NRadEngine::STimelineAbortNodeData &) {}
namespace NRadEngine {
__int64 CTimelineAbortNode::Update(const STimelineAbortNodeData &data) { return data.abort ? (__int64)RAD_SYM("exec_abort") : 0; }
}
