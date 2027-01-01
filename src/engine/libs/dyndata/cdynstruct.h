#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynitemblock.h"
#include <stddef.h>
namespace NRadEngine { class CDynStruct; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CDynStruct : public ::NRadEngine::CDynBase {
public:
    class CDef : public ::NRadEngine::CDynBase::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
private:
    CDynStruct(const ::NRadEngine::CDynStruct &);
public:
    CDynStruct(const ::NRadEngine::CDynStruct::CDef &, unsigned __int64);
private:
    const ::NRadEngine::CDynStruct & operator=(const ::NRadEngine::CDynStruct &);
public:
    ::NRadEngine::CDynItemBlock itemblock;
protected:
    char *GetPointer(unsigned __int64, ::NRadEngine::CSymbol64) const;
    template <class T> T *Get(unsigned __int64 index) const { return (T *)GetPointer(index, T::Definition().Type()); }
    static char *AddItem(::NRadEngine::CDynStruct *, unsigned __int64, unsigned __int64, const ::NRadEngine::CDynBase::CDef &);
public:
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static ::NRadEngine::CSymbol64 Construct();
    static const CDef &CDynStruct::Definition()
    {
        static CDef def(RAD_SYM("CDynStruct"), RAD_SYM("DynStruct"));
        return def;
    }
    static unsigned __int64 ExtraBytes();
    unsigned __int64 TotalSize() const;
    unsigned int Valid(unsigned __int64) const;
    ::NRadEngine::CSymbol64 TypeOf(unsigned __int64) const;
    unsigned int IndexIsA(unsigned __int64, ::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CDynStruct) == 8, "sizeof NRadEngine::CDynStruct");
static_assert(offsetof(::NRadEngine::CDynStruct, itemblock) == 0, "offsetof NRadEngine::CDynStruct::itemblock");
static_assert(sizeof(::NRadEngine::CDynStruct::CDef) == 32, "sizeof NRadEngine::CDynStruct::CDef");

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CDynStruct::ClassName() { return RAD_SYM("CDynStruct"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynStruct::Construct() { return RAD_SYM("DynamicStruct"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynStruct::Type() { return RAD_SYM("DynStruct"); }

namespace NRadEngine {
inline const CDynBase::CDef *CDynStruct::CDef::Parent() const { return &CDynBase::Definition(); }
inline unsigned __int64 CDynStruct::CDef::Count() const { return 0; }
inline unsigned int CDynStruct::CDef::IsValidType(unsigned __int64, CSymbol64) const { return 0; }
}
