#pragma once

#include "engine/libs/archive/carchive.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CArchiveKey; }
namespace NRadEngine {
class CArchiveResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CArchive archive;
    unsigned int loadcbsent;
    unsigned int _pad;
protected:
    int ValidateVersions();
public:
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return CArchiveResource::StaticIsA(category, identity); }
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
    virtual unsigned __int64 Version() const { return kDataVersion; }
    CArchiveResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CArchiveResource() { Reset(); }
    virtual void SetName(::NRadEngine::CSymbol64);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CArchive & Archive() const;
    ::NRadEngine::CArchive & Archive();
    const ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> & ArchiveContents() const;
    unsigned __int64 Size(::NRadEngine::EAssetSubType) const;
};
}
static_assert(sizeof(::NRadEngine::CArchiveResource) == 1512, "sizeof NRadEngine::CArchiveResource");
static_assert(offsetof(::NRadEngine::CArchiveResource, archive) == 88, "offsetof NRadEngine::CArchiveResource::archive");
static_assert(offsetof(::NRadEngine::CArchiveResource, loadcbsent) == 1504, "offsetof NRadEngine::CArchiveResource::loadcbsent");
static_assert(offsetof(::NRadEngine::CArchiveResource, _pad) == 1508, "offsetof NRadEngine::CArchiveResource::_pad");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CArchiveResource::Identity_() { return RAD_SYM("CArchiveResource"); }
}

namespace NRadEngine { inline CArchive &CArchiveResource::Archive() { return archive; } }

namespace NRadEngine {
}

inline const NRadEngine::CMap<NRadEngine::CArchiveKey, unsigned __int64> &NRadEngine::CArchiveResource::ArchiveContents() const { return archive.Contents(ePrimarySubType); }

namespace NRadEngine {
inline CArchiveResource::CArchiveResource(const CPresenceInit &init) : CResource(init), loadcbsent(0), _pad(0) {}
}

namespace NRadEngine {
inline void CArchiveResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 assettype = AssetType_((EAssetSubType)i);
        if (assettype != kEmptySymbol)
            RegisterAssetType(Identity_(), assettype, kDataVersion, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
}

inline unsigned __int64 NRadEngine::CArchiveResource::Version_() { return kDataVersion; }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CArchiveResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CArchiveResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CArchiveResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CArchiveResource::Category_() && a1 == ::NRadEngine::CArchiveResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CArchiveResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
