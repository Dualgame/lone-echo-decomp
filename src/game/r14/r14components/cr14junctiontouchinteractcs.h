#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14JunctionTouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14JunctionTouchInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14JunctionTouchInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SInitData;
    struct SAngleRangeD;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCD");
struct NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD {
    static const unsigned __int64 kDataVersion;
    float startangle;
    float endangle;
    float output;
    ::NRadEngine::SPad<4> pad_;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD) == 16, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD, startangle) == 0, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD::startangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD, endangle) == 4, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD::endangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD, output) == 8, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD::output");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD::pad_");
struct NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::C3Vector lockedpos;
    ::NRadEngine::C3Vector openpos;
    float minrotatedistance;
    float maxrotatedistance;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SAngleRangeD> angleranges;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    SInitData() : lockedpos(0.0f), openpos(0.0f) {}
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(lockedpos);
        RAD_INSPECT(openpos);
        RAD_INSPECT(minrotatedistance);
        RAD_INSPECT(maxrotatedistance);
        RAD_INSPECT_TABLE(angleranges, "angleranges");
        RAD_INSPECT_TABLE(inputs, "inputs");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData) == 144, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, lockedpos) == 0, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::lockedpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, openpos) == 12, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::openpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, minrotatedistance) == 24, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::minrotatedistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, maxrotatedistance) == 28, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::maxrotatedistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, angleranges) == 32, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::angleranges");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData, inputs) == 88, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData::inputs");
struct NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData init;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties) == 176, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties, init) == 32, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties::init");
struct NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SInitData> inittable;
    int Grow(const SProperties &properties)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(properties));
        inittable.Grow(properties.init);
        SInitData &init = inittable.GetLast();
        for (unsigned __int64 i = 0, count = init.angleranges.Used(); i < count; ++i) {
            SAngleRangeD &range = init.angleranges[i];
            while (range.startangle > 180.0f)
                range.startangle -= 360.0f;
            while (range.startangle < -180.0f)
                range.startangle += 360.0f;
            while (range.endangle > 180.0f)
                range.endangle -= 360.0f;
            while (range.endangle < -180.0f)
                range.endangle += 360.0f;
        }
        return 0;
    }
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource) == 152, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource, inittable) == 96, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource::inittable");
namespace NRadEngine { namespace NRadGame {
struct SR14JunctionTouchInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> touchinteract;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14InteractOutputCS> interactoutput;
    ::NRadEngine::C3Vector lockedposparentspace;
    ::NRadEngine::C3Vector openposparentspace;
    unsigned int couldrotlastframe;
    ::NRadEngine::CQuaternion initialori;
    ::NRadEngine::CQuaternion startgrabori;
    ::NRadEngine::CQuaternion startrotationhandori;
    ::NRadEngine::C3Vector localaxis;
    float handlemag;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 notouchnextoutputidx;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI) == 144, "sizeof NRadEngine::NRadGame::SR14JunctionTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, touchinteract) == 8, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, interactoutput) == 24, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, lockedposparentspace) == 40, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::lockedposparentspace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, openposparentspace) == 52, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::openposparentspace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, couldrotlastframe) == 64, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::couldrotlastframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, initialori) == 68, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::initialori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, startgrabori) == 84, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::startgrabori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, startrotationhandori) == 100, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::startrotationhandori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, localaxis) == 116, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::localaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, handlemag) == 128, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::handlemag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, pad) == 132, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI, notouchnextoutputidx) == 136, "offsetof NRadEngine::NRadGame::SR14JunctionTouchInteractCI::notouchnextoutputidx");
namespace NRadEngine { namespace NRadGame {
class CR14JunctionTouchInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14JunctionTouchInteractCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    unsigned __int64 gamepadactivateinput;
protected:
    int InitJunctionTouchInteractCI(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI &, const ::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14JunctionTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14JunctionTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14JunctionTouchInteractCS, SR14JunctionTouchInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14JunctionTouchInteractCD, 2>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14JunctionTouchInteractCD>(*(SncaComponentData::SCombinedData<SR14JunctionTouchInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14JunctionTouchInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14JunctionTouchInteractCD>(*(SncaComponentData::SCombinedData<SR14JunctionTouchInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SResource * p) { data = p; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties> *a0) { properties = a0; }
    CR14JunctionTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14JunctionTouchInteractCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void MoveToOutputInternal(::NRadEngine::NRadGame::SR14JunctionTouchInteractCI &, float);
    void MoveToOutput(::NRadEngine::SCompactPoolHandle, float);
    void UpdateAfterPlayer();
    unsigned int JunctionClosed(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS) == 352, "sizeof NRadEngine::NRadGame::CR14JunctionTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS, inputhandle) == 296, "offsetof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS, gamepadactivateinput) == 344, "offsetof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::gamepadactivateinput");
struct NRadEngine::NRadGame::CR14JunctionTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14JunctionTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCS::MT) == 352, "sizeof NRadEngine::NRadGame::CR14JunctionTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14JunctionTouchInteractCD::SAngleRangeD::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(startangle);
    RAD_INSPECT(endangle);
    RAD_INSPECT(output);
    RAD_INSPECT(pad_);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14JunctionTouchInteractCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14JunctionTouchInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, init, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14JunctionTouchInteractCD::SResource::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
    RAD_INSPECT_TABLE(inittable, "inittable");
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14JunctionTouchInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
#include "engine/libs/input/data/sinputdata.h"

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14JunctionTouchInteractCS::JunctionClosed(SCompactPoolHandle h) const
{
    const SR14JunctionTouchInteractCI &ci = components.Get(h);
    const SR14JunctionTouchInteractCD::SInitData &init = data->inittable[ci.dataidx];
    const CLocalComponentHandle<CTransformCS> transform = ci.touchinteract.ComponentSystem<CR14TouchInteractCS>()->Transform(ci.touchinteract.Component());
    const C3Vector pos = transform.ComponentSystem<CTransformCS>()->ComputeLocalToLevelTransfQ(transform.Component()).T();
    return (pos - init.lockedpos).SquaredMag() <= 0.0004f;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14JunctionTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14JunctionTouchInteract"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
