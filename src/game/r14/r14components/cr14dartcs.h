#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14DartCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14DartCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14DartCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DartCD) == 1, "sizeof NRadEngine::NRadGame::SR14DartCD");
struct NRadEngine::NRadGame::SR14DartCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float maxangle;
    float maxangularspeed;
    float synctime;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(maxangle);
        RAD_INSPECT(maxangularspeed);
        RAD_INSPECT(synctime);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14DartCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14DartCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCD::SProperties, maxangle) == 32, "offsetof NRadEngine::NRadGame::SR14DartCD::SProperties::maxangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCD::SProperties, maxangularspeed) == 36, "offsetof NRadEngine::NRadGame::SR14DartCD::SProperties::maxangularspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCD::SProperties, synctime) == 40, "offsetof NRadEngine::NRadGame::SR14DartCD::SProperties::synctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCD::SProperties, pad_) == 44, "offsetof NRadEngine::NRadGame::SR14DartCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14DartCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 collcallback = 0xffffffffffffffff;
    ::NRadEngine::SCompactPoolHandle iah;
    ::NRadEngine::SCompactPoolHandle tih;
    ::NRadEngine::SCompactPoolHandle ph;
    ::NRadEngine::SCompactPoolHandle th;
    float synctime;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CQuaternion initrot;
    ::NRadEngine::CQuaternion tgtrot;
    float initangspeed;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DartCI) == 80, "sizeof NRadEngine::NRadGame::SR14DartCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14DartCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, collcallback) == 8, "offsetof NRadEngine::NRadGame::SR14DartCI::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, iah) == 16, "offsetof NRadEngine::NRadGame::SR14DartCI::iah");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, tih) == 20, "offsetof NRadEngine::NRadGame::SR14DartCI::tih");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, ph) == 24, "offsetof NRadEngine::NRadGame::SR14DartCI::ph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, th) == 28, "offsetof NRadEngine::NRadGame::SR14DartCI::th");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, synctime) == 32, "offsetof NRadEngine::NRadGame::SR14DartCI::synctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, flags) == 36, "offsetof NRadEngine::NRadGame::SR14DartCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, initrot) == 40, "offsetof NRadEngine::NRadGame::SR14DartCI::initrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, tgtrot) == 56, "offsetof NRadEngine::NRadGame::SR14DartCI::tgtrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, initangspeed) == 72, "offsetof NRadEngine::NRadGame::SR14DartCI::initangspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DartCI, pad_) == 76, "offsetof NRadEngine::NRadGame::SR14DartCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14DartCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DartCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14DartCI,::NRadEngine::SComponentID> components;
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    int InitDartCI(::NRadEngine::NRadGame::SR14DartCI &, const ::NRadEngine::NRadGame::SR14DartCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14DartCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DartCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14DartCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14DartCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14DartCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DartCS::MT *> &);
    ::NRadEngine::NRadGame::CR14DartCS * GetST();
    const ::NRadEngine::NRadGame::CR14DartCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DartCS *> &);
    ::NRadEngine::NRadGame::CR14DartCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14DartCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14DartCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14DartCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14DartCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14DartCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14DartCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DartCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DartCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14DartCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DartCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DartCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14DartCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14DartCD>(*(CTableXT<SR14DartCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14DartCD>(*(CTableXT<SR14DartCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DartCD::SProperties> *a0) { datatable = a0; }
    CR14DartCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14DartCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DartCS) == 288, "sizeof NRadEngine::NRadGame::CR14DartCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DartCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14DartCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DartCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14DartCS::components");
struct NRadEngine::NRadGame::CR14DartCS::MT : public ::NRadEngine::NRadGame::CR14DartCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14DartCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14DartCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14DartCS::CR14DartCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14DartCD::SProperties::SProperties() { maxangle = maxangularspeed = synctime = 0.0f; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14DartCD::SProperties::ComponentType() { return RAD_SYM("R14Dart"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14DartCS::~CR14DartCS() {}
}}
