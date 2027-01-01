#include "engine/libs/script/nodes/cdebugprintreal4node.h"
void NRadEngine::CDebugPrintReal4Node::Enter(const ::NRadEngine::SDebugPrintReal4NodeData &) {}

void NRadEngine::CDebugPrintReal4Node::Exit(const ::NRadEngine::SDebugPrintReal4NodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintReal4Node::Update(const SDebugPrintReal4NodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DEBUGPRINT] %s (%f, %f, %f, %f)", data.message, data.value.x, data.value.y, data.value.z, data.value.w); } while (0);
    return Time() < data.duration;
}
}
