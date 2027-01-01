#include "engine/libs/script/nodes/cdebugprintreal2node.h"
#include "engine/libs/essentials/cmemorycontext.h"
void NRadEngine::CDebugPrintReal2Node::Enter(const ::NRadEngine::SDebugPrintReal2NodeData &) {}

void NRadEngine::CDebugPrintReal2Node::Exit(const ::NRadEngine::SDebugPrintReal2NodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintReal2Node::Update(const SDebugPrintReal2NodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s (%f, %f)", data.message, data.value.x, data.value.y); } while (0);
    return Time() < data.duration;
}
}
