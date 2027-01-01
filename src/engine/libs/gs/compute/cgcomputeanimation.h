#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgbufferpool.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { struct SWeightedMaskPoolEntry; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGBufferedMemHandle; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SComputeWeightedMaskData; }
namespace NRadEngine { class CGBufferPool; }
namespace NRadEngine { class CGWeightedMaskPool; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine {
struct SWeightedMaskPoolEntry {
public:
    ::NRadEngine::CGBuffer constantbuffer;
    ::NRadEngine::SGTextureData targettexture;
    ::NRadEngine::SGTextureOutput targettextureout;
    unsigned __int64 used = 0;
};
}
static_assert(sizeof(::NRadEngine::SWeightedMaskPoolEntry) == 72, "sizeof NRadEngine::SWeightedMaskPoolEntry");
static_assert(offsetof(::NRadEngine::SWeightedMaskPoolEntry, constantbuffer) == 0, "offsetof NRadEngine::SWeightedMaskPoolEntry::constantbuffer");
static_assert(offsetof(::NRadEngine::SWeightedMaskPoolEntry, targettexture) == 48, "offsetof NRadEngine::SWeightedMaskPoolEntry::targettexture");
static_assert(offsetof(::NRadEngine::SWeightedMaskPoolEntry, targettextureout) == 56, "offsetof NRadEngine::SWeightedMaskPoolEntry::targettextureout");
static_assert(offsetof(::NRadEngine::SWeightedMaskPoolEntry, used) == 64, "offsetof NRadEngine::SWeightedMaskPoolEntry::used");
namespace NRadEngine {
class CGWeightedMaskPool {
public:
    struct THandle;
    struct THandle {
    public:
        unsigned int pool;
        unsigned int index;
        THandle();
        unsigned int Valid();
    };
    ::NRadEngine::CTable<::NRadEngine::SWeightedMaskPoolEntry> pools[3];
    unsigned __int64 poolwidths[3];
    unsigned __int64 poolheights[3];
    ::NRadEngine::CGWeightedMaskPool::THandle pooldummys[3];
private:
    void AllocateEntry(unsigned int, unsigned int, ::NRadEngine::CAllocator &, ::NRadEngine::SWeightedMaskPoolEntry &, unsigned int);
    void FreeEntry(::NRadEngine::CAllocator &, ::NRadEngine::SWeightedMaskPoolEntry &);
    unsigned int PoolIndex(unsigned __int64, unsigned __int64) const;
public:
    void Initialize();
    void Shutdown();
    ::NRadEngine::SWeightedMaskPoolEntry & Get(::NRadEngine::CGWeightedMaskPool::THandle);
    ::NRadEngine::CGWeightedMaskPool::THandle Request(unsigned int, unsigned int);
    ::NRadEngine::CGWeightedMaskPool::THandle RequestDummy(unsigned int, unsigned int);
    void Release(::NRadEngine::CGWeightedMaskPool::THandle);
};
}
static_assert(sizeof(::NRadEngine::CGWeightedMaskPool) == 240, "sizeof NRadEngine::CGWeightedMaskPool");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool, pools) == 0, "offsetof NRadEngine::CGWeightedMaskPool::pools");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool, poolwidths) == 168, "offsetof NRadEngine::CGWeightedMaskPool::poolwidths");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool, poolheights) == 192, "offsetof NRadEngine::CGWeightedMaskPool::poolheights");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool, pooldummys) == 216, "offsetof NRadEngine::CGWeightedMaskPool::pooldummys");
static_assert(sizeof(::NRadEngine::CGWeightedMaskPool::THandle) == 8, "sizeof NRadEngine::CGWeightedMaskPool::THandle");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool::THandle, pool) == 0, "offsetof NRadEngine::CGWeightedMaskPool::THandle::pool");
static_assert(offsetof(::NRadEngine::CGWeightedMaskPool::THandle, index) == 4, "offsetof NRadEngine::CGWeightedMaskPool::THandle::index");
namespace NRadEngine {
struct SComputeWeightedMaskData {
public:
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CTable<float> weights;
    ::NRadEngine::CTable<float> prevweights;
    ::NRadEngine::CGBufferedMemHandle * weightsbuffer;
    ::NRadEngine::CGTexture sourcetexture;
    unsigned int numgroupsx;
    unsigned int numgroupsy;
    unsigned int width;
    unsigned int height;
    ::NRadEngine::C4Vector tmul;
    ::NRadEngine::C4Vector tadd;
    ::NRadEngine::CGWeightedMaskPool::THandle poolhandle;
    SComputeWeightedMaskData();
    int Initialize(unsigned __int64, ::NRadEngine::CSymbol64, const ::NRadEngine::C4Vector &, const ::NRadEngine::C4Vector &);
    int Shutdown();
    unsigned int IsActive() const;
    unsigned int Activate();
    void ActivateCB();
    const ::NRadEngine::SGTexture * TargetTexture();
};
}
static_assert(sizeof(::NRadEngine::SComputeWeightedMaskData) == 208, "sizeof NRadEngine::SComputeWeightedMaskData");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, flags) == 0, "offsetof NRadEngine::SComputeWeightedMaskData::flags");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, weights) == 8, "offsetof NRadEngine::SComputeWeightedMaskData::weights");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, prevweights) == 64, "offsetof NRadEngine::SComputeWeightedMaskData::prevweights");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, weightsbuffer) == 120, "offsetof NRadEngine::SComputeWeightedMaskData::weightsbuffer");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, sourcetexture) == 128, "offsetof NRadEngine::SComputeWeightedMaskData::sourcetexture");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, numgroupsx) == 152, "offsetof NRadEngine::SComputeWeightedMaskData::numgroupsx");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, numgroupsy) == 156, "offsetof NRadEngine::SComputeWeightedMaskData::numgroupsy");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, width) == 160, "offsetof NRadEngine::SComputeWeightedMaskData::width");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, height) == 164, "offsetof NRadEngine::SComputeWeightedMaskData::height");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, tmul) == 168, "offsetof NRadEngine::SComputeWeightedMaskData::tmul");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, tadd) == 184, "offsetof NRadEngine::SComputeWeightedMaskData::tadd");
static_assert(offsetof(::NRadEngine::SComputeWeightedMaskData, poolhandle) == 200, "offsetof NRadEngine::SComputeWeightedMaskData::poolhandle");
namespace NRadEngine {
class CGComputeAnimation {
public:
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> flattenmaskshader;
    ::NRadEngine::CGWeightedMaskPool maskpool;
    ::NRadEngine::CGBufferPool bufferpool;
    ::NRadEngine::CLockFreeQueue<::NRadEngine::SComputeWeightedMaskData *> masks;
    CGComputeAnimation() : flags(0) {}
    int Initialize();
    int Shutdown();
    ::NRadEngine::CGBufferPool & BufferPool();
    ::NRadEngine::CGWeightedMaskPool & MaskPool();
    unsigned int Register(::NRadEngine::SComputeWeightedMaskData *);
    void FlattenWeightedMasks(::NRadEngine::SGThreadContext &);
    void UnregisterAll();
};
}
static_assert(sizeof(::NRadEngine::CGComputeAnimation) == 816, "sizeof NRadEngine::CGComputeAnimation");
static_assert(offsetof(::NRadEngine::CGComputeAnimation, flags) == 0, "offsetof NRadEngine::CGComputeAnimation::flags");
static_assert(offsetof(::NRadEngine::CGComputeAnimation, flattenmaskshader) == 8, "offsetof NRadEngine::CGComputeAnimation::flattenmaskshader");
static_assert(offsetof(::NRadEngine::CGComputeAnimation, maskpool) == 40, "offsetof NRadEngine::CGComputeAnimation::maskpool");
static_assert(offsetof(::NRadEngine::CGComputeAnimation, bufferpool) == 280, "offsetof NRadEngine::CGComputeAnimation::bufferpool");
static_assert(offsetof(::NRadEngine::CGComputeAnimation, masks) == 472, "offsetof NRadEngine::CGComputeAnimation::masks");

