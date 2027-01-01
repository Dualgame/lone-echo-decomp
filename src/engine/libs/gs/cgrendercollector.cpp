#include "gs/cgrendercollector.h"
#include "gs/cgdrawdata.h"
#include "gs/cgrenderpool.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CGRenderCollector::Reset()
{
    draws.SetUsed(0);
    sortpositions.SetUsed(0);
}
}

namespace NRadEngine {
unsigned int CGRenderCollector::AddSortPosition(const C3Vector &sortpos, float sortbias) {
    C4Vector v(false);
    v.x = sortpos.x;
    v.y = sortpos.y;
    v.z = sortpos.z;
    v.w = sortbias;
    sortpositions.Grow(v);
    return (unsigned int)(sortpositions.Used() - 1);
}
}

namespace NRadEngine {
unsigned int CGRenderCollector::AddSortPositionMT(const C3Vector &sortpos, float sortbias)
{
    CThreadLocker locker(lock);
    return AddSortPosition(sortpos, sortbias);
}
}

namespace NRadEngine {
void CGRenderCollector::AddDrawData(CGRenderPool::ERenderPool pool, const CGDrawData *drawdata, unsigned short vpmask, int sortpriority, unsigned int payload) {
    SGRenderQueueEntry entry;
    entry.draw = drawdata;
    entry.renderpool = pool;
    entry.viewportmask = vpmask;
    entry.sortpriority = sortpriority;
    entry.payload = payload;
    draws.Grow(entry);
}
}

namespace NRadEngine {
void CGRenderCollector::AddDrawDataMT(CGRenderPool::ERenderPool pool, const CGDrawData *drawdata, unsigned short vpmask, int sortpriority, unsigned int payload)
{
    CThreadLocker locker(lock);
    AddDrawData(pool, drawdata, vpmask, sortpriority, payload);
}
}

namespace NRadEngine {
void CGRenderCollector::AddMainPassDrawData(CGRenderPool::ERenderPool pool, const CGDrawData *drawdata, unsigned short vpmask, int sortpriority, unsigned int sortposidx, unsigned int enablegputiming)
{
    AddDrawData(pool, drawdata, vpmask, sortpriority, sortposidx);
}
}

namespace NRadEngine {
void CGRenderCollector::AddPrepassDrawData(CGRenderPool::ERenderPool pool, const CGDrawData *drawdata, unsigned short vpmask)
{
    AddDrawData(pool, drawdata, vpmask, 0, 0xffffffff);
}
}

namespace NRadEngine {
void CGRenderCollector::AddShadowDrawData(unsigned int shadowmapidx, const CGDrawData *drawdata, CGRenderPool::ERenderPool pool)
{
    AddDrawData(pool, drawdata, 0xffff, 0, shadowmapidx);
}
}

namespace NRadEngine {
void CGRenderCollector::AddCascadeDrawData(unsigned int boxidx, const CGDrawData *drawdata, CGRenderPool::ERenderPool pool, unsigned short vpmask, unsigned __int64 shadowmapidx)
{
    if (shadowmapidx > 0 && pool == CGRenderPool::eCascadeGeo)
        pool = CGRenderPool::eCascadeGeo2;
    AddDrawData(pool, drawdata, vpmask, 0, boxidx);
}
}

namespace NRadEngine {
void CGRenderCollector::AddCascadeInstancedDrawData(const CGDrawData *drawdata, CGRenderPool::ERenderPool pool, unsigned short vpmask, unsigned __int64 shadowmapidx)
{
    if (shadowmapidx > 0)
        pool = CGRenderPool::eCascadeInstanced2;
    AddDrawData(pool, drawdata, vpmask, 0, 0);
}
}
