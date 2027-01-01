#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include <stddef.h>
#include <string.h>
#include "essentials/padding.h"
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *where) throw() { return where; }
inline void __cdecl operator delete(void *, void *) throw() {}
#endif

namespace NRadEngine {
enum ESysHeapType : int;

class CMemory {
public:
    struct SVirtualQueryInfo {
        SVirtualQueryInfo();
        unsigned __int64 physicaladdress;
        const void *start;
        const void *end;
        ESysHeapType memtype;
        unsigned int protflags;
        unsigned int isflexible;
        unsigned int isdirect;
        unsigned int isstack;
        SPad<4> pad_;
        const char *name;
    };
protected:
    static unsigned int ArrayHeaderID(void *);
    static unsigned short ArrayCount(void *mem) { return (unsigned short)*(unsigned int *)mem; }
    static void SetArrayHeader(void *mem, unsigned short count) { *(unsigned int *)mem = 0xaaaa0000u | count; }
    static unsigned int ValidArrayHeader(void *mem) { return (*(unsigned int *)mem & 0xffff0000u) == 0xaaaa0000u; }
public:
    static void *Copy(void *, const void *, unsigned __int64);
    static void *Copy16(void *, const void *, unsigned __int64);
    static void *Copy128(void *, const void *, unsigned __int64);
    static void *Move(void *, const void *, unsigned __int64);
    static void *Fill(void *, unsigned char, unsigned __int64);
    static void *Zero(void *, unsigned __int64);
    static void *Fill32(void *, unsigned int, unsigned __int64);
    static __int64 Compare(const void *, const void *, unsigned __int64);
    static void SetProtection(const void *, unsigned __int64, unsigned __int64);
    static SVirtualQueryInfo VirtualQuery(const void *);
    template <class T0> static T0 *Construct(void *mem) { return new (mem) T0(); }
    template <class T0, class... T1> static T0 *Construct(void *p, T1 &&...args) { return new (p) T0(std::forward<T1>(args)...); }
    template <class T> static T *ConstructArray(void *mem, unsigned __int64 count_) {
        RAD_ASSERT(count_ < TNewCountType(~TNewArrayHeaderType(0xFFFF0000)));
        unsigned int *pmem = (unsigned int *)mem;
        unsigned short count = (unsigned short)count_;
        SetArrayHeader(pmem, count);
        T *beginmem = (T *)(pmem + 1);
        T *tmem = beginmem;
        for (unsigned short i = 0; i < count; ++i)
            new (tmem++) T();
        return beginmem;
    }
    template <class T0> static char *Destruct(T0 *p) {
        if (!p)
            return NULL;
        p->~T0();
        return (char *)p;
    }
    template <class T> static char *DestructArray(T *mem) {
        if (!mem)
            return NULL;
        unsigned int *pmem = (unsigned int *)mem - 1;
        RAD_ASSERT(ValidArrayHeader(pmem));
        for (unsigned short i = 0; i < ArrayCount(pmem); ++i)
            mem[i].~T();
        return (char *)pmem;
    }
};
static_assert(sizeof(::NRadEngine::CMemory) == 1, "sizeof NRadEngine::CMemory");

inline void *CMemory::Zero(void *p, unsigned __int64 n) { return Fill(p, 0, n); }
}
