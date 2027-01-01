#pragma once

#include "engine/libs/components/ccomponentresource.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { namespace NRadGame {
class CRxHealthCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SRxHealthCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CRxHealthCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15cab8fd1ull; }
    CRxHealthCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxHealthCR) == 96, "sizeof NRadEngine::NRadGame::CRxHealthCR");
namespace NRadEngine { namespace NRadGame {
class CRxHealthCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CRxHealthCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxHealthCRI) == 24, "sizeof NRadEngine::NRadGame::CRxHealthCRI");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnTargetCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SRxRespawnTargetCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CRxRespawnTargetCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1602170c8ull; }
    CRxRespawnTargetCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnTargetCR) == 96, "sizeof NRadEngine::NRadGame::CRxRespawnTargetCR");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnTargetCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CRxRespawnTargetCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnTargetCRI) == 24, "sizeof NRadEngine::NRadGame::CRxRespawnTargetCRI");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SRxRespawnCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CRxRespawnCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15faabf68ull; }
    CRxRespawnCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCR) == 96, "sizeof NRadEngine::NRadGame::CRxRespawnCR");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CRxRespawnCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCRI) == 24, "sizeof NRadEngine::NRadGame::CRxRespawnCRI");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CRxHealthCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CRxRespawnCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CRxRespawnTargetCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline void CRxHealthCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CRxHealthCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CRxRespawnCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CRxRespawnCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CRxRespawnTargetCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CRxRespawnTargetCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
}}

namespace NRadEngine { namespace NRadGame {
inline CRxHealthCR::CRxHealthCR(const CPresenceInit &init) : CComponentResource<SRxHealthCD, 0>(init) {}
inline CRxRespawnCR::CRxRespawnCR(const CPresenceInit &init) : CComponentResource<SRxRespawnCD, 0>(init) {}
inline CRxRespawnTargetCR::CRxRespawnTargetCR(const CPresenceInit &init) : CComponentResource<SRxRespawnTargetCD, 0>(init) {}
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CRxHealthCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CRxHealthCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxHealthCR::Category_() && a1 == ::NRadEngine::NRadGame::CRxHealthCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CRxHealthCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CRxHealthCR::Version_() { return 5849714641; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CRxRespawnCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CRxRespawnCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxRespawnCR::Category_() && a1 == ::NRadEngine::NRadGame::CRxRespawnCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CRxRespawnCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CRxRespawnCR::Version_() { return 5899992936; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CRxRespawnTargetCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CRxRespawnTargetCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxRespawnTargetCR::Category_() && a1 == ::NRadEngine::NRadGame::CRxRespawnTargetCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CRxRespawnTargetCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CRxRespawnTargetCR::Version_() { return 5907771592; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine { namespace NRadGame {
}}
