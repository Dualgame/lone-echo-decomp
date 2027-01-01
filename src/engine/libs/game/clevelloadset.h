#pragma once

#include "engine/libs/essentials/utils.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SLevelLoad; }
namespace NRadEngine {
struct SLevelLoad {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 levelname;
    ::NRadEngine::CSymbol64 loaderlevelname;
    unsigned int startdisabled;
    ::NRadEngine::C3Vector offset;
    SLevelLoad();
    SLevelLoad(::NRadEngine::CSymbol64, unsigned int, const ::NRadEngine::C3Vector &);
    static __int64 Compare(const ::NRadEngine::SLevelLoad &, const ::NRadEngine::SLevelLoad &);
    unsigned int operator==(const ::NRadEngine::SLevelLoad &) const;
    unsigned int operator!=(const ::NRadEngine::SLevelLoad &) const;
    unsigned int operator>(const ::NRadEngine::SLevelLoad &) const;
    unsigned int operator>=(const ::NRadEngine::SLevelLoad &) const;
    unsigned int operator<(const ::NRadEngine::SLevelLoad &) const;
    unsigned int operator<=(const ::NRadEngine::SLevelLoad &) const;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(levelname);
        RAD_INSPECT(loaderlevelname);
        RAD_INSPECT(startdisabled);
        RAD_INSPECT(offset);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SLevelLoad) == 32, "sizeof NRadEngine::SLevelLoad");
static_assert(offsetof(::NRadEngine::SLevelLoad, levelname) == 0, "offsetof NRadEngine::SLevelLoad::levelname");
static_assert(offsetof(::NRadEngine::SLevelLoad, loaderlevelname) == 8, "offsetof NRadEngine::SLevelLoad::loaderlevelname");
static_assert(offsetof(::NRadEngine::SLevelLoad, startdisabled) == 16, "offsetof NRadEngine::SLevelLoad::startdisabled");
static_assert(offsetof(::NRadEngine::SLevelLoad, offset) == 20, "offsetof NRadEngine::SLevelLoad::offset");
namespace NRadEngine {
class CLevelLoadSet : public ::NRadEngine::CFixedTable<::NRadEngine::SLevelLoad,32> {
public:
    static const unsigned __int64 kDataVersion;
    void Append(const ::NRadEngine::SLevelLoad &);
    unsigned int Contains(::NRadEngine::CSymbol64) const;
    unsigned __int64 Find(::NRadEngine::CSymbol64) const;
    void Prepend(const ::NRadEngine::SLevelLoad &);
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadSet) == 1032, "sizeof NRadEngine::CLevelLoadSet");
namespace NRadEngine {
inline unsigned int SLevelLoad::operator>(const SLevelLoad &rhs) const { return Compare(*this, rhs) > 0; }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SLevelLoad::SLevelLoad() : levelname(kEmptySymbol), startdisabled(0), offset(C3Vector::realmax) {}
inline SLevelLoad::SLevelLoad(CSymbol64 name, unsigned int disabled, const C3Vector &o) : levelname(name), startdisabled(disabled), offset(o) {}
inline __int64 SLevelLoad::Compare(const SLevelLoad &a, const SLevelLoad &b) { return CompareSimpleTypes<CSymbol64, CSymbol64>::Compare(a.levelname, b.levelname); }
}
