#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/input/cinputlistener.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14MenuControllerModelCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14MenuControllerModelCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14MenuControllerModelCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuControllerModelCD) == 1, "sizeof NRadEngine::NRadGame::SR14MenuControllerModelCD");
struct NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    enum EControllerType : int { eRightHand = 0, eLeftHand = 1, eLaserPointer = 2 };
    ::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::EControllerType type;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties, type) == 32, "offsetof NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14MenuControllerModelCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle hself;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuControllerModelCI) == 16, "sizeof NRadEngine::NRadGame::SR14MenuControllerModelCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuControllerModelCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14MenuControllerModelCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuControllerModelCI, hself) == 8, "offsetof NRadEngine::NRadGame::SR14MenuControllerModelCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuControllerModelCI, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14MenuControllerModelCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14MenuControllerModelCS : public ::NRadEngine::CComponentSystem {
public:
    enum EActiveHand : int { eRightHandActive = 0, eLeftHandActive = 1 };
    struct MT;
    ::NRadEngine::NRadGame::CR14MenuControllerModelCS::EActiveHand activehand;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CInputListener input;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14MenuControllerModelCI,::NRadEngine::SComponentID> components;
protected:
    void BindInput();
    void UpdateLaserPointerActiveHand();
    int InitMenuControllerModelCI(::NRadEngine::NRadGame::SR14MenuControllerModelCI &, const ::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    void Update();
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14MenuControllerModelCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14MenuControllerModelCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14MenuControllerModelCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14MenuControllerModelCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14MenuControllerModelCS::MT *> &);
    ::NRadEngine::NRadGame::CR14MenuControllerModelCS * GetST();
    const ::NRadEngine::NRadGame::CR14MenuControllerModelCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14MenuControllerModelCS *> &);
    ::NRadEngine::NRadGame::CR14MenuControllerModelCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14MenuControllerModelCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14MenuControllerModelCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14MenuControllerModelCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14MenuControllerModelCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14MenuControllerModelCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(handle));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14MenuControllerModelCD>(*(CTableXT<SR14MenuControllerModelCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14MenuControllerModelCD>(*(CTableXT<SR14MenuControllerModelCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties> * p) { datatable = p; }
    CR14MenuControllerModelCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14MenuControllerModelCS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned int UseRightHand();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuControllerModelCS) == 440, "sizeof NRadEngine::NRadGame::CR14MenuControllerModelCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuControllerModelCS, activehand) == 168, "offsetof NRadEngine::NRadGame::CR14MenuControllerModelCS::activehand");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuControllerModelCS, pad_) == 172, "offsetof NRadEngine::NRadGame::CR14MenuControllerModelCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuControllerModelCS, input) == 176, "offsetof NRadEngine::NRadGame::CR14MenuControllerModelCS::input");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuControllerModelCS, datatable) == 320, "offsetof NRadEngine::NRadGame::CR14MenuControllerModelCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuControllerModelCS, components) == 328, "offsetof NRadEngine::NRadGame::CR14MenuControllerModelCS::components");
struct NRadEngine::NRadGame::CR14MenuControllerModelCS::MT : public ::NRadEngine::NRadGame::CR14MenuControllerModelCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuControllerModelCS::MT) == 440, "sizeof NRadEngine::NRadGame::CR14MenuControllerModelCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14MenuControllerModelCD::SProperties::SProperties() : type((::NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::EControllerType)0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14MenuControllerModelCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(type);
    RAD_INSPECT(pad_);
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14MenuControllerModelCD::SProperties::ComponentType() { return RAD_SYM("R14MenuControllerModel"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
