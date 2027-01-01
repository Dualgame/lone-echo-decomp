#pragma once

#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/input/data/sinputcontextdata.h"
#include "engine/libs/input/data/sinputdata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInputContext; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14PropInputCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14PropInputCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14PropInputCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
    struct SPropHandInput;
    struct SPropHandBlenders;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD) == 1, "sizeof NRadEngine::NRadGame::SR14PropInputCD");
struct NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 index;
    ::NRadEngine::CSymbol64 thumb;
    ::NRadEngine::CSymbol64 hand;
    SPropHandBlenders();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(index);
        RAD_INSPECT(thumb);
        RAD_INSPECT(hand);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders) == 24, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders, index) == 0, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders::index");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders, thumb) == 8, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders::thumb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders, hand) == 16, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders::hand");
struct NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders blenders;
    ::NRadEngine::SInputActionData action;
    ::NRadEngine::SInputContextData context;
    SPropHandInput() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput) == 648, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput, blenders) == 0, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput::blenders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput, action) == 24, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput::action");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput, context) == 576, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput::context");
struct NRadEngine::NRadGame::SR14PropInputCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SInputContextData lhcontext;
    ::NRadEngine::SInputContextData rhcontext;
    SInitData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SInitData) == 144, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SInitData, lhcontext) == 0, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SInitData::lhcontext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SInitData, rhcontext) == 72, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SInitData::rhcontext");
struct NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SInputActionData lhaction;
    ::NRadEngine::SInputActionData rhaction;
    ::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders lhblenders;
    ::NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders rhblenders;
    unsigned int useindex;
    unsigned int usethumb;
    unsigned int usehand;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 grabname;
    ::NRadEngine::CSymbol64 blendername;
    ::NRadEngine::CSymbol64 pressedevent;
    ::NRadEngine::CSymbol64 releasedevent;
    SRuntimeData() : releasedevent(::NRadEngine::CSymbol64((__int64)-1)) { grabname = blendername = pressedevent = ::NRadEngine::kEmptySymbol; }
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData) == 1200, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, lhaction) == 0, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::lhaction");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, rhaction) == 552, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::rhaction");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, lhblenders) == 1104, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::lhblenders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, rhblenders) == 1128, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::rhblenders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, useindex) == 1152, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::useindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, usethumb) == 1156, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::usethumb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, usehand) == 1160, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::usehand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, pad_) == 1164, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, grabname) == 1168, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::grabname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, blendername) == 1176, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::blendername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, pressedevent) == 1184, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::pressedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData, releasedevent) == 1192, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData::releasedevent");
struct NRadEngine::NRadGame::SR14PropInputCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput lefthandinput;
    ::NRadEngine::NRadGame::SR14PropInputCD::SPropHandInput righthandinput;
    unsigned int useindex;
    unsigned int usethumb;
    unsigned int usehand;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 grabname;
    ::NRadEngine::CSymbol64 blendername;
    ::NRadEngine::CSymbol64 pressedevent;
    ::NRadEngine::CSymbol64 releasedevent;
    SProperties() : releasedevent(::NRadEngine::CSymbol64((__int64)-1)) { grabname = blendername = pressedevent = ::NRadEngine::kEmptySymbol; useindex = usethumb = usehand = 0; }
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(lefthandinput);
        RAD_INSPECT(righthandinput);
        RAD_INSPECT(useindex);
        RAD_INSPECT(usethumb);
        RAD_INSPECT(usehand);
        RAD_INSPECT(pad_);
        RAD_INSPECT(grabname);
        RAD_INSPECT(blendername);
        RAD_INSPECT(pressedevent);
        RAD_INSPECT(releasedevent);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties) == 1376, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, lefthandinput) == 32, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::lefthandinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, righthandinput) == 680, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::righthandinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, useindex) == 1328, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::useindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, usethumb) == 1332, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::usethumb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, usehand) == 1336, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::usehand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, pad_) == 1340, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, grabname) == 1344, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::grabname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, blendername) == 1352, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::blendername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, pressedevent) == 1360, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::pressedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SProperties, releasedevent) == 1368, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SProperties::releasedevent");
