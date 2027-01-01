#include "engine/libs/components/scriptnodes/cappendtextnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CAppendTextNode::CAppendTextNode() {}

namespace NRadEngine {
void CAppendTextNode::Enter(const SAppendTextNodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    ComponentHandle(handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (AppendTextNode) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->AppendText(handle.Component(), data.uiitemname, data.text.Ascii());
}
}

void NRadEngine::CAppendTextNode::Exit(const ::NRadEngine::SAppendTextNodeData &) {}
__int64 NRadEngine::CAppendTextNode::Update(const ::NRadEngine::SAppendTextNodeData &) { return 0; }
