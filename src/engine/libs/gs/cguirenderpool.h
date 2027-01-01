#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cquad.h"
#include <stddef.h>
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { union realuint32; }
namespace NRadEngine { struct SGUIDrawData; }
namespace NRadEngine {
struct SGUIDrawData {
    static const unsigned int kNumMasks;
    ::NRadEngine::SGRenderTarget rt;
    ::NRadEngine::C44Matrix world;
    const ::NRadEngine::SGTexture *masks[4] = {};
    ::NRadEngine::CQuad maskrects[4];
    ::NRadEngine::CQuad maskuvs[4];
    const ::NRadEngine::SGTexture *texture = nullptr;
    unsigned int icount = 0;
    unsigned int ioffset = 0;
    unsigned int voffset = 0;
    unsigned int padding_ = 0;
};
}
static_assert(sizeof(::NRadEngine::SGUIDrawData) == 256, "sizeof NRadEngine::SGUIDrawData");
static_assert(offsetof(::NRadEngine::SGUIDrawData, rt) == 0, "offsetof NRadEngine::SGUIDrawData::rt");
static_assert(offsetof(::NRadEngine::SGUIDrawData, world) == 8, "offsetof NRadEngine::SGUIDrawData::world");
static_assert(offsetof(::NRadEngine::SGUIDrawData, masks) == 72, "offsetof NRadEngine::SGUIDrawData::masks");
static_assert(offsetof(::NRadEngine::SGUIDrawData, maskrects) == 104, "offsetof NRadEngine::SGUIDrawData::maskrects");
static_assert(offsetof(::NRadEngine::SGUIDrawData, maskuvs) == 168, "offsetof NRadEngine::SGUIDrawData::maskuvs");
static_assert(offsetof(::NRadEngine::SGUIDrawData, texture) == 232, "offsetof NRadEngine::SGUIDrawData::texture");
static_assert(offsetof(::NRadEngine::SGUIDrawData, icount) == 240, "offsetof NRadEngine::SGUIDrawData::icount");
static_assert(offsetof(::NRadEngine::SGUIDrawData, ioffset) == 244, "offsetof NRadEngine::SGUIDrawData::ioffset");
static_assert(offsetof(::NRadEngine::SGUIDrawData, voffset) == 248, "offsetof NRadEngine::SGUIDrawData::voffset");
static_assert(offsetof(::NRadEngine::SGUIDrawData, padding_) == 252, "offsetof NRadEngine::SGUIDrawData::padding_");
namespace NRadEngine {
class CGUIRenderPool {
public:
    ::NRadEngine::CTable<unsigned int> indices1;
    ::NRadEngine::CTable<unsigned int> indices2;
    ::NRadEngine::CTable<unsigned int> * renderorder;
    ::NRadEngine::CTable<::NRadEngine::realuint32> primkeys;
    ::NRadEngine::CTable<::NRadEngine::SGUIDrawData> pooldata;
    __int64 used;
    CGUIRenderPool() : renderorder(&indices1)
    {
        Reset();
    }
    ~CGUIRenderPool();
    void AddRenderData(const ::NRadEngine::SGUIDrawData &, const ::NRadEngine::realuint32 &);
    void EndRendering();
    void Reset();
    void SortAscendingUint32();
    void SortDescendingUint32();
    void SortAscendingReal();
    void SortDescendingReal();
    const ::NRadEngine::realuint32 & SortKey(unsigned __int64) const;
    ::NRadEngine::realuint32 & SortKey(unsigned __int64);
    unsigned __int64 RenderCount() const;
    const ::NRadEngine::CTable<unsigned int> & RenderOrder() const;
    ::NRadEngine::CTable<unsigned int> & RenderOrder();
    const ::NRadEngine::CTable<::NRadEngine::realuint32> & RenderSortKeys() const;
    ::NRadEngine::CTable<::NRadEngine::realuint32> & RenderSortKeys();
    const ::NRadEngine::CTable<::NRadEngine::SGUIDrawData> & RenderPoolData() const;
    ::NRadEngine::CTable<::NRadEngine::SGUIDrawData> & RenderPoolData();
};
}
static_assert(sizeof(::NRadEngine::CGUIRenderPool) == 240, "sizeof NRadEngine::CGUIRenderPool");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, indices1) == 0, "offsetof NRadEngine::CGUIRenderPool::indices1");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, indices2) == 56, "offsetof NRadEngine::CGUIRenderPool::indices2");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, renderorder) == 112, "offsetof NRadEngine::CGUIRenderPool::renderorder");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, primkeys) == 120, "offsetof NRadEngine::CGUIRenderPool::primkeys");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, pooldata) == 176, "offsetof NRadEngine::CGUIRenderPool::pooldata");
static_assert(offsetof(::NRadEngine::CGUIRenderPool, used) == 232, "offsetof NRadEngine::CGUIRenderPool::used");

namespace NRadEngine {
}

namespace NRadEngine {
inline CGUIRenderPool::~CGUIRenderPool()
{
}
}

namespace NRadEngine {
inline unsigned __int64 CGUIRenderPool::RenderCount() const { return used; }
}

inline ::NRadEngine::CTable<unsigned int> & NRadEngine::CGUIRenderPool::RenderOrder() { return *renderorder; }
inline ::NRadEngine::CTable<::NRadEngine::SGUIDrawData> & NRadEngine::CGUIRenderPool::RenderPoolData() { return pooldata; }
