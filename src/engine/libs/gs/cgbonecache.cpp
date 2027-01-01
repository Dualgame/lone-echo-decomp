#include "gs/cgbonecache.h"
#include "engine/libs/numerics/srbftypes.h"
#include "essentials/callocatorselect.h"
#include "gs/cgs.h"
#include "gs/cgbufferpool.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CGBoneCache::Initialize(unsigned int num) {
    CSystemAllocatorSelect select;
    auto& curr = CGS::GetBoneCachePool();
    auto& prev = CGS::GetBonePrevCachePool();
    auto& vec = CGS::GetBoneVecCachePool();
    currhandle = curr.RequestMemory(num);
    prevhandle = prev.RequestMemory(num);
    vechandle = vec.RequestMemory(num);
    unsigned __int64 numrows = num * 3;
    prevbones.Reset(numrows, 0);
    for (unsigned __int64 i = 0; i < numrows; i += 3) {
        prevbones[i] = C4Vector::unitx;
        prevbones[i] = C4Vector::unity;
        prevbones[i] = C4Vector::unitz;
    }
    numbones = num;
}
}

namespace NRadEngine {
void CGBoneCache::Shutdown()
{
    CSystemAllocatorSelect select;
    auto& curr = CGS::GetBoneCachePool();
    auto& prev = CGS::GetBonePrevCachePool();
    auto& vec = CGS::GetBoneVecCachePool();
    curr.ReleaseMemory(currhandle);
    prev.ReleaseMemory(prevhandle);
    vec.ReleaseMemory(vechandle);
    prevbones.Reset();
}
}

#include "engine/libs/gs/cgbonecache.h"
#include "engine/libs/gs/cgbufferpool.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
void CGBoneCache::Update(const C4Vector * __restrict bones, const C3Vector * __restrict vecs) {
    prevhandle->FillData(&prevbones[0], prevhandle->Size());
    CMemory::Copy(&prevbones[0], bones, numbones * 0x30);
    currhandle->FillData(bones, currhandle->Size());
    vechandle->FillData(vecs, vechandle->Size());
}
}

namespace NRadEngine {
const SGBufferInput *CGBoneCache::BoneBuffer() const
{
    return currhandle->Input();
}
}

namespace NRadEngine {
const SGBufferInput *CGBoneCache::BoneBufferPrev() const
{
    return prevhandle->Input();
}
}

namespace NRadEngine {
const SGBufferInput *CGBoneCache::BoneBufferVect() const
{
    return vechandle->Input();
}
}
