#include "engine/libs/script/nodes/cdebugprintstringnode.h"

namespace NRadEngine {
void CDebugPrintStringNode::Enter(const SDebugPrintStringNodeData &data)
{
    NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(1 << data.loglevel), 0, "[DEBUGPRINT] %s %s", data.message, data.value.Ascii());
}
}

void NRadEngine::CDebugPrintStringNode::Exit(const ::NRadEngine::SDebugPrintStringNodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintStringNode::Update(const SDebugPrintStringNodeData &data)
{
    return Time() < data.duration;
}
}
