#pragma once

namespace NRadEngine {
class CSerializer;
template <class T> class CPointer64 {
public:
    T *ptr;
    CPointer64(T *p) : ptr(p) {}
    T *operator->() const { return ptr; }
    T *Value() const { return ptr; }
    operator T *() const { return ptr; }
    unsigned int operator==(T *p) const { return ptr == p; }
    unsigned int operator!=(T *p) const { return ptr != p; }
    void Assign(T *);
    int Serialize(CSerializer &);
};
static_assert(sizeof(CPointer64<int>) == 8, "sizeof NRadEngine::CPointer64<int>");
}

#include <stddef.h>
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class CSerializer; }
