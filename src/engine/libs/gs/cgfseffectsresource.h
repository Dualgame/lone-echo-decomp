#pragma once

#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CGFSEffectsResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGFullScreenEffectSettings * settings;
    static const unsigned __int64 kDataVersion;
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
    virtual unsigned __int64 Version() const { return 0x58fe7b67; }
    CGFSEffectsResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGFSEffectsResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    ::NRadEngine::CGFullScreenEffectSettings & Settings();
    const ::NRadEngine::CGFullScreenEffectSettings & Settings() const;
};
}
static_assert(sizeof(::NRadEngine::CGFSEffectsResource) == 96, "sizeof NRadEngine::CGFSEffectsResource");
static_assert(offsetof(::NRadEngine::CGFSEffectsResource, settings) == 88, "offsetof NRadEngine::CGFSEffectsResource::settings");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGFSEffectsResource::Identity_() { return RAD_SYM("CGFSEffectsResource"); }
}

namespace NRadEngine {
inline void CGFSEffectsResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x58fe7b67, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CGFSEffectsResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGFSEffectsResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGFSEffectsResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGFSEffectsResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGFSEffectsResource::Category_() && a1 == ::NRadEngine::CGFSEffectsResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGFSEffectsResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGFSEffectsResource::Version_() { return 1493072743; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
