#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CGReflectionProbeData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine {
class CGReflectionProbeResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGReflectionProbeData * data;
    char *gpudata;
    ::NRadEngine::SGTextureData cubemaps;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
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
    virtual unsigned __int64 Version() const { return 0x1620f864dull; }
    CGReflectionProbeResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGReflectionProbeResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGReflectionProbeData & Data() const;
    const char * GPUData() const;
    const ::NRadEngine::SGTextureData & CubeMaps() const;
};
}
static_assert(sizeof(::NRadEngine::CGReflectionProbeResource) == 112, "sizeof NRadEngine::CGReflectionProbeResource");
static_assert(offsetof(::NRadEngine::CGReflectionProbeResource, data) == 88, "offsetof NRadEngine::CGReflectionProbeResource::data");
static_assert(offsetof(::NRadEngine::CGReflectionProbeResource, gpudata) == 96, "offsetof NRadEngine::CGReflectionProbeResource::gpudata");
static_assert(offsetof(::NRadEngine::CGReflectionProbeResource, cubemaps) == 104, "offsetof NRadEngine::CGReflectionProbeResource::cubemaps");

namespace NRadEngine {
inline CGReflectionProbeResource::~CGReflectionProbeResource() {}
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGReflectionProbeResource::Identity_() { return RAD_SYM("CGReflectionProbeResource"); }
}

namespace NRadEngine {
inline void CGReflectionProbeResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x1620f864d, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CGReflectionProbeResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGReflectionProbeResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CGReflectionProbeResource::CGReflectionProbeResource(const CPresenceInit &init) : CResource(init), data(nullptr), gpudata(nullptr) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGReflectionProbeResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGReflectionProbeResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGReflectionProbeResource::Category_() && a1 == ::NRadEngine::CGReflectionProbeResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGReflectionProbeResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGReflectionProbeResource::Version_() { return 5940151885; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
