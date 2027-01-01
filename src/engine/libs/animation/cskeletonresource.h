#pragma once

#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine {
class CSkeletonResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CSkeletonData skeldata;
    ::NRadEngine::CAnimPose bindpose;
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
    virtual unsigned __int64 Version() const { return 0x58feb476; }
    CSkeletonResource(const CPresenceInit &init) : CResource(init) {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CSkeletonData & SkelData() const;
    const ::NRadEngine::CAnimPose & BindPose() const;
};
}
static_assert(sizeof(::NRadEngine::CSkeletonResource) == 2000, "sizeof NRadEngine::CSkeletonResource");
static_assert(offsetof(::NRadEngine::CSkeletonResource, skeldata) == 88, "offsetof NRadEngine::CSkeletonResource::skeldata");
static_assert(offsetof(::NRadEngine::CSkeletonResource, bindpose) == 1760, "offsetof NRadEngine::CSkeletonResource::bindpose");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CSkeletonResource::Identity_() { return RAD_SYM("CSkeletonResource"); }
}

namespace NRadEngine {
inline const CAnimPose & CSkeletonResource::BindPose() const { return bindpose; }
}

namespace NRadEngine {
inline const CSkeletonData & CSkeletonResource::SkelData() const { return skeldata; }
}

#include "engine/libs/animation/canimposestack.h"
#include "engine/libs/numerics/cquantizer.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline void CSkeletonResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x58feb476, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CSkeletonResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CSkeletonResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CSkeletonResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSkeletonResource::Category_() && a1 == ::NRadEngine::CSkeletonResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CSkeletonResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CSkeletonResource::Version_() { return 1493087350; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
