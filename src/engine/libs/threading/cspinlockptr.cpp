#include "threading/cspinlockptr.h"
#include <new>

namespace NRadEngine {
CSpinLockPtr::CSpinLockPtr(void *memory) : allocator(0), ptr(0) {
    if (memory)
        ptr = (CSpinLock *)memory;
}
CSpinLockPtr::CSpinLockPtr(CAllocator &a) : allocator(0), ptr(0) { Create(a); }
void CSpinLockPtr::Create(CAllocator &a) {
    if (ptr) {
        RAD_ASSERT(allocator);
    }
    allocator = &a;
    ptr = new (allocator->AllocAligned(0x40, 0x40)) CSpinLock();
}
}
namespace NRadEngine {
void CSpinLockPtr::Destroy() {
    if (ptr) {
        if (allocator)
            allocator->FreeAligned(ptr);
        ptr = 0;
        allocator = 0;
    }
}
}
