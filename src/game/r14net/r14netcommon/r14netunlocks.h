#pragma once

#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetUnlockColor; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUnlockColorTarget; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUnlockContent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUnlock; }}
namespace NRadEngine { class CJsonInspectorRead; }
namespace NRadEngine { namespace NRadGame { struct SR14NetEquipSlotConfig; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlockPrereqs {
public:
    __int64 level;
    unsigned int hidden;
    ::NRadEngine::SPad<4> pad_;
    SR14NetUnlockPrereqs();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(level);
        RAD_INSPECT(hidden);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlockPrereqs) == 16, "sizeof NRadEngine::NRadGame::SR14NetUnlockPrereqs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockPrereqs, level) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlockPrereqs::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockPrereqs, hidden) == 8, "offsetof NRadEngine::NRadGame::SR14NetUnlockPrereqs::hidden");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockPrereqs, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14NetUnlockPrereqs::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlockColor {
public:
    ::NRadEngine::C4Vector values;
    ::NRadEngine::CSymbol64 name;
    SR14NetUnlockColor();
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUnlockColor &, const ::NRadEngine::NRadGame::SR14NetUnlockColor &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUnlockColor &, ::NRadEngine::CSymbol64);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlockColor) == 24, "sizeof NRadEngine::NRadGame::SR14NetUnlockColor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockColor, values) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlockColor::values");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockColor, name) == 16, "offsetof NRadEngine::NRadGame::SR14NetUnlockColor::name");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlockColorTarget {
public:
    ::NRadEngine::CSymbol64 color;
    ::NRadEngine::CSymbol64 propertyname;
    SR14NetUnlockColorTarget();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlockColorTarget) == 16, "sizeof NRadEngine::NRadGame::SR14NetUnlockColorTarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockColorTarget, color) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlockColorTarget::color");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockColorTarget, propertyname) == 8, "offsetof NRadEngine::NRadGame::SR14NetUnlockColorTarget::propertyname");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlockContent {
public:
    ::NRadEngine::CSymbol64 texture;
    ::NRadEngine::CSymbol64 overridetarget;
    unsigned int fps;
    unsigned int loopcount;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> textures;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetUnlockColorTarget> colortargets;
    SR14NetUnlockContent();
    void Swap(::NRadEngine::NRadGame::SR14NetUnlockContent &);
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(texture);
        RAD_INSPECT(overridetarget);
        RAD_INSPECT(fps);
        RAD_INSPECT(loopcount);
        RAD_INSPECT(textures);
        RAD_INSPECT(colortargets);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlockContent) == 136, "sizeof NRadEngine::NRadGame::SR14NetUnlockContent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, texture) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::texture");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, overridetarget) == 8, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::overridetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, fps) == 16, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::fps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, loopcount) == 20, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::loopcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, textures) == 24, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::textures");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlockContent, colortargets) == 80, "offsetof NRadEngine::NRadGame::SR14NetUnlockContent::colortargets");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlock {
public:
    ::NRadEngine::NRadGame::SR14NetUnlockPrereqs prereqs;
    ::NRadEngine::NRadGame::SR14NetUnlockContent content;
    __int64 starttime;
    __int64 endtime;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 type;
    SR14NetUnlock();
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUnlock &, const ::NRadEngine::NRadGame::SR14NetUnlock &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUnlock &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CJsonInspectorRead &);
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(prereqs);
        RAD_INSPECT(content);
        RAD_INSPECT(name);
        RAD_INSPECT(type);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlock) == 184, "sizeof NRadEngine::NRadGame::SR14NetUnlock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, prereqs) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlock::prereqs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, content) == 16, "offsetof NRadEngine::NRadGame::SR14NetUnlock::content");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, starttime) == 152, "offsetof NRadEngine::NRadGame::SR14NetUnlock::starttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, endtime) == 160, "offsetof NRadEngine::NRadGame::SR14NetUnlock::endtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, name) == 168, "offsetof NRadEngine::NRadGame::SR14NetUnlock::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlock, type) == 176, "offsetof NRadEngine::NRadGame::SR14NetUnlock::type");
namespace NRadEngine { namespace NRadGame {
struct SR14NetNumberConfig {
public:
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 elementname;
    SR14NetNumberConfig();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetNumberConfig) == 16, "sizeof NRadEngine::NRadGame::SR14NetNumberConfig");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetNumberConfig, component) == 0, "offsetof NRadEngine::NRadGame::SR14NetNumberConfig::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetNumberConfig, elementname) == 8, "offsetof NRadEngine::NRadGame::SR14NetNumberConfig::elementname");
