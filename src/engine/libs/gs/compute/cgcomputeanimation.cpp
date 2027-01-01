#include <stddef.h>
#include "gs/compute/cgcomputeanimation.h"
#include "engine/libs/essentials/cglobal.h"
#include "archive/carchive.h"
#include "essentials/cmemorycontext.h"
#include "scene/c3dscenegraph.h"
#include <new>
#include "essentials/callocator.h"
#include "gs/cgsurfacemanager.h"
namespace NRadEngine {
struct SGFlattenConstants {
public:
    float tmul;
    float tadd;
    unsigned int weightbuffersize;
    SGFlattenConstants();
};
}
static_assert(sizeof(::NRadEngine::SGFlattenConstants) == 12, "sizeof NRadEngine::SGFlattenConstants");
static_assert(offsetof(::NRadEngine::SGFlattenConstants, tmul) == 0, "offsetof NRadEngine::SGFlattenConstants::tmul");
static_assert(offsetof(::NRadEngine::SGFlattenConstants, tadd) == 4, "offsetof NRadEngine::SGFlattenConstants::tadd");
static_assert(offsetof(::NRadEngine::SGFlattenConstants, weightbuffersize) == 8, "offsetof NRadEngine::SGFlattenConstants::weightbuffersize");
#include "error/errormacros.h"
#include "gs/cgtexture.h"
#include "gs/cgcomputebarrier.h"
#include "gs/cgrawinterface.h"
#include "gs/cgs.h"
#include "gs/cgbufferpool.h"
#include "threading/clockfreequeue.h"
#include "threading/cthreaddata.h"
#include "containers/cstackallocator.h"
#include "essentials/safecast.h"
#include "gs/cgbuffer.h"
#include "essentials/cmemory.h"
namespace NRadEngine {
inline SGFlattenConstants::SGFlattenConstants() : tmul(0.0f), tadd(0.0f), weightbuffersize(0) {}
}

namespace NRadEngine {

void CGWeightedMaskPool::AllocateEntry(unsigned int width, unsigned int height, CAllocator &alloc, SWeightedMaskPoolEntry &entry, unsigned int fillblack)
{
    CMemory::Construct<SWeightedMaskPoolEntry>(&entry);

    void *textureinit = 0;
    if (fillblack) {
        const unsigned __int64 memsize = width * height;
        textureinit = CThreadData<CStackAllocator, 0>::Instance()->DirectAlloc(memsize, 0);
        CMemory::Fill32(textureinit, 0, memsize);
    }

    unsigned __int64 texturesize;
    CGSurfaceManager::CreateTexture2D(entry.targettexture, width, height, texturesize, (ETextureFormat)0, 1, 0, 0, 0, 1, 1, 0, (EMSAAMode)0, (EEQAASamples)0, 0, alloc, textureinit, "weighted_mask_compute_target");

    if (textureinit)
        CThreadData<CStackAllocator, 0>::Instance()->DirectFree((const char *)textureinit, 0);

    entry.targettextureout = CGSurfaceManager::CreateOutputTexture(entry.targettexture, eR8eUNORM, "weighted_mask_compute_target");

    SGFlattenConstants constants;
    SGConstantBufferInit init;
    init.size = sizeof(constants);
    init.dynamic = 1;
    init.attach = 0;
    init.slot = 3;
    init.data = &constants;
    entry.constantbuffer.Initialize(init, alloc);
    entry.used = 0;
}
}

