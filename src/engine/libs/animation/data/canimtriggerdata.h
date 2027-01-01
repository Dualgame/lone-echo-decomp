#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimTriggerData; }
namespace NRadEngine { class CAnimTriggerDataList; }
namespace NRadEngine { class CAnimTriggerDataRoot; }
namespace NRadEngine { class CLightQuantizerAnimTriggerData; }
namespace NRadEngine {
class CAnimTriggerData : public ::NRadEngine::CDynStruct {
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 ustart;
    unsigned __int64 uend;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAnimTriggerData(const ::NRadEngine::CAnimTriggerData &);
public:
    CAnimTriggerData(const ::NRadEngine::CAnimTriggerData::CDef &, unsigned __int64);
    CAnimTriggerData();
private:
    const ::NRadEngine::CAnimTriggerData & operator=(const ::NRadEngine::CAnimTriggerData &);
public:
    static const CDef &CAnimTriggerData::Definition()
    {
        static CDef def(ClassName(), Type());
        return def;
    }
    void Initialize();
    static ::NRadEngine::CSymbol64 AnimTriggerID();
};
}
static_assert(sizeof(::NRadEngine::CAnimTriggerData) == 32, "sizeof NRadEngine::CAnimTriggerData");
static_assert(offsetof(::NRadEngine::CAnimTriggerData, name) == 8, "offsetof NRadEngine::CAnimTriggerData::name");
static_assert(offsetof(::NRadEngine::CAnimTriggerData, ustart) == 16, "offsetof NRadEngine::CAnimTriggerData::ustart");
static_assert(offsetof(::NRadEngine::CAnimTriggerData, uend) == 24, "offsetof NRadEngine::CAnimTriggerData::uend");
static_assert(sizeof(::NRadEngine::CAnimTriggerData::CDef) == 32, "sizeof NRadEngine::CAnimTriggerData::CDef");
namespace NRadEngine {
class CAnimTriggerDataList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAnimTriggerDataList(const ::NRadEngine::CAnimTriggerDataList &);
public:
    CAnimTriggerDataList(const ::NRadEngine::CAnimTriggerDataList::CDef &, unsigned __int64);
    CAnimTriggerDataList();
private:
    const ::NRadEngine::CAnimTriggerDataList & operator=(const ::NRadEngine::CAnimTriggerDataList &);
public:
    static const CDef &CAnimTriggerDataList::Definition()
    {
        static CDef def(ClassName(), Type());
        return def;
    }
    const ::NRadEngine::CAnimTriggerData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CAnimTriggerDataList) == 8, "sizeof NRadEngine::CAnimTriggerDataList");
static_assert(sizeof(::NRadEngine::CAnimTriggerDataList::CDef) == 40, "sizeof NRadEngine::CAnimTriggerDataList::CDef");
namespace NRadEngine {
class CAnimTriggerDataRoot : public ::NRadEngine::CDynDataRoot {
public:
    class CDef : public ::NRadEngine::CDynDataRoot::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAnimTriggerDataRoot(const ::NRadEngine::CAnimTriggerDataRoot &);
public:
    CAnimTriggerDataRoot(const ::NRadEngine::CAnimTriggerDataRoot::CDef &, unsigned __int64);
    CAnimTriggerDataRoot();
private:
    const ::NRadEngine::CAnimTriggerDataRoot & operator=(const ::NRadEngine::CAnimTriggerDataRoot &);
public:
    static const ::NRadEngine::CAnimTriggerDataRoot::CDef & Definition();
    unsigned int AnimTriggerListValid() const;
    ::NRadEngine::CSymbol64 AnimTriggerListType() const;
    const ::NRadEngine::CAnimTriggerDataList & AnimTriggerList() const;
    ::NRadEngine::CAnimTriggerDataList & AnimTriggerList();
    unsigned int AnimTriggerListIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 AnimTriggerListCount() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimTriggerDataRoot) == 16, "sizeof NRadEngine::CAnimTriggerDataRoot");
