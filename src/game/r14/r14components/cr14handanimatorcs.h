#pragma once

#include "engine/libs/animation/canimik.h"
#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/clinearramp.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14HandAnimatorCI; }}
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CSpringQ; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPlane; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { namespace NRadGame { struct SFingerContactTask; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HandAnimatorCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame { struct SR14GripSurfaceEstimate; }}
namespace NRadEngine { namespace NRadGame {
struct SR14HandAnimatorCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandAnimatorCD) == 1, "sizeof NRadEngine::NRadGame::SR14HandAnimatorCD");
struct NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SAnimIdData handcontactanim;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties, handcontactanim) == 32, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties::handcontactanim");
namespace NRadEngine { namespace NRadGame {
struct SFingerContactTask {
public:
    const ::NRadEngine::NRadGame::SR14HandAnimatorCI * ci;
    unsigned __int64 arm;
    unsigned __int64 f;
    float startblend;
    float currentblend;
    float dt;
    unsigned int usebvh;
    ::NRadEngine::CFlagsT<unsigned int,1> rayflags;
    ::NRadEngine::CPhId rayfilter;
    ::NRadEngine::CAnimationCS * unsafeanimcs;
    ::NRadEngine::CSpringQ * segmentsprings;
    unsigned int CastRay(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::CRay, float, float &);
    unsigned int TriangleCircleIntersect(::NRadEngine::CPhBody *, unsigned __int64, const ::NRadEngine::CPlane &, const ::NRadEngine::C3Vector &, float, unsigned __int64 &, ::NRadEngine::C3Vector &, unsigned __int64 &, ::NRadEngine::C3Vector &);
    unsigned int TraceSurface(float, float, const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, ::NRadEngine::CQuaternion &, float &, float &);
    void RotateToCollide(unsigned __int64, float, float, const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, ::NRadEngine::CQuaternion &, unsigned int &, unsigned int &);
    void UpdateFingerContacts();
    void UpdateFingerAnimPoses();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SFingerContactTask) == 64, "sizeof NRadEngine::NRadGame::SFingerContactTask");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, ci) == 0, "offsetof NRadEngine::NRadGame::SFingerContactTask::ci");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, arm) == 8, "offsetof NRadEngine::NRadGame::SFingerContactTask::arm");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, f) == 16, "offsetof NRadEngine::NRadGame::SFingerContactTask::f");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, startblend) == 24, "offsetof NRadEngine::NRadGame::SFingerContactTask::startblend");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, currentblend) == 28, "offsetof NRadEngine::NRadGame::SFingerContactTask::currentblend");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, dt) == 32, "offsetof NRadEngine::NRadGame::SFingerContactTask::dt");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, usebvh) == 36, "offsetof NRadEngine::NRadGame::SFingerContactTask::usebvh");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, rayflags) == 40, "offsetof NRadEngine::NRadGame::SFingerContactTask::rayflags");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, rayfilter) == 44, "offsetof NRadEngine::NRadGame::SFingerContactTask::rayfilter");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, unsafeanimcs) == 48, "offsetof NRadEngine::NRadGame::SFingerContactTask::unsafeanimcs");
static_assert(offsetof(::NRadEngine::NRadGame::SFingerContactTask, segmentsprings) == 56, "offsetof NRadEngine::NRadGame::SFingerContactTask::segmentsprings");
namespace NRadEngine { namespace NRadGame {
struct SR14HandAnimatorCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> anim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> model;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> body;
    ::NRadEngine::SAnimAimConstraintParams thumbpistons[2][2];
    unsigned int jointidxs[2][5][3];
    ::NRadEngine::CSpringQ jointsprings[2][5][3];
    ::NRadEngine::CTransfQ handtargets[2];
    unsigned int handjointidxs[2];
    ::NRadEngine::CTransfQ jointbasepose[2][5][3];
    ::NRadEngine::CLinearRamp<float> blendramps[2];
    float blendsmoothin[2];
    float blendsmoothout[2];
    ::NRadEngine::NRadGame::SR14GripSurfaceEstimate surface[2];
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SFingerContactTask> tasks;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset[2];
    void Transfer(::NRadEngine::NRadGame::SR14HandAnimatorCI &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandAnimatorCI) == 3376, "sizeof NRadEngine::NRadGame::SR14HandAnimatorCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, anim) == 8, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, model) == 24, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, body) == 40, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::body");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, thumbpistons) == 56, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::thumbpistons");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, jointidxs) == 200, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::jointidxs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, jointsprings) == 320, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::jointsprings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, handtargets) == 1880, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::handtargets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, handjointidxs) == 1944, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::handjointidxs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, jointbasepose) == 1952, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::jointbasepose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, blendramps) == 2912, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::blendramps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, blendsmoothin) == 2936, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::blendsmoothin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, blendsmoothout) == 2944, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::blendsmoothout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, surface) == 2952, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::surface");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, tasks) == 3192, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::tasks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandAnimatorCI, graboffset) == 3248, "offsetof NRadEngine::NRadGame::SR14HandAnimatorCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14HandAnimatorCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HandAnimatorCI,::NRadEngine::SComponentID> components;
protected:
    int InitHandAnimatorCI(::NRadEngine::NRadGame::SR14HandAnimatorCI &, const ::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HandAnimatorCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HandAnimatorCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HandAnimatorCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HandAnimatorCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HandAnimatorCS * GetST();
    const ::NRadEngine::NRadGame::CR14HandAnimatorCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HandAnimatorCS *> &);
    ::NRadEngine::NRadGame::CR14HandAnimatorCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HandAnimatorCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14HandAnimatorCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HandAnimatorCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HandAnimatorCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HandAnimatorCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14HandAnimatorCD>(*(CTableXT<SR14HandAnimatorCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14HandAnimatorCD>(*(CTableXT<SR14HandAnimatorCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties> * p) { datatable = p; }
    CR14HandAnimatorCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HandAnimatorCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateFingerContacts();
    void UpdateFingerAnimPoses();
    void UpdateThumbPistonAnimPoses();
    void SetBodyComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> &);
    void SetFingerContactBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, float, float, float, float);
    ::NRadEngine::CTransfQ TargetHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    void SetTargetHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::CTransfQ &);
    void SetTargetSurface(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::NRadGame::SR14GripSurfaceEstimate &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandAnimatorCS) == 288, "sizeof NRadEngine::NRadGame::CR14HandAnimatorCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandAnimatorCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14HandAnimatorCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandAnimatorCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14HandAnimatorCS::components");
struct NRadEngine::NRadGame::CR14HandAnimatorCS::MT : public ::NRadEngine::NRadGame::CR14HandAnimatorCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandAnimatorCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14HandAnimatorCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14HandAnimatorCS *CR14HandAnimatorCS::GetST() { return GetSTInternal<CR14HandAnimatorCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14HandAnimatorCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HandAnimatorCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(handcontactanim);
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cmodelcs.h"
#include "game/r14/r14components/cr14bodycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HandAnimatorCD::SProperties::ComponentType() { return RAD_SYM("R14HandAnimator"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