namespace NRadEngine {
extern const unsigned __int64 kWeightedMaskPoolSize128x64, kWeightedMaskPoolSize256, kWeightedMaskPoolSize512;
void CGWeightedMaskPool::Initialize() {
    CAllocator &a = CMemoryContext::GpuStack();
    struct PoolSpec { unsigned width, height; unsigned __int64 count; };
    PoolSpec specs[] = {{128, 64, kWeightedMaskPoolSize128x64 + 1}, {256, 256, kWeightedMaskPoolSize256 + 1}, {512, 512, kWeightedMaskPoolSize512 + 1}};
    for (unsigned i = 0; i < 3; ++i) {
        const auto &s = specs[i];
        poolwidths[i] = s.width;
        poolheights[i] = s.height;
        pools[i].Reset(s.count, 0);
        AllocateEntry(s.width, s.height, a, pools[i][0], 1);
        pools[i][0].used = 1;
        pooldummys[i].pool = i;
        pooldummys[i].index = 0;
        for (unsigned __int64 j = 1; j < s.count; ++j)
            AllocateEntry(s.width, s.height, a, pools[i][j], 0);
    }
}
}

namespace NRadEngine {
void CGWeightedMaskPool::Shutdown()
{
    CAllocator &alloc = CMemoryContext::Allocator(eGpuStackAllocator);
    for (unsigned int i = 0; i < 3; ++i) {
        pools[i][0].used = 0;
        unsigned __int64 jused = pools[i].Used();
        for (unsigned __int64 j = 0; j < jused; ++j) {
            SWeightedMaskPoolEntry &entry = pools[i][j];
            entry.constantbuffer.Shutdown();
            CGSurfaceManager::DestroyOutputTexture(entry.targettextureout);
            CGSurfaceManager::DestroyTexture(entry.targettexture, 0, 1);
        }
        pools[i].RemoveAll();
    }
}
}

namespace NRadEngine {
CGWeightedMaskPool::THandle CGWeightedMaskPool::Request(unsigned int width, unsigned int height) {
    THandle handle;
    unsigned int pool = PoolIndex(width, height);
    if (pool != 4) {
        for (unsigned int j = 0, jused = uint32_(pools[pool].Used()); j < jused; ++j) {
            if (pools[pool][j].used == 0) {
                pools[pool][j].used = 1;
                handle.pool = pool;
                handle.index = j;
                break;
            }
        }
    }
    return handle;
}
}

namespace NRadEngine {
int SComputeWeightedMaskData::Initialize(unsigned __int64 numweights, CSymbol64 sourcetextureid, const C4Vector &_tmul, const C4Vector &_tadd)
{
    RAD_ASSERT(numweights > 0);
    weights.Reset(numweights, 0);
    prevweights.Reset(numweights, 0);
    for (unsigned __int64 i = 0; i < numweights; ++i) {
        weights[i] = 0.0f;
        prevweights[i] = 0.0f;
    }

    CGlobal<CGComputeAnimation> computeanimation(nullptr);
    weightsbuffer = computeanimation->BufferPool().RequestMemory(numweights);

    RAD_RETURN_ON_ERROR(sourcetexture.LoadAndInit(sourcetextureid, 0));

    width = uint32_(sourcetexture.Width());
    height = uint32_(sourcetexture.Height());
    tmul = _tmul;
    tadd = _tadd;
    RAD_ASSERT(width % 16 == 0);
    RAD_ASSERT(height % 16 == 0);
    numgroupsx = width / 16;
    numgroupsy = height / 16;

    poolhandle = computeanimation->MaskPool().RequestDummy(width, height);
    RAD_ASSERT(poolhandle.Valid());
    return 0;
}
}

