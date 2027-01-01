#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CUICanvasInstance; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SCanvasUICI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { enum EUICoordinateSpace : int; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
struct SCanvasUICD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SCanvasUICD) == 1, "sizeof NRadEngine::SCanvasUICD");
struct NRadEngine::SCanvasUICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName uiasset;
    float scalemin;
    float scalemax;
    float pixels;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 transform;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CAssetName texture;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(uiasset);
        RAD_INSPECT(scalemin);
        RAD_INSPECT(scalemax);
        RAD_INSPECT(pixels);
        RAD_INSPECT(pad_);
        RAD_INSPECT(transform);
        RAD_INSPECT(model);
        RAD_INSPECT(texture);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SCanvasUICD::SProperties) == 80, "sizeof NRadEngine::SCanvasUICD::SProperties");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, uiasset) == 32, "offsetof NRadEngine::SCanvasUICD::SProperties::uiasset");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, scalemin) == 40, "offsetof NRadEngine::SCanvasUICD::SProperties::scalemin");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, scalemax) == 44, "offsetof NRadEngine::SCanvasUICD::SProperties::scalemax");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, pixels) == 48, "offsetof NRadEngine::SCanvasUICD::SProperties::pixels");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, pad_) == 52, "offsetof NRadEngine::SCanvasUICD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, transform) == 56, "offsetof NRadEngine::SCanvasUICD::SProperties::transform");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, model) == 64, "offsetof NRadEngine::SCanvasUICD::SProperties::model");
static_assert(offsetof(::NRadEngine::SCanvasUICD::SProperties, texture) == 72, "offsetof NRadEngine::SCanvasUICD::SProperties::texture");
namespace NRadEngine {
struct SCanvasUICI {
    struct SPointerData;
    const ::NRadEngine::SCanvasUICD::SProperties * data;
    float scalemin;
    float scalemax;
    float pixels;
    float scale;
    struct SPointerData {
    public:
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::C3Vector pointer;
        ::NRadEngine::C3Vector projpointer;
        ::NRadEngine::C3Vector prevprojpointer;
        ::NRadEngine::C2Vector deltacanvas;
        unsigned __int64 closestprimidx = 0xffffffffffffffff;
        unsigned __int64 prevclosestprimidx = 0xffffffffffffffff;
        ::NRadEngine::CUICanvasInstance *closestcanvas = nullptr;
        ::NRadEngine::CUICanvasInstance *prevclosestcanvas = nullptr;
    };
    ::NRadEngine::SCanvasUICI::SPointerData pointer;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CUICanvasInstance * canvas;
    unsigned int isinteractive;
    unsigned int textureoverride;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SCanvasUICI) == 152, "sizeof NRadEngine::SCanvasUICI");
