#pragma once

#include "engine/libs/containers/csimpletable.h"
namespace NRadEngine {
template <class T> class CSimpleStack : public CSimpleTable<T> {
public:
    CSimpleStack() {}
    void Push(const T &v) { RAD_ASSERT(this->Full() == false); this->Grow(v); }
    unsigned int Pop(T &v) {
        if (this->IsEmpty())
            return 0;
        v = Top();
        this->RemoveLast();
        return 1;
    }
    T &Top() { RAD_ASSERT(this->IsEmpty() == false); return this->GetLast(); }
};
}
static_assert(sizeof(NRadEngine::CSimpleStack<unsigned int>) == 32, "sizeof NRadEngine::CSimpleStack<unsigned int>");
