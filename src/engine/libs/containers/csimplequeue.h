#pragma once

#include "containers/cmemblock.h"
#include "essentials/safecast.h"
#include "containers/csimpletable.h"
namespace NRadEngine {
template <class T0> class CSimpleQueue : public CSimpleTable<T0> {
public:
    unsigned int current;
    unsigned int end;
    CSimpleQueue();
    void Init(unsigned __int64, unsigned __int64, CAllocator *);
    void InitConstruct(unsigned __int64, unsigned __int64, CAllocator *);
    void Resize(unsigned int, unsigned __int64);
    void Reset(unsigned int);
    void RemoveAll();
    void Attach(void *, unsigned __int64);
    void Detach();
    T0 &Enqueue();
    void Enqueue(const T0 &);
    unsigned int Dequeue();
    unsigned int Dequeue(T0 &);
    void Remove(unsigned int);
    T0 &GetFirst();
    const T0 &GetFirst() const;
    T0 &GetLast();
    const T0 &GetLast() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    T0 &operator[](unsigned __int64) const;
    void *DataPointer();
};

template <class T0> CSimpleQueue<T0>::CSimpleQueue() {
    current = 0;
    end = 0;
}
template <class T0> void CSimpleQueue<T0>::Init(unsigned __int64 size, unsigned __int64 alignment, CAllocator *alloc) {
    Reset(alignment != 0);
    CSimpleTable<T0>::Init(size, alignment, alloc);
}
template <class T0> void CSimpleQueue<T0>::InitConstruct(unsigned __int64 size, unsigned __int64 alignment, CAllocator *alloc) {
    Reset(alignment != 0);
    CSimpleTable<T0>::InitConstruct(size, alignment, alloc);
}
template <class T0> void CSimpleQueue<T0>::Reset(unsigned int aligned) {
    current = 0;
    end = 0;
    CSimpleTable<T0>::Reset(aligned);
}
template <class T0> void CSimpleQueue<T0>::RemoveAll() {
    current = 0;
    end = 0;
    CSimpleTable<T0>::RemoveAll();
}
template <class T0> T0 &CSimpleQueue<T0>::Enqueue() {
    RAD_ASSERT(this->Full() == false);
    T0 &entry = this->data[end];
    if (++end == this->max)
        end = 0;
    ++this->n;
    return entry;
}
template <class T0> void CSimpleQueue<T0>::Enqueue(const T0 &value) {
    RAD_ASSERT(this->Full() == false);
    this->data[end] = value;
    if (++end == this->max)
        end = 0;
    ++this->n;
}
template <class T0> unsigned int CSimpleQueue<T0>::Dequeue() {
    if (this->IsEmpty())
        return 0;
    if (++current == this->max)
        current = 0;
    --this->n;
    return 1;
}
template <class T0> unsigned int CSimpleQueue<T0>::Dequeue(T0 &value) {
    if (this->IsEmpty())
        return 0;
    value = GetFirst();
    if (++current == this->max)
        current = 0;
    --this->n;
    return 1;
}
template <class T0> void CSimpleQueue<T0>::Remove(unsigned int i) {
    RAD_ASSERT(this->data != nullptr);
    RAD_ASSERT(this->IsEmpty() == false);
    RAD_ASSERT(i < this->max);
    RAD_ASSERT((current < end) ? (current <= i && i <= end) : (current <= i || i <= end));
    unsigned int idx = i;
    unsigned int next = GetNextIndex(idx);
    while (next != 0xffffffff) {
        CMemory::Move(&this->data[idx], &this->data[next], sizeof(T0));
        idx = next;
        next = GetNextIndex(next);
    }
    this->SetUsed(this->Used() - 1);
    if (end > 0)
        --end;
    else
        end = uint32_(this->max) - 1;
}
template <class T0> T0 &CSimpleQueue<T0>::GetFirst() {
    RAD_ASSERT(this->IsEmpty() == false);
    return this->data[current];
}
template <class T0> const T0 &CSimpleQueue<T0>::GetFirst() const {
    RAD_ASSERT(this->IsEmpty() == false);
    return this->data[current];
}
template <class T0> T0 &CSimpleQueue<T0>::GetLast() {
    unsigned __int64 last = end == 0 ? this->max - 1 : end - 1;
    return this->data[last];
}
template <class T0> unsigned int CSimpleQueue<T0>::GetFirstIndex() const {
    RAD_ASSERT(this->IsEmpty() == false);
    return current;
}
template <class T0> unsigned int CSimpleQueue<T0>::GetLastIndex() const {
    RAD_ASSERT(this->IsEmpty() == false);
    unsigned int last = end == 0 ? uint32_(this->max) - 1 : end - 1;
    return last;
}
template <class T0> unsigned int CSimpleQueue<T0>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < this->max);
    ++curridx;
    if (curridx == this->max)
        curridx = 0;
    if (curridx == end)
        return 0xffffffff;
    else
        return curridx;
}
template <class T0> unsigned int CSimpleQueue<T0>::GetPrevIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < this->max);
    if (curridx == current)
        return 0xffffffff;
    if (curridx == 0)
        curridx = uint32_(this->max) - 1;
    else
        --curridx;
    return curridx;
}
template <class T0> T0 &CSimpleQueue<T0>::operator[](unsigned __int64 i) const {
    RAD_ASSERT(this->data != 0);
    RAD_ASSERT(i < this->max);
    RAD_ASSERT((current < end) ? (current <= i && i <= end) : (current <= i || i <= end));
    return this->data[i];
}
}
