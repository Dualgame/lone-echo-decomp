#pragma once

#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { namespace NRadGame { struct SR14RagdollCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RagdollCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14RagdollCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RagdollCD) == 1, "sizeof NRadEngine::NRadGame::SR14RagdollCD");
struct NRadEngine::NRadGame::SR14RagdollCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SAnimIdData ragdollanim;
    template <class T0> int Inspect(T0 &);
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RagdollCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14RagdollCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCD::SProperties, ragdollanim) == 32, "offsetof NRadEngine::NRadGame::SR14RagdollCD::SProperties::ragdollanim");
namespace NRadEngine { namespace NRadGame {
struct SR14RagdollCI {
    struct SJointWeights;
    unsigned __int64 dataidx;
    struct SJointWeights {
    public:
        unsigned int indices[10];
        float weights[10];
        unsigned int parents[10];
        void InitWeights(const ::NRadEngine::CSkeletonData &);
    };
    ::NRadEngine::NRadGame::SR14RagdollCI::SJointWeights jointweights;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> animation;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> playerphysics;
    ::NRadEngine::CSimpleTable<unsigned __int64> ragdollbodyindices;
    unsigned int initialized = 0;
    unsigned int pelvisboneidx;
    ::NRadEngine::CAnimTree * animtree;
    unsigned int anyawakelastframe = 0;
    ::NRadEngine::SPad<4> pad_;
    __int64 hackframecount = -1;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RagdollCI) == 384, "sizeof NRadEngine::NRadGame::SR14RagdollCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RagdollCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, jointweights) == 8, "offsetof NRadEngine::NRadGame::SR14RagdollCI::jointweights");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, physics) == 128, "offsetof NRadEngine::NRadGame::SR14RagdollCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, animation) == 176, "offsetof NRadEngine::NRadGame::SR14RagdollCI::animation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, playernav) == 224, "offsetof NRadEngine::NRadGame::SR14RagdollCI::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, playerphysics) == 272, "offsetof NRadEngine::NRadGame::SR14RagdollCI::playerphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, ragdollbodyindices) == 320, "offsetof NRadEngine::NRadGame::SR14RagdollCI::ragdollbodyindices");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, initialized) == 352, "offsetof NRadEngine::NRadGame::SR14RagdollCI::initialized");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, pelvisboneidx) == 356, "offsetof NRadEngine::NRadGame::SR14RagdollCI::pelvisboneidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, animtree) == 360, "offsetof NRadEngine::NRadGame::SR14RagdollCI::animtree");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, anyawakelastframe) == 368, "offsetof NRadEngine::NRadGame::SR14RagdollCI::anyawakelastframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, pad_) == 372, "offsetof NRadEngine::NRadGame::SR14RagdollCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI, hackframecount) == 376, "offsetof NRadEngine::NRadGame::SR14RagdollCI::hackframecount");
