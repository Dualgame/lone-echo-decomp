#pragma once

#include "engine/libs/animation/cspringblend.h"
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
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CSpringBlend; }
namespace NRadEngine { namespace NRadGame { struct SR14TouchAnimBlendersCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SBlendOverride; }}
namespace NRadEngine { namespace NRadGame {
struct SBlendOverride {
public:
    unsigned int mask;
    float overrides[6];
    unsigned int active;
    ::NRadEngine::SPad<4> pad_;
    SBlendOverride();
    unsigned int Active(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SBlendOverride) == 36, "sizeof NRadEngine::NRadGame::SBlendOverride");
static_assert(offsetof(::NRadEngine::NRadGame::SBlendOverride, mask) == 0, "offsetof NRadEngine::NRadGame::SBlendOverride::mask");
static_assert(offsetof(::NRadEngine::NRadGame::SBlendOverride, overrides) == 4, "offsetof NRadEngine::NRadGame::SBlendOverride::overrides");
static_assert(offsetof(::NRadEngine::NRadGame::SBlendOverride, active) == 28, "offsetof NRadEngine::NRadGame::SBlendOverride::active");
static_assert(offsetof(::NRadEngine::NRadGame::SBlendOverride, pad_) == 32, "offsetof NRadEngine::NRadGame::SBlendOverride::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14TouchAnimBlendersCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCD) == 1, "sizeof NRadEngine::NRadGame::SR14TouchAnimBlendersCD");
struct NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    ::NRadEngine::CSymbol64 lefthandmodelname;
    ::NRadEngine::CSymbol64 righthandmodelname;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(lefthandmodelname);
        RAD_INSPECT(righthandmodelname);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties, lefthandmodelname) == 32, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties::lefthandmodelname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties, righthandmodelname) == 40, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties::righthandmodelname");
namespace NRadEngine { namespace NRadGame {
struct SR14TouchAnimBlendersCI {
    SR14TouchAnimBlendersCI();
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> lefthandanim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> righthandanim;
    ::NRadEngine::CSpring<float> leftthumbupspring;
    ::NRadEngine::CSpring<float> leftindexfingerspring;
    ::NRadEngine::CSpring<float> lefthandtriggerspring;
    ::NRadEngine::CSpringBlend * leftthumbblend;
    ::NRadEngine::CSpringBlend * leftindexfingerblend;
    ::NRadEngine::CSpringBlend * lefthandtriggerblend;
    ::NRadEngine::CSpring<float> rightthumbupspring;
    ::NRadEngine::CSpring<float> rightindexfingerspring;
    ::NRadEngine::CSpring<float> righthandtriggerspring;
    ::NRadEngine::CSpringBlend * rightthumbblend;
    ::NRadEngine::CSpringBlend * rightindexfingerblend;
    ::NRadEngine::CSpringBlend * righthandtriggerblend;
    ::NRadEngine::CSpring<float> leftfacebuttonspring;
    ::NRadEngine::CSpring<float> rightfacebuttonspring;
    ::NRadEngine::CSpringBlend * leftfacebuttonblend;
    ::NRadEngine::CSpringBlend * rightfacebuttonblend;
    ::NRadEngine::CSpring<float> lefthandoverridespring;
    ::NRadEngine::CSpring<float> righthandoverridespring;
    ::NRadEngine::CSpringBlend * lefthandoverrideblender;
    ::NRadEngine::CSpringBlend * righthandoverrideblender;
    ::NRadEngine::CSpring<float> lefthandoverridecontextselectspring;
    ::NRadEngine::CSpring<float> righthandoverridecontextselectspring;
    ::NRadEngine::CSpringBlend * lefthandoverridecontextselectblender;
    ::NRadEngine::CSpringBlend * righthandoverridecontextselectblender;
    ::NRadEngine::CSpring<float> lefthandoverridenormalcontextspring;
    ::NRadEngine::CSpring<float> righthandoverridenormalcontextspring;
    ::NRadEngine::CSpringBlend * lefthandoverridenormalcontextblender;
    ::NRadEngine::CSpringBlend * righthandoverridenormalcontextblender;
    ::NRadEngine::CSpring<float> lefthandoverriderpscontextspring;
    ::NRadEngine::CSpring<float> righthandoverriderpscontextspring;
    ::NRadEngine::CSpringBlend * lefthandoverriderpscontextblender;
    ::NRadEngine::CSpringBlend * righthandoverriderpscontextblender;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI) == 424, "sizeof NRadEngine::NRadGame::SR14TouchAnimBlendersCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandanim) == 8, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandanim) == 24, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftthumbupspring) == 40, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftthumbupspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftindexfingerspring) == 56, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftindexfingerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandtriggerspring) == 72, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandtriggerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftthumbblend) == 88, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftthumbblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftindexfingerblend) == 96, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftindexfingerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandtriggerblend) == 104, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightthumbupspring) == 112, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightthumbupspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightindexfingerspring) == 128, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightindexfingerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandtriggerspring) == 144, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandtriggerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightthumbblend) == 160, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightthumbblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightindexfingerblend) == 168, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightindexfingerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandtriggerblend) == 176, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftfacebuttonspring) == 184, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftfacebuttonspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightfacebuttonspring) == 200, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightfacebuttonspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, leftfacebuttonblend) == 216, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::leftfacebuttonblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, rightfacebuttonblend) == 224, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::rightfacebuttonblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverridespring) == 232, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverridespring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverridespring) == 248, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverridespring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverrideblender) == 264, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverrideblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverrideblender) == 272, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverrideblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverridecontextselectspring) == 280, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverridecontextselectspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverridecontextselectspring) == 296, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverridecontextselectspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverridecontextselectblender) == 312, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverridecontextselectblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverridecontextselectblender) == 320, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverridecontextselectblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverridenormalcontextspring) == 328, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverridenormalcontextspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverridenormalcontextspring) == 344, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverridenormalcontextspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverridenormalcontextblender) == 360, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverridenormalcontextblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverridenormalcontextblender) == 368, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverridenormalcontextblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverriderpscontextspring) == 376, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverriderpscontextspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverriderpscontextspring) == 392, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverriderpscontextspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, lefthandoverriderpscontextblender) == 408, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::lefthandoverriderpscontextblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI, righthandoverriderpscontextblender) == 416, "offsetof NRadEngine::NRadGame::SR14TouchAnimBlendersCI::righthandoverriderpscontextblender");
namespace NRadEngine { namespace NRadGame {
class CR14TouchAnimBlendersCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14TouchAnimBlendersCI,::NRadEngine::SComponentID> components;
    float prevlefthandtrigger;
    float prevrighthandtrigger;
    unsigned int leftthumbisup;
    unsigned int leftindexisup;
    unsigned int rightthumbisup;
    unsigned int rightindexisup;
    float lefthandoverrideblend;
    float righthandoverrideblend;
    float lefthandoverridecontextselectblend;
    float righthandoverridecontextselectblend;
    float lefthandoverridenormalcontextblend;
    float righthandoverridenormalcontextblend;
    float lefthandoverriderpscontextblend;
    float righthandoverriderpscontextblend;
    ::NRadEngine::NRadGame::SBlendOverride blendoverride;
    ::NRadEngine::CFlagsT<unsigned int,1> manualmask;
protected:
    int InitR14TouchAnimBlendersCI(::NRadEngine::NRadGame::SR14TouchAnimBlendersCI &, const ::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS::MT *> &);
    ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS * GetST();
    const ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS *> &);
    ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14TouchAnimBlendersCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14TouchAnimBlendersCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14TouchAnimBlendersCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14TouchAnimBlendersCD>(*(CTableXT<SR14TouchAnimBlendersCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14TouchAnimBlendersCD>(*(CTableXT<SR14TouchAnimBlendersCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties> * p) { datatable = p; }
    CR14TouchAnimBlendersCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14TouchAnimBlendersCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateBlenders();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    void SetOverride(::NRadEngine::NRadGame::SBlendOverride);
    void ClearOverride();
    float LeftThumbBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftIndexBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftTriggerBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftFaceButtonBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightThumbBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightIndexBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightTriggerBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightFaceButtonBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftOverrideBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightOverrideBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftOverrideContextSelectBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightOverrideContextSelectBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftOverrideNormalContextBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightOverrideNormalContextBlend(::NRadEngine::SCompactPoolHandle) const;
    float LeftOverrideRPSContextBlend(::NRadEngine::SCompactPoolHandle) const;
    float RightOverrideRPSContextBlend(::NRadEngine::SCompactPoolHandle) const;
    void SetLeftOverrideBlend(float);
    void SetRightOverrideBlend(float);
    void SetLeftOverrideContextSelectBlend(float);
    void SetRightOverrideContextSelectBlend(float);
    void SetLeftOverrideNormalContextBlend(float);
    void SetRightOverrideNormalContextBlend(float);
    void SetLeftOverrideRPSContextBlend(float);
    void SetRightOverrideRPSContextBlend(float);
    void SetManualControl(unsigned __int64, unsigned int);
    void DeferredSetOverride(SBlendOverride a1) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, SBlendOverride>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetOverride, a1); }
    void DeferredClearOverride() { CDeferredMethodQueue::SFunctor0<void, CR14TouchAnimBlendersCS>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::ClearOverride); }
    void DeferredSetManualControl(unsigned __int64 blend, unsigned int enable) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchAnimBlendersCS, unsigned __int64, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetManualControl, blend, enable);
    }
    void DeferredSetLeftOverrideBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetLeftOverrideBlend, blend); }
    void DeferredSetRightOverrideBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetRightOverrideBlend, blend); }
    void DeferredSetLeftOverrideContextSelectBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetLeftOverrideContextSelectBlend, blend); }
    void DeferredSetRightOverrideContextSelectBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetRightOverrideContextSelectBlend, blend); }
    void DeferredSetLeftOverrideNormalContextBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetLeftOverrideNormalContextBlend, blend); }
    void DeferredSetRightOverrideNormalContextBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetRightOverrideNormalContextBlend, blend); }
    void DeferredSetLeftOverrideRPSContextBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetLeftOverrideRPSContextBlend, blend); }
    void DeferredSetRightOverrideRPSContextBlend(float blend) { CDeferredMethodQueue::SFunctor1<void, CR14TouchAnimBlendersCS, float>::QueueMethod(__MethodQueue(), this, &CR14TouchAnimBlendersCS::SetRightOverrideRPSContextBlend, blend); }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS) == 384, "sizeof NRadEngine::NRadGame::CR14TouchAnimBlendersCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, prevlefthandtrigger) == 288, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::prevlefthandtrigger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, prevrighthandtrigger) == 292, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::prevrighthandtrigger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, leftthumbisup) == 296, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::leftthumbisup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, leftindexisup) == 300, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::leftindexisup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, rightthumbisup) == 304, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::rightthumbisup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, rightindexisup) == 308, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::rightindexisup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, lefthandoverrideblend) == 312, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::lefthandoverrideblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, righthandoverrideblend) == 316, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::righthandoverrideblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, lefthandoverridecontextselectblend) == 320, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::lefthandoverridecontextselectblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, righthandoverridecontextselectblend) == 324, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::righthandoverridecontextselectblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, lefthandoverridenormalcontextblend) == 328, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::lefthandoverridenormalcontextblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, righthandoverridenormalcontextblend) == 332, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::righthandoverridenormalcontextblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, lefthandoverriderpscontextblend) == 336, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::lefthandoverriderpscontextblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, righthandoverriderpscontextblend) == 340, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::righthandoverriderpscontextblend");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, blendoverride) == 344, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::blendoverride");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS, manualmask) == 380, "offsetof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::manualmask");
