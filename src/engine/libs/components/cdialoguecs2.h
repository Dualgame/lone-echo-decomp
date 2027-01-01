#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { struct SDialogue2CI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CDialogue2CS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
struct SDialogue2CD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SDialogue2CD) == 1, "sizeof NRadEngine::SDialogue2CD");
struct NRadEngine::SDialogue2CD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 attachactor;
    ::NRadEngine::CSymbol64 attachmodel;
    ::NRadEngine::CSymbol64 attachname;
    unsigned int isrefpoint;
    unsigned int distcheck;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(attachactor);
        RAD_INSPECT(attachmodel);
        RAD_INSPECT(attachname);
        RAD_INSPECT(isrefpoint);
        RAD_INSPECT(distcheck);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SDialogue2CD::SProperties) == 64, "sizeof NRadEngine::SDialogue2CD::SProperties");
static_assert(offsetof(::NRadEngine::SDialogue2CD::SProperties, attachactor) == 32, "offsetof NRadEngine::SDialogue2CD::SProperties::attachactor");
static_assert(offsetof(::NRadEngine::SDialogue2CD::SProperties, attachmodel) == 40, "offsetof NRadEngine::SDialogue2CD::SProperties::attachmodel");
static_assert(offsetof(::NRadEngine::SDialogue2CD::SProperties, attachname) == 48, "offsetof NRadEngine::SDialogue2CD::SProperties::attachname");
static_assert(offsetof(::NRadEngine::SDialogue2CD::SProperties, isrefpoint) == 56, "offsetof NRadEngine::SDialogue2CD::SProperties::isrefpoint");
static_assert(offsetof(::NRadEngine::SDialogue2CD::SProperties, distcheck) == 60, "offsetof NRadEngine::SDialogue2CD::SProperties::distcheck");
namespace NRadEngine {
struct SDialogue2CI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 lasttime;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CSoundCS> hsound;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransf;
};
}
static_assert(sizeof(::NRadEngine::SDialogue2CI) == 48, "sizeof NRadEngine::SDialogue2CI");
static_assert(offsetof(::NRadEngine::SDialogue2CI, dataidx) == 0, "offsetof NRadEngine::SDialogue2CI::dataidx");
static_assert(offsetof(::NRadEngine::SDialogue2CI, lasttime) == 8, "offsetof NRadEngine::SDialogue2CI::lasttime");
static_assert(offsetof(::NRadEngine::SDialogue2CI, hsound) == 16, "offsetof NRadEngine::SDialogue2CI::hsound");
static_assert(offsetof(::NRadEngine::SDialogue2CI, htransf) == 32, "offsetof NRadEngine::SDialogue2CI::htransf");
namespace NRadEngine {
class CDialogue2CS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SDialogue2CD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SDialogue2CI,::NRadEngine::SComponentID> components;
protected:
    int InitDialogueCI(::NRadEngine::SDialogue2CI &, const ::NRadEngine::SDialogue2CD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SDialogue2CD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogue2CS::Category_() && a1 == ::NRadEngine::CDialogue2CS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CDialogue2CS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CDialogue2CS::MT *> &);
    ::NRadEngine::CDialogue2CS * GetST();
    const ::NRadEngine::CDialogue2CS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CDialogue2CS *> &);
    ::NRadEngine::CDialogue2CS * UnsafeGetST();
    const ::NRadEngine::CDialogue2CS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SDialogue2CD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SDialogue2CD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SDialogue2CD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SDialogue2CD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SDialogue2CD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogue2CD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SDialogue2CD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SDialogue2CD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogue2CD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SDialogue2CD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SDialogue2CD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SDialogue2CI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SDialogue2CD>(*(CTableXT<SDialogue2CD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SDialogue2CD>(*(CTableXT<SDialogue2CD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SDialogue2CD::SProperties> * p) { datatable = p; }
    CDialogue2CS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CDialogue2CS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned int IsPlaying(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol);
    unsigned __int64 TimeSinceLastDialogue(::NRadEngine::SCompactPoolHandle);
    void PlayDialogue(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol, const char *, float);
    void StopDialogue(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSoundSymbol);
    void DeferredPlayDialogue(SCompactPoolHandle handle, CSoundSymbol sound, char const * text, float value) {
        CDeferredMethodQueue::SFunctor4<void,CDialogue2CS,SCompactPoolHandle,CSoundSymbol,char const *,float>::QueueMethod(__MethodQueue(), this, &CDialogue2CS::PlayDialogue, handle, sound, text, value);
    }
    void DeferredStopDialogue(SCompactPoolHandle component, CSoundSymbol soundid) {
        CDeferredMethodQueue::SFunctor2<void,CDialogue2CS,SCompactPoolHandle,CSoundSymbol>::QueueMethod(__MethodQueue(), this, &CDialogue2CS::StopDialogue, component, soundid);
    }
};
}
static_assert(sizeof(::NRadEngine::CDialogue2CS) == 288, "sizeof NRadEngine::CDialogue2CS");
static_assert(offsetof(::NRadEngine::CDialogue2CS, datatable) == 168, "offsetof NRadEngine::CDialogue2CS::datatable");
static_assert(offsetof(::NRadEngine::CDialogue2CS, components) == 176, "offsetof NRadEngine::CDialogue2CS::components");
struct NRadEngine::CDialogue2CS::MT : public ::NRadEngine::CDialogue2CS {
public:
};
static_assert(sizeof(::NRadEngine::CDialogue2CS::MT) == 288, "sizeof NRadEngine::CDialogue2CS::MT");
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
inline SDialogue2CD::SProperties::SProperties() {}
}

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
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

#include "components/ctransformcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SDialogue2CD::SProperties::ComponentType() { return RAD_SYM("ncaDialogue2"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
