#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "json/json.h"

#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CJsonInspectorRead; }
namespace NRadEngine { class CJsonReadArrayIter; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CJsonReadContext; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CJsonReadContext {
public:
    ::NRadEngine::CJsonInspectorRead & inspector;
    unsigned __int64 pathidx;
    CJsonReadContext(::NRadEngine::CJsonInspectorRead &, const char *);
    ~CJsonReadContext();
    virtual unsigned int Valid() const;
    operator bool() const;
};
}
static_assert(sizeof(::NRadEngine::CJsonReadContext) == 24, "sizeof NRadEngine::CJsonReadContext");
static_assert(offsetof(::NRadEngine::CJsonReadContext, pathidx) == 16, "offsetof NRadEngine::CJsonReadContext::pathidx");
namespace NRadEngine {
class CJsonReadArrayIter : public ::NRadEngine::CJsonReadContext {
public:
    unsigned __int64 i;
    unsigned __int64 n;
    unsigned __int64 pathidx;
    CJsonReadArrayIter(::NRadEngine::CJsonInspectorRead &, const char *);
    ~CJsonReadArrayIter();
    virtual unsigned int Valid() const;
    void Advance();
    ::NRadEngine::CJsonReadArrayIter & operator++();
};
}
static_assert(sizeof(::NRadEngine::CJsonReadArrayIter) == 48, "sizeof NRadEngine::CJsonReadArrayIter");
static_assert(offsetof(::NRadEngine::CJsonReadArrayIter, i) == 24, "offsetof NRadEngine::CJsonReadArrayIter::i");
static_assert(offsetof(::NRadEngine::CJsonReadArrayIter, n) == 32, "offsetof NRadEngine::CJsonReadArrayIter::n");
static_assert(offsetof(::NRadEngine::CJsonReadArrayIter, pathidx) == 40, "offsetof NRadEngine::CJsonReadArrayIter::pathidx");
namespace NRadEngine {
template <class A, class B> class CPair;
template <class T, __int64 N> class CFixedTable;
template <unsigned __int64 N> class CFixedStringT;
template <class T> class CTable;
template <class T> class CTableXT;
class CJsonInspectorRead {
public:
    const ::NRadEngine::CJson & json;
    ::NRadEngine::CString path;
    unsigned int append;
    ::NRadEngine::SPad<4> pad;
    CJsonInspectorRead(const ::NRadEngine::CJson &, unsigned int, ::NRadEngine::CAllocator &);
    CJsonInspectorRead(::NRadEngine::CJson &, unsigned int, ::NRadEngine::CAllocator &);
    CJsonInspectorRead(const ::NRadEngine::CJsonInspectorRead &);
    ::NRadEngine::CJsonInspectorRead & operator=(const ::NRadEngine::CJsonInspectorRead &);
    ~CJsonInspectorRead();
    const ::NRadEngine::CJson & Json() const;
    unsigned int Append() const;
    const char * Context() const;
    unsigned int ContextValid() const;
    unsigned __int64 ArrayCount();
    ::NRadEngine::CJsonReadContext PushContext(const char *);
    int Inspect(__int64 &, const char *);
    int Inspect(float &, const char *);
    int Inspect(::NRadEngine::CSymbol64 &, const char *);
    int Inspect(::NRadEngine::CSoundSymbol &, const char *);
    int Inspect(unsigned __int64 &, const char *);
    int Inspect(unsigned int &, const char *);
    int Inspect(int &, const char *);
    int Inspect(unsigned short &, const char *);
    int Inspect(short &, const char *);
    int Inspect(unsigned char &, const char *);
    int Inspect(char &, const char *);
    int Inspect(bool &, const char *);
    int Inspect(::NRadEngine::CString &, const char *);
    int Failure(const char *, ...) const;
    template <class T0> int InspectTable(T0 &, const char *);
    template <class T0> int InspectFlagBit(T0 &, T0, const char *);
    template <class T0> int InspectInteger(T0 &, const char *, void *);
    template <class T> int Inspect(T &, const char *);
    template <class A, class B> int Inspect(CPair<A, B> &, const char *);
    template <class T, __int64 N> int Inspect(CFixedTable<T, N> &, const char *);
    template <unsigned __int64 N> int Inspect(CFixedStringT<N> &, const char *);
    template <class T> int Inspect(CTable<T> &, const char *);
    template <class T> int Inspect(CTableXT<T> &, const char *);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CJsonInspectorRead) == 72, "sizeof NRadEngine::CJsonInspectorRead");
