#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/data/sggpupsysdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SParticleForceCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SGGPUPSysForce; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CParticleForceCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SParticleForceCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SParticleForceCD) == 1, "sizeof NRadEngine::SParticleForceCD");
struct NRadEngine::SParticleForceCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int forcetype;
    float height;
    float radius;
    float killradius;
    float magnitude;
    unsigned int filterid;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(forcetype);
        RAD_INSPECT(height);
        RAD_INSPECT(radius);
        RAD_INSPECT(killradius);
        RAD_INSPECT(magnitude);
        RAD_INSPECT(filterid);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SParticleForceCD::SProperties) == 56, "sizeof NRadEngine::SParticleForceCD::SProperties");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, forcetype) == 32, "offsetof NRadEngine::SParticleForceCD::SProperties::forcetype");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, height) == 36, "offsetof NRadEngine::SParticleForceCD::SProperties::height");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, radius) == 40, "offsetof NRadEngine::SParticleForceCD::SProperties::radius");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, killradius) == 44, "offsetof NRadEngine::SParticleForceCD::SProperties::killradius");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, magnitude) == 48, "offsetof NRadEngine::SParticleForceCD::SProperties::magnitude");
static_assert(offsetof(::NRadEngine::SParticleForceCD::SProperties, filterid) == 52, "offsetof NRadEngine::SParticleForceCD::SProperties::filterid");
namespace NRadEngine {
struct SParticleForceCI {
public:
    unsigned int dataidx;
    unsigned int forceidx;
    ::NRadEngine::SCompactPoolHandle htransf;
    float height;
    float radius;
    float killradius;
    float magnitude;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SParticleForceCI) == 28, "sizeof NRadEngine::SParticleForceCI");
static_assert(offsetof(::NRadEngine::SParticleForceCI, dataidx) == 0, "offsetof NRadEngine::SParticleForceCI::dataidx");
static_assert(offsetof(::NRadEngine::SParticleForceCI, forceidx) == 4, "offsetof NRadEngine::SParticleForceCI::forceidx");
static_assert(offsetof(::NRadEngine::SParticleForceCI, htransf) == 8, "offsetof NRadEngine::SParticleForceCI::htransf");
static_assert(offsetof(::NRadEngine::SParticleForceCI, height) == 12, "offsetof NRadEngine::SParticleForceCI::height");
static_assert(offsetof(::NRadEngine::SParticleForceCI, radius) == 16, "offsetof NRadEngine::SParticleForceCI::radius");
static_assert(offsetof(::NRadEngine::SParticleForceCI, killradius) == 20, "offsetof NRadEngine::SParticleForceCI::killradius");
static_assert(offsetof(::NRadEngine::SParticleForceCI, magnitude) == 24, "offsetof NRadEngine::SParticleForceCI::magnitude");
namespace NRadEngine {
class CParticleForceCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SParticleForceCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SParticleForceCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGGPUPSysForce> forces;
protected:
    int InitParticleForceCI(::NRadEngine::SParticleForceCI &, const ::NRadEngine::SParticleForceCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SParticleForceCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleForceCS::Category_() && a1 == ::NRadEngine::CParticleForceCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CParticleForceCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CParticleForceCS::MT *> &);
    ::NRadEngine::CParticleForceCS * GetST();
    const ::NRadEngine::CParticleForceCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CParticleForceCS *> &);
    ::NRadEngine::CParticleForceCS * UnsafeGetST();
    const ::NRadEngine::CParticleForceCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SParticleForceCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SParticleForceCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SParticleForceCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SParticleForceCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SParticleForceCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SParticleForceCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SParticleForceCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SParticleForceCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SParticleForceCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SParticleForceCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SParticleForceCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SParticleForceCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SParticleForceCD>(*(CTableXT<SParticleForceCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SParticleForceCD>(*(CTableXT<SParticleForceCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SParticleForceCD::SProperties> *a0) { datatable = a0; }
    CParticleForceCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CParticleForceCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void SetForceType(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SGGPUPSysForce::EForceType);
    void SetHeight(::NRadEngine::SCompactPoolHandle, float);
    void SetRadius(::NRadEngine::SCompactPoolHandle, float);
    void SetKillRadius(::NRadEngine::SCompactPoolHandle, float);
    void SetMagnitude(::NRadEngine::SCompactPoolHandle, float);
    void SetFilterID(::NRadEngine::SCompactPoolHandle, unsigned int);
    ::NRadEngine::SGGPUPSysForce::EForceType ForceType(::NRadEngine::SCompactPoolHandle) const;
    float Height(::NRadEngine::SCompactPoolHandle) const;
    float Radius(::NRadEngine::SCompactPoolHandle) const;
    float KillRadius(::NRadEngine::SCompactPoolHandle) const;
    float Magnitude(::NRadEngine::SCompactPoolHandle) const;
    unsigned int FilterID(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetForceType(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SGGPUPSysForce::EForceType);
    void DeferredSetHeight(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CParticleForceCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleForceCS::SetHeight, h, v);
    }
    void DeferredSetRadius(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CParticleForceCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleForceCS::SetRadius, h, v);
    }
    void DeferredSetKillRadius(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CParticleForceCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleForceCS::SetKillRadius, h, v);
    }
    void DeferredSetMagnitude(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CParticleForceCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleForceCS::SetMagnitude, h, v);
    }
    void DeferredSetFilterID(::NRadEngine::SCompactPoolHandle, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CParticleForceCS) == 320, "sizeof NRadEngine::CParticleForceCS");
static_assert(offsetof(::NRadEngine::CParticleForceCS, datatable) == 168, "offsetof NRadEngine::CParticleForceCS::datatable");
static_assert(offsetof(::NRadEngine::CParticleForceCS, components) == 176, "offsetof NRadEngine::CParticleForceCS::components");
static_assert(offsetof(::NRadEngine::CParticleForceCS, forces) == 288, "offsetof NRadEngine::CParticleForceCS::forces");
struct NRadEngine::CParticleForceCS::MT : public ::NRadEngine::CParticleForceCS {
public:
};
static_assert(sizeof(::NRadEngine::CParticleForceCS::MT) == 320, "sizeof NRadEngine::CParticleForceCS::MT");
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
inline SParticleForceCD::SProperties::SProperties() {}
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
inline void CParticleForceCS::SetHeight(SCompactPoolHandle h, float v) { components.Get(h).height = v; }
inline void CParticleForceCS::SetRadius(SCompactPoolHandle h, float v) { components.Get(h).radius = v; }
inline void CParticleForceCS::SetKillRadius(SCompactPoolHandle h, float v) { components.Get(h).killradius = v; }
inline void CParticleForceCS::SetMagnitude(SCompactPoolHandle h, float v) { components.Get(h).magnitude = v; }
inline float CParticleForceCS::Height(SCompactPoolHandle component) const { return components.Get(component).height; }
inline float CParticleForceCS::Radius(SCompactPoolHandle component) const { return components.Get(component).radius; }
inline float CParticleForceCS::KillRadius(SCompactPoolHandle component) const { return components.Get(component).killradius; }
inline float CParticleForceCS::Magnitude(SCompactPoolHandle component) const { return components.Get(component).magnitude; }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SParticleForceCD::SProperties::ComponentType() { return RAD_SYM("ParticleForce"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SParticleForceCD::SProperties::DefaultName() { return ::NRadEngine::SParticleForceCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
