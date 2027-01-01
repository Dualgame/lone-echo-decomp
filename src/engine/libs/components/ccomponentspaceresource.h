#pragma once

#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { struct SComponentSpaceData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CComponentSpaceResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SComponentSpaceData * data;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CComponentSpaceResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SComponentSpaceData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CComponentSpaceResource) == 96, "sizeof NRadEngine::CComponentSpaceResource");
static_assert(offsetof(::NRadEngine::CComponentSpaceResource, data) == 88, "offsetof NRadEngine::CComponentSpaceResource::data");
namespace NRadEngine {
class CComponentSpaceInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CComponentSpaceResource> {
public:
};
}
static_assert(sizeof(::NRadEngine::CComponentSpaceInstance) == 24, "sizeof NRadEngine::CComponentSpaceInstance");

inline const NRadEngine::SComponentSpaceData &NRadEngine::CComponentSpaceResource::Data() const { return *data; }

namespace NRadEngine {
inline unsigned int CComponentSpaceResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CComponentSpaceResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0xac1bb24a, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline void CComponentSpaceResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "components/scomponentspacedata.h"
#include "io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
inline CComponentSpaceResource::CComponentSpaceResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
inline CSymbol64 CComponentSpaceResource::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CComponentSpaceResource::Version() const { return 0xac1bb24a; }
inline void CComponentSpaceResource::Reset() { if (data) { data->Detach(); data=nullptr; } }
inline int CComponentSpaceResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CComponentSpaceResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CComponentSpaceResource::Identity_() { return RAD_SYM("CComponentSpaceResource"); }
inline unsigned int NRadEngine::CComponentSpaceResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CComponentSpaceResource::Category_() && a1 == ::NRadEngine::CComponentSpaceResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CComponentSpaceResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CComponentSpaceResource::Version_() { return 2887496266; }

inline const ::NRadEngine::CPresenceInit &NRadEngine::CComponentSpaceResource::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
inline CSymbol64 CComponentSpaceResource::AssetType_(EAssetSubType subtype) {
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
}
