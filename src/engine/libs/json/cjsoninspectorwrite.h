#pragma once

#include "engine/libs/containers/cstring.h"
#include <stddef.h>
namespace NRadEngine { class CJsonInspectorWrite; }
namespace NRadEngine { class CJsonWriteArrayIter; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CJsonWriteContext; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CJsonWriteContext {
public:
    ::NRadEngine::CJsonInspectorWrite & inspector;
    unsigned __int64 pathidx;
    CJsonWriteContext(::NRadEngine::CJsonInspectorWrite &, const char *);
    ~CJsonWriteContext();
    unsigned int Valid() const;
    operator bool() const;
};
}
static_assert(sizeof(::NRadEngine::CJsonWriteContext) == 16, "sizeof NRadEngine::CJsonWriteContext");
static_assert(offsetof(::NRadEngine::CJsonWriteContext, pathidx) == 8, "offsetof NRadEngine::CJsonWriteContext::pathidx");
namespace NRadEngine {
class CJsonWriteArrayIter : public ::NRadEngine::CJsonWriteContext {
public:
    unsigned __int64 pathidx;
    unsigned __int64 i;
    CJsonWriteArrayIter(::NRadEngine::CJsonInspectorWrite &, const char *);
    ~CJsonWriteArrayIter();
    void Advance();
    ::NRadEngine::CJsonWriteArrayIter & operator++();
};
}
static_assert(sizeof(::NRadEngine::CJsonWriteArrayIter) == 32, "sizeof NRadEngine::CJsonWriteArrayIter");
static_assert(offsetof(::NRadEngine::CJsonWriteArrayIter, pathidx) == 16, "offsetof NRadEngine::CJsonWriteArrayIter::pathidx");
static_assert(offsetof(::NRadEngine::CJsonWriteArrayIter, i) == 24, "offsetof NRadEngine::CJsonWriteArrayIter::i");
namespace NRadEngine {
template <class A, class B> class CPair;
template <unsigned __int64 N> class CFixedStringT;
template <class T> class CTable;
template <class T> class CTableXT;
class CJsonInspectorWrite {
public:
    ::NRadEngine::CJson & json;
    ::NRadEngine::CString path;
    CJsonInspectorWrite(::NRadEngine::CJson &, ::NRadEngine::CAllocator &);
    CJsonInspectorWrite(const ::NRadEngine::CJsonInspectorWrite &);
    ~CJsonInspectorWrite();
    ::NRadEngine::CJsonInspectorWrite & operator=(const ::NRadEngine::CJsonInspectorWrite &);
    ::NRadEngine::CJson & Json() const;
    const char * Context() const;
    unsigned int ContextValid() const;
    ::NRadEngine::CJsonWriteContext PushContext(const char *);
    int Inspect(__int64, const char *);
    int Inspect(float, const char *);
    int Inspect(::NRadEngine::CSymbol64, const char *);
    int Inspect(::NRadEngine::CSoundSymbol, const char *);
    int Inspect(unsigned __int64, const char *);
    int Inspect(unsigned int, const char *);
    int Inspect(int, const char *);
    int Inspect(unsigned short, const char *);
    int Inspect(short, const char *);
    int Inspect(unsigned char, const char *);
    int Inspect(char, const char *);
    int Inspect(::NRadEngine::CString &, const char *);
    int Failure(const char *, ...) const;
    template <class T0> int InspectInteger(T0, const char *);
    template <class T0> int InspectTable(T0 &, const char *);
    template <class T0> int InspectFlagBit(T0 &, T0, const char *);
    template <class T> int Inspect(T &, const char *);
    template <class A, class B> int Inspect(CPair<A, B> &, const char *);
    template <unsigned __int64 N> int Inspect(CFixedStringT<N> &, const char *);
    template <class T> int Inspect(CTable<T> &, const char *);
    template <class T> int Inspect(CTableXT<T> &, const char *);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CJsonInspectorWrite) == 64, "sizeof NRadEngine::CJsonInspectorWrite");
static_assert(offsetof(::NRadEngine::CJsonInspectorWrite, path) == 8, "offsetof NRadEngine::CJsonInspectorWrite::path");

