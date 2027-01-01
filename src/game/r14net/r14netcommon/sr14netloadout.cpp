#include "engine/libs/json/cjsoninspectorwrite.h"
#include "game/r14net/r14netcommon/sr14netloadout.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/cerrordb.h"
namespace NRadEngine {
namespace NRadGame {
void SR14NetLoadout::From(const CJson &json, const char *path)
{
    for (unsigned __int64 i = 0; i < instances.Used(); ++i)
        instances[i].items.RemoveAll();
    CJsonInspectorRead inspector(json, 0, CMemoryContext::System());
    CJsonReadContext context(inspector, path);
    OutputError(Inspect(inspector), NWriteLog::eError);
    for (unsigned __int64 i = 0; i < instances.Used(); ++i)
        instances[i].items.Sort();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void SR14NetLoadout::To(CJson &json, const char *path)
{
    json.Clear(path, 0);
    for (unsigned __int64 i = 0; i < instances.Used(); ++i)
        instances[i].items.Sort();
    CJsonInspectorWrite inspector(json, CMemoryContext::System());
    CJsonWriteContext context(inspector, path);
    OutputError(Inspect(inspector), NWriteLog::eError);
}
}
}
