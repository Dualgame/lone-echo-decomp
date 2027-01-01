#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include <stddef.h>
#include "containers/ccompactpool.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14LinearPositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientationConstraintCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14LinearConstraintTouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14LinearConstraintTouchInteractCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14LinearConstraintTouchInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD");
struct NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties()
    {
        oriconstraintdata.counterclockwiseangle = 0.0f;
        oriconstraintdata.clockwiseangle = 0.0f;
        oriconstraintdata.startposition = 0.0f;
        oriconstraintdata.rotationaxis = 0;
        oriconstraintdata.flags.Set(4);
    }
    ::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties linconstraintdata;
    ::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties oriconstraintdata;
    unsigned __int64 holdconstrainttype;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties) == 288, "sizeof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties, linconstraintdata) == 32, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties::linconstraintdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties, oriconstraintdata) == 168, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties::oriconstraintdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties, holdconstrainttype) == 280, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties::holdconstrainttype");
namespace NRadEngine { namespace NRadGame {
struct SR14LinearConstraintTouchInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS> lincon;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14OrientationConstraintCS> oricon;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI) == 40, "sizeof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI, lincon) == 8, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI::lincon");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI, oricon) == 24, "offsetof NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI::oricon");
namespace NRadEngine { namespace NRadGame {
class CR14LinearConstraintTouchInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI,::NRadEngine::SComponentID> components;
protected:
    int InitR14LinearConstraintTouchInteractCI(::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI &, const ::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14LinearConstraintTouchInteractCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14LinearConstraintTouchInteractCD, 0>::SaveLoadData(data, s); }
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14LinearConstraintTouchInteractCD>(*(CTableXT<SR14LinearConstraintTouchInteractCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14LinearConstraintTouchInteractCD>(*(CTableXT<SR14LinearConstraintTouchInteractCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties> * p) { datatable = p; }
    CR14LinearConstraintTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14LinearConstraintTouchInteractCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void MoveToPos(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    void MoveToPos(::NRadEngine::SCompactPoolHandle, float, unsigned int);
    void LockToPos(::NRadEngine::SCompactPoolHandle, float);
    void Unlock(::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS) == 288, "sizeof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::components");
struct NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
inline void NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS::Unlock(::NRadEngine::SCompactPoolHandle comp)
{
    ::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCI &data = components.Get(comp);
    data.lincon.compsys->Unlock(data.lincon.Component());
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14LinearConstraintTouchInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, linconstraintdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_INSPECT(oriconstraintdata);
    RAD_INSPECT(holdconstrainttype);
    return 0;
}
}}

#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14LinearConstraintTouchInteractCS::MoveToPos(SCompactPoolHandle h, float pos, unsigned int instant)
{
    SR14LinearConstraintTouchInteractCI &ci = components.Get(h);
    ci.lincon.ComponentSystem<CR14LinearPositionConstraintCS>()->MoveToPos(ci.lincon.Component(), pos, instant);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14LinearConstraintTouchInteractCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14LinearConstraintTouchInteractCI &ci = components.Get(hcomp);
    ci.lincon.ComponentSystem<CR14LinearPositionConstraintCS>()->DeferredEnableComponent(ci.lincon.Component(), eEnableComponent);
    ci.oricon.ComponentSystem<CR14OrientationConstraintCS>()->DeferredEnableComponent(ci.oricon.Component(), eEnableComponent);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14LinearConstraintTouchInteractCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14LinearConstraintTouchInteractCI &ci = components.Get(hcomp);
    ci.lincon.ComponentSystem<CR14LinearPositionConstraintCS>()->DeferredDisableComponent(ci.lincon.Component(), eEnableComponent);
    ci.oricon.ComponentSystem<CR14OrientationConstraintCS>()->DeferredDisableComponent(ci.oricon.Component(), eEnableComponent);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14LinearConstraintTouchInteractCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14LinearConstraintTouchInteractCS::LockToPos(SCompactPoolHandle h, float pos) {
    auto &constraint = components.Get(h).lincon;
    constraint.compsys->LockToPos(constraint.comp, pos);
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14LinearConstraintTouchInteract"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
