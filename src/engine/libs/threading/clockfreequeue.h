#pragma once
#include "os/thread/csysthread_win_xb1.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

template <class T> class CLockFreeQueue {
public:
    struct SHeader;
protected:
    CLockFreeQueue(CLockFreeQueue &);
public:
    CLockFreeQueue() : data(0), datacount(0) {
        header = (SHeader *)(headerstorage + ((0 - (unsigned __int64)headerstorage) & 63));
        header->iused = 0;
    }
protected:
    CLockFreeQueue &operator=(CLockFreeQueue &);
public:
    union UIndex {
        __int64 bits;
        struct {
            unsigned int index;
            unsigned int count;
        } data;
    };
    struct SNode {
        volatile UIndex next;
        T value;
        unsigned char pad_[(64 - (sizeof(UIndex) + sizeof(T)) % 64) % 64];
    };
    struct SHeader {
        volatile UIndex head;
        unsigned char pad0_[64 - sizeof(UIndex)];
        volatile UIndex tail;
        unsigned char pad1_[64 - sizeof(UIndex)];
        volatile UIndex free;
        unsigned char pad2_[64 - sizeof(UIndex)];
        volatile __int64 iused;
        unsigned char pad3_[64 - sizeof(__int64)];
    };
    SHeader *header;
    unsigned char headerstorage[sizeof(SHeader) + 64];
    SNode *data;
    unsigned __int64 datacount;
protected:
    void Setup();
public:
    ~CLockFreeQueue() { RAD_ASSERT(header->iused == 0); RAD_ASSERT(!data); header = 0; }
    void Initialize(unsigned __int64);
    void Shutdown() {
        CMemoryContext::Current().FreeAligned(data);
        Detach();
    }
    void Attach(void *, unsigned __int64);
    void Detach() {
        data = 0;
        datacount = 0;
        header->iused = 0;
    }
    unsigned int Enqueue(const T &);
    unsigned int Dequeue(T &);
    void Reset();
    unsigned int HasEntries() const { return header->iused > 0; }
    __int64 Used() const { return header->iused; }
    unsigned __int64 Size() const;
};

template <class T> void CLockFreeQueue<T>::Setup() {
    header->head.data.index = 0;
    header->tail.data.index = 0;
    header->head.data.count = 0;
    header->tail.data.count = 0;
    header->free.data.index = 1;
    header->free.data.count = 0;
    data[0].next.data.index = 0xffffffff;
    data[0].next.data.count = 0;
    for (unsigned int i = 1; i + 1 < datacount; i++) {
        data[i].next.data.index = i + 1;
        data[i].next.data.count = 0;
    }
    data[datacount - 1].next.data.index = 0xffffffff;
    data[datacount - 1].next.data.count = 1;
}

template <class T> void CLockFreeQueue<T>::Initialize(unsigned __int64 count) {
    unsigned __int64 size = sizeof(SNode) * count;
    Attach(CMemoryContext::Current().AllocAligned(64, size), size);
}

template <class T> void CLockFreeQueue<T>::Attach(void *mem, unsigned __int64 size) {
    RAD_ASSERT(!data);
    datacount = size / sizeof(SNode);
    RAD_ASSERT(datacount > 1);
    data = (SNode *)mem;
    Setup();
}

template <class T> unsigned int CLockFreeQueue<T>::Enqueue(const T &value) {
    __declspec(align(64)) volatile UIndex newnode;
    __declspec(align(64)) volatile UIndex last;
    __declspec(align(64)) volatile UIndex next;
    RAD_ASSERT(((((unsigned __int64)&(newnode.bits) ^ ((unsigned __int64)&(newnode.bits) - 1)) >> 1) + 1) >= 64); RAD_ASSERT(((((unsigned __int64)&(next.bits) ^ ((unsigned __int64)&(next.bits) - 1)) >> 1) + 1) >= 64); RAD_ASSERT(((((unsigned __int64)&(last.bits) ^ ((unsigned __int64)&(last.bits) - 1)) >> 1) + 1) >= 64);
    do {
        newnode.bits = header->free.bits;
        if (newnode.data.index == 0xffffffff)
            return 0;
        next.bits = data[newnode.data.index].next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&header->free.bits, newnode.bits, next.bits));
    CSysThread::AtomicIncrementVariable64(&header->iused);
    data[newnode.data.index].value = value;
    data[newnode.data.index].next.data.index = 0xffffffff;
    while (1) {
        last.bits = header->tail.bits;
        _ReadWriteBarrier();
        next.bits = data[last.data.index].next.bits;
        newnode.data.count = last.data.count + 1;
        data[newnode.data.index].next.data.count = newnode.data.count + 1;
        if (last.bits == header->tail.bits) {
            if (next.data.index == 0xffffffff) {
                if (CSysThread::AtomicUpdateVariable64(&data[last.data.index].next.bits, next.bits, newnode.bits)) {
                    CSysThread::AtomicUpdateVariable64(&header->tail.bits, last.bits, newnode.bits);
                    break;
                }
            } else {
                CSysThread::AtomicUpdateVariable64(&header->tail.bits, last.bits, next.bits);
            }
        }
    }
    return 1;
}

inline void DataSync() { _ReadWriteBarrier(); }

template <class T> unsigned int CLockFreeQueue<T>::Dequeue(T &value) {
    T v;
    __declspec(align(64)) volatile UIndex first;
    __declspec(align(64)) volatile UIndex next;
    __declspec(align(64)) volatile UIndex last;
    RAD_ASSERT(((((upint)&first.bits ^ ((upint)&first.bits - 1)) >> 1) + 1) >= 64);
    RAD_ASSERT(((((upint)&next.bits ^ ((upint)&next.bits - 1)) >> 1) + 1) >= 64);
    RAD_ASSERT(((((upint)&last.bits ^ ((upint)&last.bits - 1)) >> 1) + 1) >= 64);
    while (true) {
        first.bits = header->head.bits;
        last.bits = header->tail.bits;
        DataSync();
        next.bits = data[first.data.index].next.bits;
        DataSync();
        if (first.bits == header->head.bits && last.bits == header->tail.bits) {
            if (first.bits == last.bits) {
                if (next.data.index == 0xffffffff)
                    return 0;
                CSysThread::AtomicUpdateVariable64(&header->tail.bits, last.bits, next.bits);
            } else {
                if (next.data.index == 0xffffffff)
                    return 0;
                v = data[next.data.index].value;
                if (CSysThread::AtomicUpdateVariable64(&header->head.bits, first.bits, next.bits))
                    break;
            }
        }
    }
    value = v;
    do {
        next.bits = header->free.bits;
        data[first.data.index].next.bits = next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&header->free.bits, next.bits, first.bits));
    do { (void)(CSysThread::AtomicDecrementVariable64(&header->iused) > 0); } while (0);
    return 1;
}

}