static_assert(sizeof(::NRadEngine::CAnimTriggerDataRoot::CDef) == 32, "sizeof NRadEngine::CAnimTriggerDataRoot::CDef");
namespace NRadEngine {
class CLightQuantizerAnimTriggerData : public ::NRadEngine::CAnimTriggerData {
public:
    class CDef : public ::NRadEngine::CAnimTriggerData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CLightQuantizerAnimTriggerData(const ::NRadEngine::CLightQuantizerAnimTriggerData &);
public:
    CLightQuantizerAnimTriggerData(const ::NRadEngine::CLightQuantizerAnimTriggerData::CDef &, unsigned __int64);
    CLightQuantizerAnimTriggerData();
private:
    const ::NRadEngine::CLightQuantizerAnimTriggerData & operator=(const ::NRadEngine::CLightQuantizerAnimTriggerData &);
public:
    static const ::NRadEngine::CLightQuantizerAnimTriggerData::CDef & Definition();
    static ::NRadEngine::CSymbol64 AnimTriggerID();
    ::NRadEngine::CSymbol64 light;
    ::NRadEngine::CSymbol64 quantizer;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CLightQuantizerAnimTriggerData) == 48, "sizeof NRadEngine::CLightQuantizerAnimTriggerData");
static_assert(offsetof(::NRadEngine::CLightQuantizerAnimTriggerData, light) == 32, "offsetof NRadEngine::CLightQuantizerAnimTriggerData::light");
static_assert(offsetof(::NRadEngine::CLightQuantizerAnimTriggerData, quantizer) == 40, "offsetof NRadEngine::CLightQuantizerAnimTriggerData::quantizer");
static_assert(sizeof(::NRadEngine::CLightQuantizerAnimTriggerData::CDef) == 32, "sizeof NRadEngine::CLightQuantizerAnimTriggerData::CDef");

namespace NRadEngine {
inline const CAnimTriggerData &CAnimTriggerDataList::operator[](unsigned __int64 idx) const {
    return *reinterpret_cast<const CAnimTriggerData *>(GetPointer(idx, CAnimTriggerData::Definition().Type()));
}
}

namespace NRadEngine {
inline CAnimTriggerData::CDef::CDef(CSymbol64 name, CSymbol64 type) : CDynStruct::CDef(name, type) {}

}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSymbol64 NRadEngine::CAnimTriggerData::Type() { return RAD_SYM("AnimTrigger"); }

namespace NRadEngine {
inline CAnimTriggerDataList::CDef::CDef(CSymbol64 name, CSymbol64 type) : CDynList::CDef(name, type, CAnimTriggerData::Type()) {}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const CAnimTriggerDataList &CAnimTriggerDataRoot::AnimTriggerList() const
{
    const CAnimTriggerDataList *list = Get<CAnimTriggerDataList>(1);
    RAD_ASSERT(list != nullptr);
    return *list;
}
}

namespace NRadEngine {
inline unsigned __int64 CAnimTriggerData::CDef::Count() const { return 0; }
inline unsigned int CAnimTriggerData::CDef::IsValidType(unsigned __int64 varname, CSymbol64 vartype) const { return CDynStruct::Definition().IsValidType(varname, vartype); }
inline const ::NRadEngine::CDynBase::CDef *CAnimTriggerDataList::CDef::Parent() const { return &CDynList::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAnimTriggerData::CDef::Parent() const { return &CDynStruct::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimTriggerData::ClassName() { return RAD_SYM("CAnimTriggerData"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimTriggerDataList::ClassName() { return RAD_SYM("CAnimTriggerDataList"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimTriggerDataList::Type() { return RAD_SYM("AnimTriggerList"); }
inline unsigned int NRadEngine::CAnimTriggerDataRoot::AnimTriggerListValid() const { return Valid(1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CLightQuantizerAnimTriggerData::Type() { return RAD_SYM("LightQuantizerTrigger"); }
