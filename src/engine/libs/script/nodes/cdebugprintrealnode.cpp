#include "engine/libs/script/nodes/cdebugprintrealnode.h"
#include "engine/libs/essentials/cmemorycontext.h"
void NRadEngine::CDebugPrintRealNode::Enter(const ::NRadEngine::SDebugPrintRealNodeData &) {}

void NRadEngine::CDebugPrintRealNode::Exit(const ::NRadEngine::SDebugPrintRealNodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintRealNode::Update(const SDebugPrintRealNodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s %f", data.message, data.value); } while (0);
    return Time() < data.duration;
}
}
