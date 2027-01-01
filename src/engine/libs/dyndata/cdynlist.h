#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynitemblock.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CDynList; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CDynList : public ::NRadEngine::CDynBase {
public:
    class CDef : public ::NRadEngine::CDynBase::CDef {
    public:
        ::NRadEngine::CSymbol64 contains;
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        ::NRadEngine::CSymbol64 Contains() const;
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    };
private:
    CDynList(const ::NRadEngine::CDynList &);
public:
    CDynList(const ::NRadEngine::CDynList::CDef &, unsigned __int64);
private:
    const ::NRadEngine::CDynList & operator=(const ::NRadEngine::CDynList &);
public:
    ::NRadEngine::CDynItemBlock itemblock;
protected:
    char *GetPointer(unsigned __int64, ::NRadEngine::CSymbol64) const;
    static char *AddItem(::NRadEngine::CDynList *, unsigned __int64, unsigned __int64, const ::NRadEngine::CDynBase::CDef &);
public:
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static ::NRadEngine::CSymbol64 Construct();
    static const CDef &CDynList::Definition()
    {
        static CDef def(ClassName(), Type(), kEmptySymbol);
        return def;
    }
    static unsigned __int64 ExtraBytes();
    template <class T> T *Get(unsigned __int64 index) const { return (T *)GetPointer(index, T::Definition().Type()); }
    unsigned __int64 Count() const;
    unsigned __int64 Used() const;
    unsigned __int64 TotalSize() const;
    unsigned int Valid(unsigned __int64) const;
    ::NRadEngine::CSymbol64 TypeOf(unsigned __int64) const;
    unsigned int IndexIsA(unsigned __int64, ::NRadEngine::CSymbol64) const;
    void Swap(unsigned __int64, unsigned __int64);
    static void Swap(::NRadEngine::CDynList &, unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CDynList) == 8, "sizeof NRadEngine::CDynList");
static_assert(offsetof(::NRadEngine::CDynList, itemblock) == 0, "offsetof NRadEngine::CDynList::itemblock");
static_assert(sizeof(::NRadEngine::CDynList::CDef) == 40, "sizeof NRadEngine::CDynList::CDef");
static_assert(offsetof(::NRadEngine::CDynList::CDef, contains) == 32, "offsetof NRadEngine::CDynList::CDef::contains");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline CDynList::CDef::CDef(CSymbol64 name, CSymbol64 type, CSymbol64 contains_) : CDynBase::CDef(name, type)
{
    construct = CDynList::Construct();
    contains = contains_;
}
}
namespace NRadEngine {
}

namespace NRadEngine {
inline const ::NRadEngine::CDynBase::CDef *CDynList::CDef::Parent() const { return &CDynBase::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CDynList::ClassName() { return RAD_SYM("CDynList"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynList::Construct() { return RAD_SYM("DynamicList"); }
inline unsigned __int64 NRadEngine::CDynList::Count() const { return itemblock.Count(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynList::Type() { return RAD_SYM("DynList"); }
