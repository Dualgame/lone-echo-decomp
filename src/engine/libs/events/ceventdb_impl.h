#pragma once

#include "engine/libs/events/ceventdb.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/threading/clockreadwrite.h"

namespace NRadEngine {

template <class T> unsigned __int64 CEventDBT<T>::AllocListener() {
    SListener *list = 0;
    unsigned __int64 index = deadlist;
    if (index == (unsigned __int64)-1) {
        listeners.Grow();
        index = listeners.Last();
        list = &listeners.GetLast();
    } else {
        list = &listeners[index];
        deadlist = list->next;
    }
    list->next = (unsigned __int64)-1;
    return index;
}

template <class T> void CEventDBT<T>::FreeListener(unsigned __int64 index) {
    SListener &list = listeners[index];
    list.next = deadlist;
    deadlist = index;
}

template <class T> void CEventDBT<T>::AddRecord(const SParms &parms) {
    events.Grow(parms.evt);
    records.Grow();
    SRecord &rec = records.GetLast();
    rec.index = events.Last();
    rec.filter = parms.filter;
}

template <class T>
unsigned __int64 CEventDBT<T>::RegisterListener(CSymbol64 filter, const CCallback<const T &, unsigned int> &callback) {
    unsigned __int64 idx = AllocListener();
    SListener &list = listeners[idx];
    list.filter = filter;
    list.callback = callback;
    list.next = (unsigned __int64)-1;
    unsigned __int64 lookupidx;
    if (lookup.FindKey(filter, lookupidx)) {
        unsigned __int64 *next = &lookup[lookupidx].Value();
        while (*next != (unsigned __int64)-1)
            next = &listeners[*next].next;
        *next = idx;
    } else
        lookup.AddKeyAtIndex(filter, idx, lookupidx);
    return idx;
}

template <class T> void CEventDBT<T>::UnregisterListener(unsigned __int64 handle) {
    SListener &list = listeners[handle];
    unsigned __int64 idx;
    const unsigned int found = lookup.FindKey(list.filter, idx);
    RAD_ASSERT(found);
    if (idx >= lookup.Used())
        return;
    unsigned __int64 *ptr = &lookup[idx].Value();
    unsigned __int64 count = 0;
    while (*ptr != handle && *ptr != (unsigned __int64)-1) {
        count++;
        ptr = &listeners[*ptr].next;
    }
    RAD_ASSERT(*ptr == handle);
    *ptr = listeners[handle].next;
    if (count == 0 && *ptr == (unsigned __int64)-1)
        lookup.RemoveKeyAt(idx);
    FreeListener(handle);
}

template <class T> void CEventDBT<T>::UnregisterListeners(void *object) {
    if (object == 0) {
        lookup.RemoveAllKeys();
        listeners.RemoveAll();
        deadlist = (unsigned __int64)-1;
    } else {
        for (unsigned __int64 lookupindex = lookup.Used() - 1; lookupindex != (unsigned __int64)-1; lookupindex--) {
            unsigned __int64 *indexptr = &lookup[lookupindex].Value();
            unsigned __int64 index = lookup[lookupindex].Value();
            unsigned __int64 count = 0;
            unsigned __int64 freed = 0;
            while (index != (unsigned __int64)-1) {
                count++;
                SListener &list = listeners[index];
                if (list.callback.Self() == object) {
                    *indexptr = list.next;
                    FreeListener(index);
                    freed++;
                } else
                    indexptr = &list.next;
                index = *indexptr;
            }
            if (count == freed)
                lookup.RemoveKeyAt(lookupindex);
        }
    }
}

template <class T> void CEventDBT<T>::CallListeners(unsigned __int64 lookupindex, const T &evt) {
    unsigned __int64 *indexptr = &lookup[lookupindex].Value();
    unsigned __int64 index = lookup[lookupindex].Value();
    unsigned __int64 count = 0;
    unsigned __int64 freed = 0;
    while (index != (unsigned __int64)-1) {
        count++;
        SListener &list = listeners[index];
        if (list.callback(evt)) {
            *indexptr = list.next;
            FreeListener(index);
            freed++;
        } else
            indexptr = &list.next;
        index = *indexptr;
    }
    if (count == freed)
        lookup.RemoveKeyAt(lookupindex);
}

template <class T> void CEventDBT<T>::FireEvent(CSymbol64 filter, const T &evt, unsigned int defer) {
    InvokeOrDeferEvent(filter, evt, defer);
    if ((__int64)filter != (__int64)kEmptySymbol)
        InvokeOrDeferEvent(kEmptySymbol, evt, defer);
}

template <class T> void CEventDBT<T>::FireEvent(const char *filter, const T &evt, unsigned int defer) {
    unsigned __int64 nlen = CSysString::Length(filter, (unsigned __int64)-1);
    while (nlen) {
        CSymbol64 filtersymbol(CSymbol64::CalculateSymbolValue(filter, kEmptySymbol, 0, nlen, 1));
        InvokeOrDeferEvent(filtersymbol, evt, defer);
        while (nlen && filter[--nlen] != '|') {
        }
    }
    InvokeOrDeferEvent(kEmptySymbol, evt, defer);
}

template <class T> void CEventDBT<T>::FireDeferred() {
    addrecordproc.ProcessRemaining();
    for (unsigned __int64 i = 0, used = records.Used(); i < used; i++) {
        SRecord &rec = records[i];
        const T &evt = events[rec.index];
        unsigned __int64 index;
        if (lookup.FindKey(rec.filter, index))
            CallListeners(index, evt);
    }
    events.RemoveAll();
    records.RemoveAll();
}

template <class T> void CEventDBT<T>::InvokeOrDeferEvent(CSymbol64 filter, const T &evt, unsigned int defer) {
    if (defer) {
        SParms p;
        p.filter = filter;
        p.evt = evt;
        addrecordproc.Process(p, ringbuffers[CThreadData<CTaskKernel, 0>()->CoreID()]);
    } else {
        unsigned __int64 index;
        if (lookup.FindKey(filter, index))
            CallListeners(index, evt);
    }
}

template <class T>
CEventDBT<T>::CEventDBT()
    : addrecordproc(16), deadlist((unsigned __int64)-1), lookup(CMemParmsT<unsigned __int64>(0, 32)), listeners(CMemParmsT<unsigned __int64>(128, 128)),
      events(CMemParmsT<unsigned __int64>(2048, 2048)), records(CMemParmsT<unsigned __int64>(2048, 2048)), ringbuffers(CMemParmsT<unsigned __int64>(8, 8)) {
    CCallback<const SParms &, void> proc = CCallback<const SParms &, void>::template Create<CEventDBT<T>, &CEventDBT<T>::AddRecord>(this);
    addrecordproc.SetProc(proc);
    unsigned __int64 threadcount = CGlobal<CTaskScheduler>::Instance() ? CGlobal<CTaskScheduler>::Instance()->UsedKernels() : 1;
    ringbuffers.Reset(threadcount, 0);
    for (unsigned __int64 i = 0; i < threadcount; i++) {
        CMemory::Construct<CRingBuffer>(&ringbuffers[i]);
        ringbuffers[i].Initialize(1024, 0);
    }
}

template <class T> CEventDBT<T>::~CEventDBT() {
    for (unsigned __int64 i = 0; i < ringbuffers.Used(); i++)
        ringbuffers[i].Shutdown();
    ringbuffers.Reset();
    lookup.Reset();
    listeners.Reset();
    events.Reset();
    records.Reset();
}

template <class T> void CEventDBT<T>::FireEventT(CSymbol64 filter, const void *evt, unsigned int defer, unsigned __int64 expectedsize) {
    FireEvent(filter, *static_cast<const T *>(evt), defer);
}

template <class T>
void CEventDBT<T>::InvokeOrDeferEventT(CSymbol64 filter, const void *evt, unsigned int defer, unsigned __int64 expectedsize) {
    InvokeOrDeferEvent(filter, *static_cast<const T *>(evt), defer);
}

template <class T> void CEventDB::Destroy(void *db) {
    CSystemAllocatorSelect sel_;
    RAD_DELETE((CEventDBT<T> *)db);
}

template <class T> void CEventDB::FireDeferredEvents(void *db) {
    CEventDBT<T> *pdb = (CEventDBT<T> *)db;
    pdb->FireDeferred();
}

template <class T> CEventDBT<T> *CEventDB::GetDBPointer() {
    CSymbol64 eventid = T::TypeId();
    for (unsigned __int64 i = 0, used = dbs.Used(); i < used; i++) {
        SEventDB &db = dbs[i];
        if (db.eventid == eventid)
            return (CEventDBT<T> *)db.db;
    }
    return 0;
}

template <class T> CEventDBT<T> &CEventDB::GetDB() {
    CEventDBT<T> *db = GetDBPointer<T>();
    RAD_ASSERT(db != 0);
    return *db;
}

template <class T> CEventDBT<T> &CEventDB::GetOrCreateDB() {
    CEventDBT<T> *pdb = GetDBPointer<T>();
    if (pdb)
        return *pdb;
    CSystemAllocatorSelect sel_;
    CEventDBT<T> *newdb = RAD_NEW(CEventDBT<T>);
    dbs.Grow();
    SEventDB &db = dbs.GetLast();
    db.eventid = T::TypeId();
    db.db = newdb;
    db.destroy = CCallback<void *, void>::Create<&CEventDB::Destroy<T> >();
    db.firedeferred = CCallback<void *, void>::Create<&CEventDB::FireDeferredEvents<T> >();
    return *newdb;
}

template <class T> unsigned __int64 CEventDB::RegisterListener(CSymbol64 filter, const CCallback<T const &, unsigned int> &callback) {
    CWriteLockerT<CLockReadWrite> wlock(lock);
    CEventDBT<T> &db = GetOrCreateDB<T>();
    return db.RegisterListener(filter, callback);
}

template <class T> void CEventDB::UnregisterListener(unsigned __int64 handle) {
    CWriteLockerT<CLockReadWrite> wlock(lock);
    CEventDBT<T> &db = GetDB<T>();
    db.UnregisterListener(handle);
}

template <class T> void CEventDB::FireEvent(CSymbol64 filter, const T &evt, unsigned int defer) {
    CReadLockerT<CLockReadWrite> rlock(lock);
    CEventDBT<T> *db = GetDBPointer<T>();
    if (db)
        db->FireEvent(filter, evt, defer);
}

template <class T> void CEventDB::FireEvent(const char *filter, const T &evt, unsigned int defer) {
    CReadLockerT<CLockReadWrite> rlock(lock);
    CEventDBT<T> *db = GetDBPointer<T>();
    if (db)
        db->FireEvent(filter, evt, defer);
}

}
inline NRadEngine::CEventDB::CEventDB(const ::NRadEngine::CMemParmsT<unsigned __int64> &p) : dbs(p) {}