struct NRadEngine::NRadGame::CR14TouchAnimBlendersCS::MT : public ::NRadEngine::NRadGame::CR14TouchAnimBlendersCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCS::MT) == 384, "sizeof NRadEngine::NRadGame::CR14TouchAnimBlendersCS::MT");
namespace NRadEngine { namespace NRadGame {
inline unsigned int SBlendOverride::Active(unsigned int idx) {
    RAD_ASSERT(idx < 6);
    return (mask & (1 << idx)) && active;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/animation/cspringblend.h"
namespace NRadEngine { namespace NRadGame {
inline float CR14TouchAnimBlendersCS::LeftTriggerBlend(SCompactPoolHandle hcomp) const { const SR14TouchAnimBlendersCI &ci = components.Get(hcomp); return ci.lefthandtriggerspring.Current(); }
inline float CR14TouchAnimBlendersCS::RightTriggerBlend(SCompactPoolHandle hcomp) const { const SR14TouchAnimBlendersCI &ci = components.Get(hcomp); return ci.righthandtriggerspring.Current(); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14TouchAnimBlendersCD::SProperties::SProperties() {}
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline float CR14TouchAnimBlendersCS::LeftOverrideContextSelectBlend(SCompactPoolHandle hcomp) const { return components.Get(hcomp).lefthandoverridecontextselectspring.c; }
inline float CR14TouchAnimBlendersCS::RightOverrideContextSelectBlend(SCompactPoolHandle hcomp) const { return components.Get(hcomp).righthandoverridecontextselectspring.c; }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14TouchAnimBlendersCS::SetManualControl(unsigned __int64 blend, unsigned int enable) {
    RAD_ASSERT(blend < 6);
    manualmask.SetTo(1 << blend, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
inline SBlendOverride::SBlendOverride() : mask(0), active(0) {}
} }

namespace NRadEngine {
namespace NRadGame {
inline void CR14TouchAnimBlendersCS::SetOverride(SBlendOverride blendoverride_) {
    blendoverride = blendoverride_;
    blendoverride.active = 1;
}
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14TouchAnimBlendersCS::ClearOverride() { blendoverride.active = 0; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14TouchAnimBlendersCD::SProperties::ComponentType() { return RAD_SYM("R14TouchAnimBlenders"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
