#pragma once

#include "engine/libs/resource/cresourceinstance.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGTextureResource; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGTexture : public ::NRadEngine::CResourceInstance {
public:
    CGTexture() {}
    virtual ~CGTexture() {
    }
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    const ::NRadEngine::CGTextureResource * Resource() const;
    ::NRadEngine::CGTextureResource * Resource();
    const ::NRadEngine::SGTexture * Texture() const;
    unsigned __int64 Width() const;
    unsigned __int64 Height() const;
    unsigned __int64 ArraySize() const;
    const ::NRadEngine::SGTexture * GPUMemTexture() const;
};
}
static_assert(sizeof(::NRadEngine::CGTexture) == 24, "sizeof NRadEngine::CGTexture");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/gs/cgtextureresource.h"
namespace NRadEngine {
inline const SGTexture &CGTextureResource::Texture() const { return texture.Texture(); }
inline const SGTexture *CGTexture::Texture() const {
    if (resource) {
        const CGTextureResource *texresource = static_cast<const CGTextureResource *>(resource);
        return &texresource->Texture();
    } else {
        return 0;
    }
}
}

namespace NRadEngine {
inline const SGTexture *CGTexture::GPUMemTexture() const
{
    const CGTextureResource *texresource = static_cast<const CGTextureResource *>(resource);
    if (texresource == nullptr)
        return nullptr;
    return &texresource->Texture();
}
}

namespace NRadEngine {
inline const CGTextureResource *CGTexture::Resource() const { return static_cast<const CGTextureResource *>(resource); }
inline CGTextureResource *CGTexture::Resource() { return static_cast<CGTextureResource *>(resource); }
}

namespace NRadEngine {
inline unsigned __int64 CGTexture::Width() const {
    if (resource)
        return static_cast<const CGTextureResource *>(resource)->Width();
    return 0;
}
inline unsigned __int64 CGTexture::Height() const {
    if (resource)
        return static_cast<const CGTextureResource *>(resource)->Height();
    return 0;
}
}

namespace NRadEngine {
}
