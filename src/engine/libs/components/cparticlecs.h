#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SParticleCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CParticleCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
struct SParticleCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SParticleCD) == 1, "sizeof NRadEngine::SParticleCD");
struct NRadEngine::SParticleCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName assetname;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 attachment;
    unsigned int isrefpoint;
    unsigned int ignoreattachrot;
    float emissionratescale;
    float particlelifescale;
    float colorscaler;
    float colorscaleg;
    float colorscaleb;
    float alphascale;
    float emissionvolscalex;
    float emissionvolscaley;
    float emissionvolscalez;
    float particlescalex;
    float particlescaley;
    float particlescalez;
    float forcescalex;
    float forcescaley;
    float forcescalez;
    float localforcescale;
    float offsetx;
    float offsety;
    float offsetz;
    float rotx;
    float roty;
    float rotz;
    float scalex;
    float scaley;
    float scalez;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(assetname);
        RAD_INSPECT(model);
        RAD_INSPECT(attachment);
        RAD_INSPECT(isrefpoint);
        RAD_INSPECT(ignoreattachrot);
        RAD_INSPECT(emissionratescale);
        RAD_INSPECT(particlelifescale);
        RAD_INSPECT(colorscaler);
        RAD_INSPECT(colorscaleg);
        RAD_INSPECT(colorscaleb);
        RAD_INSPECT(alphascale);
        RAD_INSPECT(emissionvolscalex);
        RAD_INSPECT(emissionvolscaley);
        RAD_INSPECT(emissionvolscalez);
        RAD_INSPECT(particlescalex);
        RAD_INSPECT(particlescaley);
        RAD_INSPECT(particlescalez);
        RAD_INSPECT(forcescalex);
        RAD_INSPECT(forcescaley);
        RAD_INSPECT(forcescalez);
        RAD_INSPECT(localforcescale);
        RAD_INSPECT(offsetx);
        RAD_INSPECT(offsety);
        RAD_INSPECT(offsetz);
        RAD_INSPECT(rotx);
        RAD_INSPECT(roty);
        RAD_INSPECT(rotz);
        RAD_INSPECT(scalex);
        RAD_INSPECT(scaley);
        RAD_INSPECT(scalez);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SParticleCD::SProperties) == 168, "sizeof NRadEngine::SParticleCD::SProperties");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, assetname) == 32, "offsetof NRadEngine::SParticleCD::SProperties::assetname");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, model) == 40, "offsetof NRadEngine::SParticleCD::SProperties::model");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, attachment) == 48, "offsetof NRadEngine::SParticleCD::SProperties::attachment");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, isrefpoint) == 56, "offsetof NRadEngine::SParticleCD::SProperties::isrefpoint");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, ignoreattachrot) == 60, "offsetof NRadEngine::SParticleCD::SProperties::ignoreattachrot");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, emissionratescale) == 64, "offsetof NRadEngine::SParticleCD::SProperties::emissionratescale");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, particlelifescale) == 68, "offsetof NRadEngine::SParticleCD::SProperties::particlelifescale");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, colorscaler) == 72, "offsetof NRadEngine::SParticleCD::SProperties::colorscaler");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, colorscaleg) == 76, "offsetof NRadEngine::SParticleCD::SProperties::colorscaleg");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, colorscaleb) == 80, "offsetof NRadEngine::SParticleCD::SProperties::colorscaleb");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, alphascale) == 84, "offsetof NRadEngine::SParticleCD::SProperties::alphascale");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, emissionvolscalex) == 88, "offsetof NRadEngine::SParticleCD::SProperties::emissionvolscalex");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, emissionvolscaley) == 92, "offsetof NRadEngine::SParticleCD::SProperties::emissionvolscaley");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, emissionvolscalez) == 96, "offsetof NRadEngine::SParticleCD::SProperties::emissionvolscalez");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, particlescalex) == 100, "offsetof NRadEngine::SParticleCD::SProperties::particlescalex");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, particlescaley) == 104, "offsetof NRadEngine::SParticleCD::SProperties::particlescaley");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, particlescalez) == 108, "offsetof NRadEngine::SParticleCD::SProperties::particlescalez");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, forcescalex) == 112, "offsetof NRadEngine::SParticleCD::SProperties::forcescalex");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, forcescaley) == 116, "offsetof NRadEngine::SParticleCD::SProperties::forcescaley");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, forcescalez) == 120, "offsetof NRadEngine::SParticleCD::SProperties::forcescalez");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, localforcescale) == 124, "offsetof NRadEngine::SParticleCD::SProperties::localforcescale");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, offsetx) == 128, "offsetof NRadEngine::SParticleCD::SProperties::offsetx");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, offsety) == 132, "offsetof NRadEngine::SParticleCD::SProperties::offsety");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, offsetz) == 136, "offsetof NRadEngine::SParticleCD::SProperties::offsetz");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, rotx) == 140, "offsetof NRadEngine::SParticleCD::SProperties::rotx");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, roty) == 144, "offsetof NRadEngine::SParticleCD::SProperties::roty");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, rotz) == 148, "offsetof NRadEngine::SParticleCD::SProperties::rotz");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, scalex) == 152, "offsetof NRadEngine::SParticleCD::SProperties::scalex");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, scaley) == 156, "offsetof NRadEngine::SParticleCD::SProperties::scaley");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, scalez) == 160, "offsetof NRadEngine::SParticleCD::SProperties::scalez");
