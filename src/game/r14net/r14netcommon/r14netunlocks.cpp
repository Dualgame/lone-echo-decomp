#include "game/r14net/r14netcommon/r14netunlocks.h"
#include "json/json.h"
#include "essentials/csymbol64.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/utils.h"

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/json/cjsoninspectorread.h"
namespace NRadEngine {
namespace NRadGame {
void SR14NetUnlockContent::Swap(SR14NetUnlockContent &o)
{
    swap(texture, o.texture);
    swap(overridetarget, o.overridetarget);
    swap(fps, o.fps);
    swap(loopcount, o.loopcount);
    textures.Swap(o.textures);
    colortargets.Swap(o.colortargets);
}
}
}

#include "engine/libs/os/csystime.h"
#include <limits.h>
namespace NRadEngine {
namespace NRadGame {
int SR14NetUnlock::Inspect(CJsonInspectorRead &inspector)
{
    RAD_RETURN_ON_ERROR(Inspect<CJsonInspectorRead>(inspector));
    const CJson &json = inspector.Json();
    {
        CJsonReadContext _(inspector, "starttime");
        if (!json.InvalidOrNull(inspector.Context())) {
            if (json.IsInt(inspector.Context()))
                starttime = json.Int(inspector.Context(), 0, 0);
            else if (json.IsString(inspector.Context()))
                starttime = CSysTime::UnixTimeFromStringUtc(json.TString(inspector.Context(), "", 0), "%Y-%m-%d %H:%M");
            else
                starttime = _I64_MAX;
        } else {
            starttime = 0;
        }
    }
    {
        CJsonReadContext _(inspector, "endtime");
        if (!json.InvalidOrNull(inspector.Context())) {
            if (json.IsInt(inspector.Context()))
                endtime = json.Int(inspector.Context(), 0, 0);
            else if (json.IsString(inspector.Context()))
                endtime = CSysTime::UnixTimeFromStringUtc(json.TString(inspector.Context(), "", 0), "%Y-%m-%d %H:%M");
            else
                endtime = 0;
        } else {
            endtime = _I64_MAX;
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int SR14NetUnlocks::Load()
{
    CJson json;
    {
        CSuppressErrorBreakSelect _(1);
        OutputError(CJson::LoadFromSourceDb(json, "game/json/r14/multiplayer/item_unlocks.json"), NWriteLog::eError);
    }
    CJsonInspectorRead read(json, 1, CMemoryContext::System());
    RAD_RETURN_ON_ERROR(Inspect(read));
    equipslotconfigs.Sort();
    colors.Sort();
    const char *path = "items";
    CJsonReadContext ctxt(read, path);
    for (void *it = json.Next(path, 0); it; it = json.Next(path, it)) {
        const char *name = json.NameAt(it);
        RAD_RETURN_ON_ERROR(read.InspectTable(items, name));
    }
    items.Optimize();
    auto comparefn = [](const SR14NetUnlock &a, const SR14NetUnlock &b) -> __int64 {
        return SR14NetUnlock::Compare(a, b);
    };
    auto swapfn = [](SR14NetUnlock *unlocks, unsigned __int64 a, unsigned __int64 b) {
        SR14NetUnlock &one = unlocks[a];
        SR14NetUnlock &two = unlocks[b];
        swap(one.prereqs, two.prereqs);
        swap(one.starttime, two.starttime);
        swap(one.endtime, two.endtime);
        swap(one.name, two.name);
        swap(one.type, two.type);
        one.content.Swap(two.content);
    };
    Sort<decltype(comparefn), SR14NetUnlock, SR14NetUnlock *, decltype(swapfn), 512>(items.Get(), items.Used(), comparefn, swapfn);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void SR14NetPlayerUnlocks::From(const CJson &json, const char *path) {
    unlocks.RemoveAll();
    unsigned __int64 count = json.Count(path);
    for (unsigned __int64 i = 0; i < count; ++i) {
        unlocks.AddUnsorted(json.Symbol(MakeTStrPrintF<512>("%s[%llu]", path, i).Ascii(), kEmptySymbol, 0));
    }
    unlocks.Sort();
}
}}

namespace NRadEngine {
template <int N> STempString<N> MakeTStrPrintF(const char *format, ...);

namespace NRadGame {
void SR14NetPlayerUnlocks::To(CJson &json, const char *path) {
    json.Clear(path, 0);
    unlocks.Sort();
    for (unsigned __int64 i = 0; i < unlocks.Used(); ++i) {
        STempString<512> name = MakeTStrPrintF<512>("%s[%llu]", path, i);
        __int64 index = (__int64)i;
        if (index < 0) index += unlocks.Used();
        json.SetSymbol(name.s, unlocks.CTable<CSymbol64>::operator[](index));
    }
}
}
}
