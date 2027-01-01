#include <windows.h>
#include "os/csysheap.h"
#include <malloc.h>

namespace NRadEngine {

void *CSysHeap::Alloc(unsigned __int64 size, ESysHeapType type, unsigned __int64 align, unsigned __int64 memstart) {
    (void)type;
    (void)memstart;

    return _aligned_malloc(size, align ? align : 1);
}

void *CSysHeap::VAlloc(void *address, unsigned __int64 size, unsigned int alloctype, unsigned int protection) {
    return VirtualAlloc(address, size, alloctype, protection);
}

void CSysHeap::Free(void *memory, unsigned __int64 size) {
    (void)size;
    _aligned_free(memory);
}

void CSysHeap::VFree(void *memory, unsigned __int64 size, unsigned int freetype) {
    VirtualFree(memory, size, freetype);
}

}
