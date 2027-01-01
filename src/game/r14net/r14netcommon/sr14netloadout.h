#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadoutItem; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadoutInstance; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadout; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetLoadoutItem {
public:
    ::NRadEngine::CSymbol64 itemslot;
    ::NRadEngine::CSymbol64 item;
    SR14NetLoadoutItem();
    SR14NetLoadoutItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetLoadoutItem &, const ::NRadEngine::NRadGame::SR14NetLoadoutItem &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetLoadoutItem &, ::NRadEngine::CSymbol64);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLoadoutItem) == 16, "sizeof NRadEngine::NRadGame::SR14NetLoadoutItem");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutItem, itemslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetLoadoutItem::itemslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutItem, item) == 8, "offsetof NRadEngine::NRadGame::SR14NetLoadoutItem::item");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLoadoutInstance {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLoadoutItem> items;
    ::NRadEngine::CSymbol64 name;
    SR14NetLoadoutInstance();
    ::NRadEngine::NRadGame::SR14NetLoadoutInstance & operator=(const ::NRadEngine::NRadGame::SR14NetLoadoutInstance &);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLoadoutInstance) == 64, "sizeof NRadEngine::NRadGame::SR14NetLoadoutInstance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutInstance, items) == 0, "offsetof NRadEngine::NRadGame::SR14NetLoadoutInstance::items");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutInstance, name) == 56, "offsetof NRadEngine::NRadGame::SR14NetLoadoutInstance::name");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLoadout {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLoadoutInstance> instances;
    unsigned short number;
    ::NRadEngine::SPad<6> pad_;
    SR14NetLoadout() : instances(), number(0) {}
    void From(const ::NRadEngine::CJson &, const char *);
    void To(::NRadEngine::CJson &, const char *);
    template <class T0> int Inspect(T0 &);
    SR14NetLoadout &operator=(const SR14NetLoadout &other)
    {
        if (this != &other) {
            number = other.number;
            instances.RemoveAll();
            for (unsigned __int64 i = 0; i < other.instances.Used(); ++i)
                instances.Grow(other.instances[i]);
        }
        return *this;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLoadout) == 64, "sizeof NRadEngine::NRadGame::SR14NetLoadout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadout, instances) == 0, "offsetof NRadEngine::NRadGame::SR14NetLoadout::instances");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadout, number) == 56, "offsetof NRadEngine::NRadGame::SR14NetLoadout::number");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadout, pad_) == 58, "offsetof NRadEngine::NRadGame::SR14NetLoadout::pad_");
namespace NRadEngine { namespace NRadGame {
inline SR14NetLoadoutItem::SR14NetLoadoutItem() : itemslot(kEmptySymbol), item(kEmptySymbol) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetLoadoutInstance::SR14NetLoadoutInstance() : items(), name(kEmptySymbol) {}
}}

namespace NRadEngine { namespace NRadGame {
inline __int64 SR14NetLoadoutItem::Compare(const SR14NetLoadoutItem &a, const SR14NetLoadoutItem &b) { return CSymbol64::Compare(a.itemslot, b.itemslot); }
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetLoadoutItem::SR14NetLoadoutItem(CSymbol64 slot, CSymbol64 name) : itemslot(slot), item(name) {}
inline __int64 SR14NetLoadoutItem::Compare(const SR14NetLoadoutItem &a, CSymbol64 key) { return CSymbol64::Compare(a.itemslot, key); }
}}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetLoadout::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, instances, "instances"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, number, "number"));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetLoadoutInstance &SR14NetLoadoutInstance::operator=(const SR14NetLoadoutInstance &other)
{
    if (this != &other) {
        name = other.name;
        items.RemoveAll();
        for (unsigned __int64 i = 0; i < other.items.Used(); ++i)
            items.Grow(other.items[i]);
    }
    return *this;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetLoadoutItem::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, itemslot, "itemslot"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, item, "item"));
    return 0;
}
template <class T0> int SR14NetLoadoutInstance::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, items, "items"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, name, "name"));
    return 0;
}
}}
