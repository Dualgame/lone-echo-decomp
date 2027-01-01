#pragma once

#include "engine/libs/audio/soundtypes.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SEmitterHandle; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { struct TParamRequestHandle; }
namespace NRadEngine { struct SSoundCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
struct SSoundCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SSoundCD) == 1, "sizeof NRadEngine::SSoundCD");
struct NRadEngine::SSoundCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTransfQ soundtransform;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SSoundCD::SProperties) == 64, "sizeof NRadEngine::SSoundCD::SProperties");
static_assert(offsetof(::NRadEngine::SSoundCD::SProperties, soundtransform) == 32, "offsetof NRadEngine::SSoundCD::SProperties::soundtransform");
namespace NRadEngine {
struct SSoundCI {
public:
    ::NRadEngine::SEmitterHandle * defaultemitter;
    ::NRadEngine::CSimpleMap<::NRadEngine::CSymbol64,::NRadEngine::SEmitterHandle *> attachedemitters;
    ::NRadEngine::CSimpleMap<::NRadEngine::CSoundSymbol,::NRadEngine::TParamRequestHandle> rtpclookup;
};
}
static_assert(sizeof(::NRadEngine::SSoundCI) == 88, "sizeof NRadEngine::SSoundCI");
static_assert(offsetof(::NRadEngine::SSoundCI, defaultemitter) == 0, "offsetof NRadEngine::SSoundCI::defaultemitter");
static_assert(offsetof(::NRadEngine::SSoundCI, attachedemitters) == 8, "offsetof NRadEngine::SSoundCI::attachedemitters");
static_assert(offsetof(::NRadEngine::SSoundCI, rtpclookup) == 48, "offsetof NRadEngine::SSoundCI::rtpclookup");
namespace NRadEngine {
class CSoundCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SSoundCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SSoundCI,::NRadEngine::SComponentID> components;
protected:
    int InitSoundCI(::NRadEngine::SSoundCI &, const ::NRadEngine::SSoundCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SSoundCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSoundCS::Category_() && a1 == ::NRadEngine::CSoundCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CSoundCS::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CSoundCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CSoundCS::MT *> &);
    ::NRadEngine::CSoundCS * GetST();
    const ::NRadEngine::CSoundCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CSoundCS *> &);
    ::NRadEngine::CSoundCS * UnsafeGetST();
    const ::NRadEngine::CSoundCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { datatable = static_cast<const CTableXT<SSoundCD::SProperties> *>(p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SSoundCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SSoundCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SSoundCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SSoundCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSoundCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SSoundCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SSoundCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSoundCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SSoundCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SSoundCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable();
    virtual void Disable();
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations();
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SSoundCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle h) const
    {
        return SComponentGUID(gamespace->LevelName(), components.Owner(h));
    }
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle) const;
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SSoundCD>(*(CTableXT<SSoundCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SSoundCD>(*(CTableXT<SSoundCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SSoundCD::SProperties> *a0) { datatable = a0; }
    CSoundCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CSoundCS();
    virtual int Initialize();
    virtual int Shutdown();
    static int SaveLoadGlobal(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::CSoundSymbol GetSwitch(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol);
    ::NRadEngine::SEmitterHandle * GetSoundEmitterHandle(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::SSoundHandle * PlaySound(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, float, float);
    ::NRadEngine::SSoundHandle * PlaySoundAtAttach(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS>, ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS>, ::NRadEngine::CSoundSymbol, ::NRadEngine::CSymbol64, unsigned int, float, float);
    ::NRadEngine::SSoundHandle * PlaySoundAtAttachHead(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS>, ::NRadEngine::CComponentHandle<::NRadEngine::CCharacterAnimationCS>, ::NRadEngine::CSoundSymbol, float, float);
    ::NRadEngine::SSoundHandle * PlayUnmanagedSound(::NRadEngine::CSoundSymbol, const char *, ::NRadEngine::CPhysicsNode *, ::NRadEngine::C3Vector);
    void Play2DSound(::NRadEngine::CSoundSymbol);
    void StopSound(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, float);
    void SetSwitchOnActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    void SetSwitchOnAllEmitters(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    void SetGlobalParameter(::NRadEngine::CSoundSymbol, float);
    void SetActorParameter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, float);
    void SetJointParameter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS>, ::NRadEngine::CSoundSymbol, float, ::NRadEngine::CSymbol64);
    unsigned int IsParameterValid(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol) const;
    unsigned int Parameter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, float &) const;
    void RegisterParameter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol);
    void UnregisterParameter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol);
    CFuture<SSoundHandle *> DeferredPlaySound(SCompactPoolHandle component, CSoundSymbol soundname, float rampin, float starttime) {
        return CDeferredMethodQueue::SFunctor4<SSoundHandle *,CSoundCS,SCompactPoolHandle,CSoundSymbol,float,float>::QueueMethod(__MethodQueue(), this, &CSoundCS::PlaySound, component, soundname, rampin, starttime);
    }
    CFuture<SSoundHandle *> DeferredPlaySoundAtAttach(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CComponentHandle<CAnimationCS> animation, CSoundSymbol sound, CSymbol64 name, unsigned int value, float value2, float value3) {
        return CDeferredMethodQueue::SFunctor8<SSoundHandle *,CSoundCS,SCompactPoolHandle,CComponentHandle<CModelCS>,CComponentHandle<CAnimationCS>,CSoundSymbol,CSymbol64,unsigned int,float,float>::QueueMethod(__MethodQueue(), this, &CSoundCS::PlaySoundAtAttach, handle, model, animation, sound, name, value, value2, value3);
    }
    CFuture<SSoundHandle *> DeferredPlaySoundAtAttachHead(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CComponentHandle<CCharacterAnimationCS> characteranimation, CSoundSymbol sound, float value, float value2) {
        return CDeferredMethodQueue::SFunctor6<SSoundHandle *,CSoundCS,SCompactPoolHandle,CComponentHandle<CModelCS>,CComponentHandle<CCharacterAnimationCS>,CSoundSymbol,float,float>::QueueMethod(__MethodQueue(), this, &CSoundCS::PlaySoundAtAttachHead, handle, model, characteranimation, sound, value, value2);
    }
    CFuture<SSoundHandle *> DeferredPlayUnmanagedSound(CSoundSymbol soundname, char const * name, CPhysicsNode * parent, C3Vector position) {
        return CDeferredMethodQueue::SFunctor4<SSoundHandle *,CSoundCS,CSoundSymbol,char const *,CPhysicsNode *,C3Vector>::QueueMethod(__MethodQueue(), this, &CSoundCS::PlayUnmanagedSound, soundname, name, parent, position);
    }
    void DeferredPlay2DSound(::NRadEngine::CSoundSymbol);
    void DeferredStopSound(SCompactPoolHandle a1, CSoundSymbol a2, float a3) { CDeferredMethodQueue::SFunctor3<void, CSoundCS, SCompactPoolHandle, CSoundSymbol, float>::QueueMethod(__MethodQueue(), this, &CSoundCS::StopSound, a1, a2, a3); }
    void DeferredSetSwitchOnActor(SCompactPoolHandle component, CSoundSymbol group, CSoundSymbol value) {
        CDeferredMethodQueue::SFunctor3<void,CSoundCS,SCompactPoolHandle,CSoundSymbol,CSoundSymbol>::QueueMethod(__MethodQueue(), this, &CSoundCS::SetSwitchOnActor, component, group, value);
    }
    void DeferredSetSwitchOnAllEmitters(CSoundSymbol a1, CSoundSymbol a2) { CDeferredMethodQueue::SFunctor2<void, CSoundCS, CSoundSymbol, CSoundSymbol>::QueueMethod(__MethodQueue(), this, &CSoundCS::SetSwitchOnAllEmitters, a1, a2); }
    void DeferredSetGlobalParameter(CSoundSymbol name, float value) {
        CDeferredMethodQueue::SFunctor2<void, CSoundCS, CSoundSymbol, float>::QueueMethod(__MethodQueue(), this, &CSoundCS::SetGlobalParameter, name, value);
    }
    void DeferredSetActorParameter(SCompactPoolHandle handle, CSoundSymbol sound, float value) {
        CDeferredMethodQueue::SFunctor3<void,CSoundCS,SCompactPoolHandle,CSoundSymbol,float>::QueueMethod(__MethodQueue(), this, &CSoundCS::SetActorParameter, handle, sound, value);
    }
    void DeferredSetJointParameter(SCompactPoolHandle a1, CComponentHandle<CAnimationCS> a2, CSoundSymbol a3, float a4, CSymbol64 a5) { CDeferredMethodQueue::SFunctor5<void, CSoundCS, SCompactPoolHandle, CComponentHandle<CAnimationCS>, CSoundSymbol, float, CSymbol64>::QueueMethod(__MethodQueue(), this, &CSoundCS::SetJointParameter, a1, a2, a3, a4, a5); }
    void DeferredRegisterParameter(SCompactPoolHandle a1, CSoundSymbol a2) { CDeferredMethodQueue::SFunctor2<void, CSoundCS, SCompactPoolHandle, CSoundSymbol>::QueueMethod(__MethodQueue(), this, &CSoundCS::RegisterParameter, a1, a2); }
    void DeferredUnregisterParameter(SCompactPoolHandle a1, CSoundSymbol a2) { CDeferredMethodQueue::SFunctor2<void, CSoundCS, SCompactPoolHandle, CSoundSymbol>::QueueMethod(__MethodQueue(), this, &CSoundCS::UnregisterParameter, a1, a2); }
};
}
static_assert(sizeof(::NRadEngine::CSoundCS) == 288, "sizeof NRadEngine::CSoundCS");
static_assert(offsetof(::NRadEngine::CSoundCS, datatable) == 168, "offsetof NRadEngine::CSoundCS::datatable");
static_assert(offsetof(::NRadEngine::CSoundCS, components) == 176, "offsetof NRadEngine::CSoundCS::components");
struct NRadEngine::CSoundCS::MT : public ::NRadEngine::CSoundCS {
public:
};
static_assert(sizeof(::NRadEngine::CSoundCS::MT) == 288, "sizeof NRadEngine::CSoundCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSoundCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(soundtransform);
    return 0;
}
}

#include "engine/libs/audio/symbols/csoundsymbol.h"
namespace NRadEngine {
}

inline NRadEngine::CSoundCS *NRadEngine::CSoundCS::GetST() { return GetSTInternal<CSoundCS>(); }

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/numerics/c3vector.h"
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

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "audio/csoundplayer.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SSoundCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SSoundCD::SProperties::ComponentType() { return RAD_SYM("ncaSound"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