namespace NRadEngine {

inline CEventDBT_ *CEventDB::GetDBPointer(CSymbol64 eventid) const {
    for (unsigned __int64 i = 0, used = dbs.Used(); i < used; i++) {
        SEventDB &db = dbs[i];
        if (db.eventid == eventid)
            return (CEventDBT_ *)db.db;
    }
    return 0;
}

inline void CEventDB::UnregisterListeners(void *object) {
    CWriteLockerT<CLockReadWrite> wlock(lock);
    for (unsigned __int64 i = 0, used = dbs.Used(); i < used; i++) {
        CEventDBT_ *db = (CEventDBT_ *)dbs[i].db;
        db->UnregisterListeners(object);
    }
}

inline void CEventDB::FireEvent(CSymbol64 eventid, CSymbol64 filter, const void *evt, unsigned int defer, unsigned __int64 expectedsize) {
    CReadLockerT<CLockReadWrite> rlock(lock);
    CEventDBT_ *db = GetDBPointer(eventid);
    if (db)
        db->FireEventT(filter, evt, defer, expectedsize);
}

inline void CEventDB::FireDeferred() {
    CWriteLockerT<CLockReadWrite> wlock(lock);
    for (unsigned __int64 i = 0, used = dbs.Used(); i < used; i++) {
        SEventDB &db = dbs[i];
        db.firedeferred(db.db);
    }
}

inline CEventDB::~CEventDB() {
    for (unsigned __int64 i = 0, used = dbs.Used(); i < used; i++) {
        SEventDB &db = dbs[i];
        db.destroy(db.db);
    }
    dbs.Reset();
}

}
