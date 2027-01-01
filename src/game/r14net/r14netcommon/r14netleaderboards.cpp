#include "game/r14net/r14netcommon/r14netleaderboards.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/cjsoninspectorwrite.h"
#include "engine/libs/essentials/inspectutils.h"
namespace NRadEngine { namespace NRadGame {
int SR14NetLeaderboardsData::Load()
{
    CJson json;
    {
        CSuppressErrorBreakSelect _(1);
        OutputError(CJson::LoadFromSourceDb(json, "game/json/r14/multiplayer/leaderboards.json"), NWriteLog::eError);
    }
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    RAD_RETURN_ON_ERROR(Inspect(read));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetLeaderboard::FromService(const CJson &json)
{
    unsigned __int64 count = json.Count("");
    if (!count)
        return;
    if (json.IsInt("[0]|rank")) {
        selfrank = json.Int("[0]|rank", 0, 0);
        return;
    }
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    OutputError(InspectService(read), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetLeaderboard::From(const CJson &json)
{
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    if (json.Count("entries"))
        OutputError(InspectGlobal(read), NWriteLog::eError);
    else
        OutputError(InspectUser(read), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetLeaderboard::To(CJson &json)
{
    CJsonInspectorWrite write(json, CMemoryContext::System());
    OutputError(Inspect(write), NWriteLog::eError);
}
}}
