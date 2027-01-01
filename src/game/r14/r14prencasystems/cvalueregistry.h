#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
namespace NRadEngine {
class CSerializer;
class CValueCache;
template <class T> struct SValue {
    CSymbol64 name;
    T value;
};
template <class T> class CValueTable {
public:
    CTable<SValue<T> > values;
    unsigned short updatetag;
    SPad<6> padding;
protected:
    void UpdateCache(const CValueCache &) const;
public:
    CValueTable();
    virtual ~CValueTable();
    void RegisterValue(const CValueCache &);
    unsigned int HasValue(const CValueCache &) const;
    unsigned int HasValue(CSymbol64) const;
    T GetValue(const CValueCache &) const;
    T GetValue(CSymbol64) const;
    T &GetValue_(const CValueCache &);
    T &GetValue_(CSymbol64);
    void SetValue(const CValueCache &, T);
    void SetValue(CSymbol64, T);
    const CTable<SValue<T> > &Values() const;
    int Serialize(CSerializer &);
    void Reset();
};
}

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { template <class T0> class CValueTable; }
namespace NRadEngine { template <class T0> struct SValue; }
namespace NRadEngine { class CValueCache; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SVectorWithContext; }
namespace NRadEngine {
struct SVectorWithContext {
public:
    ::NRadEngine::C3Vector value;
    unsigned int isworld;
    SVectorWithContext();
    SVectorWithContext(const ::NRadEngine::C3Vector &, unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SVectorWithContext) == 16, "sizeof NRadEngine::SVectorWithContext");
static_assert(offsetof(::NRadEngine::SVectorWithContext, value) == 0, "offsetof NRadEngine::SVectorWithContext::value");
static_assert(offsetof(::NRadEngine::SVectorWithContext, isworld) == 12, "offsetof NRadEngine::SVectorWithContext::isworld");
namespace NRadEngine {
class CVectorWithContextValueTable : public ::NRadEngine::CValueTable<::NRadEngine::SVectorWithContext> {
public:
    void Translate(const ::NRadEngine::C3Vector &);
};
}
static_assert(sizeof(::NRadEngine::CVectorWithContextValueTable) == 72, "sizeof NRadEngine::CVectorWithContextValueTable");
namespace NRadEngine {
class CValueCache {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned short idx;
    unsigned short tag;
    ::NRadEngine::SPad<4> pad;
    CValueCache(::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 Name() const;
    unsigned int Valid() const;
    unsigned short Index() const;
    unsigned short Tag() const;
    void SetName(::NRadEngine::CSymbol64);
    void Invalidate();
};
}
static_assert(sizeof(::NRadEngine::CValueCache) == 16, "sizeof NRadEngine::CValueCache");
static_assert(offsetof(::NRadEngine::CValueCache, name) == 0, "offsetof NRadEngine::CValueCache::name");
static_assert(offsetof(::NRadEngine::CValueCache, idx) == 8, "offsetof NRadEngine::CValueCache::idx");
static_assert(offsetof(::NRadEngine::CValueCache, tag) == 10, "offsetof NRadEngine::CValueCache::tag");
static_assert(offsetof(::NRadEngine::CValueCache, pad) == 12, "offsetof NRadEngine::CValueCache::pad");
namespace NRadEngine {
class CValueRegistry {
public:
    ::NRadEngine::CValueTable<unsigned int> flagvalues;
    ::NRadEngine::CValueTable<int> intvalues;
    ::NRadEngine::CValueTable<unsigned __int64> uint64values;
    ::NRadEngine::CValueTable<float> realvalues;
    ::NRadEngine::CValueTable<::NRadEngine::CSymbol64> symbolvalues;
    ::NRadEngine::CVectorWithContextValueTable vectorvalues;
    void Translate(const ::NRadEngine::C3Vector &);
    void RegisterFlagValue(const ::NRadEngine::CValueCache &);
    void RegisterFlagValue(::NRadEngine::CSymbol64);
    void RegisterIntValue(const ::NRadEngine::CValueCache &);
    void RegisterIntValue(::NRadEngine::CSymbol64);
    void RegisterUInt64Value(const ::NRadEngine::CValueCache &);
    void RegisterUInt64Value(::NRadEngine::CSymbol64);
    void RegisterRealValue(const ::NRadEngine::CValueCache &);
    void RegisterRealValue(::NRadEngine::CSymbol64);
    void RegisterSymbolValue(const ::NRadEngine::CValueCache &);
    void RegisterSymbolValue(::NRadEngine::CSymbol64);
    void RegisterVectorValue(const ::NRadEngine::CValueCache &);
    void RegisterVectorValue(::NRadEngine::CSymbol64);
    unsigned int HasFlagValue(const ::NRadEngine::CValueCache &) const;
    unsigned int HasFlagValue(::NRadEngine::CSymbol64) const;
    unsigned int GetFlagValue(const ::NRadEngine::CValueCache &) const;
    unsigned int GetFlagValue(::NRadEngine::CSymbol64) const;
    unsigned int HasIntValue(const ::NRadEngine::CValueCache &) const;
    unsigned int HasIntValue(::NRadEngine::CSymbol64) const;
    int GetIntValue(const ::NRadEngine::CValueCache &) const;
    int GetIntValue(::NRadEngine::CSymbol64) const;
    unsigned int HasUInt64Value(const ::NRadEngine::CValueCache &) const;
    unsigned int HasUInt64Value(::NRadEngine::CSymbol64) const;
    unsigned __int64 GetUInt64Value(const ::NRadEngine::CValueCache &) const;
    unsigned __int64 GetUInt64Value(::NRadEngine::CSymbol64) const;
    unsigned int HasRealValue(const ::NRadEngine::CValueCache &) const;
    unsigned int HasRealValue(::NRadEngine::CSymbol64) const;
    float GetRealValue(const ::NRadEngine::CValueCache &) const;
    float GetRealValue(::NRadEngine::CSymbol64) const;
    unsigned int HasSymbolValue(const ::NRadEngine::CValueCache &) const;
    unsigned int HasSymbolValue(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 GetSymbolValue(const ::NRadEngine::CValueCache &) const;
    ::NRadEngine::CSymbol64 GetSymbolValue(::NRadEngine::CSymbol64) const;
    unsigned int HasVectorValue(const ::NRadEngine::CValueCache &) const;
    unsigned int HasVectorValue(::NRadEngine::CSymbol64) const;
    ::NRadEngine::C3Vector GetVectorValue(const ::NRadEngine::CValueCache &) const;
    ::NRadEngine::C3Vector GetVectorValue(::NRadEngine::CSymbol64) const;
    ::NRadEngine::SVectorWithContext GetVectorValueFull(const ::NRadEngine::CValueCache &) const;
    ::NRadEngine::SVectorWithContext GetVectorValueFull(::NRadEngine::CSymbol64) const;
    void SetFlagValue(const ::NRadEngine::CValueCache &, unsigned int);
    void SetFlagValue(::NRadEngine::CSymbol64, unsigned int);
    void SetIntValue(const ::NRadEngine::CValueCache &, int);
    void SetIntValue(::NRadEngine::CSymbol64, int);
    void SetUInt64Value(const ::NRadEngine::CValueCache &, unsigned __int64);
    void SetUInt64Value(::NRadEngine::CSymbol64, unsigned __int64);
    void SetRealValue(const ::NRadEngine::CValueCache &, float);
    void SetRealValue(::NRadEngine::CSymbol64, float);
    void SetSymbolValue(const ::NRadEngine::CValueCache &, ::NRadEngine::CSymbol64);
    void SetSymbolValue(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetVectorValue(const ::NRadEngine::CValueCache &, const ::NRadEngine::C3Vector &, unsigned int);
    void SetVectorValue(::NRadEngine::CSymbol64, const ::NRadEngine::C3Vector &, unsigned int);
    const ::NRadEngine::CTable<::NRadEngine::SValue<unsigned int> > & FlagValues() const;
    const ::NRadEngine::CTable<::NRadEngine::SValue<int> > & IntValues() const;
    const ::NRadEngine::CTable<::NRadEngine::SValue<unsigned __int64> > & UInt64Values() const;
    const ::NRadEngine::CTable<::NRadEngine::SValue<float> > & RealValues() const;
    const ::NRadEngine::CTable<::NRadEngine::SValue<::NRadEngine::CSymbol64> > & SymbolValues() const;
    const ::NRadEngine::CTable<::NRadEngine::SValue<::NRadEngine::SVectorWithContext> > & VectorValues() const;
    int Serialize(::NRadEngine::CSerializer &);
    void LoadReset();
};
}
static_assert(sizeof(::NRadEngine::CValueRegistry) == 432, "sizeof NRadEngine::CValueRegistry");
static_assert(offsetof(::NRadEngine::CValueRegistry, flagvalues) == 0, "offsetof NRadEngine::CValueRegistry::flagvalues");
static_assert(offsetof(::NRadEngine::CValueRegistry, intvalues) == 72, "offsetof NRadEngine::CValueRegistry::intvalues");
static_assert(offsetof(::NRadEngine::CValueRegistry, uint64values) == 144, "offsetof NRadEngine::CValueRegistry::uint64values");
static_assert(offsetof(::NRadEngine::CValueRegistry, realvalues) == 216, "offsetof NRadEngine::CValueRegistry::realvalues");
static_assert(offsetof(::NRadEngine::CValueRegistry, symbolvalues) == 288, "offsetof NRadEngine::CValueRegistry::symbolvalues");
static_assert(offsetof(::NRadEngine::CValueRegistry, vectorvalues) == 360, "offsetof NRadEngine::CValueRegistry::vectorvalues");

namespace NRadEngine {
template <class T> inline CValueTable<T>::CValueTable() : values(CMemParmsT<unsigned __int64>(0, 32)) { updatetag = 0; }
template <class T> inline CValueTable<T>::~CValueTable() {}
static_assert(sizeof(CValueTable<unsigned int>) == 72, "sizeof CValueTable<unsigned int>");
static_assert(sizeof(CValueTable<SVectorWithContext>) == 72, "sizeof CValueTable<SVectorWithContext>");
static_assert(sizeof(SValue<SVectorWithContext>) == 24, "sizeof SValue<SVectorWithContext>");
}
