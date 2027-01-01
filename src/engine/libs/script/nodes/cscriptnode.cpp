#include "engine/libs/script/nodes/cscriptnode.h"
namespace NRadEngine {
CPresence *CScriptNode::Lookup_(CSymbol64 actor, CSymbol64 id) const
{
    if (context && context->script->lookup)
        return static_cast<CPresence *>(context->script->lookup(context->script->lookupcontext, actor, id));
    return 0;
}
}
#include "engine/libs/essentials/inspect.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CScriptNode::CScriptNode() : context(nullptr) {}

void NRadEngine::CScriptNode::SetContext(::NRadEngine::SScriptThread *a0) { context = a0; }
