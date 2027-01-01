#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/cjsoninspectorwrite.h"
#include "game/r14net/r14netgame/sr14userconductsettings.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
int SR14ConductSettings::FromJson(const CJson &json, const char *name) {
    CJsonInspectorRead inspector(json, 0, CMemoryContext::System());
    if (name) {
        CJsonReadContext context = inspector.PushContext(name);
        Inspect(inspector);
    } else {
        Inspect(inspector);
    }
    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
int SR14ConductSettings::ToJson(CJson &json, const char *name) {
    CJsonInspectorWrite inspector(json, CMemoryContext::System());
    if (name) {
        CJsonWriteContext ctxt_ = inspector.PushContext(name);
        RAD_RETURN_ON_ERROR(Inspect(inspector));
    } else {
        RAD_RETURN_ON_ERROR(Inspect(inspector));
    }
    return 0;
}
}}