static_assert(offsetof(::NRadEngine::CJsonInspectorRead, path) == 8, "offsetof NRadEngine::CJsonInspectorRead::path");
static_assert(offsetof(::NRadEngine::CJsonInspectorRead, append) == 64, "offsetof NRadEngine::CJsonInspectorRead::append");
static_assert(offsetof(::NRadEngine::CJsonInspectorRead, pad) == 68, "offsetof NRadEngine::CJsonInspectorRead::pad");
namespace NRadEngine {

}
namespace NRadEngine {
inline CJsonReadContext::operator bool() const
{
    return Valid() > 0;
}

template <class T0>
int CJsonInspectorRead::InspectFlagBit(T0 & flags, T0 mask, const char * name)
{
    if (CJsonReadContext c_{*this, name})
    {
        json.Boolean(Context()) ? flags |= mask : flags &= ~mask;
    }
    return 0;
}
}
namespace NRadEngine {
inline CJsonReadContext::~CJsonReadContext() { inspector.path.Truncate(pathidx); }
}
namespace NRadEngine {
inline CJsonReadArrayIter::~CJsonReadArrayIter() {
    inspector.path.Truncate(pathidx);
}
}
namespace NRadEngine {

}

namespace NRadEngine {
inline const char * CJsonInspectorRead::Context() const { return path.Ascii(); }
}
namespace NRadEngine {
inline const CJson &CJsonInspectorRead::Json() const { return json; }
}

#include <limits>
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
template <class A, class B> class CPair;
template <class T, __int64 N> class CFixedTable;
template <class T> class CTable;
template <class T> class CTableXT;
template <unsigned __int64 N> class CFixedStringT;

inline unsigned __int64 CJsonInspectorRead::ArrayCount()
{
    if (json.TypeOf(Context()) == CJson::eArray)
        return json.Count(Context());
    return 0;
}

inline CJsonReadContext::CJsonReadContext(CJsonInspectorRead &inspector_, const char *name)
    : inspector(inspector_), pathidx(inspector_.path.Length())
{
    if (CSysString::Length(name) > 0)
    {
        if (name[0] != '[')
        {
            inspector_.path.Append('|');
            inspector_.path.Append(name, (unsigned __int64)-1);
            CSysString::Replace(inspector_.path.GetString() + pathidx + 1, '.', '|', 1);
        }
        else
            inspector_.path.Append(name, (unsigned __int64)-1);
    }
}

inline CJsonReadArrayIter::CJsonReadArrayIter(CJsonInspectorRead &inspector_, const char *name)
    : CJsonReadContext(inspector_, name), i(0), n(inspector_.ArrayCount()), pathidx(inspector_.path.Length())
{
    inspector_.path.Append("[0]", (unsigned __int64)-1);
}

inline void CJsonReadArrayIter::Advance()
{
    inspector.path.Truncate(pathidx);
    inspector.path.SPrintF("%s[%llu]", inspector.path.Ascii(), ++i);
}

inline CJsonReadArrayIter &CJsonReadArrayIter::operator++()
{
    Advance();
    return *this;
}

inline int CJsonInspectorRead::Inspect(__int64 &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
    {
        if (!json.IsBoolean(Context()))
            value = json.Int(Context(), value, 0);
        else
            value = json.Boolean(Context(), (unsigned int)value, 0);
    }
    return 0;
}

inline int CJsonInspectorRead::Inspect(float &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
        value = json.Real(Context(), value, 0);
    return 0;
}

inline int CJsonInspectorRead::Inspect(CSymbol64 &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
        value = json.Symbol(Context(), value, 0);
    return 0;
}

template <class T0> int CJsonInspectorRead::InspectInteger(T0 &value, const char *name, void *)
{
    __int64 v = value;
    RAD_RETURN_ON_ERROR(Inspect(v, name));
    if (v != -1)
    {
        if ((unsigned __int64)v > (unsigned __int64)(std::numeric_limits<T0>::max)())
            return Failure("Integer is out of the range supported by its storage type");
        value = (T0)v;
    }
    else
        value = STypeTraits<T0>::NeverIndex();
    return 0;
}

template <> inline int CJsonInspectorRead::InspectInteger<int>(int &value, const char *name, void *)
{
    __int64 v = value;
    RAD_RETURN_ON_ERROR(Inspect(v, name));
    if (v < (std::numeric_limits<int>::min)() || v > (std::numeric_limits<int>::max)())
        return Failure("Integer is out of the range supported by its storage type");
    value = (int)v;
    return 0;
}

