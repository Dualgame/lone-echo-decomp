#include "engine/libs/components/scriptnodes/csoundrtpcexpression.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CSoundRtpcExpression::CSoundRtpcExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)), rtpcid(0) {}

namespace NRadEngine {
void CSoundRtpcExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = defval;
    CComponentHandle<CSoundCS> hsound;
    SComponentNodeUtils::ComponentHandle(context, hsound, actor, component);
    if (!hsound.Valid())
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "SoundRtpc", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    else {
        const CSoundCS::MT *sound = hsound.ComponentSystem<CSoundCS>();
        sound->Parameter(hsound.Component(), rtpcid, output.output);
    }
}
}
