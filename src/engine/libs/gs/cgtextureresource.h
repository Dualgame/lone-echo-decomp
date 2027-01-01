#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstextypes_win_xb1.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGTextureResourceData; }
namespace NRadEngine { class CGTextureResourceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct STextureStreamData; }
namespace NRadEngine { class CGTextureResource; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SDeviceTextureReplaceDesc; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
struct STextureHeader {
public:
    ::NRadEngine::DDSSurface hdr;
    ::NRadEngine::DDSHeaderDXT10 hdr10;
};
}
static_assert(sizeof(::NRadEngine::STextureHeader) == 144, "sizeof NRadEngine::STextureHeader");
static_assert(offsetof(::NRadEngine::STextureHeader, hdr) == 0, "offsetof NRadEngine::STextureHeader::hdr");
static_assert(offsetof(::NRadEngine::STextureHeader, hdr10) == 124, "offsetof NRadEngine::STextureHeader::hdr10");
namespace NRadEngine {
struct SDeviceTextureReplaceDesc {
public:
    char *gpuaddr = nullptr;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::STextureHeader hdr;
    ::NRadEngine::SGTextureData native;
    unsigned __int64 memsize = 0;
    unsigned int width = 0;
    unsigned int height = 0;
    unsigned int mipcount = 0;
    unsigned short createasarray = 0;
    unsigned short volumetexture = 0;
};
}
static_assert(sizeof(::NRadEngine::SDeviceTextureReplaceDesc) == 192, "sizeof NRadEngine::SDeviceTextureReplaceDesc");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, gpuaddr) == 0, "offsetof NRadEngine::SDeviceTextureReplaceDesc::gpuaddr");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, name) == 8, "offsetof NRadEngine::SDeviceTextureReplaceDesc::name");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, hdr) == 16, "offsetof NRadEngine::SDeviceTextureReplaceDesc::hdr");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, native) == 160, "offsetof NRadEngine::SDeviceTextureReplaceDesc::native");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, memsize) == 168, "offsetof NRadEngine::SDeviceTextureReplaceDesc::memsize");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, width) == 176, "offsetof NRadEngine::SDeviceTextureReplaceDesc::width");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, height) == 180, "offsetof NRadEngine::SDeviceTextureReplaceDesc::height");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, mipcount) == 184, "offsetof NRadEngine::SDeviceTextureReplaceDesc::mipcount");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, createasarray) == 188, "offsetof NRadEngine::SDeviceTextureReplaceDesc::createasarray");
static_assert(offsetof(::NRadEngine::SDeviceTextureReplaceDesc, volumetexture) == 190, "offsetof NRadEngine::SDeviceTextureReplaceDesc::volumetexture");
namespace NRadEngine {
class CGTextureResourceInit : public ::NRadEngine::CPresenceInit {
public:
    unsigned int forcekeeptexeldata;
    ::NRadEngine::SPad<4> pad_;
    CGTextureResourceInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CGTextureResourceInit) == 32, "sizeof NRadEngine::CGTextureResourceInit");
