#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14BounceCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14BounceCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14BounceCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BounceCD) == 1, "sizeof NRadEngine::NRadGame::SR14BounceCD");
struct NRadEngine::NRadGame::SR14BounceCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float parallelrestitution;
    float perpendicularrestitution;
    float perpendicularrestitutionbegin;
    float perpendicularrestitutionend;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(parallelrestitution);
        RAD_INSPECT(perpendicularrestitution);
        RAD_INSPECT(perpendicularrestitutionbegin);
        RAD_INSPECT(perpendicularrestitutionend);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "BounceLikeABall");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "LerpPerpendicularRestitution");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14BounceCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14BounceCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCD::SProperties, parallelrestitution) == 32, "offsetof NRadEngine::NRadGame::SR14BounceCD::SProperties::parallelrestitution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCD::SProperties, perpendicularrestitution) == 36, "offsetof NRadEngine::NRadGame::SR14BounceCD::SProperties::perpendicularrestitution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCD::SProperties, perpendicularrestitutionbegin) == 40, "offsetof NRadEngine::NRadGame::SR14BounceCD::SProperties::perpendicularrestitutionbegin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCD::SProperties, perpendicularrestitutionend) == 44, "offsetof NRadEngine::NRadGame::SR14BounceCD::SProperties::perpendicularrestitutionend");
namespace NRadEngine { namespace NRadGame {
struct SR14BounceCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 collcallback = 0xffffffffffffffff;
    unsigned __int64 framenumber;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BounceCI) == 24, "sizeof NRadEngine::NRadGame::SR14BounceCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14BounceCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCI, collcallback) == 8, "offsetof NRadEngine::NRadGame::SR14BounceCI::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BounceCI, framenumber) == 16, "offsetof NRadEngine::NRadGame::SR14BounceCI::framenumber");
namespace NRadEngine { namespace NRadGame {
class CR14BounceCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BounceCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14BounceCI,::NRadEngine::SComponentID> components;
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    int InitBounceCI(::NRadEngine::NRadGame::SR14BounceCI &, const ::NRadEngine::NRadGame::SR14BounceCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14BounceCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BounceCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14BounceCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14BounceCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BounceCS::MT *> &);
    ::NRadEngine::NRadGame::CR14BounceCS * GetST();
    const ::NRadEngine::NRadGame::CR14BounceCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BounceCS *> &);
    ::NRadEngine::NRadGame::CR14BounceCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14BounceCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14BounceCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14BounceCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14BounceCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14BounceCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14BounceCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BounceCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BounceCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14BounceCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BounceCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BounceCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14BounceCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14BounceCD>(*(CTableXT<SR14BounceCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14BounceCD>(*(CTableXT<SR14BounceCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BounceCD::SProperties> *a0) { datatable = a0; }
    CR14BounceCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14BounceCS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned __int64 BouncedOnFrame(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BounceCS) == 288, "sizeof NRadEngine::NRadGame::CR14BounceCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BounceCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14BounceCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BounceCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14BounceCS::components");
struct NRadEngine::NRadGame::CR14BounceCS::MT : public ::NRadEngine::NRadGame::CR14BounceCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BounceCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14BounceCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14BounceCS::CR14BounceCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BounceCD::SProperties::ComponentType() { return RAD_SYM("R14Bounce"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14BounceCS::~CR14BounceCS() {}
}}
