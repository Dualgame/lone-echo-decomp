#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgrendertargetallocator.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGSamplerState; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { enum EEQAASamples : int; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum ERenderTargetBucket : int; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { class CGSystemSurface; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { enum ECaptureFormat : int; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CGRenderTargetAllocator; }
namespace NRadEngine {
enum ECaptureFormat : int { eCaptureFormatBmp = 0, eCaptureFormatRaw = 1, eCaptureFormatExr = 2, eCaptureFormatTga = 3, eCaptureFormatPng = 4 };
}
namespace NRadEngine {
class CGRenderTargetManager {
public:
    struct SCaptureTarget {
    public:
        ::NRadEngine::CGSystemSurface * surface;
        unsigned __int64 inuse;
        SCaptureTarget();
    };
    struct STarget {
    public:
        ::NRadEngine::CGRenderTarget * target;
        float width;
        float height;
        unsigned __int64 fixedwidth;
        unsigned __int64 fixedheight;
        unsigned __int64 fixeddepth;
        unsigned int textureidx;
        unsigned int aliasidx;
        unsigned char writeonly;
        unsigned char depthbuffer;
        unsigned char depthstencilbuffer;
        unsigned char sizetype;
        unsigned char msaa;
        unsigned char resolvable;
        unsigned char usehtile;
        unsigned char fixedmsaamode;
        ::NRadEngine::EEQAASamples eqaamode;
        ::NRadEngine::SPad<4> padding;
        STarget();
    };
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CGRenderTargetManager::STarget> external;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CGRenderTargetManager::STarget> internal;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CGRenderTargetManager::STarget> depth;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CGRenderTargetManager::STarget> stencil;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CGRenderTargetManager::STarget> aliases;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SGBufferInput const *> buffers;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SGTexture const *> statictextures;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SGSamplerState> samplers;
    ::NRadEngine::CTable<::NRadEngine::SGTexture> textures;
    unsigned __int64 displaywidth;
    unsigned __int64 displayheight;
    unsigned __int64 vptargetwidth;
    unsigned __int64 vptargetheight;
    unsigned int needresize;
    unsigned int locked;
    unsigned __int64 curlowresdepth;
    ::NRadEngine::CGRenderTargetAllocator rtallocator;
    ::NRadEngine::SGTextureData dummyao;
    ::NRadEngine::SGTextureData dummydecals;
    ::NRadEngine::SGTextureData dummyaltfx;
    ::NRadEngine::CTable<::NRadEngine::CGRenderTargetManager::SCaptureTarget> capturetargets;
    unsigned int resizetoken;
    unsigned int padding;
protected:
    ::NRadEngine::CGRenderTargetManager::STarget * FindReadTarget(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTargetManager::STarget * FindReadTarget(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGRenderTargetManager::STarget * FindWriteTarget(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTargetManager::STarget * FindWriteTarget(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGRenderTargetManager::STarget * FindDepthTarget(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTargetManager::STarget * FindDepthTarget(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CGRenderTargetManager::STarget * FindTarget(::NRadEngine::CSymbol64) const;
    void AddAlias(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
    void UpdateAlias(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
public:
    CGRenderTargetManager()
        : displaywidth(0), displayheight(0), vptargetwidth(0), vptargetheight(0), needresize(0), locked(0), curlowresdepth(0), resizetoken(0), padding(0)
    {
        textures.Reserve(128);
        buffers.Reserve(128);
    }
    ~CGRenderTargetManager() {}
    int Initialize(unsigned __int64, unsigned __int64);
    int Shutdown();
    int BeforeResize();
    int Resize(unsigned __int64, unsigned __int64);
    int ResizeFixedTarget(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples);
    int ResizeFixedDepthTarget(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, ::NRadEngine::EMSAAMode);
    void RegisterTarget(::NRadEngine::CSymbol64, ::NRadEngine::CGRenderTarget *, unsigned int);
    void RegisterBuffer(::NRadEngine::CSymbol64, ::NRadEngine::CGBuffer *);
    void RegisterTexture(::NRadEngine::CSymbol64, const ::NRadEngine::SGTexture *);
    int CreateTarget(::NRadEngine::CSymbol64, ::NRadEngine::ETextureFormat, float, float, unsigned __int64, unsigned int, unsigned int, unsigned int, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::EEQAASamples);
    int CreateDisplaySizeTarget(::NRadEngine::CSymbol64, ::NRadEngine::ETextureFormat, float, float, unsigned __int64, unsigned int, unsigned int, unsigned int, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::EEQAASamples);
    int CreateFixedSizeTarget(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, unsigned int, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::ERenderTargetBucket, ::NRadEngine::EEQAASamples);
    int CreateVolumeTexture(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, ::NRadEngine::ERenderTargetBucket);
    int CreateDepthTarget(::NRadEngine::CSymbol64, ::NRadEngine::ETextureFormat, float, float, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::ERenderTargetBucket);
    int CreateDisplaySizeDepthTarget(::NRadEngine::CSymbol64, ::NRadEngine::ETextureFormat, float, float, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::ERenderTargetBucket);
    int CreateFixedSizeDepthTarget(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, ::NRadEngine::EMSAAMode, unsigned int, unsigned int, ::NRadEngine::ERenderTargetBucket);
    ::NRadEngine::CGRenderTexture * FindRenderTexture(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTexture * FindRenderTexture(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGDepthBuffer * FindDepthBuffer(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGDepthBuffer * FindDepthBuffer(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGDepthBuffer * FindDepthBuffer(::NRadEngine::CSymbol64, unsigned int &);
    const ::NRadEngine::CGDepthBuffer * FindDepthBuffer(::NRadEngine::CSymbol64, unsigned int &) const;
    ::NRadEngine::CGRenderTarget * FindRenderTarget(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTarget * FindRenderTarget(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGRenderTexture * FindOutputTexture(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGRenderTexture * FindOutputTexture(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SGTexture * FindStaticTexture(::NRadEngine::CSymbol64);
    const ::NRadEngine::SGTexture * FindStaticTexture(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SGSamplerState * FindSampler(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SGTexture * FindTexture(::NRadEngine::CSymbol64);
    const ::NRadEngine::SGTexture * FindTexture(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SGBufferInput * FindBuffer(::NRadEngine::CSymbol64);
    const ::NRadEngine::SGBufferInput * FindBuffer(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGSystemSurface * GetCaptureSurface(::NRadEngine::CSymbol64);
    unsigned int BeginCapture(::NRadEngine::SGThreadContext &, ::NRadEngine::CSymbol64, ::NRadEngine::CGSystemSurface *) const;
    unsigned int FinishCapture(::NRadEngine::CStream &, ::NRadEngine::CGSystemSurface *, ::NRadEngine::ECaptureFormat) const;
    unsigned int GetCapturePath(::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CSymbol64, unsigned int) const;
    void AllCapturesFinished();
    unsigned int GetTargetInfo(::NRadEngine::CSymbol64, unsigned int &, unsigned int &, unsigned int &, unsigned int &) const;
    unsigned __int64 DisplayWidth() const;
    unsigned __int64 DisplayHeight() const;
    ::NRadEngine::C2iVector DisplaySize() const;
    unsigned __int64 VPTargetWidth() const;
    unsigned __int64 VPTargetHeight() const;
    ::NRadEngine::C2iVector VPTargetSize() const;
    unsigned int NeedsResize() const;
    unsigned int ResizeToken() const;
    ::NRadEngine::CGRenderTargetAllocator & RTAllocator();
    unsigned __int64 CurrentLowResDepthIndex() const;
    unsigned __int64 LastLowResDepthIndex() const;
    void SwapLowResDepth();
    void LogMemory();
};
}
static_assert(sizeof(::NRadEngine::CGRenderTargetManager) == 2120, "sizeof NRadEngine::CGRenderTargetManager");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, external) == 0, "offsetof NRadEngine::CGRenderTargetManager::external");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, internal) == 64, "offsetof NRadEngine::CGRenderTargetManager::internal");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, depth) == 128, "offsetof NRadEngine::CGRenderTargetManager::depth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, stencil) == 192, "offsetof NRadEngine::CGRenderTargetManager::stencil");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, aliases) == 256, "offsetof NRadEngine::CGRenderTargetManager::aliases");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, buffers) == 320, "offsetof NRadEngine::CGRenderTargetManager::buffers");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, statictextures) == 384, "offsetof NRadEngine::CGRenderTargetManager::statictextures");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, samplers) == 448, "offsetof NRadEngine::CGRenderTargetManager::samplers");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, textures) == 512, "offsetof NRadEngine::CGRenderTargetManager::textures");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, displaywidth) == 568, "offsetof NRadEngine::CGRenderTargetManager::displaywidth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, displayheight) == 576, "offsetof NRadEngine::CGRenderTargetManager::displayheight");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, vptargetwidth) == 584, "offsetof NRadEngine::CGRenderTargetManager::vptargetwidth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, vptargetheight) == 592, "offsetof NRadEngine::CGRenderTargetManager::vptargetheight");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, needresize) == 600, "offsetof NRadEngine::CGRenderTargetManager::needresize");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, locked) == 604, "offsetof NRadEngine::CGRenderTargetManager::locked");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, curlowresdepth) == 608, "offsetof NRadEngine::CGRenderTargetManager::curlowresdepth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, rtallocator) == 616, "offsetof NRadEngine::CGRenderTargetManager::rtallocator");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, dummyao) == 2032, "offsetof NRadEngine::CGRenderTargetManager::dummyao");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, dummydecals) == 2040, "offsetof NRadEngine::CGRenderTargetManager::dummydecals");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, dummyaltfx) == 2048, "offsetof NRadEngine::CGRenderTargetManager::dummyaltfx");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, capturetargets) == 2056, "offsetof NRadEngine::CGRenderTargetManager::capturetargets");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, resizetoken) == 2112, "offsetof NRadEngine::CGRenderTargetManager::resizetoken");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager, padding) == 2116, "offsetof NRadEngine::CGRenderTargetManager::padding");
static_assert(sizeof(::NRadEngine::CGRenderTargetManager::STarget) == 64, "sizeof NRadEngine::CGRenderTargetManager::STarget");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, target) == 0, "offsetof NRadEngine::CGRenderTargetManager::STarget::target");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, width) == 8, "offsetof NRadEngine::CGRenderTargetManager::STarget::width");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, height) == 12, "offsetof NRadEngine::CGRenderTargetManager::STarget::height");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, fixedwidth) == 16, "offsetof NRadEngine::CGRenderTargetManager::STarget::fixedwidth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, fixedheight) == 24, "offsetof NRadEngine::CGRenderTargetManager::STarget::fixedheight");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, fixeddepth) == 32, "offsetof NRadEngine::CGRenderTargetManager::STarget::fixeddepth");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, textureidx) == 40, "offsetof NRadEngine::CGRenderTargetManager::STarget::textureidx");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, aliasidx) == 44, "offsetof NRadEngine::CGRenderTargetManager::STarget::aliasidx");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, writeonly) == 48, "offsetof NRadEngine::CGRenderTargetManager::STarget::writeonly");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, depthbuffer) == 49, "offsetof NRadEngine::CGRenderTargetManager::STarget::depthbuffer");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, depthstencilbuffer) == 50, "offsetof NRadEngine::CGRenderTargetManager::STarget::depthstencilbuffer");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, sizetype) == 51, "offsetof NRadEngine::CGRenderTargetManager::STarget::sizetype");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, msaa) == 52, "offsetof NRadEngine::CGRenderTargetManager::STarget::msaa");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, resolvable) == 53, "offsetof NRadEngine::CGRenderTargetManager::STarget::resolvable");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, usehtile) == 54, "offsetof NRadEngine::CGRenderTargetManager::STarget::usehtile");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, fixedmsaamode) == 55, "offsetof NRadEngine::CGRenderTargetManager::STarget::fixedmsaamode");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, eqaamode) == 56, "offsetof NRadEngine::CGRenderTargetManager::STarget::eqaamode");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::STarget, padding) == 60, "offsetof NRadEngine::CGRenderTargetManager::STarget::padding");
static_assert(sizeof(::NRadEngine::CGRenderTargetManager::SCaptureTarget) == 16, "sizeof NRadEngine::CGRenderTargetManager::SCaptureTarget");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::SCaptureTarget, surface) == 0, "offsetof NRadEngine::CGRenderTargetManager::SCaptureTarget::surface");
static_assert(offsetof(::NRadEngine::CGRenderTargetManager::SCaptureTarget, inuse) == 8, "offsetof NRadEngine::CGRenderTargetManager::SCaptureTarget::inuse");

