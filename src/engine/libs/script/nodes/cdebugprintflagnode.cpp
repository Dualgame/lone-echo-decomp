#include "engine/libs/script/nodes/cdebugprintflagnode.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CDebugPrintFlagNode::CDebugPrintFlagNode() {}
namespace NRadEngine {
void CDebugPrintFlagNode::Enter(const SDebugPrintFlagNodeData &data)
{
    NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(1 << data.loglevel), 0, "[DEBUGPRINT] %s %s", data.message, data.value ? "True" : "False");
}
}

void NRadEngine::CDebugPrintFlagNode::Exit(const ::NRadEngine::SDebugPrintFlagNodeData &) {}
namespace NRadEngine {
__int64 CDebugPrintFlagNode::Update(const SDebugPrintFlagNodeData &data)
{
    return Time() < data.duration;
}
}
