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
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SSimpleBlender; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14AcknowledgementCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14AcknowledgementCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14AcknowledgementCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AcknowledgementCD) == 1, "sizeof NRadEngine::NRadGame::SR14AcknowledgementCD");
struct NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 acknowledgementflagsblender;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties, acknowledgementflagsblender) == 32, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties::acknowledgementflagsblender");
namespace NRadEngine { namespace NRadGame {
struct SR14AcknowledgementCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CFlagsT<unsigned int,1> acknowledgementflags;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::SSimpleBlender * flagsblender;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCharacterAnimationCS> hcharanim;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AcknowledgementCI) == 40, "sizeof NRadEngine::NRadGame::SR14AcknowledgementCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCI, acknowledgementflags) == 8, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCI::acknowledgementflags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCI, _pad) == 12, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCI::_pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCI, flagsblender) == 16, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCI::flagsblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AcknowledgementCI, hcharanim) == 24, "offsetof NRadEngine::NRadGame::SR14AcknowledgementCI::hcharanim");
namespace NRadEngine { namespace NRadGame {
class CR14AcknowledgementCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14AcknowledgementCI,::NRadEngine::SComponentID> components;
protected:
    int InitAcknowledgementCI(::NRadEngine::NRadGame::SR14AcknowledgementCI &, const ::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AcknowledgementCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14AcknowledgementCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14AcknowledgementCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AcknowledgementCS::MT *> &);
    ::NRadEngine::NRadGame::CR14AcknowledgementCS * GetST();
    const ::NRadEngine::NRadGame::CR14AcknowledgementCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AcknowledgementCS *> &);
    ::NRadEngine::NRadGame::CR14AcknowledgementCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14AcknowledgementCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14AcknowledgementCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14AcknowledgementCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14AcknowledgementCD>(*(CTableXT<SR14AcknowledgementCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14AcknowledgementCD>(*(CTableXT<SR14AcknowledgementCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties> * p) { datatable = p; }
    CR14AcknowledgementCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14AcknowledgementCS();
    virtual int Initialize();
    virtual int Shutdown();
    void SetAcknowledgementFlag(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void DeferredSetAcknowledgementFlag(SCompactPoolHandle a1, CSymbol64 a2, unsigned int a3) { CDeferredMethodQueue::SFunctor3<void, CR14AcknowledgementCS, SCompactPoolHandle, CSymbol64, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14AcknowledgementCS::SetAcknowledgementFlag, a1, a2, a3); }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AcknowledgementCS) == 288, "sizeof NRadEngine::NRadGame::CR14AcknowledgementCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AcknowledgementCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14AcknowledgementCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AcknowledgementCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14AcknowledgementCS::components");
struct NRadEngine::NRadGame::CR14AcknowledgementCS::MT : public ::NRadEngine::NRadGame::CR14AcknowledgementCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14AcknowledgementCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14AcknowledgementCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AcknowledgementCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14AcknowledgementCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(acknowledgementflagsblender);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ccharacteranimationcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14AcknowledgementCD::SProperties::ComponentType() { return RAD_SYM("R14Acknowledgement"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
