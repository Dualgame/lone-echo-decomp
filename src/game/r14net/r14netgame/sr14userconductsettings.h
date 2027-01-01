#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14UserConductSetting; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame {
struct SR14UserConductSetting {
public:
    ::NRadEngine::CSymbol64 username;
    unsigned int muted;
    unsigned int ghost;
    SR14UserConductSetting();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(username);
        RAD_INSPECT(muted);
        RAD_INSPECT(ghost);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14UserConductSetting) == 16, "sizeof NRadEngine::NRadGame::SR14UserConductSetting");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UserConductSetting, username) == 0, "offsetof NRadEngine::NRadGame::SR14UserConductSetting::username");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UserConductSetting, muted) == 8, "offsetof NRadEngine::NRadGame::SR14UserConductSetting::muted");
static_assert(offsetof(::NRadEngine::NRadGame::SR14UserConductSetting, ghost) == 12, "offsetof NRadEngine::NRadGame::SR14UserConductSetting::ghost");
namespace NRadEngine { namespace NRadGame {
struct SR14ConductSettings {
public:
    unsigned int selfmuted;
    unsigned int allmuted;
    unsigned int allghost;
    ::NRadEngine::SPad<4> pad0;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14UserConductSetting> table;
    SR14ConductSettings()
        : pad0(0)
        , table(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {
        selfmuted = 0;
        allmuted = 0;
        allghost = 0;
    }
    int FromJson(const ::NRadEngine::CJson &, const char *);
    int ToJson(::NRadEngine::CJson &, const char *);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(selfmuted);
        RAD_INSPECT(allmuted);
        RAD_INSPECT(allghost);
        RAD_INSPECT_TABLE(table, "table");
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ConductSettings) == 72, "sizeof NRadEngine::NRadGame::SR14ConductSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConductSettings, selfmuted) == 0, "offsetof NRadEngine::NRadGame::SR14ConductSettings::selfmuted");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConductSettings, allmuted) == 4, "offsetof NRadEngine::NRadGame::SR14ConductSettings::allmuted");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConductSettings, allghost) == 8, "offsetof NRadEngine::NRadGame::SR14ConductSettings::allghost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConductSettings, pad0) == 12, "offsetof NRadEngine::NRadGame::SR14ConductSettings::pad0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ConductSettings, table) == 16, "offsetof NRadEngine::NRadGame::SR14ConductSettings::table");

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14UserConductSetting::SR14UserConductSetting() { username = ::NRadEngine::kEmptySymbol; muted = 0; ghost = 0; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