static_assert(sizeof(::NRadEngine::NRadGame::SR14RagdollCI::SJointWeights) == 120, "sizeof NRadEngine::NRadGame::SR14RagdollCI::SJointWeights");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI::SJointWeights, indices) == 0, "offsetof NRadEngine::NRadGame::SR14RagdollCI::SJointWeights::indices");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI::SJointWeights, weights) == 40, "offsetof NRadEngine::NRadGame::SR14RagdollCI::SJointWeights::weights");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RagdollCI::SJointWeights, parents) == 80, "offsetof NRadEngine::NRadGame::SR14RagdollCI::SJointWeights::parents");
namespace NRadEngine { namespace NRadGame {
class CR14RagdollCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RagdollCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RagdollCI,::NRadEngine::SComponentID> components;
protected:
    int InitRagdollCI(::NRadEngine::NRadGame::SR14RagdollCI &, const ::NRadEngine::NRadGame::SR14RagdollCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CComponentSystemInit & DefaultInit();
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RagdollCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RagdollCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RagdollCS * GetST();
    const ::NRadEngine::NRadGame::CR14RagdollCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RagdollCS *> &);
    ::NRadEngine::NRadGame::CR14RagdollCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RagdollCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *);
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RagdollCD, 0>::CreateData(); }
    virtual void *CreateData() const;
    static void DestroyDataS(void *);
    virtual void DestroyData(void *) const;
    virtual void (* GetDestroyDataFunction() const)(void *);
    static void *CloneDataS(void *);
    virtual void *CloneData(void *) const;
    virtual void *(* GetCloneDataFunction() const)(void *);
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *, ::NRadEngine::CGameSaveStream &);
    virtual unsigned int Enabled(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int Enabled(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory) const;
    virtual void EnableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory);
    virtual void DisableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory);
    virtual void Enable();
    virtual void Disable();
    virtual void AllocatePooledComponents(::NRadEngine::SActor);
    virtual void FreePooledComponents(::NRadEngine::SActor);
    virtual void ResetActorGenerations();
    virtual void SaveLoadEnabledComponents(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponent(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual unsigned int FirstActorComponent(::NRadEngine::SActor, ::NRadEngine::SComponentID &) const;
    virtual unsigned int NextActorComponent(::NRadEngine::SComponentID &) const;
    virtual ::NRadEngine::SCompactPoolHandle Component(::NRadEngine::SComponentID) const;
    virtual ::NRadEngine::SCompactPoolHandle Component(::NRadEngine::SActor, ::NRadEngine::CSymbol64) const;
    virtual ::NRadEngine::SCompactPoolHandle AnyComponent(::NRadEngine::SActor) const;
    virtual ::NRadEngine::SCompactPoolHandle AnyEnabledComponent(::NRadEngine::SActor) const;
    virtual ::NRadEngine::SComponentGUID ComponentGUID(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int IsComponentValid(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14RagdollCD>(*(CTableXT<SR14RagdollCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RagdollCD>(*(CTableXT<SR14RagdollCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RagdollCD::SProperties> *);
    CR14RagdollCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RagdollCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    void Update();
    void UpdateAfterPhysics();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RagdollCS) == 288, "sizeof NRadEngine::NRadGame::CR14RagdollCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RagdollCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RagdollCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RagdollCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14RagdollCS::components");
struct NRadEngine::NRadGame::CR14RagdollCS::MT : public ::NRadEngine::NRadGame::CR14RagdollCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RagdollCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14RagdollCS::MT");

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline ::NRadEngine::CSymbol64 CR14RagdollCS::Identity_() { return ::NRadEngine::NRadGame::SR14RagdollCD::SProperties::ComponentType(); }
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14RagdollCS::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RagdollCS::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RagdollCS::SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RagdollCD::SProperties> *>(data_); }
inline void *CR14RagdollCS::CreateData() const { return CComponentSystem::SDataFactory<SR14RagdollCD, 0>::CreateData(); }
inline void CR14RagdollCS::DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RagdollCD, 0>::DestroyData(data); }
inline void CR14RagdollCS::DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RagdollCD, 0>::DestroyData(data); }
inline void (*CR14RagdollCS::GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RagdollCD, 0>::DestroyData; }
inline unsigned int CR14RagdollCS::Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
inline unsigned int CR14RagdollCS::Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
inline void CR14RagdollCS::Enable() { EnableT(components); }
inline void CR14RagdollCS::Disable() { DisableT(components); }
inline void CR14RagdollCS::AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
inline void CR14RagdollCS::FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
inline void CR14RagdollCS::ResetActorGenerations() { ResetActorGenerationsT(components); }
inline void CR14RagdollCS::SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
inline int CR14RagdollCS::SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
inline unsigned int CR14RagdollCS::FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
inline unsigned int CR14RagdollCS::NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
inline SCompactPoolHandle CR14RagdollCS::Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
inline SCompactPoolHandle CR14RagdollCS::Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
inline SCompactPoolHandle CR14RagdollCS::AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
inline SComponentGUID CR14RagdollCS::ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
inline SComponentID CR14RagdollCS::ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
inline SActor CR14RagdollCS::ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
inline unsigned int CR14RagdollCS::IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
}}
namespace NRadEngine { namespace NRadGame {
inline void *CR14RagdollCS::CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RagdollCD, 0>::CloneData(data); }
inline void *(*CR14RagdollCS::GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RagdollCD, 0>::CloneData; }
inline int CR14RagdollCS::SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RagdollCD, 0>::SaveLoadData(data, s); }
inline void CR14RagdollCS::EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
inline void CR14RagdollCS::DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
}}
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RagdollCS::Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
inline void NRadEngine::NRadGame::CR14RagdollCS::SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RagdollCD::SProperties> *a0) { datatable = a0; }
inline unsigned int NRadEngine::NRadGame::CR14RagdollCS::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RagdollCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RagdollCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RagdollCS::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RagdollCD::SProperties::ComponentType() { return RAD_SYM("R14Ragdoll"); }
inline NRadEngine::NRadGame::SR14RagdollCD::SProperties::SProperties() {}
inline const ::NRadEngine::CComponentSystemInit &NRadEngine::NRadGame::CR14RagdollCS::DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
inline void* NRadEngine::NRadGame::CR14RagdollCS::CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RagdollCD, 0 >::CloneData(a0); }
inline int NRadEngine::NRadGame::CR14RagdollCS::SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RagdollCD, 0 >::SaveLoadData(a0, a1); }
namespace NRadEngine { namespace NRadGame {
inline SCompactPoolHandle CR14RagdollCS::AnyEnabledComponent(SActor actor) const {
    SComponentID compid(actor, kEmptySymbol);
    if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
        return components.HandleFromOwner(compid);
    while (NextActorComponentT(components, compid)) {
        if (Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
    }
    return SCompactPoolHandle();
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RagdollCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(ragdollanim);
    return 0;
}
}}
