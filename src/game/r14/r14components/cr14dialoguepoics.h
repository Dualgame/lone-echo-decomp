#pragma once

#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { namespace NRadGame { struct SR14DialogueReport; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14DialoguePOICI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14DialoguePOICS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14DialogueReport {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFixedStringT<128> text;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DialogueReport) == 136, "sizeof NRadEngine::NRadGame::SR14DialogueReport");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialogueReport, name) == 0, "offsetof NRadEngine::NRadGame::SR14DialogueReport::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialogueReport, text) == 8, "offsetof NRadEngine::NRadGame::SR14DialogueReport::text");
namespace NRadEngine { namespace NRadGame {
struct SR14DialoguePOICD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DialoguePOICD) == 1, "sizeof NRadEngine::NRadGame::SR14DialoguePOICD");
struct NRadEngine::NRadGame::SR14DialoguePOICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CFixedStringT<128> idtext;
    float minrangesq;
    float maxrangesq;
    float farrangesq;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::COBB> boxes;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    ::NRadEngine::CSymbol64 volumerequirement;
    ::NRadEngine::CTable<::NRadEngine::COBB> inboxes;
    ::NRadEngine::CTable<::NRadEngine::CSphere> inspheres;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14DialogueReport> reports;
    SProperties() : pad_(0)
    {
        flags.Set(0x7e);
        minrangesq = 0.0f;
        maxrangesq = 10000.0f;
        farrangesq = maxrangesq * 2.0f;
        volumerequirement = RAD_SYM("None");
    }
    unsigned int UseHighlighting() const;
    unsigned int RequireButtonPress() const;
    unsigned int RequireLOS() const;
    unsigned int VisibleLOS() const;
    unsigned int MaskVisible() const;
    unsigned int MaskNear() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(idtext);
        RAD_INSPECT(minrangesq);
        RAD_INSPECT(maxrangesq);
        RAD_INSPECT(farrangesq);
        RAD_INSPECT(pad_);
        RAD_INSPECT_TABLE(boxes, "boxes");
        RAD_INSPECT_TABLE(spheres, "spheres");
        RAD_INSPECT(volumerequirement);
        RAD_INSPECT_TABLE(inboxes, "inboxes");
        RAD_INSPECT_TABLE(inspheres, "inspheres");
        RAD_INSPECT_TABLE(reports, "reports");
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "UseHighlighting");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "RequireButtonPress");
        RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "RequireLOS");
        RAD_INSPECT_FLAG(flags.flags[0], 0x10u, "VisibleLOS");
        RAD_INSPECT_FLAG(flags.flags[0], 0x20u, "MaskVisible");
        RAD_INSPECT_FLAG(flags.flags[0], 0x40u, "MaskNear");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties) == 464, "sizeof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, idtext) == 32, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::idtext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, minrangesq) == 160, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::minrangesq");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, maxrangesq) == 164, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::maxrangesq");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, farrangesq) == 168, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::farrangesq");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, pad_) == 172, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, boxes) == 176, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::boxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, spheres) == 232, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::spheres");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, volumerequirement) == 288, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::volumerequirement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, inboxes) == 296, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::inboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, inspheres) == 352, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::inspheres");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties, reports) == 408, "offsetof NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::reports");
namespace NRadEngine { namespace NRadGame {
struct SR14DialoguePOICI {
public:
    ::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties * data;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htcs;
    ::NRadEngine::CFixedStringT<128> idtext;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14DialogueReport> reports;
    ::NRadEngine::CFixedTable<unsigned __int64,6> unfinishedindices;
    float viewdot;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int Visible() const;
    void SetVisible(unsigned int);
    unsigned int Near() const;
    void SetNear(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DialoguePOICI) == 272, "sizeof NRadEngine::NRadGame::SR14DialoguePOICI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, data) == 0, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::data");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, htcs) == 8, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::htcs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, idtext) == 24, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::idtext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, reports) == 152, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::reports");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, unfinishedindices) == 208, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::unfinishedindices");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, viewdot) == 264, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::viewdot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DialoguePOICI, flags) == 268, "offsetof NRadEngine::NRadGame::SR14DialoguePOICI::flags");
