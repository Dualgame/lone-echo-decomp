#pragma once

#include "engine/libs/gs/data/cgtexturestreamingdata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGTextureStreamingData; }
namespace NRadEngine {
class CGTextureStreamingResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGTextureStreamingData tsdata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType;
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
    virtual unsigned __int64 Version() const { return 0x529fe0c2; }
    CGTextureStreamingResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGTextureStreamingResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGTextureStreamingData & TSData() const;
};
}
static_assert(sizeof(::NRadEngine::CGTextureStreamingResource) == 376, "sizeof NRadEngine::CGTextureStreamingResource");
static_assert(offsetof(::NRadEngine::CGTextureStreamingResource, tsdata) == 88, "offsetof NRadEngine::CGTextureStreamingResource::tsdata");

namespace NRadEngine {
inline CGTextureStreamingResource::~CGTextureStreamingResource() {}
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGTextureStreamingResource::Identity_() { return RAD_SYM("CGTextureStreamingResource"); }
}

namespace NRadEngine {
inline void CGTextureStreamingResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x529fe0c2, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline const CGTextureStreamingData &CGTextureStreamingResource::TSData() const { return tsdata; }
}

namespace NRadEngine {
inline unsigned int CGTextureStreamingResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGTextureStreamingResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CGTextureStreamingResource::CGTextureStreamingResource(const CPresenceInit &init) : CResource(init) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGTextureStreamingResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGTextureStreamingResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGTextureStreamingResource::Category_() && a1 == ::NRadEngine::CGTextureStreamingResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGTextureStreamingResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGTextureStreamingResource::Version_() { return 1386209474; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
