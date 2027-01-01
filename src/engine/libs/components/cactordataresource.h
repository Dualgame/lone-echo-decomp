#pragma once

#include "engine/libs/components/sactordata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CActorDataResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SActorData::SResource * data;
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
    CActorDataResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SActorData::SResource * DataPtr() const;
    const ::NRadEngine::SActorData::SResource & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CActorDataResource) == 96, "sizeof NRadEngine::CActorDataResource");
static_assert(offsetof(::NRadEngine::CActorDataResource, data) == 88, "offsetof NRadEngine::CActorDataResource::data");

namespace NRadEngine {
inline const SActorData::SResource *CActorDataResource::DataPtr() const { RAD_ASSERT(data != 0); return data; }
}

namespace NRadEngine {
inline void CActorDataResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i);
    }
}
}

#include "io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
inline int CActorDataResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}

namespace NRadEngine {
inline unsigned int CActorDataResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CActorDataResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CActorDataResource::CActorDataResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
inline CSymbol64 CActorDataResource::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CActorDataResource::Version() const { return 0x597bbdde; }
inline void CActorDataResource::Reset() { if (data) { data->Detach(); data = 0; } }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CActorDataResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CActorDataResource::Identity_() { return RAD_SYM("CActorDataResource"); }
inline unsigned int NRadEngine::CActorDataResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CActorDataResource::Category_() && a1 == ::NRadEngine::CActorDataResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CActorDataResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CActorDataResource::Version_() { return 1501281758; }

inline const ::NRadEngine::CPresenceInit &NRadEngine::CActorDataResource::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
inline CSymbol64 CActorDataResource::AssetType_(EAssetSubType subtype) {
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