inline int CJsonInspectorRead::Inspect(unsigned int &value, const char *name)
{
    return InspectInteger(value, name, 0);
}

inline int CJsonInspectorRead::Inspect(unsigned short &value, const char *name)
{
    return InspectInteger(value, name, 0);
}
inline int CJsonInspectorRead::Inspect(unsigned __int64 &value, const char *name)
{
    return InspectInteger(value, name, 0);
}

inline int CJsonInspectorRead::Inspect(unsigned char &value, const char *name)
{
    return InspectInteger(value, name, 0);
}
inline int CJsonInspectorRead::Inspect(int &value, const char *name)
{
    return InspectInteger(value, name, 0);
}

template <class T> int CJsonInspectorRead::Inspect(T &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
        RAD_RETURN_ON_ERROR(value.Inspect(*this));
    return 0;
}

template <class A, class B> int CJsonInspectorRead::Inspect(CPair<A, B> &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
    {
        RAD_RETURN_ON_ERROR(Inspect(value.first, "[0]"));
        RAD_RETURN_ON_ERROR(Inspect(value.second, "[1]"));
    }
    return 0;
}

template <unsigned __int64 N> int CJsonInspectorRead::Inspect(CFixedStringT<N> &value, const char *name)
{
    if (CJsonReadContext c_{*this, name})
        value = json.TString(Context(), "", 0);
    return 0;
}

template <class T, __int64 N> int CJsonInspectorRead::Inspect(CFixedTable<T, N> &table, const char *name)
{
    table.RemoveAll();
    if (CJsonReadContext c_{*this, name})
    {
        if (ArrayCount() > N)
            return Failure("Fixed size array contains too many items (count: %llu, max: %u)", ArrayCount(), (unsigned int)N);
        for (CJsonReadArrayIter iter(*this, ""); iter.Valid(); ++iter)
        {
            table.Grow();
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table.GetLast(), SInspectName<const char *>::Get("", kEmptySymbol)));
        }
    }
    return 0;
}

template <class T> int CJsonInspectorRead::Inspect(CTable<T> &table, const char *name)
{
    return InspectTable(table, name);
}

template <class T> int CJsonInspectorRead::Inspect(CTableXT<T> &table, const char *name)
{
    return InspectTable(table, name);
}

template <class T0> int CJsonInspectorRead::InspectTable(T0 &table, const char *name)
{
    if (CJsonReadContext c_{*this, name})
    {
        if (!append)
            table.Reset(0, ArrayCount());
        for (CJsonReadArrayIter iter(*this, ""); iter.Valid(); ++iter)
        {
            table.Grow();
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table.GetLast(), SInspectName<const char *>::Get("", kEmptySymbol)));
        }
    }
    else if (!append)
        table.Reset();
    return 0;
}

inline unsigned int CJsonReadArrayIter::Valid() const
{ RAD_ASSERT(i >= n || inspector.ContextValid());
    return i < n ? 1 : 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CJsonInspectorRead::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}

inline NRadEngine::CJsonInspectorRead::CJsonInspectorRead(::NRadEngine::CJson &j, unsigned int a, ::NRadEngine::CAllocator &alloc) : json(j), path(CMemParmsT<unsigned __int64>()), append(a) {
    if (!j.Cached())
        j.EnableCache();
    path.SetAllocator(alloc);
}
inline NRadEngine::CJsonInspectorRead::CJsonInspectorRead(const ::NRadEngine::CJson &j, unsigned int a, ::NRadEngine::CAllocator &alloc) : json(j), path(CMemParmsT<unsigned __int64>()), append(a) {
    path.SetAllocator(alloc);
}
inline NRadEngine::CJsonInspectorRead::~CJsonInspectorRead() { RAD_ASSERT(path.Length() == 0);}

namespace NRadEngine {
inline unsigned int CJsonInspectorRead::ContextValid() const { return json.Valid(Context()); }
}

namespace NRadEngine {
inline unsigned int CJsonReadContext::Valid() const { return inspector.ContextValid(); }
}

namespace NRadEngine {
inline NRadEngine::CJsonReadContext NRadEngine::CJsonInspectorRead::PushContext(const char *path)
{
    return CJsonReadContext(*this, path);
}
}
