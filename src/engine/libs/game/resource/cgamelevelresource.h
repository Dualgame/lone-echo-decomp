#pragma once

#include "engine/libs/components/ccomponentspaceresource.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { struct SGameLevelData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CRadSourceInstance; }
namespace NRadEngine { class CComponentSpaceInstance; }
namespace NRadEngine {
class CGameLevelResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SGameLevelData * data;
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
    virtual unsigned __int64 Version() const { return 0x58c05300; }
    CGameLevelResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SGameLevelData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CGameLevelResource) == 96, "sizeof NRadEngine::CGameLevelResource");
static_assert(offsetof(::NRadEngine::CGameLevelResource, data) == 88, "offsetof NRadEngine::CGameLevelResource::data");
namespace NRadEngine {
class CGameLevelInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CGameLevelResource> {
public:
    ::NRadEngine::CComponentSpaceInstance componentspace;
    ::NRadEngine::CTableXT<::NRadEngine::CRadSourceInstance> radsources;
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    const ::NRadEngine::CComponentSpaceInstance & ComponentSpace() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CRadSourceInstance> & RadSources() const;
};
}
static_assert(sizeof(::NRadEngine::CGameLevelInstance) == 104, "sizeof NRadEngine::CGameLevelInstance");
static_assert(offsetof(::NRadEngine::CGameLevelInstance, componentspace) == 24, "offsetof NRadEngine::CGameLevelInstance::componentspace");
static_assert(offsetof(::NRadEngine::CGameLevelInstance, radsources) == 48, "offsetof NRadEngine::CGameLevelInstance::radsources");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGameLevelResource::Identity_() { return RAD_SYM("CGameLevelResource"); }
}

namespace NRadEngine {
inline const SGameLevelData &CGameLevelResource::Data() const { RAD_ASSERT(data != 0); return *data; }
inline const CTableXT<CRadSourceInstance> &CGameLevelInstance::RadSources() const { return radsources; }
inline const CComponentSpaceInstance &CGameLevelInstance::ComponentSpace() const { return componentspace; }
}

namespace NRadEngine {
inline void CGameLevelResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i);
    }
}
}

#include "io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
inline int CGameLevelResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}

namespace NRadEngine {
inline unsigned int CGameLevelResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGameLevelResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "game/data/sgameleveldata.h"
namespace NRadEngine {
inline CGameLevelResource::CGameLevelResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
inline void CGameLevelResource::Reset() {
    if (data) {
        data->Detach();
        data = 0;
    }
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGameLevelResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGameLevelResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGameLevelResource::Category_() && a1 == ::NRadEngine::CGameLevelResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGameLevelResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGameLevelResource::Version_() { return 1488999168; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
