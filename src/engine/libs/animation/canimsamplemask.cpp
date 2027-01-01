#include "animation/canimsamplemask.h"
#include "essentials/callocator.h"
#include "animation/data/skeletontypes.h"
#include "animation/data/animtypes.h"

namespace NRadEngine {
void NRadEngine::CAnimSampleMask::Initialize(char * mem, const NRadEngine::CSkeletonData * skel) {
    skeleton = skel;
    enabled = 0;

    const unsigned __int64 numreals = skel->bindpose.reals.Used();
    const unsigned __int64 numtransf = skel->bindpose.transforms.Used();
    const unsigned __int64 numnutransf = skel->bindpose.transformsnu.Used();
    const unsigned __int64 numsymbols = skel->bindpose.symbols.Used();

    const unsigned __int64 realmem = NRadEngine::align(numreals, (unsigned __int64)32) >> 3;
    const unsigned __int64 transfmem = NRadEngine::align(numtransf, (unsigned __int64)32) >> 3;
    const unsigned __int64 nutransfmem = NRadEngine::align(numnutransf, (unsigned __int64)32) >> 3;

    auto initflags = [&](NRadEngine::CAnimPoseFlagsEx & flags, void * p, unsigned __int64 count) {
        flags.data = static_cast<unsigned int *>(p);
        flags.size = NRadEngine::align(count, (unsigned __int64)32) >> 5;
        flags.remaindermask = 0;
        const unsigned __int64 unusedbits = (flags.size << 5) - count;
        for (unsigned __int64 i = 0; i < unusedbits; ++i)
            flags.remaindermask |= 1u << (31 - i);
    };

    initflags(masks.reals, mem, numreals);
    mem += realmem;

    initflags(masks.transfts, mem, numtransf);
    mem += transfmem;

    initflags(masks.transfrs, mem, numtransf);
    mem += transfmem;

    initflags(masks.transfss, mem, numtransf);
    mem += transfmem;

    initflags(masks.nutransfs, mem, numnutransf);
    mem += nutransfmem;

    initflags(masks.symbols, mem, numsymbols);
}
}

namespace NRadEngine {
void CAnimSampleMask::Initialize(CAllocator & alloc, const CSkeletonData * skel) {
    if (memory)
        allocator->Free(memory);
    enabled = 0;
    skeleton = 0;
    memory = 0;
    allocator = 0;
    const SAnimPoseData & pose = skel->bindpose;
    unsigned __int64 size = (align(pose.reals.Used(), (unsigned __int64)32) >> 3)
                          + 3 * (align(pose.transforms.Used(), (unsigned __int64)32) >> 3)
                          + (align(pose.transformsnu.Used(), (unsigned __int64)32) >> 3)
                          + (align(pose.symbols.Used(), (unsigned __int64)32) >> 3);
    memory = (char *)alloc.Alloc(size);
    allocator = &alloc;
    Initialize(memory, skel);
}
}

namespace NRadEngine {
void CAnimSampleMask::Initialize(const CSkeletonData *skeletondata) { Initialize(CMemoryContext::Current(), skeletondata); }
}

namespace NRadEngine {
void CAnimSampleMask::Shutdown()
{
    if (memory)
        allocator->Free(memory);
    enabled = 0;
    skeleton = 0;
    memory = 0;
    allocator = 0;
}
}

namespace NRadEngine {
void CAnimSampleMask::Copy(const CAnimSampleMask &rhs)
{
    masks.reals.Copy(rhs.masks.reals);
    masks.transfts.Copy(rhs.masks.transfts);
    masks.transfrs.Copy(rhs.masks.transfrs);
    masks.transfss.Copy(rhs.masks.transfss);
    masks.nutransfs.Copy(rhs.masks.nutransfs);
    masks.symbols.Copy(rhs.masks.symbols);
}
}

namespace NRadEngine {
void CAnimSampleMask::Combine(const CAnimSampleMask &rhs)
{
    masks.reals.Combine(rhs.masks.reals);
    masks.transfts.Combine(rhs.masks.transfts);
    masks.transfrs.Combine(rhs.masks.transfrs);
    masks.transfss.Combine(rhs.masks.transfss);
    masks.nutransfs.Combine(rhs.masks.nutransfs);
    masks.symbols.Combine(rhs.masks.symbols);
}
}

namespace NRadEngine {
void CAnimSampleMask::Flood(unsigned int state) {
    masks.reals.Flood(state);
    masks.transfts.Flood(state);
    masks.transfrs.Flood(state);
    masks.transfss.Flood(state);
    masks.nutransfs.Flood(state);
    masks.symbols.Flood(state);
}
}

namespace NRadEngine {
unsigned int CAnimSampleMask::HasAtLeastOne() const {
    return masks.reals.HasAtLeastOne() || masks.transfts.HasAtLeastOne() || masks.transfrs.HasAtLeastOne() ||
           masks.transfss.HasAtLeastOne() || masks.nutransfs.HasAtLeastOne() || masks.symbols.HasAtLeastOne();
}
}

namespace NRadEngine {
unsigned int CAnimSampleMask::HasAll() const {
    return masks.reals.HasAll() && masks.transfts.HasAll() && masks.transfrs.HasAll() &&
           masks.transfss.HasAll() && masks.nutransfs.HasAll() && masks.symbols.HasAll();
}
}

namespace NRadEngine {
void CAnimSampleMaskStack::Push(const CAnimSampleMask &newmask, CAnimSampleMask &refmask)
{
    if (maskcount > 0) {
        refmask.SetEnabled(1);
        refmask.Copy(newmask);
        if (maskcount)
            refmask.Combine(*masks[maskcount - 1]);
        masks[maskcount] = &refmask;
        ++maskcount;
    } else {
        masks[maskcount] = &newmask;
        ++maskcount;
    }
}
}

namespace NRadEngine {
void CAnimSampleMaskStack::PushFirst(const CAnimSampleMask &mask)
{
    masks[maskcount++] = &mask;
}
}

namespace NRadEngine {
void CAnimSampleMaskStack::Pop()
{
    --maskcount;
    masks[maskcount] = 0;
}
}
