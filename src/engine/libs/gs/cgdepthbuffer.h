#pragma once

#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { struct SGRTAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGDepthTarget; }
namespace NRadEngine { struct SGDepthTargetData; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGDepthBuffer : public ::NRadEngine::CGRenderTexture {
public:
    ::NRadEngine::SGDepthTargetData depth;
    ::NRadEngine::SGDepthTargetData deptharrayslices[16];
    unsigned int shadowbuffer;
    unsigned short usehtile;
    unsigned short decompresscopy;
    ::NRadEngine::SGDepthTargetData readonlydepth[3];
    ::NRadEngine::SGTextureData stenciltexture;
protected:
    void Cleanup(unsigned int);
public:
    CGDepthBuffer();
    virtual ~CGDepthBuffer();
    int Initialize(::NRadEngine::ETextureFormat, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::SGRTAllocator &, ::NRadEngine::CSymbol64);
    int Destroy();
    int BeforeResize();
    int Resize(unsigned __int64, unsigned __int64, ::NRadEngine::EMSAAMode);
    ::NRadEngine::SGDepthTarget & DepthTarget();
    const ::NRadEngine::SGDepthTarget & DepthTarget() const;
    const ::NRadEngine::SGDepthTarget & DepthArraySlices(unsigned __int64) const;
    const ::NRadEngine::SGDepthTargetData & DepthTargetData() const;
    const ::NRadEngine::SGDepthTargetData & DepthDataArraySlices(unsigned __int64) const;
    unsigned int ShadowBuffer() const;
    const ::NRadEngine::SGDepthTarget & ReadOnlyDepth(unsigned int, unsigned int) const;
    const ::NRadEngine::SGTexture & StencilTexture() const;
};
}
static_assert(sizeof(::NRadEngine::CGDepthBuffer) == 576, "sizeof NRadEngine::CGDepthBuffer");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, depth) == 400, "offsetof NRadEngine::CGDepthBuffer::depth");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, deptharrayslices) == 408, "offsetof NRadEngine::CGDepthBuffer::deptharrayslices");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, shadowbuffer) == 536, "offsetof NRadEngine::CGDepthBuffer::shadowbuffer");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, usehtile) == 540, "offsetof NRadEngine::CGDepthBuffer::usehtile");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, decompresscopy) == 542, "offsetof NRadEngine::CGDepthBuffer::decompresscopy");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, readonlydepth) == 544, "offsetof NRadEngine::CGDepthBuffer::readonlydepth");
static_assert(offsetof(::NRadEngine::CGDepthBuffer, stenciltexture) == 568, "offsetof NRadEngine::CGDepthBuffer::stenciltexture");

inline const ::NRadEngine::SGTexture &NRadEngine::CGDepthBuffer::StencilTexture() const { return stenciltexture.Texture(); }
inline ::NRadEngine::SGDepthTarget & NRadEngine::CGDepthBuffer::DepthTarget() { return depth; }
inline const ::NRadEngine::SGDepthTarget & NRadEngine::CGDepthBuffer::DepthTarget() const { return depth; }

inline const ::NRadEngine::SGDepthTarget &NRadEngine::CGDepthBuffer::ReadOnlyDepth(unsigned int rodepth, unsigned int rostencil) const
{
    RAD_ASSERT(rodepth || rostencil);
    if (rodepth && rostencil)
        return readonlydepth[0].DepthTarget();
    else if (rodepth)
        return readonlydepth[1].DepthTarget();
    else
        return readonlydepth[2].DepthTarget();
}

namespace NRadEngine { inline const SGDepthTarget &CGDepthBuffer::DepthArraySlices(unsigned __int64 idx) const { return deptharrayslices[idx].DepthTarget(); } }
