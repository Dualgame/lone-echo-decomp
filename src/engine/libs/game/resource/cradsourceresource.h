#pragma once

#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
#include "game/data/sradsourcedata.h"
namespace NRadEngine { struct SRadSourceData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CRadSourceResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SRadSourceData * data;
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
    virtual unsigned __int64 Version() const { return 0x30867e560ull; }
    CRadSourceResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SRadSourceData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CRadSourceResource) == 96, "sizeof NRadEngine::CRadSourceResource");
static_assert(offsetof(::NRadEngine::CRadSourceResource, data) == 88, "offsetof NRadEngine::CRadSourceResource::data");
namespace NRadEngine {
class CRadSourceInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CRadSourceResource> {
public:
};
}
static_assert(sizeof(::NRadEngine::CRadSourceInstance) == 24, "sizeof NRadEngine::CRadSourceInstance");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CRadSourceResource::Identity_() { return RAD_SYM("CRadSourceResource"); }
}

namespace NRadEngine {
inline void CRadSourceResource::Reset()
{
    SRadSourceData *p = data;
    if (p != nullptr)
    {
        p->nodegraph.Detach();
        p->shapelists.Detach();
        data = nullptr;
    }
}
}

inline const NRadEngine::SRadSourceData &NRadEngine::CRadSourceResource::Data() const { return *data; }

namespace NRadEngine {
inline unsigned int CRadSourceResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CRadSourceResource::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
}

#include "io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
inline CRadSourceResource::CRadSourceResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
inline int CRadSourceResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CRadSourceResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CRadSourceResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CRadSourceResource::Category_() && a1 == ::NRadEngine::CRadSourceResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CRadSourceResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CRadSourceResource::Version_() { return 13025928544; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
