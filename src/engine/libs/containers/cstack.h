#pragma once
#include "containers/ctable.h"

namespace NRadEngine {

template <class T, template <class> class B> class CStack : public B<T> {
public:
    CStack(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>()) : B<T>(p) {}
protected:
    unsigned int Validate() const { return this->Used() > 0; }
public:
    void Push(const T &v) { this->Grow(v); }
    T &Top() { RAD_ASSERT(Validate()); return *this->GetEntry(this->Last()); }
    const T &Top() const { RAD_ASSERT(Validate()); return *this->GetEntry(this->Last()); }
    void Top(T &v) const { RAD_ASSERT(Validate()); this->CopyEntry(this->iused - 1, v); }
    unsigned int Pop() {
        if (!Validate()) return 0;
        this->RemoveLast();
        return 1;
    }
    unsigned int Pop(T &v) {
        if (!Validate())
            return 0;
        this->CopyEntry(this->iused - 1, v);
        this->RemoveLast();
        return 1;
    }
};

}