struct NRadEngine::NRadGame::SR14PropInputCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PropInputCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PropInputCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &properties)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(properties));
        SInitData initdata;
        initdata.lhcontext = properties.lefthandinput.context;
        initdata.rhcontext = properties.righthandinput.context;
        initdatatable.Grow(initdata);
        SRuntimeData runtimedata;
        runtimedata.lhaction = properties.lefthandinput.action;
        runtimedata.rhaction = properties.righthandinput.action;
        runtimedata.lhblenders = properties.lefthandinput.blenders;
        runtimedata.rhblenders = properties.righthandinput.blenders;
        runtimedata.useindex = properties.useindex;
        runtimedata.usethumb = properties.usethumb;
        runtimedata.usehand = properties.usehand;
        runtimedata.grabname = properties.grabname;
        runtimedata.blendername = properties.blendername;
        runtimedata.pressedevent = properties.pressedevent;
        runtimedata.releasedevent = properties.releasedevent;
        runtimedatatable.Grow(runtimedata);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(initdatatable, "initdatatable");
        RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14PropInputCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14PropInputCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14PropInputCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CInputContext * lhcontext;
    ::NRadEngine::CInputContext * rhcontext;
    unsigned __int64 action;
    ::NRadEngine::SCompactPoolHandle tih;
    ::NRadEngine::SCompactPoolHandle sgh;
    ::NRadEngine::SCompactPoolHandle ah;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSpring<float> indexspring;
    ::NRadEngine::CSpring<float> thumbspring;
    ::NRadEngine::CSpring<float> handspring;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PropInputCI) == 96, "sizeof NRadEngine::NRadGame::SR14PropInputCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PropInputCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, lhcontext) == 8, "offsetof NRadEngine::NRadGame::SR14PropInputCI::lhcontext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, rhcontext) == 16, "offsetof NRadEngine::NRadGame::SR14PropInputCI::rhcontext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, action) == 24, "offsetof NRadEngine::NRadGame::SR14PropInputCI::action");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, tih) == 32, "offsetof NRadEngine::NRadGame::SR14PropInputCI::tih");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, sgh) == 36, "offsetof NRadEngine::NRadGame::SR14PropInputCI::sgh");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, ah) == 40, "offsetof NRadEngine::NRadGame::SR14PropInputCI::ah");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, flags) == 44, "offsetof NRadEngine::NRadGame::SR14PropInputCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, indexspring) == 48, "offsetof NRadEngine::NRadGame::SR14PropInputCI::indexspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, thumbspring) == 64, "offsetof NRadEngine::NRadGame::SR14PropInputCI::thumbspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PropInputCI, handspring) == 80, "offsetof NRadEngine::NRadGame::SR14PropInputCI::handspring");
namespace NRadEngine { namespace NRadGame {
class CR14PropInputCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14PropInputCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PropInputCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PropInputCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> animhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS> touchblenders;
protected:
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitPropInputCI(::NRadEngine::NRadGame::SR14PropInputCI &, const ::NRadEngine::NRadGame::SR14PropInputCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PropInputCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PropInputCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PropInputCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14PropInputCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14PropInputCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PropInputCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PropInputCS * GetST();
    const ::NRadEngine::NRadGame::CR14PropInputCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PropInputCS *> &);
    ::NRadEngine::NRadGame::CR14PropInputCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PropInputCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14PropInputCS, SR14PropInputCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PropInputCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PropInputCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PropInputCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PropInputCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PropInputCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PropInputCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PropInputCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PropInputCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PropInputCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PropInputCD, 2>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14PropInputCD>(*(SncaComponentData::SCombinedData<SR14PropInputCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14PropInputCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SR14PropInputCD>(*(SncaComponentData::SCombinedData<SR14PropInputCD> *)dest, actor); }
    void SetData(const ::NRadEngine::NRadGame::SR14PropInputCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PropInputCD::SProperties> *a0) { properties = a0; }
    CR14PropInputCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PropInputCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void Update();
    void SaveLoadBind(::NRadEngine::NRadGame::SR14PropInputCI &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PropInputCS) == 440, "sizeof NRadEngine::NRadGame::CR14PropInputCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14PropInputCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14PropInputCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14PropInputCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, inputhandle) == 296, "offsetof NRadEngine::NRadGame::CR14PropInputCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, animhandle) == 344, "offsetof NRadEngine::NRadGame::CR14PropInputCS::animhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PropInputCS, touchblenders) == 392, "offsetof NRadEngine::NRadGame::CR14PropInputCS::touchblenders");
struct NRadEngine::NRadGame::CR14PropInputCS::MT : public ::NRadEngine::NRadGame::CR14PropInputCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PropInputCS::MT) == 440, "sizeof NRadEngine::NRadGame::CR14PropInputCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14PropInputCD::SInitData::SInitData() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PropInputCD::SPropHandInput::Inspect(I &inspector) {
    RAD_INSPECT(blenders);
    RAD_INSPECT(action);
    RAD_INSPECT(context);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PropInputCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT(lhcontext);
    RAD_INSPECT(rhcontext);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PropInputCD::SRuntimeData::Inspect(I &inspector) {
    RAD_INSPECT(lhaction);
    RAD_INSPECT(rhaction);
    RAD_INSPECT(lhblenders);
    RAD_INSPECT(rhblenders);
    RAD_INSPECT(useindex);
    RAD_INSPECT(usethumb);
    RAD_INSPECT(usehand);
    RAD_INSPECT(pad_);
    RAD_INSPECT(grabname);
    RAD_INSPECT(blendername);
    RAD_INSPECT(pressedevent);
    RAD_INSPECT(releasedevent);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14PropInputCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14PropInputCS::CR14PropInputCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr) {}
} }

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cinputcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14PropInputCD::SPropHandBlenders::SPropHandBlenders() { index = thumb = hand = ::NRadEngine::kEmptySymbol; }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PropInputCD::SProperties::ComponentType() { return RAD_SYM("R14PropInput"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14PropInputCS::~CR14PropInputCS() {}
}}