#include "engine/libs/numerics/c2ivector.h"
namespace NRadEngine {
inline C2iVector CGRenderTargetManager::DisplaySize() const { return C2iVector((int)displaywidth, (int)displayheight); }
inline C2iVector CGRenderTargetManager::VPTargetSize() const { return C2iVector((int)vptargetwidth, (int)vptargetheight); }
}

#include "engine/libs/gs/gstypes.h"
inline NRadEngine::CGRenderTargetManager::STarget::STarget()
    : target(0), width(0.0f), height(0.0f), fixedwidth(0), fixedheight(0), fixeddepth(0), textureidx(0xffffffff), aliasidx(0xffffffff), writeonly(0), depthbuffer(0),
      depthstencilbuffer(0), sizetype(0), msaa(0), resolvable(0), usehtile(0), fixedmsaamode(0), eqaamode(eEQAASamplesDefault), padding(0) {}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGRenderTargetManager::SCaptureTarget::SCaptureTarget() : surface(nullptr), inuse(0) {}

inline unsigned __int64 NRadEngine::CGRenderTargetManager::CurrentLowResDepthIndex() const { return curlowresdepth; }
inline void NRadEngine::CGRenderTargetManager::LogMemory() { rtallocator.WriteAllocations(); }
inline unsigned int NRadEngine::CGRenderTargetManager::NeedsResize() const { return needresize; }
inline ::NRadEngine::CGRenderTargetAllocator & NRadEngine::CGRenderTargetManager::RTAllocator() { return rtallocator; }
inline unsigned __int64 NRadEngine::CGRenderTargetManager::VPTargetHeight() const { return vptargetheight; }
inline unsigned __int64 NRadEngine::CGRenderTargetManager::VPTargetWidth() const { return vptargetwidth; }
