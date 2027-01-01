#include "engine/libs/script/nodes/cdebugprintsymbolnode.h"

namespace NRadEngine {
void CDebugPrintSymbolNode::Enter(const SDebugPrintSymbolNodeData &data)
{
    NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(1 << data.loglevel), 0, "[DEBUGPRINT] %s %s", data.message, data.value.String());
}
}

void NRadEngine::CDebugPrintSymbolNode::Exit(const ::NRadEngine::SDebugPrintSymbolNodeData &) {}
namespace NRadEngine {
unsigned int CDebugPrintSymbolNode::Update(const SDebugPrintSymbolNodeData &data)
{
    return Time() < data.duration;
}
}
