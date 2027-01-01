#pragma once

#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CParticleSystemData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CParticleSystemResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CParticleSystemData * data;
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
    virtual unsigned __int64 Version() const { return 0x546be81d; }
    CParticleSystemResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CParticleSystemResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    virtual void AddDebugTweaks();
    const ::NRadEngine::CParticleSystemData & Data() const;
    unsigned int HasData() const;
};
}
static_assert(sizeof(::NRadEngine::CParticleSystemResource) == 96, "sizeof NRadEngine::CParticleSystemResource");
static_assert(offsetof(::NRadEngine::CParticleSystemResource, data) == 88, "offsetof NRadEngine::CParticleSystemResource::data");

namespace NRadEngine {
inline CParticleSystemResource::~CParticleSystemResource() { Reset(); }
}
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
inline const ::NRadEngine::CParticleSystemData &NRadEngine::CParticleSystemResource::Data() const { RAD_ASSERT(data != 0); return *data; }
inline unsigned int NRadEngine::CParticleSystemResource::HasData() const { return data != 0; }
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CParticleSystemResource::Identity_() { return RAD_SYM("CParticleSystemResource"); }
}

namespace NRadEngine {
inline void CParticleSystemResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 assettype = AssetType_((EAssetSubType)i);
        if (assettype != kEmptySymbol)
            RegisterAssetType(Identity_(), assettype, 0x546be81d, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CParticleSystemResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CParticleSystemResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CParticleSystemResource::CParticleSystemResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystemResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CParticleSystemResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleSystemResource::Category_() && a1 == ::NRadEngine::CParticleSystemResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CParticleSystemResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CParticleSystemResource::Version_() { return 1416357917; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
