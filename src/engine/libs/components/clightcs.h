#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLight; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SLightCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CLightCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SLightCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SLightCD) == 1, "sizeof NRadEngine::SLightCD");
struct NRadEngine::SLightCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::C3Vector color;
    float intensity;
    float attenuation;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(offset);
        RAD_INSPECT(color);
        RAD_INSPECT(intensity);
        RAD_INSPECT(attenuation);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SLightCD::SProperties) == 64, "sizeof NRadEngine::SLightCD::SProperties");
static_assert(offsetof(::NRadEngine::SLightCD::SProperties, offset) == 32, "offsetof NRadEngine::SLightCD::SProperties::offset");
static_assert(offsetof(::NRadEngine::SLightCD::SProperties, color) == 44, "offsetof NRadEngine::SLightCD::SProperties::color");
static_assert(offsetof(::NRadEngine::SLightCD::SProperties, intensity) == 56, "offsetof NRadEngine::SLightCD::SProperties::intensity");
static_assert(offsetof(::NRadEngine::SLightCD::SProperties, attenuation) == 60, "offsetof NRadEngine::SLightCD::SProperties::attenuation");
namespace NRadEngine {
struct SLightCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLight * light;
    ::NRadEngine::C3Vector color;
    float intensity;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SLightCI) == 32, "sizeof NRadEngine::SLightCI");
static_assert(offsetof(::NRadEngine::SLightCI, dataidx) == 0, "offsetof NRadEngine::SLightCI::dataidx");
static_assert(offsetof(::NRadEngine::SLightCI, light) == 8, "offsetof NRadEngine::SLightCI::light");
static_assert(offsetof(::NRadEngine::SLightCI, color) == 16, "offsetof NRadEngine::SLightCI::color");
static_assert(offsetof(::NRadEngine::SLightCI, intensity) == 28, "offsetof NRadEngine::SLightCI::intensity");
namespace NRadEngine {
class CLightCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SLightCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SLightCI,::NRadEngine::SComponentID> components;
protected:
    int InitLightCI(::NRadEngine::SLightCI &, const ::NRadEngine::SLightCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SLightCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CLightCS::Category_() && a1 == ::NRadEngine::CLightCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CLightCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CLightCS::MT *> &);
    ::NRadEngine::CLightCS * GetST();
    const ::NRadEngine::CLightCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CLightCS *> &);
    ::NRadEngine::CLightCS * UnsafeGetST();
    const ::NRadEngine::CLightCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SLightCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SLightCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SLightCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SLightCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SLightCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SLightCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SLightCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SLightCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SLightCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SLightCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SLightCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SLightCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SLightCD>(*(CTableXT<SLightCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SLightCD>(*(CTableXT<SLightCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SLightCD::SProperties> *a0) { datatable = a0; }
    CLightCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CLightCS();
    virtual int Initialize();
    virtual int Shutdown();
    void SetEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetColor(::NRadEngine::SCompactPoolHandle, float, float, float);
    void SetIntensity(::NRadEngine::SCompactPoolHandle, float);
    void SetAttenuation(::NRadEngine::SCompactPoolHandle, float);
    void SetOffset(::NRadEngine::SCompactPoolHandle, float, float, float);
    float Intensity(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetEnabled(SCompactPoolHandle component, unsigned int enabled) {
        CDeferredMethodQueue::SFunctor2<void,CLightCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CLightCS::SetEnabled, component, enabled);
    }
    void DeferredSetColor(SCompactPoolHandle component, float r, float g, float b) {
        CDeferredMethodQueue::SFunctor4<void,CLightCS,SCompactPoolHandle,float,float,float>::QueueMethod(__MethodQueue(), this, &CLightCS::SetColor, component, r, g, b);
    }
    void DeferredSetIntensity(SCompactPoolHandle component, float intensity) {
        CDeferredMethodQueue::SFunctor2<void,CLightCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CLightCS::SetIntensity, component, intensity);
    }
    void DeferredSetAttenuation(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CLightCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CLightCS::SetAttenuation, h, v);
    }
    void DeferredSetOffset(SCompactPoolHandle component, float x, float y, float z) {
        CDeferredMethodQueue::SFunctor4<void,CLightCS,SCompactPoolHandle,float,float,float>::QueueMethod(__MethodQueue(), this, &CLightCS::SetOffset, component, x, y, z);
    }
};
}
static_assert(sizeof(::NRadEngine::CLightCS) == 288, "sizeof NRadEngine::CLightCS");
static_assert(offsetof(::NRadEngine::CLightCS, datatable) == 168, "offsetof NRadEngine::CLightCS::datatable");
static_assert(offsetof(::NRadEngine::CLightCS, components) == 176, "offsetof NRadEngine::CLightCS::components");
struct NRadEngine::CLightCS::MT : public ::NRadEngine::CLightCS {
public:
};
static_assert(sizeof(::NRadEngine::CLightCS::MT) == 288, "sizeof NRadEngine::CLightCS::MT");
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
inline SLightCD::SProperties::SProperties() : offset(::NRadEngine::C3Vector(0.0f, 0.0f, 0.0f)), color(::NRadEngine::C3Vector(0.0f, 1.0f, 0.0f)), intensity(1.0f), attenuation(1.0f) {}
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SLightCD::SProperties::ComponentType() { return RAD_SYM("ncaLight"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SLightCD::SProperties::DefaultName() { return ::NRadEngine::SLightCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