namespace NRadEngine {
inline CGWeightedMaskPool::THandle::THandle() {
    pool = 0xffffffffu;
    index = 0xffffffffu;
}

inline SComputeWeightedMaskData::SComputeWeightedMaskData()
    : flags(0)
    , weights(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , prevweights(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , sourcetexture()
    , numgroupsx(0)
    , numgroupsy(0)
    , width(0)
    , height(0)
    , tmul(0.0f)
    , tadd(0.0f)
    , poolhandle() {}
}

inline ::NRadEngine::CGWeightedMaskPool & NRadEngine::CGComputeAnimation::MaskPool() { return maskpool; }
inline ::NRadEngine::SWeightedMaskPoolEntry & NRadEngine::CGWeightedMaskPool::Get(::NRadEngine::CGWeightedMaskPool::THandle handle) {
    RAD_ASSERT(handle.index != (unsigned int)-1);
    RAD_ASSERT(handle.pool != (unsigned int)-1);
    RAD_ASSERT(handle.pool < 3);
    RAD_ASSERT(handle.index < pools[handle.pool].Used());
    return pools[handle.pool][handle.index];
}
inline const ::NRadEngine::SGTexture * NRadEngine::SComputeWeightedMaskData::TargetTexture() {
    SWeightedMaskPoolEntry &entry = CGlobal<CGComputeAnimation>::Instance()->MaskPool().Get(poolhandle);
    return &entry.targettexture.Texture();
}

inline NRadEngine::CGBufferPool &NRadEngine::CGComputeAnimation::BufferPool() { return bufferpool; }
inline unsigned int NRadEngine::CGWeightedMaskPool::PoolIndex(unsigned __int64 width, unsigned __int64 height) const {
    for (unsigned int i = 0; i < 3; ++i) {
        if (poolwidths[i] == width && poolheights[i] == height)
            return i;
    }
    RAD_ASSERT(false);
    return 4;
}
inline unsigned int NRadEngine::CGWeightedMaskPool::THandle::Valid() { return pool != 0xffffffffu && index != 0xffffffffu; }
inline NRadEngine::CGWeightedMaskPool::THandle NRadEngine::CGWeightedMaskPool::RequestDummy(unsigned int width, unsigned int height) {
    const unsigned __int64 pool = PoolIndex(width, height);
    RAD_ASSERT(pool != 4 && pooldummys[pool].Valid());
    return pool != 4 ? pooldummys[pool] : THandle();
}

#include "engine/libs/essentials/csymbol64.h"

inline unsigned int NRadEngine::SComputeWeightedMaskData::IsActive() const { return flags.True(1); }
