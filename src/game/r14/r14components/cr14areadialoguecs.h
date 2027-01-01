#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14AreaDialogueCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14AreaDialogueCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14AreaDialogueCD {
public:
    struct SProperties;
    struct SR14DialogueReport;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AreaDialogueCD) == 1, "sizeof NRadEngine::NRadGame::SR14AreaDialogueCD");
struct NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFixedStringT<128> text;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport) == 136, "sizeof NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport, name) == 0, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport, text) == 8, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport::text");
struct NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::COBB> boxes;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14AreaDialogueCD::SR14DialogueReport> reports;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties) == 200, "sizeof NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties, boxes) == 32, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties::boxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties, spheres) == 88, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties::spheres");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties, reports) == 144, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties::reports");
namespace NRadEngine { namespace NRadGame {
struct SR14AreaDialogueCI {
public:
    ::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties * data;
    ::NRadEngine::SCompactPoolHandle thandle;
    ::NRadEngine::SCompactPoolHandle pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AreaDialogueCI) == 16, "sizeof NRadEngine::NRadGame::SR14AreaDialogueCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCI, data) == 0, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCI::data");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCI, thandle) == 8, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCI::thandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AreaDialogueCI, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14AreaDialogueCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14AreaDialogueCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14AreaDialogueCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimpleTable<::NRadEngine::SCompactPoolHandle> active;
    ::NRadEngine::CTransformCS::MT * tcs;
protected:
    int InitAreaDialogueCI(::NRadEngine::NRadGame::SR14AreaDialogueCI &, const ::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AreaDialogueCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14AreaDialogueCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14AreaDialogueCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14AreaDialogueCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AreaDialogueCS::MT *> &);
    ::NRadEngine::NRadGame::CR14AreaDialogueCS * GetST();
    const ::NRadEngine::NRadGame::CR14AreaDialogueCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AreaDialogueCS *> &);
    ::NRadEngine::NRadGame::CR14AreaDialogueCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14AreaDialogueCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14AreaDialogueCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AreaDialogueCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AreaDialogueCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AreaDialogueCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14AreaDialogueCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14AreaDialogueCD>(*(CTableXT<SR14AreaDialogueCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14AreaDialogueCD>(*(CTableXT<SR14AreaDialogueCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties> * p) { datatable = p; }
    CR14AreaDialogueCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14AreaDialogueCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCompactPoolHandle> & ActiveAreas() const;
    const ::NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties * AreaDialogue(const ::NRadEngine::SCompactPoolHandle &) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AreaDialogueCS) == 328, "sizeof NRadEngine::NRadGame::CR14AreaDialogueCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AreaDialogueCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14AreaDialogueCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AreaDialogueCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14AreaDialogueCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AreaDialogueCS, active) == 288, "offsetof NRadEngine::NRadGame::CR14AreaDialogueCS::active");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AreaDialogueCS, tcs) == 320, "offsetof NRadEngine::NRadGame::CR14AreaDialogueCS::tcs");
struct NRadEngine::NRadGame::CR14AreaDialogueCS::MT : public ::NRadEngine::NRadGame::CR14AreaDialogueCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14AreaDialogueCS::MT) == 328, "sizeof NRadEngine::NRadGame::CR14AreaDialogueCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14AreaDialogueCD::SR14DialogueReport::Inspect(I &inspector) {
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
template <class I> int SR14AreaDialogueCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(boxes, "boxes");
    RAD_INSPECT_TABLE(spheres, "spheres");
    RAD_INSPECT_TABLE(reports, "reports");
    return 0;
}
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14AreaDialogueCD::SProperties::ComponentType() { return RAD_SYM("R14AreaDialogue"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
