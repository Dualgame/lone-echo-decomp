#pragma once

namespace NRadEngine {

struct SAllocatorStats {
    void *beginaddress;
    unsigned __int64 used;
    unsigned __int64 free;
    unsigned __int64 numallocations;
    unsigned __int64 maxused;
    unsigned __int64 maxnumallocations;
    unsigned __int64 largestfragmentsize;
    unsigned __int64 size;
    unsigned __int64 maxallowedallocationsize;
    unsigned __int64 minallowedallocationsize;
    unsigned __int64 defaultalignment;
    unsigned __int64 lostsize;
    const char *name;
    SAllocatorStats();
};
static_assert(sizeof(::NRadEngine::SAllocatorStats) == 104, "sizeof NRadEngine::SAllocatorStats");

struct SSharedAllocatorInterface {
    void *(*alloc)(void *, unsigned __int64);
    void *(*realloc)(void *, const void *, unsigned __int64);
    void *(*calloc)(void *, unsigned __int64, unsigned __int64);
    void *(*recalloc)(void *, const void *, unsigned __int64, unsigned __int64);
    void *(*allocaligned)(void *, unsigned __int64, unsigned __int64);
    void (*free)(void *, const void *);
    void (*freealigned)(void *, const void *);
    void *(*create)(void *, unsigned __int64, const char *);
    void (*destroy)(void *);
    void (*writeallocations)(void *, void *, unsigned __int64, const char *);
    unsigned __int64 (*memused)(void *);
    void (*stats)(void *, SAllocatorStats *);
    SSharedAllocatorInterface();
    void Validate();
};
static_assert(sizeof(::NRadEngine::SSharedAllocatorInterface) == 96, "sizeof NRadEngine::SSharedAllocatorInterface");

}

inline NRadEngine::SAllocatorStats::SAllocatorStats() : used(0), free(0), numallocations(0), maxused(0), maxnumallocations(0), largestfragmentsize(0), size(0), maxallowedallocationsize(0), minallowedallocationsize(0), defaultalignment(0), lostsize(0), name(nullptr) {}
