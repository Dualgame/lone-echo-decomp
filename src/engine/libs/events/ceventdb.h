#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/clockreadwrite.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEventDBT_; }
namespace NRadEngine { template <class T0, class T1> class CCallback; template <class T> class CEventDBT; }
namespace NRadEngine {
class CEventDBT_ {
public:
    virtual void UnregisterListeners(void *) = 0;
    virtual void FireEventT(::NRadEngine::CSymbol64, const void *, unsigned int, unsigned __int64) = 0;
    virtual void InvokeOrDeferEventT(::NRadEngine::CSymbol64, const void *, unsigned int, unsigned __int64) = 0;
};
}
static_assert(sizeof(::NRadEngine::CEventDBT_) == 8, "sizeof NRadEngine::CEventDBT_");
namespace NRadEngine {
class CEventDB {
public:
    struct SEventDB {
    public:
        ::NRadEngine::CSymbol64 eventid;
        void *db;
        ::NRadEngine::CCallback<void *,void> destroy;
        ::NRadEngine::CCallback<void *,void> firedeferred;
    };
    ::NRadEngine::CTable<::NRadEngine::CEventDB::SEventDB> dbs;
    ::NRadEngine::CLockReadWrite lock;
protected:
    ::NRadEngine::CEventDBT_ * GetDBPointer(::NRadEngine::CSymbol64) const;
public:
    void UnregisterListeners(void *);
    void FireEvent(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, unsigned int, unsigned __int64);
    void FireEvent(::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::CSymbol64 *, const void *, unsigned int, unsigned __int64);
    void FireDeferred();
    CEventDB(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    ~CEventDB();
protected:
    template <class T0> static void Destroy(void *);
    template <class T0> static void FireDeferredEvents(void *);
    template <class T0> ::NRadEngine::CEventDBT<T0> * GetDBPointer();
    template <class T0> ::NRadEngine::CEventDBT<T0> & GetDB();
    template <class T0> ::NRadEngine::CEventDBT<T0> & GetOrCreateDB();
public:
    template <class T0> void UnregisterListener(unsigned __int64);
    template <class T0> void FireEvent(const char *, const T0 &, unsigned int);
    template <class T0> void FireEvent(::NRadEngine::CSymbol64, const T0 &, unsigned int);
    template <class T0> unsigned __int64 RegisterListener(::NRadEngine::CSymbol64, const ::NRadEngine::CCallback<T0 const &,unsigned int> &);
};
}
static_assert(sizeof(::NRadEngine::CEventDB) == 64, "sizeof NRadEngine::CEventDB");
static_assert(offsetof(::NRadEngine::CEventDB, dbs) == 0, "offsetof NRadEngine::CEventDB::dbs");
static_assert(offsetof(::NRadEngine::CEventDB, lock) == 56, "offsetof NRadEngine::CEventDB::lock");
static_assert(sizeof(::NRadEngine::CEventDB::SEventDB) == 48, "sizeof NRadEngine::CEventDB::SEventDB");
static_assert(offsetof(::NRadEngine::CEventDB::SEventDB, eventid) == 0, "offsetof NRadEngine::CEventDB::SEventDB::eventid");
static_assert(offsetof(::NRadEngine::CEventDB::SEventDB, db) == 8, "offsetof NRadEngine::CEventDB::SEventDB::db");
static_assert(offsetof(::NRadEngine::CEventDB::SEventDB, destroy) == 16, "offsetof NRadEngine::CEventDB::SEventDB::destroy");
static_assert(offsetof(::NRadEngine::CEventDB::SEventDB, firedeferred) == 32, "offsetof NRadEngine::CEventDB::SEventDB::firedeferred");
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cringbuffer.h"
#include "engine/libs/multicore/casyncproc.h"

namespace NRadEngine {

template <class T> class CEventDBT : public CEventDBT_ {
public:
    struct SListener {
        CSymbol64 filter;
        CCallback<const T &, unsigned int> callback;
        unsigned __int64 next;
    };
    struct SRecord {
        CSymbol64 filter;
        unsigned __int64 index;
    };
    struct SParms {
        CSymbol64 filter;
        T evt;
    };

    CAsyncProc<SParms> addrecordproc;
    unsigned __int64 deadlist;
    CMap<CSymbol64, unsigned __int64> lookup;
    CTable<SListener> listeners;
    CTable<T> events;
    CTable<SRecord> records;
    CTable<CRingBuffer> ringbuffers;

protected:
    unsigned __int64 AllocListener();
    void FreeListener(unsigned __int64);
    void AddRecord(const SParms &);
    void CallListeners(unsigned __int64, const T &);

public:
    unsigned __int64 RegisterListener(CSymbol64, const CCallback<const T &, unsigned int> &);
    void UnregisterListener(unsigned __int64);
    virtual void UnregisterListeners(void *);
    void FireEvent(CSymbol64, const T &, unsigned int);
    void FireEvent(const char *, const T &, unsigned int);
    void InvokeOrDeferEvent(CSymbol64, const T &, unsigned int);
    void FireDeferred();
    CEventDBT();
    virtual ~CEventDBT();
    virtual void FireEventT(CSymbol64, const void *, unsigned int, unsigned __int64);
    virtual void InvokeOrDeferEventT(CSymbol64, const void *, unsigned int, unsigned __int64);
};

}
