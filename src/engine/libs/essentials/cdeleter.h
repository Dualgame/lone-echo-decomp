#pragma once

#include "engine/libs/essentials/callocator.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/padding.h"
namespace NRadEngine {
template <class T> class CDeleterPolicyDelete {
public:
    static void Delete(CAllocator &allocator, T &object)
    {
        RAD_DELETE_IN_(allocator, object);
        object = 0;
    }
};
template <class T, template <class> class Policy> class CDeleter {
public:
    CAllocator &allocator;
    T &object;
    CDeleter(T &object_, CAllocator &allocator_) : allocator(allocator_), object(object_), enabled(1), pad(0) {}
    unsigned int enabled;
    SPad<4> pad;
    ~CDeleter() { Delete(); }
    void Disable() { enabled = 0; }
    void Delete()
    {
        if (enabled) {
            Policy<T>::Delete(allocator, object);
            enabled = 0;
        }
    }
};
}
