#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/clockreadwrite.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadTools { class CPropertyDataInit; }}
namespace NRadEngine { class CDynData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SDynFunction; }
namespace NRadEngine {
struct SDynFunctionHeader {
public:
    ::NRadEngine::CSymbol64 classname;
    ::NRadEngine::CSymbol64 id;
    unsigned __int64 classsize;
    unsigned __int64 references;
};
}
static_assert(sizeof(::NRadEngine::SDynFunctionHeader) == 32, "sizeof NRadEngine::SDynFunctionHeader");
static_assert(offsetof(::NRadEngine::SDynFunctionHeader, classname) == 0, "offsetof NRadEngine::SDynFunctionHeader::classname");
static_assert(offsetof(::NRadEngine::SDynFunctionHeader, id) == 8, "offsetof NRadEngine::SDynFunctionHeader::id");
static_assert(offsetof(::NRadEngine::SDynFunctionHeader, classsize) == 16, "offsetof NRadEngine::SDynFunctionHeader::classsize");
static_assert(offsetof(::NRadEngine::SDynFunctionHeader, references) == 24, "offsetof NRadEngine::SDynFunctionHeader::references");
namespace NRadEngine {
struct SDynFunction {
public:
    ::NRadEngine::SDynFunctionHeader header;
    int (* cdfunc)(::NRadEngine::NRadTools::CPropertyDataInit &, ::NRadEngine::CDynData *);
    SDynFunction(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, int (*)(::NRadEngine::NRadTools::CPropertyDataInit &, ::NRadEngine::CDynData *), unsigned __int64);
    static __int64 Compare(const ::NRadEngine::SDynFunction &, const ::NRadEngine::SDynFunction &);
    static __int64 Compare(const ::NRadEngine::SDynFunction &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SDynFunction) == 40, "sizeof NRadEngine::SDynFunction");
static_assert(offsetof(::NRadEngine::SDynFunction, header) == 0, "offsetof NRadEngine::SDynFunction::header");
static_assert(offsetof(::NRadEngine::SDynFunction, cdfunc) == 32, "offsetof NRadEngine::SDynFunction::cdfunc");
namespace NRadEngine {
class CDynFuncMap {
public:
    ::NRadEngine::CTable<::NRadEngine::SDynFunction> funcmap;
    ::NRadEngine::CLockReadWrite readwritelock;
    unsigned __int64 numrefs;
    static ::NRadEngine::CSymbol64 ID();
    CDynFuncMap() : numrefs(1) {}
    static void InitializeEnvData();
    static void ShutdownEnvData();
    static int (* LookupCreateDataCallback(::NRadEngine::CSymbol64))(::NRadEngine::NRadTools::CPropertyDataInit &, ::NRadEngine::CDynData *);
    static void RegisterFunctionData(::NRadEngine::SDynFunction &);
    static void UnregisterFunctionData(::NRadEngine::CSymbol64);
    template <class T> static void UnregisterType();
    template <class T> static void RegisterType();
};
}
static_assert(sizeof(::NRadEngine::CDynFuncMap) == 72, "sizeof NRadEngine::CDynFuncMap");
static_assert(offsetof(::NRadEngine::CDynFuncMap, funcmap) == 0, "offsetof NRadEngine::CDynFuncMap::funcmap");
static_assert(offsetof(::NRadEngine::CDynFuncMap, readwritelock) == 56, "offsetof NRadEngine::CDynFuncMap::readwritelock");
static_assert(offsetof(::NRadEngine::CDynFuncMap, numrefs) == 64, "offsetof NRadEngine::CDynFuncMap::numrefs");
namespace NRadEngine {
inline CSymbol64 CDynFuncMap::ID() { return RAD_SYM("CDynFuncMap"); }
}
namespace NRadEngine {
inline __int64 SDynFunction::Compare(const SDynFunction & a, const CSymbol64 & b) {
    return ((__int64)a.header.classname < (__int64)b) ? -1 : ((__int64)a.header.classname > (__int64)b);
}
inline __int64 SDynFunction::Compare(const SDynFunction & a, const SDynFunction & b) {
    return Compare(a, b.header.classname);
}
inline SDynFunction::SDynFunction(CSymbol64 classname, CSymbol64 id, int (*cdfunc_)(NRadTools::CPropertyDataInit &, CDynData *), unsigned __int64 classsize) : cdfunc(cdfunc_) {
    header.classname = classname;
    header.classsize = classsize;
    header.id = id;
    header.references = 1;
}
}

namespace NRadEngine {
template <class T> inline void CDynFuncMap::RegisterType() {
    SDynFunction func(T::ClassName(), T::Type(), 0, sizeof(T));
    RegisterFunctionData(func);
}
}

namespace NRadEngine {
template <class T> inline void CDynFuncMap::UnregisterType() { UnregisterFunctionData(T::ClassName()); }
}

#include "engine/libs/essentials/csymbol64.h"
