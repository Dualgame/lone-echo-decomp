#pragma once

#include "engine/libs/gs/cgrendertarget.h"
#include "engine/libs/gs/cgrendertargetallocator.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { enum EEQAASamples : int; }
namespace NRadEngine { struct SGRTAllocator; }
namespace NRadEngine { class CGRenderTargetAllocator; }
namespace NRadEngine { enum ERenderTargetBucket : int; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGTextureOutput; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine {
class CGRenderTexture : public ::NRadEngine::CGRenderTarget {
public:
    ::NRadEngine::SGTextureData texture;
    ::NRadEngine::SGTextureData texarrayslices[16];
    ::NRadEngine::SGTextureOutput textureoutput;
    unsigned int createcomputetarget;
    unsigned int autogenmips;
    ::NRadEngine::SGTextureData resolvetexture;
    ::NRadEngine::SGRTAllocator allocator;
    ::NRadEngine::SGRTAllocator resolveallocator;
protected:
    void Cleanup(unsigned int);
public:
    CGRenderTexture();
    virtual ~CGRenderTexture();
    int Initialize(::NRadEngine::ETextureFormat, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CSymbol64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::SGRTAllocator, ::NRadEngine::SGRTAllocator);
    int Initialize(::NRadEngine::ETextureFormat, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CSymbol64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::CGRenderTargetAllocator &, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::ERenderTargetBucket);
    int Destroy();
    int BeforeResize();
    int Resize(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples);
    void GenerateMipMaps(::NRadEngine::SGThreadContext &);
    unsigned int Resolvable() const;
    unsigned int AutogenMipmaps() const;
    const ::NRadEngine::SGTexture & Texture() const;
    const ::NRadEngine::SGTexture & TextureArraySlice(unsigned __int64) const;
    const ::NRadEngine::SGTextureOutput & TextureOutput() const;
    const ::NRadEngine::SGTexture & MSAATexture() const;
    const ::NRadEngine::SGTextureData & TextureData() const;
    const ::NRadEngine::SGTextureData & TextureDataArraySlice(unsigned __int64) const;
    const ::NRadEngine::SGTextureData & MSAATextureData() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderTexture) == 400, "sizeof NRadEngine::CGRenderTexture");
static_assert(offsetof(::NRadEngine::CGRenderTexture, texture) == 224, "offsetof NRadEngine::CGRenderTexture::texture");
static_assert(offsetof(::NRadEngine::CGRenderTexture, texarrayslices) == 232, "offsetof NRadEngine::CGRenderTexture::texarrayslices");
static_assert(offsetof(::NRadEngine::CGRenderTexture, textureoutput) == 360, "offsetof NRadEngine::CGRenderTexture::textureoutput");
static_assert(offsetof(::NRadEngine::CGRenderTexture, createcomputetarget) == 368, "offsetof NRadEngine::CGRenderTexture::createcomputetarget");
static_assert(offsetof(::NRadEngine::CGRenderTexture, autogenmips) == 372, "offsetof NRadEngine::CGRenderTexture::autogenmips");
static_assert(offsetof(::NRadEngine::CGRenderTexture, resolvetexture) == 376, "offsetof NRadEngine::CGRenderTexture::resolvetexture");
static_assert(offsetof(::NRadEngine::CGRenderTexture, allocator) == 384, "offsetof NRadEngine::CGRenderTexture::allocator");
static_assert(offsetof(::NRadEngine::CGRenderTexture, resolveallocator) == 392, "offsetof NRadEngine::CGRenderTexture::resolveallocator");
namespace NRadEngine {
inline const SGTexture & CGRenderTexture::Texture() const {
    return !resolvetexture.Texture().IsNull() ? resolvetexture.Texture() : texture.Texture();
}
}

inline unsigned int NRadEngine::CGRenderTexture::AutogenMipmaps() const { return autogenmips; }
inline const ::NRadEngine::SGTextureData & NRadEngine::CGRenderTexture::TextureData() const { return !resolvetexture.texture.IsNull() ? resolvetexture : texture; }

inline const ::NRadEngine::SGTextureOutput &NRadEngine::CGRenderTexture::TextureOutput() const { return textureoutput; }

inline const ::NRadEngine::SGTextureData &NRadEngine::CGRenderTexture::MSAATextureData() const { return texture; }