namespace NRadEngine { namespace NRadGame {
struct SR14NetEquipSlotConfig {
public:
    ::NRadEngine::CSymbol64 equipslot;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 localcomponent;
    SR14NetEquipSlotConfig();
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetEquipSlotConfig &, const ::NRadEngine::NRadGame::SR14NetEquipSlotConfig &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetEquipSlotConfig &, ::NRadEngine::CSymbol64);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetEquipSlotConfig) == 24, "sizeof NRadEngine::NRadGame::SR14NetEquipSlotConfig");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipSlotConfig, equipslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetEquipSlotConfig::equipslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipSlotConfig, component) == 8, "offsetof NRadEngine::NRadGame::SR14NetEquipSlotConfig::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEquipSlotConfig, localcomponent) == 16, "offsetof NRadEngine::NRadGame::SR14NetEquipSlotConfig::localcomponent");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnlocks {
public:
    ::NRadEngine::NRadGame::SR14NetNumberConfig numberconfig;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetEquipSlotConfig> equipslotconfigs;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetUnlockColor> colors;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetUnlock> items;
    SR14NetUnlocks();
    int Load();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnlocks) == 184, "sizeof NRadEngine::NRadGame::SR14NetUnlocks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlocks, numberconfig) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnlocks::numberconfig");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlocks, equipslotconfigs) == 16, "offsetof NRadEngine::NRadGame::SR14NetUnlocks::equipslotconfigs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlocks, colors) == 72, "offsetof NRadEngine::NRadGame::SR14NetUnlocks::colors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnlocks, items) == 128, "offsetof NRadEngine::NRadGame::SR14NetUnlocks::items");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerUnlocks {
public:
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> unlocks;
    SR14NetPlayerUnlocks();
    void From(const ::NRadEngine::CJson &, const char *);
    void To(::NRadEngine::CJson &, const char *);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerUnlocks) == 56, "sizeof NRadEngine::NRadGame::SR14NetPlayerUnlocks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerUnlocks, unlocks) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerUnlocks::unlocks");

#include "engine/libs/essentials/csymbol64.h"
inline __int64 NRadEngine::NRadGame::SR14NetUnlock::Compare(const SR14NetUnlock &unlock, ::NRadEngine::CSymbol64 name) { return ::NRadEngine::CSymbol64::Compare(unlock.name, name); }
namespace NRadEngine { namespace NRadGame {
inline SR14NetEquipSlotConfig::SR14NetEquipSlotConfig() : equipslot(kEmptySymbol), component(kEmptySymbol), localcomponent(kEmptySymbol) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetUnlockColor::SR14NetUnlockColor() : values(0.f), name(kEmptySymbol) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetUnlockColorTarget::SR14NetUnlockColorTarget() : color(kEmptySymbol), propertyname(kEmptySymbol) {}
}}

namespace NRadEngine {
namespace NRadGame {
inline SR14NetUnlockContent::SR14NetUnlockContent()
    : texture(kEmptySymbol)
    , overridetarget(kEmptySymbol)
    , fps(0xf)
    , loopcount(0)
    , textures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , colortargets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetUnlockPrereqs::SR14NetUnlockPrereqs() : level(0), hidden(0) {}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14NetUnlock::SR14NetUnlock() : name(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14NetNumberConfig::SR14NetNumberConfig() : component(::NRadEngine::kEmptySymbol), elementname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
inline __int64 SR14NetEquipSlotConfig::Compare(const SR14NetEquipSlotConfig &a, const SR14NetEquipSlotConfig &b) { return CSymbol64::Compare(a.equipslot, b.equipslot); }
inline __int64 SR14NetUnlockColor::Compare(const SR14NetUnlockColor &a, const SR14NetUnlockColor &b) { return CSymbol64::Compare(a.name, b.name); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetNumberConfig::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(component);
    RAD_INSPECT(elementname);
    return 0;
}
}}

#include "engine/libs/json/cjsoninspectorread.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetUnlocks::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(numberconfig);
    RAD_INSPECT(equipslotconfigs);
    RAD_INSPECT(colors);
    return 0;
}
inline __int64 SR14NetUnlock::Compare(const SR14NetUnlock &a, const SR14NetUnlock &b) { return CSymbol64::Compare(a.name, b.name); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
inline __int64 SR14NetEquipSlotConfig::Compare(const SR14NetEquipSlotConfig &a, CSymbol64 b) { return CSymbol64::Compare(a.equipslot, b); }
}}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
inline __int64 SR14NetUnlockColor::Compare(const SR14NetUnlockColor &a, CSymbol64 b) { return CSymbol64::Compare(a.name, b); }
}}

namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetEquipSlotConfig::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, equipslot, "equipslot"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, component, "component"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, localcomponent, "localcomponent"));
    return 0;
}
template <class T0> int SR14NetUnlockColor::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, values, "values"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, name, "name"));
    return 0;
}
template <class T0> int SR14NetUnlockColorTarget::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, color, "color"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, propertyname, "propertyname"));
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetPlayerUnlocks::SR14NetPlayerUnlocks() {}
inline NRadEngine::NRadGame::SR14NetUnlocks::SR14NetUnlocks() {}