namespace NRadEngine { namespace NRadGame {
class CR14DialoguePOICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
protected:
    static ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14DialoguePOICS> activepoi;
    static unsigned int activelocked;
public:
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14DialoguePOICI,::NRadEngine::SComponentID> components;
protected:
    int InitDialoguePOICI(::NRadEngine::NRadGame::SR14DialoguePOICI &, const ::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    static const ::NRadEngine::NRadGame::SR14DialoguePOICI * ActivePOI();
    void SetActivePOI(::NRadEngine::NRadGame::CR14DialoguePOICS *, ::NRadEngine::NRadGame::SR14DialoguePOICI *);
    void SetVisible(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DebugRenderComponent(const ::NRadEngine::NRadGame::SR14DialoguePOICI &);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DialoguePOICS::Category_() && a1 == ::NRadEngine::NRadGame::CR14DialoguePOICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    CDeferredMethodMarker DeferredMethodMarker() const { return GameSpaceMT()->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DialoguePOICS::MT *> &);
    ::NRadEngine::NRadGame::CR14DialoguePOICS * GetST();
    const ::NRadEngine::NRadGame::CR14DialoguePOICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DialoguePOICS *> &);
    ::NRadEngine::NRadGame::CR14DialoguePOICS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14DialoguePOICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14DialoguePOICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DialoguePOICD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DialoguePOICD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DialoguePOICD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14DialoguePOICD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14DialoguePOICD>(*(CTableXT<SR14DialoguePOICD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14DialoguePOICD>(*(CTableXT<SR14DialoguePOICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties> * p) { datatable = p; }
    CR14DialoguePOICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14DialoguePOICS();
    const char * Text(::NRadEngine::SCompactPoolHandle) const;
    const char * Report(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    ::NRadEngine::CSymbol64 ReportID(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    float ViewDot(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Visible(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Near(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Active(::NRadEngine::SCompactPoolHandle) const;
    const char * UnfinishedReport(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    ::NRadEngine::CSymbol64 UnfinishedReportID(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    unsigned __int64 NumUnfinishedReports(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HasUnfinishedReports(::NRadEngine::SCompactPoolHandle) const;
    void SetText(::NRadEngine::SCompactPoolHandle, const char *);
    void RemoveAllReports(::NRadEngine::SCompactPoolHandle);
    void RemoveReport(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void RenameReport(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    void AddReport(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void Update();
    static unsigned int HasActivePOI();
    static void LockActivePOI();
    static void UnlockActivePOI();
    static ::NRadEngine::CSymbol64 ActivePOIActorID();
    static const ::NRadEngine::CFixedStringT<128> & ActivePOIText();
    static const ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14DialogueReport> & ActiveReports();
    void DeferredSetText(SCompactPoolHandle h, char const * text) {
        CDeferredMethodQueue::SFunctor2<void,CR14DialoguePOICS,SCompactPoolHandle,char const *>::QueueMethod(__MethodQueue(), this, &CR14DialoguePOICS::SetText, h, text);
    }
    void DeferredRemoveAllReports(::NRadEngine::SCompactPoolHandle a0) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14DialoguePOICS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14DialoguePOICS::RemoveAllReports, a0);
    }
    void DeferredRemoveReport(SCompactPoolHandle a1, CSymbol64 a2) { CDeferredMethodQueue::SFunctor2<void, CR14DialoguePOICS, SCompactPoolHandle, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14DialoguePOICS::RemoveReport, a1, a2); }
    void DeferredRenameReport(SCompactPoolHandle component, CSymbol64 scenename, const char *text) { CDeferredMethodQueue::SFunctor3<void, CR14DialoguePOICS, SCompactPoolHandle, CSymbol64, const char *>::QueueMethod(__MethodQueue(), this, &CR14DialoguePOICS::RenameReport, component, scenename, text); }
    void DeferredAddReport(::NRadEngine::SCompactPoolHandle a0, ::NRadEngine::CSymbol64 a1, const char *a2) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor3<void, CR14DialoguePOICS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *>::QueueMethod(__MethodQueue(), this, &CR14DialoguePOICS::AddReport, a0, a1, a2);
    }
    void EmitActivated(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Activated"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitDeactivated(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Deactivated"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnVisible(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnVisible"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnInvisible(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnInvisible"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOICS) == 288, "sizeof NRadEngine::NRadGame::CR14DialoguePOICS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOICS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14DialoguePOICS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DialoguePOICS, components) == 176, "offsetof NRadEngine::NRadGame::CR14DialoguePOICS::components");
struct NRadEngine::NRadGame::CR14DialoguePOICS::MT : public ::NRadEngine::NRadGame::CR14DialoguePOICS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOICS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14DialoguePOICS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14DialogueReport::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(text);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
inline CR14DialoguePOICS *CR14DialoguePOICS::UnsafeGetST() { return this; }
inline const CR14DialoguePOICS *CR14DialoguePOICS::UnsafeGetST() const { return this; }
} }

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14DialoguePOICD::SProperties::RequireLOS() const { return flags.True(8); }
inline unsigned int SR14DialoguePOICD::SProperties::VisibleLOS() const { return flags.True(0x10); }
inline unsigned int SR14DialoguePOICD::SProperties::MaskVisible() const { return flags.True(0x20); }
inline unsigned int CR14DialoguePOICS::GlobalGetST(CTable<CR14DialoguePOICS *> &systems) { return GlobalGetSTInternal<CR14DialoguePOICS>(systems); }
inline void CR14DialoguePOICS::SetVisible(SCompactPoolHandle component, unsigned int visible) {
    SR14DialoguePOICI &ci = components.Get(component);
    unsigned int wasvisible = ci.Visible();
    ci.SetVisible(visible);
    if (!wasvisible && visible) {
        EmitOnVisible(component);
    } else if (wasvisible && !visible) {
        EmitOnInvisible(component);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14DialoguePOICD::SProperties::MaskNear() const { return flags.True(0x40); }
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::ComponentType() { return RAD_SYM("R14DialoguePOI"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14DialoguePOICD::SProperties::ComponentType(); }
inline unsigned int NRadEngine::NRadGame::SR14DialoguePOICI::Near() const { return flags.True(2); }
inline void NRadEngine::NRadGame::SR14DialoguePOICI::SetNear(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14DialoguePOICI::SetVisible(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::NRadGame::SR14DialoguePOICI::Visible() const { return flags.True(1); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
