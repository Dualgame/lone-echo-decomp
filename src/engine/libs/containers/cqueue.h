#pragma once
#include "containers/ctable.h"

namespace NRadEngine {

template <class T> class CQueue : public CTable<T> {
protected:
    unsigned int Validate() const { return this->Used() > 0; }
public:
    CQueue(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>()) : CTable<T>(p) {}
    void Push(const T &entry) { this->Grow(entry); }
    unsigned int Pop() {
        if (!Validate())
            return 0;
        this->Remove(0, 1);
        return 1;
    }
    T &Front() {
        RAD_ASSERT(Validate());
        return *this->GetEntry(0);
    }
    const T &Back() const {
        RAD_ASSERT(Validate());
        return this->GetLast();
    }
    unsigned int Pop(T &entry) {
        if (!Validate())
            return 0;
        this->CopyEntry(0, entry);
        this->Remove(0, 1);
        return 1;
    }
};

}
