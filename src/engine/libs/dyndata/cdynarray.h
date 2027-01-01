#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndata.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CDynArray; }
namespace NRadEngine { class CDynData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CDynTypeName; }
namespace NRadEngine {
class CDynArray : public ::NRadEngine::CDynBase {
public:
    class CDef : public ::NRadEngine::CDynBase::CDef {
    public:
        ::NRadEngine::CSymbol64 contains;
        unsigned short itemsize;
        unsigned char pad[6];
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        ::NRadEngine::CSymbol64 Contains() const;
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    };
private:
    CDynArray(const ::NRadEngine::CDynArray &);
public:
    CDynArray(const ::NRadEngine::CDynArray::CDef &, unsigned __int64);
private:
    const ::NRadEngine::CDynArray & operator=(const ::NRadEngine::CDynArray &);
public:
    ::NRadEngine::CDynOffset contains;
    unsigned short typesize;
    unsigned short itemsize;
    unsigned short count;
    unsigned short pad;
protected:
    unsigned __int64 Size() const;
    char *Get(unsigned __int64) const;
    static char *AddItem(::NRadEngine::CDynArray *, unsigned __int64, unsigned __int64, const ::NRadEngine::CDynBase::CDef &);
    static void SwapMembers(::NRadEngine::CDynArray &);
    static void SwapChildren(::NRadEngine::CDynArray &, ::NRadEngine::CDynData &);
public:
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static ::NRadEngine::CSymbol64 Construct();
    static const CDef &CDynArray::Definition() {
        static CDef def(ClassName(), Type(), kEmptySymbol, 0);
        return def;
    }
    unsigned __int64 Count() const;
    unsigned __int64 Used() const;
    const ::NRadEngine::CDynTypeName * ContainsType() const;
    void Swap(unsigned __int64, unsigned __int64);
    static void Swap(::NRadEngine::CDynArray &, unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CDynArray) == 16, "sizeof NRadEngine::CDynArray");
static_assert(offsetof(::NRadEngine::CDynArray, contains) == 0, "offsetof NRadEngine::CDynArray::contains");
static_assert(offsetof(::NRadEngine::CDynArray, typesize) == 8, "offsetof NRadEngine::CDynArray::typesize");
static_assert(offsetof(::NRadEngine::CDynArray, itemsize) == 10, "offsetof NRadEngine::CDynArray::itemsize");
static_assert(offsetof(::NRadEngine::CDynArray, count) == 12, "offsetof NRadEngine::CDynArray::count");
static_assert(offsetof(::NRadEngine::CDynArray, pad) == 14, "offsetof NRadEngine::CDynArray::pad");
static_assert(sizeof(::NRadEngine::CDynArray::CDef) == 48, "sizeof NRadEngine::CDynArray::CDef");
static_assert(offsetof(::NRadEngine::CDynArray::CDef, contains) == 32, "offsetof NRadEngine::CDynArray::CDef::contains");
static_assert(offsetof(::NRadEngine::CDynArray::CDef, itemsize) == 40, "offsetof NRadEngine::CDynArray::CDef::itemsize");
static_assert(offsetof(::NRadEngine::CDynArray::CDef, pad) == 42, "offsetof NRadEngine::CDynArray::CDef::pad");
inline NRadEngine::CDynArray::CDef::CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_, ::NRadEngine::CSymbol64 contains_, unsigned __int64 itemsize_)
    : ::NRadEngine::CDynBase::CDef(classname_, type_)
{
    construct = CDynArray::Construct();
    contains = contains_;
    RAD_ASSERT(itemsize_ <= 0xffff);
    itemsize = (unsigned short)itemsize_;
}
inline char *NRadEngine::CDynArray::Get(unsigned __int64 i) const { if (i >= count) return 0; return (char *)this + typesize + i * itemsize; }

namespace NRadEngine {
}

namespace NRadEngine {
inline const CDynBase::CDef *CDynArray::CDef::Parent() const { return &CDynBase::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CDynArray::ClassName() { return RAD_SYM("CDynArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynArray::Construct() { return RAD_SYM("DynamicArray"); }
inline unsigned __int64 NRadEngine::CDynArray::Count() const { return count; }
inline void NRadEngine::CDynArray::SwapMembers(::NRadEngine::CDynArray &) {}
inline ::NRadEngine::CSymbol64 NRadEngine::CDynArray::Type() { return RAD_SYM("DynArray"); }