static_assert(offsetof(::NRadEngine::CGTextureResourceInit, forcekeeptexeldata) == 24, "offsetof NRadEngine::CGTextureResourceInit::forcekeeptexeldata");
static_assert(offsetof(::NRadEngine::CGTextureResourceInit, pad_) == 28, "offsetof NRadEngine::CGTextureResourceInit::pad_");
namespace NRadEngine {
class CGTextureResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CGTextureResourceData * data;
    ::NRadEngine::SGTextureData texture;
    char *gpuaddr;
    char *gpuresdata;
    unsigned int curmipcount;
    unsigned int curwidth;
    unsigned int curheight;
    unsigned int memsize;
    unsigned int blockcompressed;
    unsigned int mipclampoffset;
    ::NRadEngine::C4Vector tadd;
    ::NRadEngine::C4Vector tmul;
    unsigned int gpuresourcedatasize;
    unsigned int forcekeeptexeldata;
protected:
    void Cleanup(unsigned int);
    void ComputeMipClampOffset();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    typedef ::NRadEngine::CGTextureResourceInit TInit;
    static const CGTextureResourceInit &DefaultInit()
    {
        static CGTextureResourceInit init(CResource::Category_(), Identity_());
        return init;
    }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType | 1 << eGPUSubType;
        static unsigned int computed = 0;
        static CSymbol64 assettypes[kNumAssetSubTypes];
        if (!computed) {
            for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
                if (subtypes & (1 << i))
                    assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
            }
            computed = 1;
        }
        RAD_ASSERT(subtype < kNumAssetSubTypes);
        return assettypes[subtype];
    }
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x10b7f3009ull; }
    CGTextureResource(const CGTextureResourceInit &init)
        : CResource(init), data(nullptr), gpuaddr(nullptr), gpuresdata(nullptr), curmipcount(0), curwidth(0), curheight(0), memsize(0), blockcompressed(0),
          mipclampoffset(0), tadd(0.0f), tmul(0.0f), gpuresourcedatasize(0), forcekeeptexeldata(0) {
        forcekeeptexeldata = init.forcekeeptexeldata;
    }
    virtual ~CGTextureResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    static int CreatePackfilePath(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CFixedStringT<512> &);
    static unsigned __int64 CalculateSizeAtMipCount(const ::NRadEngine::STextureStreamData &, unsigned __int64);
    static int ForceLoadAllMips(::NRadEngine::CGTextureResource *);
    static unsigned int EvictMipmaps(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGTextureResource *, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::SDeviceTextureReplaceDesc *, volatile unsigned __int64 *);
    static unsigned int BeginMipLoad(::NRadEngine::CGSComputeContext &, const ::NRadEngine::CGTextureResource *, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::SDeviceTextureReplaceDesc *, volatile unsigned __int64 *);
    static int FinalizeMipLoad(::NRadEngine::SDeviceTextureReplaceDesc *);
    static void CleanupCanceledLoad(::NRadEngine::SDeviceTextureReplaceDesc *);
    void ReplaceDeviceTexture(const ::NRadEngine::SDeviceTextureReplaceDesc *);
    const ::NRadEngine::SGTexture & Texture() const;
    const ::NRadEngine::CGTextureResourceData & Data() const;
    const ::NRadEngine::STextureStreamData & PackfileLayout() const;
    unsigned __int64 MaxMipCount() const;
    unsigned __int64 MaxWidth() const;
    unsigned __int64 MaxHeight() const;
    unsigned __int64 MipCount() const;
    unsigned __int64 Width() const;
    unsigned __int64 Height() const;
    unsigned __int64 Size() const;
    char *GpuAddr() const;
    unsigned int BlockCompressed() const;
    unsigned int MipClampOffset() const;
    ::NRadEngine::C4Vector TAdd() const;
    ::NRadEngine::C4Vector TMul() const;
    void DisableStreaming();
    unsigned int StreamingDisabled() const;
};
}
static_assert(sizeof(::NRadEngine::CGTextureResource) == 184, "sizeof NRadEngine::CGTextureResource");
static_assert(offsetof(::NRadEngine::CGTextureResource, data) == 88, "offsetof NRadEngine::CGTextureResource::data");
static_assert(offsetof(::NRadEngine::CGTextureResource, texture) == 96, "offsetof NRadEngine::CGTextureResource::texture");
static_assert(offsetof(::NRadEngine::CGTextureResource, gpuaddr) == 104, "offsetof NRadEngine::CGTextureResource::gpuaddr");
static_assert(offsetof(::NRadEngine::CGTextureResource, gpuresdata) == 112, "offsetof NRadEngine::CGTextureResource::gpuresdata");
static_assert(offsetof(::NRadEngine::CGTextureResource, curmipcount) == 120, "offsetof NRadEngine::CGTextureResource::curmipcount");
static_assert(offsetof(::NRadEngine::CGTextureResource, curwidth) == 124, "offsetof NRadEngine::CGTextureResource::curwidth");
static_assert(offsetof(::NRadEngine::CGTextureResource, curheight) == 128, "offsetof NRadEngine::CGTextureResource::curheight");
static_assert(offsetof(::NRadEngine::CGTextureResource, memsize) == 132, "offsetof NRadEngine::CGTextureResource::memsize");
static_assert(offsetof(::NRadEngine::CGTextureResource, blockcompressed) == 136, "offsetof NRadEngine::CGTextureResource::blockcompressed");
static_assert(offsetof(::NRadEngine::CGTextureResource, mipclampoffset) == 140, "offsetof NRadEngine::CGTextureResource::mipclampoffset");
static_assert(offsetof(::NRadEngine::CGTextureResource, tadd) == 144, "offsetof NRadEngine::CGTextureResource::tadd");
static_assert(offsetof(::NRadEngine::CGTextureResource, tmul) == 160, "offsetof NRadEngine::CGTextureResource::tmul");
static_assert(offsetof(::NRadEngine::CGTextureResource, gpuresourcedatasize) == 176, "offsetof NRadEngine::CGTextureResource::gpuresourcedatasize");
static_assert(offsetof(::NRadEngine::CGTextureResource, forcekeeptexeldata) == 180, "offsetof NRadEngine::CGTextureResource::forcekeeptexeldata");
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
inline CGTextureResource::~CGTextureResource() {}
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGTextureResource::Identity_() { return RAD_SYM("CGTextureResource"); }
}

namespace NRadEngine {
inline CGTextureResourceInit::CGTextureResourceInit(CSymbol64 category, CSymbol64 identity)
    : CPresenceInit(category, identity), forcekeeptexeldata(0), pad_(0) {}

}

namespace NRadEngine {
inline void CGTextureResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x10b7f3009, (EAssetSubType)i);
    }
}
}

#include "engine/libs/gs/data/cgtextureresourcedata.h"
namespace NRadEngine {
inline const STextureStreamData &CGTextureResource::PackfileLayout() const { return data->packfilelayout; }
inline unsigned __int64 CGTextureResource::MaxMipCount() const { return data->maxmipcount; }
inline unsigned __int64 CGTextureResource::MaxWidth() const { return data->maxwidth; }
inline unsigned __int64 CGTextureResource::MaxHeight() const { return data->maxheight; }
inline unsigned __int64 CGTextureResource::MipCount() const { return curmipcount; }
inline unsigned __int64 CGTextureResource::Size() const { return memsize; }
inline unsigned int CGTextureResource::BlockCompressed() const { return blockcompressed; }
inline unsigned int CGTextureResource::MipClampOffset() const { return mipclampoffset; }
inline void CGTextureResource::DisableStreaming() { data->streamingdisabled = 1; }
inline unsigned int CGTextureResource::StreamingDisabled() const { return data->streamingdisabled; }
}

namespace NRadEngine {
inline unsigned __int64 CGTextureResource::Width() const { return curwidth; }
inline unsigned __int64 CGTextureResource::Height() const { return curheight; }
inline const CGTextureResourceData &CGTextureResource::Data() const { return *data; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CGTextureResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGTextureResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGTextureResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGTextureResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGTextureResource::Category_() && a1 == ::NRadEngine::CGTextureResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGTextureResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGTextureResource::Version_() { return 4487852041; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
