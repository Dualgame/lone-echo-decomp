#include "game/r14net/r14netcommon/r14netuiswatches.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/json.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/utils.h"
namespace NRadEngine { namespace NRadGame {
int SR14NetUISwatchCategory::Inspect(CJsonInspectorRead &inspector) {
    const unsigned __int64 first = inspector.append ? swatches.Used() : 0;
    RAD_RETURN_ON_ERROR(Inspect<CJsonInspectorRead>(inspector));
    unhiddencnt = swatches.Used();
    for (unsigned __int64 i = first; i < unhiddencnt; ++i)
        swatches[i].idx = i;
    return 0;
}
int SR14NetUISwatches::Load() {
    CJson json;
    {
        CSuppressErrorBreakSelect _(1);
        OutputError(CJson::LoadFromSourceDb(json, "game/json/r14/multiplayer/item_swatches.json"), NWriteLog::eError);
    }
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    RAD_CHECK_RETURN(Inspect(read));
    auto comparefn = [](const SR14NetUISwatchCategory &a, const SR14NetUISwatchCategory &b) -> __int64 {
        return SR14NetUISwatchCategory::Compare(a, b);
    };
    auto swapfn = [](SR14NetUISwatchCategory *categories, unsigned __int64 a, unsigned __int64 b) {
        SR14NetUISwatchCategory &one = categories[a];
        SR14NetUISwatchCategory &two = categories[b];
        one.swatches.Swap(two.swatches);
        swap(one.name, two.name);
        swap(one.unhiddencnt, two.unhiddencnt);
    };
    Sort<decltype(comparefn), SR14NetUISwatchCategory, SR14NetUISwatchCategory *, decltype(swapfn), 512>(categories.Get(), categories.Used(), comparefn, swapfn);
    return 0;
}
}}