namespace NRadEngine {
inline CJsonWriteContext::~CJsonWriteContext()
{
    inspector.path.Truncate(pathidx);
}

inline CJsonWriteArrayIter::~CJsonWriteArrayIter()
{
    inspector.path.Truncate(pathidx);
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
#include "engine/libs/os/csysstring.h"
#include "json/json.h"
namespace NRadEngine {
inline CJsonWriteContext::CJsonWriteContext(CJsonInspectorWrite &inspector_, const char *name)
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
    if (!inspector_.json.Valid(inspector_.Context()))
        inspector_.json.SetNull(inspector_.Context());
}

inline unsigned int CJsonWriteContext::Valid() const
{
    return inspector.ContextValid();
}

inline CJsonWriteContext::operator bool() const
{
    return Valid() > 0;
}

inline CJsonWriteArrayIter::CJsonWriteArrayIter(CJsonInspectorWrite &inspector_, const char *name)
    : CJsonWriteContext(inspector_, name), pathidx(inspector_.path.Length()), i(0)
{
}

inline void CJsonWriteArrayIter::Advance()
{
    inspector.path.Truncate(pathidx);
    inspector.path.SPrintF("%s[%llu]", inspector.path.Ascii(), i++);
    if (!inspector.json.Valid(inspector.Context()))
        inspector.json.SetNull(inspector.Context());
}

inline CJsonWriteArrayIter &CJsonWriteArrayIter::operator++()
{
    Advance();
    return *this;
}

inline int CJsonInspectorWrite::Inspect(__int64 value, const char *name)
{
    if (CJsonWriteContext c_{*this, name})
        json.SetInt(Context(), value);
    return 0;
}

inline int CJsonInspectorWrite::Inspect(float value, const char *name)
{
    if (CJsonWriteContext c_{*this, name})
        json.SetReal(Context(), value);
    return 0;
}

inline int CJsonInspectorWrite::Inspect(CSymbol64 value, const char *name)
{
    if (CJsonWriteContext c_{*this, name})
        json.SetSymbol(Context(), value);
    return 0;
}

template <class T0> int CJsonInspectorWrite::InspectInteger(T0 value_, const char *name)
{
    __int64 value = value_;
    return Inspect(value, name);
}

inline int CJsonInspectorWrite::Inspect(unsigned int value, const char *name)
{
    return InspectInteger(value, name);
}

inline int CJsonInspectorWrite::Inspect(int value, const char *name)
{
    return InspectInteger(value, name);
}

inline int CJsonInspectorWrite::Inspect(unsigned short value, const char *name)
{
    return InspectInteger(value, name);
}

template <class T> int CJsonInspectorWrite::Inspect(T &value, const char *name)
{
    if (CJsonWriteContext c_{*this, name})
        RAD_RETURN_ON_ERROR(value.Inspect(*this));
    return 0;
}

template <class A, class B> int CJsonInspectorWrite::Inspect(CPair<A, B> &value, const char *name)
{
    CJsonWriteContext c_(*this, name);
    if (c_)
    {
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, value.first, "[0]"));
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, value.second, "[1]"));
    }
    return 0;
}

template <unsigned __int64 N> int CJsonInspectorWrite::Inspect(CFixedStringT<N> &value, const char *name)
{
    if (CJsonWriteContext c_{*this, name})
        json.SetString(Context(), value.Ascii());
    return 0;
}

template <class T> int CJsonInspectorWrite::Inspect(CTable<T> &table, const char *name)
{
    return InspectTable(table, name);
}

template <class T> int CJsonInspectorWrite::Inspect(CTableXT<T> &table, const char *name)
{
    return InspectTable(table, name);
}

template <class T0> int CJsonInspectorWrite::InspectTable(T0 &table, const char *name)
{
    if (table.Used() > 0)
    {
        CJsonWriteArrayIter iter(*this, name);
        if (iter)
        {
            for (unsigned __int64 i = 0, n = table.Used(); i < n; ++i)
            {
                ++iter;
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], SInspectName<const char *>::Get("", kEmptySymbol)));
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
template <class T0> int CJsonInspectorWrite::InspectFlagBit(T0 &flags, T0 bit, const char *name)
{
    CJsonWriteContext c_(*this, name);
    if (c_)
        json.SetBoolean(Context(), (flags & bit) != 0);
    return 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CJsonInspectorWrite::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}

#include "engine/libs/containers/cmemparms.h"
namespace NRadEngine {
inline CJsonInspectorWrite::CJsonInspectorWrite(CJson &j, CAllocator &allocator) : json(j), path(CMemParmsT<unsigned __int64>()) {
    j.ResetCache();
    path.SetAllocator(allocator);
}
inline CJsonInspectorWrite::~CJsonInspectorWrite() { RAD_ASSERT(path.Length() == 0); }
}

namespace NRadEngine {
inline const char *CJsonInspectorWrite::Context() const { return path.Ascii(); }
inline unsigned int CJsonInspectorWrite::ContextValid() const { return json.Valid(Context()); }
}

namespace NRadEngine {
inline CJsonWriteContext CJsonInspectorWrite::PushContext(const char *path) {
    return CJsonWriteContext(*this, path);
}
}
