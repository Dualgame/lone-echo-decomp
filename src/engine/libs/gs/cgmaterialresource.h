#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { struct SGMaterialData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CGMaterialResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SGMaterialData * data;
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
    static void RegisterResourceType()
    {
        for (unsigned int i = 0; i < 2; i++) {
            CSymbol64 type = AssetType_((EAssetSubType)i);
            if (type != kEmptySymbol)
                RegisterAssetType(Identity_(), type, kDataVersion, (EAssetSubType)i);
        }
    }
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return kDataVersion; }
    CGMaterialResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGMaterialResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    virtual void AddDebugTweaks();
    const ::NRadEngine::SGMaterialData & Data() const;
    ::NRadEngine::SGMaterialData & Data();
    const ::NRadEngine::CTable<unsigned int> & GetMaterialProperties() const;
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & GetMaterialPropertyOffsetMap() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & UVSets() const;
    const ::NRadEngine::CMap<unsigned int,::NRadEngine::CSymbol64> & Permutations() const;
};
}
static_assert(sizeof(::NRadEngine::CGMaterialResource) == 96, "sizeof NRadEngine::CGMaterialResource");
static_assert(offsetof(::NRadEngine::CGMaterialResource, data) == 88, "offsetof NRadEngine::CGMaterialResource::data");

namespace NRadEngine {
inline CGMaterialResource::~CGMaterialResource() { Reset(); }
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGMaterialResource::Identity_() { return RAD_SYM("CGMaterialResource"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const SGMaterialData &CGMaterialResource::Data() const { RAD_ASSERT(data != nullptr); return *data; }
inline SGMaterialData &CGMaterialResource::Data() { RAD_ASSERT(data != nullptr); return *data; }
}

#include "engine/libs/gs/data/sgmaterialdata.h"
inline const ::NRadEngine::CMap<unsigned int, ::NRadEngine::CSymbol64> &NRadEngine::CGMaterialResource::Permutations() const { RAD_ASSERT(data != nullptr); return data->permutations; }

inline unsigned __int64 NRadEngine::CGMaterialResource::Version_() { return kDataVersion; }

namespace NRadEngine {
inline unsigned int CGMaterialResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CGMaterialResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CGMaterialResource::CGMaterialResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGMaterialResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGMaterialResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGMaterialResource::Category_() && a1 == ::NRadEngine::CGMaterialResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGMaterialResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
