#include "engine/libs/script/nodes/cdebugprintintegernode.h"
#include "engine/libs/essentials/cmemorycontext.h"
void NRadEngine::CDebugPrintIntegerNode::Enter(const ::NRadEngine::SDebugPrintIntegerNodeData &) {}

void NRadEngine::CDebugPrintIntegerNode::Exit(const ::NRadEngine::SDebugPrintIntegerNodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintIntegerNode::Update(const SDebugPrintIntegerNodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s %d", data.message, data.value); } while (0);
    return Time() < data.duration;
}
}
