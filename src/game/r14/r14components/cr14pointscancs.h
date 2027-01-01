#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/resource/cassetname.h"
#include "game/r14/r14data/sr14pointscandata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14PointScanCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14PointScanCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14PointScanCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PointScanCD) == 1, "sizeof NRadEngine::NRadGame::SR14PointScanCD");
struct NRadEngine::NRadGame::SR14PointScanCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName resourcename;
    ::NRadEngine::NRadGame::SR14PointScanData pointscandata;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PointScanCD::SProperties) == 1152, "sizeof NRadEngine::NRadGame::SR14PointScanCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanCD::SProperties, resourcename) == 32, "offsetof NRadEngine::NRadGame::SR14PointScanCD::SProperties::resourcename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanCD::SProperties, pointscandata) == 40, "offsetof NRadEngine::NRadGame::SR14PointScanCD::SProperties::pointscandata");
namespace NRadEngine { namespace NRadGame {
struct SR14PointScanCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PointScanCI) == 8, "sizeof NRadEngine::NRadGame::SR14PointScanCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PointScanCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14PointScanCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PointScanCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PointScanCI,::NRadEngine::SComponentID> components;
protected:
    int InitScanCI(::NRadEngine::NRadGame::SR14PointScanCI &, const ::NRadEngine::NRadGame::SR14PointScanCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PointScanCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PointScanCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PointScanCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14PointScanCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PointScanCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PointScanCS * GetST();
    const ::NRadEngine::NRadGame::CR14PointScanCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PointScanCS *> &);
    ::NRadEngine::NRadGame::CR14PointScanCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PointScanCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14PointScanCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PointScanCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PointScanCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14PointScanCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PointScanCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PointScanCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PointScanCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PointScanCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PointScanCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PointScanCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PointScanCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14PointScanCD>(*(CTableXT<SR14PointScanCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14PointScanCD>(*(CTableXT<SR14PointScanCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PointScanCD::SProperties> *a0) { datatable = a0; }
    CR14PointScanCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PointScanCS();
    virtual int Initialize();
    virtual int Shutdown();
    const char * Title(::NRadEngine::SCompactPoolHandle) const;
    const char * Description(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 ThumbnailModel(::NRadEngine::SCompactPoolHandle) const;
    void ThumbnailAnim(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &) const;
    ::NRadEngine::CSymbol64 ResourceName(::NRadEngine::SCompactPoolHandle) const;
    void EmitPointScanCompleted(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_PointScanCompleted"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanCS) == 288, "sizeof NRadEngine::NRadGame::CR14PointScanCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PointScanCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14PointScanCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PointScanCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14PointScanCS::components");
struct NRadEngine::NRadGame::CR14PointScanCS::MT : public ::NRadEngine::NRadGame::CR14PointScanCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14PointScanCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14PointScanCS::CR14PointScanCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PointScanCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(resourcename);
    RAD_INSPECT(pointscandata);
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline const char *CR14PointScanCS::Title(SCompactPoolHandle h) const { return (*datatable)[components.Get(h).dataidx].pointscandata.label.Ascii(); }
inline const char *CR14PointScanCS::Description(SCompactPoolHandle h) const { return (*datatable)[components.Get(h).dataidx].pointscandata.description.Ascii(); }
inline CSymbol64 CR14PointScanCS::ThumbnailModel(SCompactPoolHandle h) const { return (*datatable)[components.Get(h).dataidx].pointscandata.thumbnailmodel; }
inline void CR14PointScanCS::ThumbnailAnim(SCompactPoolHandle h, CSymbol64 &animset, CSymbol64 &anim) const
{
    const SR14PointScanData &psdata = (*datatable)[components.Get(h).dataidx].pointscandata;
    animset = psdata.thumbnailanimset;
    anim = psdata.thumbnailanim;
}
inline CSymbol64 CR14PointScanCS::ResourceName(SCompactPoolHandle h) const
{
    const SR14PointScanCI &ci = components.Get(h);
    return (*datatable)[ci.dataidx].resourcename;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14PointScanCD::SProperties::SProperties() : resourcename(kEmptySymbol) {}
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PointScanCD::SProperties::ComponentType() { return RAD_SYM("R14PointScanComponent"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14PointScanCS::~CR14PointScanCS() {}
}}