static_assert(offsetof(::NRadEngine::SCanvasUICI, data) == 0, "offsetof NRadEngine::SCanvasUICI::data");
static_assert(offsetof(::NRadEngine::SCanvasUICI, scalemin) == 8, "offsetof NRadEngine::SCanvasUICI::scalemin");
static_assert(offsetof(::NRadEngine::SCanvasUICI, scalemax) == 12, "offsetof NRadEngine::SCanvasUICI::scalemax");
static_assert(offsetof(::NRadEngine::SCanvasUICI, pixels) == 16, "offsetof NRadEngine::SCanvasUICI::pixels");
static_assert(offsetof(::NRadEngine::SCanvasUICI, scale) == 20, "offsetof NRadEngine::SCanvasUICI::scale");
static_assert(offsetof(::NRadEngine::SCanvasUICI, pointer) == 24, "offsetof NRadEngine::SCanvasUICI::pointer");
static_assert(offsetof(::NRadEngine::SCanvasUICI, htransform) == 104, "offsetof NRadEngine::SCanvasUICI::htransform");
static_assert(offsetof(::NRadEngine::SCanvasUICI, hmodel) == 120, "offsetof NRadEngine::SCanvasUICI::hmodel");
static_assert(offsetof(::NRadEngine::SCanvasUICI, canvas) == 136, "offsetof NRadEngine::SCanvasUICI::canvas");
static_assert(offsetof(::NRadEngine::SCanvasUICI, isinteractive) == 144, "offsetof NRadEngine::SCanvasUICI::isinteractive");
static_assert(offsetof(::NRadEngine::SCanvasUICI, textureoverride) == 148, "offsetof NRadEngine::SCanvasUICI::textureoverride");
static_assert(sizeof(::NRadEngine::SCanvasUICI::SPointerData) == 80, "sizeof NRadEngine::SCanvasUICI::SPointerData");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, flags) == 0, "offsetof NRadEngine::SCanvasUICI::SPointerData::flags");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, pointer) == 4, "offsetof NRadEngine::SCanvasUICI::SPointerData::pointer");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, projpointer) == 16, "offsetof NRadEngine::SCanvasUICI::SPointerData::projpointer");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, prevprojpointer) == 28, "offsetof NRadEngine::SCanvasUICI::SPointerData::prevprojpointer");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, deltacanvas) == 40, "offsetof NRadEngine::SCanvasUICI::SPointerData::deltacanvas");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, closestprimidx) == 48, "offsetof NRadEngine::SCanvasUICI::SPointerData::closestprimidx");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, prevclosestprimidx) == 56, "offsetof NRadEngine::SCanvasUICI::SPointerData::prevclosestprimidx");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, closestcanvas) == 64, "offsetof NRadEngine::SCanvasUICI::SPointerData::closestcanvas");
static_assert(offsetof(::NRadEngine::SCanvasUICI::SPointerData, prevclosestcanvas) == 72, "offsetof NRadEngine::SCanvasUICI::SPointerData::prevclosestcanvas");
namespace NRadEngine {
class CCanvasUICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SCanvasUICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SCanvasUICI,::NRadEngine::SComponentID> components;
protected:
    int InitCanvasUICI(::NRadEngine::SCanvasUICI &, const ::NRadEngine::SCanvasUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void OverrideTexture(::NRadEngine::SCanvasUICI &);
    void ClearOverrideTexture(::NRadEngine::SCanvasUICI &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SCanvasUICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CCanvasUICS::Category_() && a1 == ::NRadEngine::CCanvasUICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CCanvasUICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CCanvasUICS::MT *> &);
    ::NRadEngine::CCanvasUICS * GetST();
    const ::NRadEngine::CCanvasUICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CCanvasUICS *> &);
    ::NRadEngine::CCanvasUICS * UnsafeGetST();
    const ::NRadEngine::CCanvasUICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SCanvasUICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SCanvasUICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SCanvasUICD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SCanvasUICD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SCanvasUICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCanvasUICD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCanvasUICD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SCanvasUICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCanvasUICD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCanvasUICD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SCanvasUICD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SCanvasUICI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SCanvasUICD>(*(CTableXT<SCanvasUICD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SCanvasUICD>(*(CTableXT<SCanvasUICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SCanvasUICD::SProperties> *a0) { datatable = a0; }
    CCanvasUICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CCanvasUICS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void Update();
    void SetText(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    void AppendText(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    void SetAlpha(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    void SetColor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C3Vector);
    void ShowUIElement(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void SetOverrideTexture(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const ::NRadEngine::CGTexture *);
    void SetAllAsChanged();
    void SetElementPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C2Vector, ::NRadEngine::EUICoordinateSpace);
    void SetElementSize(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C2Vector, ::NRadEngine::EUICoordinateSpace);
    void SetElementPivot(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C2Vector, ::NRadEngine::EUICoordinateSpace);
    void SetElementAnchor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector, ::NRadEngine::EUICoordinateSpace);
    void SetPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetCanvasScale(::NRadEngine::SCompactPoolHandle, float, float);
    void SetCanvasPixelSize(::NRadEngine::SCompactPoolHandle, float);
    void SetPointerPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    void EnablePointer(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetSpriteUV(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned short NumEnabledComponents() const;
    ::NRadEngine::SCompactPoolHandle HandleFromIndex(unsigned short) const;
    ::NRadEngine::CTransfQ Transform(::NRadEngine::SCompactPoolHandle) const;
    float Scale(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 ResolutionWidth(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 ResolutionHeight(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C2Vector CanvasWorldSize(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 CanvasName(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector Position(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PointerInRangeOfCanvas(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PointerInRangeOfElement(::NRadEngine::SCompactPoolHandle) const;
    unsigned int OnPressed(::NRadEngine::SCompactPoolHandle) const;
    unsigned int OnReleased(::NRadEngine::SCompactPoolHandle) const;
    unsigned int OnStartHovering(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Hovering(::NRadEngine::SCompactPoolHandle) const;
    unsigned int OnExitHover(::NRadEngine::SCompactPoolHandle) const;
    float PointerDistance(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C2Vector PointerDelta(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C2Vector PointerSpeed(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector PointerPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector PointerProjectedPositionWorld(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C2Vector PointerProjectedPositionCanvas(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 ClosestElementNameSymbol(::NRadEngine::SCompactPoolHandle) const;
    const char * ClosestElementNameString(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector ElementPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementSize(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementPreferredSize(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementPivot(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C4Vector ElementAnchor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    unsigned int IsInteractive(::NRadEngine::SCompactPoolHandle) const;
    void EmitOnStartHovering(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnStartHovering"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnExitHovering(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnExitHovering"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnPressed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnPressed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnReleased(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnReleased"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}
static_assert(sizeof(::NRadEngine::CCanvasUICS) == 288, "sizeof NRadEngine::CCanvasUICS");
static_assert(offsetof(::NRadEngine::CCanvasUICS, datatable) == 168, "offsetof NRadEngine::CCanvasUICS::datatable");
static_assert(offsetof(::NRadEngine::CCanvasUICS, components) == 176, "offsetof NRadEngine::CCanvasUICS::components");
struct NRadEngine::CCanvasUICS::MT : public ::NRadEngine::CCanvasUICS {
public:
};
static_assert(sizeof(::NRadEngine::CCanvasUICS::MT) == 288, "sizeof NRadEngine::CCanvasUICS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SCanvasUICD::SProperties::SProperties() {
    uiasset = kEmptySymbol;
    scalemin = 1.0f;
    scalemax = 1.0f;
    pixels = 150.0f;
    transform = kEmptySymbol;
    model = kEmptySymbol;
    texture = kEmptySymbol;
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SCanvasUICD::SProperties::ComponentType() { return RAD_SYM("CanvasUI"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SCanvasUICD::SProperties::DefaultName() { return ::NRadEngine::SCanvasUICD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
