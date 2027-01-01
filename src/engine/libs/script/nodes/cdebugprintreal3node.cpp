#include "engine/libs/script/nodes/cdebugprintreal3node.h"
#include "engine/libs/essentials/cmemorycontext.h"
void NRadEngine::CDebugPrintReal3Node::Enter(const ::NRadEngine::SDebugPrintReal3NodeData &) {}

void NRadEngine::CDebugPrintReal3Node::Exit(const ::NRadEngine::SDebugPrintReal3NodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintReal3Node::Update(const SDebugPrintReal3NodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s (%f, %f, %f)", data.message, data.value.x, data.value.y, data.value.z); } while (0);
    return Time() < data.duration;
}
}
