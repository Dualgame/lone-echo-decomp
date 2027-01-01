#pragma once

#include "engine/libs/numerics/c4vector.h"

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgrenderpool.h"
#include "engine/libs/threading/cthread.h"
#include <stddef.h>
#include "essentials/cmemorycontext.h"
namespace NRadEngine { class CGDrawData; }
namespace NRadEngine { struct SGRenderQueueEntry; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
struct SGRenderQueueEntry {
public:
    const ::NRadEngine::CGDrawData * draw;
    unsigned short renderpool;
    unsigned short viewportmask;
    int sortpriority;
    unsigned int payload;
    ::NRadEngine::SPad<4> pad0;
};
}
static_assert(sizeof(::NRadEngine::SGRenderQueueEntry) == 24, "sizeof NRadEngine::SGRenderQueueEntry");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, draw) == 0, "offsetof NRadEngine::SGRenderQueueEntry::draw");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, renderpool) == 8, "offsetof NRadEngine::SGRenderQueueEntry::renderpool");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, viewportmask) == 10, "offsetof NRadEngine::SGRenderQueueEntry::viewportmask");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, sortpriority) == 12, "offsetof NRadEngine::SGRenderQueueEntry::sortpriority");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, payload) == 16, "offsetof NRadEngine::SGRenderQueueEntry::payload");
static_assert(offsetof(::NRadEngine::SGRenderQueueEntry, pad0) == 20, "offsetof NRadEngine::SGRenderQueueEntry::pad0");
namespace NRadEngine {
class CGRenderCollector {
public:
    ::NRadEngine::CThreadLock lock;
    ::NRadEngine::CTable<::NRadEngine::SGRenderQueueEntry> draws;
    ::NRadEngine::CTable<::NRadEngine::C4Vector> sortpositions;
    CGRenderCollector()
        : draws(CMemParmsT<unsigned __int64>(0, 0x200, CMemoryContext::CurrentPtr())),
          sortpositions(CMemParmsT<unsigned __int64>(0, 0x200, CMemoryContext::CurrentPtr())) {}
    ~CGRenderCollector();
    void Reset();
    unsigned int AddSortPosition(const ::NRadEngine::C3Vector &, float);
    unsigned int AddSortPositionMT(const ::NRadEngine::C3Vector &, float);
    void AddDrawData(::NRadEngine::CGRenderPool::ERenderPool, const ::NRadEngine::CGDrawData *, unsigned short, int, unsigned int);
    void AddDrawDataMT(::NRadEngine::CGRenderPool::ERenderPool, const ::NRadEngine::CGDrawData *, unsigned short, int, unsigned int);
    void AddMainPassDrawData(::NRadEngine::CGRenderPool::ERenderPool, const ::NRadEngine::CGDrawData *, unsigned short, int, unsigned int, unsigned int);
    void AddPrepassDrawData(::NRadEngine::CGRenderPool::ERenderPool, const ::NRadEngine::CGDrawData *, unsigned short);
    void AddShadowDrawData(unsigned int, const ::NRadEngine::CGDrawData *, ::NRadEngine::CGRenderPool::ERenderPool);
    void AddCascadeDrawData(unsigned int, const ::NRadEngine::CGDrawData *, ::NRadEngine::CGRenderPool::ERenderPool, unsigned short, unsigned __int64);
    void AddCascadeInstancedDrawData(const ::NRadEngine::CGDrawData *, ::NRadEngine::CGRenderPool::ERenderPool, unsigned short, unsigned __int64);
    unsigned __int64 DrawCount() const;
    const ::NRadEngine::CTable<::NRadEngine::SGRenderQueueEntry> & Draws() const;
    const ::NRadEngine::CTable<::NRadEngine::C4Vector> & SortPositions() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderCollector) == 152, "sizeof NRadEngine::CGRenderCollector");
static_assert(offsetof(::NRadEngine::CGRenderCollector, lock) == 0, "offsetof NRadEngine::CGRenderCollector::lock");
static_assert(offsetof(::NRadEngine::CGRenderCollector, draws) == 40, "offsetof NRadEngine::CGRenderCollector::draws");
static_assert(offsetof(::NRadEngine::CGRenderCollector, sortpositions) == 96, "offsetof NRadEngine::CGRenderCollector::sortpositions");

namespace NRadEngine {
}

namespace NRadEngine {
inline CGRenderCollector::~CGRenderCollector()
{
}
}

inline unsigned __int64 NRadEngine::CGRenderCollector::DrawCount() const { return draws.Used(); }
inline const ::NRadEngine::CTable<::NRadEngine::SGRenderQueueEntry> & NRadEngine::CGRenderCollector::Draws() const { return draws; }
inline const ::NRadEngine::CTable<::NRadEngine::C4Vector> & NRadEngine::CGRenderCollector::SortPositions() const { return sortpositions; }