static_assert(offsetof(::NRadEngine::SParticleCD::SProperties, pad_) == 164, "offsetof NRadEngine::SParticleCD::SProperties::pad_");
namespace NRadEngine {
struct SParticleCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CParticleEffectNodeHandle effect;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SParticleCI) == 24, "sizeof NRadEngine::SParticleCI");
static_assert(offsetof(::NRadEngine::SParticleCI, dataidx) == 0, "offsetof NRadEngine::SParticleCI::dataidx");
static_assert(offsetof(::NRadEngine::SParticleCI, effect) == 8, "offsetof NRadEngine::SParticleCI::effect");
namespace NRadEngine {
class CParticleCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SParticleCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SParticleCI,::NRadEngine::SComponentID> components;
protected:
    int InitParticleCI(::NRadEngine::SParticleCI &, const ::NRadEngine::SParticleCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SParticleCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleCS::Category_() && a1 == ::NRadEngine::CParticleCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CParticleCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CParticleCS::MT *> &);
    ::NRadEngine::CParticleCS * GetST();
    const ::NRadEngine::CParticleCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CParticleCS *> &);
    ::NRadEngine::CParticleCS * UnsafeGetST();
    const ::NRadEngine::CParticleCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SParticleCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SParticleCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SParticleCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SParticleCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SParticleCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SParticleCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SParticleCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SParticleCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SParticleCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SParticleCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SParticleCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SParticleCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SParticleCD>(*(CTableXT<SParticleCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SParticleCD>(*(CTableXT<SParticleCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SParticleCD::SProperties> *a0) { datatable = a0; }
    CParticleCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CParticleCS();
    virtual int Initialize();
    virtual int Shutdown();
    void SetEmissionRateScale(::NRadEngine::SCompactPoolHandle, float);
    void SetParticleLifeScale(::NRadEngine::SCompactPoolHandle, float);
    void SetColorScale(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C4Vector);
    void SetAlphaScale(::NRadEngine::SCompactPoolHandle, float);
    void SetEmitterScale(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetParticleScale(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetForceScale(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalForceScale(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetEmissionRateScale(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetEmissionRateScale, handle, value);
    }
    void DeferredSetParticleLifeScale(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetParticleLifeScale, handle, value);
    }
    void DeferredSetColorScale(SCompactPoolHandle handle, C4Vector color) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,C4Vector>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetColorScale, handle, color);
    }
    void DeferredSetAlphaScale(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetAlphaScale, handle, value);
    }
    void DeferredSetEmitterScale(SCompactPoolHandle handle, C3Vector vector) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,C3Vector>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetEmitterScale, handle, vector);
    }
    void DeferredSetParticleScale(SCompactPoolHandle handle, C3Vector vector) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,C3Vector>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetParticleScale, handle, vector);
    }
    void DeferredSetForceScale(SCompactPoolHandle handle, C3Vector vector) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,C3Vector>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetForceScale, handle, vector);
    }
    void DeferredSetLocalForceScale(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void,CParticleCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CParticleCS::SetLocalForceScale, handle, value);
    }
};
}
static_assert(sizeof(::NRadEngine::CParticleCS) == 288, "sizeof NRadEngine::CParticleCS");
static_assert(offsetof(::NRadEngine::CParticleCS, datatable) == 168, "offsetof NRadEngine::CParticleCS::datatable");
static_assert(offsetof(::NRadEngine::CParticleCS, components) == 176, "offsetof NRadEngine::CParticleCS::components");
struct NRadEngine::CParticleCS::MT : public ::NRadEngine::CParticleCS {
public:
};
static_assert(sizeof(::NRadEngine::CParticleCS::MT) == 288, "sizeof NRadEngine::CParticleCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SParticleCD::SProperties::SProperties() : model(::NRadEngine::CSymbol64((__int64)-1)), attachment(::NRadEngine::CSymbol64((__int64)-1)), isrefpoint(0), ignoreattachrot(0), emissionratescale(0.0f), particlelifescale(0.0f), colorscaler(0.0f), colorscaleg(0.0f), colorscaleb(0.0f), alphascale(0.0f), emissionvolscalex(0.0f), emissionvolscaley(0.0f), emissionvolscalez(0.0f), particlescalex(0.0f), particlescaley(0.0f), particlescalez(0.0f), forcescalex(0.0f), forcescaley(0.0f), forcescalez(0.0f), localforcescale(0.0f), offsetx(0.0f), offsety(0.0f), offsetz(0.0f), rotx(0.0f), roty(0.0f), rotz(0.0f), scalex(0.0f), scaley(0.0f), scalez(0.0f) {}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/numerics/c4vector.h"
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

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SParticleCD::SProperties::ComponentType() { return RAD_SYM("ncaParticleSystem"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
