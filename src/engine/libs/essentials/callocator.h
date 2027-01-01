#pragma once
#include "containers/cflags.h"
#include "essentials/csymbol.h"

namespace NRadEngine {

struct SAllocatorStats;

class CAllocator {
public:
    enum { eThreadSafe = 1, eFlexibleMem = 2, eAllowBypassFrees = 4, eBypassFrees = 8 };
    const char *label;
    CAllocator *parent;
    CAllocator *child;
    CAllocator *sibling;
private:
    static void LinkChildToParent(CAllocator *, CAllocator *);
    static void UnlinkChildFromParent(CAllocator *, CAllocator *);
public:
    CFlagsT<unsigned __int64, 1> flags;
protected:
    void Initialize(CAllocator *, const char *);
    void Shutdown();
public:
    CAllocator();
    virtual ~CAllocator();
    static CSymbol64 ID();
    virtual void *Alloc(unsigned __int64) = 0;
    virtual void *ReAlloc(const void *, unsigned __int64) = 0;
    virtual void *Calloc(unsigned __int64, unsigned __int64) = 0;
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64) = 0;
    virtual void *AllocAligned(unsigned __int64, unsigned __int64) = 0;
    virtual void Free(const void *) = 0;
    virtual void FreeAligned(const void *) = 0;
    virtual unsigned __int64 Used() const = 0;
    virtual unsigned __int64 Available() const = 0;
    virtual void Stats(SAllocatorStats &) const = 0;
    virtual void WriteAllocations() const = 0;
    virtual unsigned __int64 AllocationSize(const void *) const;
    virtual unsigned int MemIsInAllocator(const void *, unsigned __int64) const;
    virtual unsigned int IsElephantAllocator() const;
    const char *Label() const { return label; }
    CAllocator *Parent() const { return parent; }
    CAllocator *Child() const { return child; }
    CAllocator *Sibling() const { return sibling; }
    unsigned int ThreadSafe() const { return flags.True(eThreadSafe); }
    void SetThreadSafe(unsigned int threadsafe) { flags.SetTo(eThreadSafe, threadsafe); }
    unsigned int UsesFlexibleMemory() const;
    void SetUsesFlexibleMemory(unsigned int);
    unsigned int AllowBypassFrees() const;
    void StartBypassFrees();
};
static_assert(sizeof(::NRadEngine::CAllocator) == 48, "sizeof NRadEngine::CAllocator");

}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAllocator::ID() { return RAD_SYM("CAllocator"); }