namespace NRadEngine {
int SComputeWeightedMaskData::Shutdown()
{
    if (flags.True(1)) {
        CGWeightedMaskPool &maskpool = CGlobal<CGComputeAnimation>::Instance()->maskpool;
        CGWeightedMaskPool::THandle handle = poolhandle;
        maskpool.pools[handle.pool][handle.index].used = 0;
    }

    int erval = sourcetexture.UnloadAndShutdown();
    if (erval)
        return erval;

    CGlobal<CGComputeAnimation>::Instance()->bufferpool.ReleaseMemory(weightsbuffer);
    weights.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
unsigned int SComputeWeightedMaskData::Activate()
{
    CGWeightedMaskPool::THandle handle = CGlobal<CGComputeAnimation>::Instance()->MaskPool().Request(width, height);
    if (!handle.Valid())
        return 0;
    poolhandle = handle;
    flags.Set(1);
    return 1;
}
}

namespace NRadEngine {
void SComputeWeightedMaskData::ActivateCB()
{
    RAD_ASSERT(flags.False(2));
    SWeightedMaskPoolEntry &entry = CGlobal<CGComputeAnimation>::Instance()->MaskPool().Get(poolhandle);
    SGFlattenConstants *constants = (SGFlattenConstants *)entry.constantbuffer.Map();
    constants->tmul = tmul.x;
    constants->tadd = tadd.x;
    constants->weightbuffersize = uint32_(weights.Used());
    entry.constantbuffer.Unmap();
    flags.Set(2);
}
}

namespace NRadEngine {
extern const unsigned __int64 kWeightedMaskWeightsPoolSize;
extern const unsigned __int64 kWeightedMaskMaxRegistered;

int CGComputeAnimation::Initialize()
{
    int erval = flattenmaskshader.Initialize(RAD_SYM("flattenmasks"), CGlobal<CArchive>::Instance(), CMemoryContext::System(), 0);
    if (erval)
        return erval;

    maskpool.Initialize();
    bufferpool.Initialize(4, kWeightedMaskWeightsPoolSize, "Mask weights pool");

    masks.Initialize(kWeightedMaskMaxRegistered);

    flags.Set(1);

    erval = 0;
    return erval;
}
}

namespace NRadEngine {
int CGComputeAnimation::Shutdown()
{
    if (flags.True(1)) {
        masks.Shutdown();
        bufferpool.Shutdown();
        maskpool.Shutdown();
        flattenmaskshader.Shutdown();
        flags.Clear(1);
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CGComputeAnimation::Register(SComputeWeightedMaskData *data)
{
    return masks.Enqueue(data) != 0;
}
}

namespace NRadEngine {

void CGComputeAnimation::FlattenWeightedMasks(SGThreadContext &context)
{
    const unsigned __int64 nummasks = masks.Used();
    if (nummasks == 0)
        return;

    SGMarker marker(context, "Flatten Weighted Masks");
    CThreadData<CStackAllocator, 0> stack;
    const unsigned __int64 size = nummasks * sizeof(SComputeWeightedMaskData);
    SComputeWeightedMaskData **tempmasks = (SComputeWeightedMaskData **)stack->DirectAlloc(size, 0);

    bufferpool.Lock();
    {
        SComputeWeightedMaskData *data = 0;
        while (masks.Dequeue(data)) {
            if (data->flags.False(2))
                data->ActivateCB();
            data->weightsbuffer->FillData(data->weights.Get(), data->weights.Used() * sizeof(float));
            tempmasks[masks.Used()] = data;
        }
    }
    bufferpool.Unlock();

    for (unsigned __int64 i = 0; i < nummasks; ++i) {
        SComputeWeightedMaskData &data = *tempmasks[i];
        CGRawInterface::SetComputeShader(context, flattenmaskshader.Shader());
        SWeightedMaskPoolEntry &entry = maskpool.Get(data.poolhandle);
        CGComputeBarrierT<SGThreadContext> barrier(context, entry.targettextureout);
        CGRawInterface::SetCSInputBuffers(context, *data.weightsbuffer->Input(), 0);
        CGRawInterface::SetCSInputTextures(context, *data.sourcetexture.Texture(), 1);
        CGRawInterface::SetCSOutputTextures(context, entry.targettextureout, 0);
        entry.constantbuffer.ConstantBufferBind(context, 0x20);
        CGRawInterface::Dispatch(context, data.numgroupsx, data.numgroupsy, 1);
        CGRawInterface::UnbindCSInputs(context, 2);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }

    stack->DirectFree((const char *)tempmasks, 0);
}
}
