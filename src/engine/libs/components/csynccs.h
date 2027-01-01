#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CSyncCS; }
namespace NRadEngine { struct SSyncCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SSyncSetup; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { struct SMatchDirData; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
struct SMatchDirData {
public:
    ::NRadEngine::CSymbol64 refpoint;
    float angleoffset;
    ::NRadEngine::SPad<4> pad_;
    SMatchDirData();
};
}
static_assert(sizeof(::NRadEngine::SMatchDirData) == 16, "sizeof NRadEngine::SMatchDirData");
static_assert(offsetof(::NRadEngine::SMatchDirData, refpoint) == 0, "offsetof NRadEngine::SMatchDirData::refpoint");
static_assert(offsetof(::NRadEngine::SMatchDirData, angleoffset) == 8, "offsetof NRadEngine::SMatchDirData::angleoffset");
static_assert(offsetof(::NRadEngine::SMatchDirData, pad_) == 12, "offsetof NRadEngine::SMatchDirData::pad_");
namespace NRadEngine {
struct SCompromiseData {
public:
    float xz;
    float y;
    float s;
    float rot;
    SCompromiseData(float = 0.0f);
};
}
static_assert(sizeof(::NRadEngine::SCompromiseData) == 16, "sizeof NRadEngine::SCompromiseData");
static_assert(offsetof(::NRadEngine::SCompromiseData, xz) == 0, "offsetof NRadEngine::SCompromiseData::xz");
static_assert(offsetof(::NRadEngine::SCompromiseData, y) == 4, "offsetof NRadEngine::SCompromiseData::y");
static_assert(offsetof(::NRadEngine::SCompromiseData, s) == 8, "offsetof NRadEngine::SCompromiseData::s");
static_assert(offsetof(::NRadEngine::SCompromiseData, rot) == 12, "offsetof NRadEngine::SCompromiseData::rot");
namespace NRadEngine {
struct SSyncSetup {
public:
    ::NRadEngine::CSymbol64 groupname;
    ::NRadEngine::CSymbol64 self;
    ::NRadEngine::CSymbol64 selfjoint;
    ::NRadEngine::CSymbol64 selfrefpoint;
    ::NRadEngine::CSymbol64 selfgamespace;
    ::NRadEngine::SCompromiseData selfpercent;
    ::NRadEngine::CSymbol64 target;
    ::NRadEngine::CSymbol64 targetjoint;
    ::NRadEngine::CSymbol64 targetrefpoint;
    ::NRadEngine::CSymbol64 targetgamespace;
    ::NRadEngine::CTransfQ targettransform;
    ::NRadEngine::SCompromiseData targetpercent;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float time;
    float rotationfirstblendtime;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 orijoint;
    ::NRadEngine::C2Vector xrange;
    ::NRadEngine::C2Vector zrange;
    SSyncSetup();
};
}
static_assert(sizeof(::NRadEngine::SSyncSetup) == 176, "sizeof NRadEngine::SSyncSetup");
static_assert(offsetof(::NRadEngine::SSyncSetup, groupname) == 0, "offsetof NRadEngine::SSyncSetup::groupname");
static_assert(offsetof(::NRadEngine::SSyncSetup, self) == 8, "offsetof NRadEngine::SSyncSetup::self");
static_assert(offsetof(::NRadEngine::SSyncSetup, selfjoint) == 16, "offsetof NRadEngine::SSyncSetup::selfjoint");
static_assert(offsetof(::NRadEngine::SSyncSetup, selfrefpoint) == 24, "offsetof NRadEngine::SSyncSetup::selfrefpoint");
static_assert(offsetof(::NRadEngine::SSyncSetup, selfgamespace) == 32, "offsetof NRadEngine::SSyncSetup::selfgamespace");
static_assert(offsetof(::NRadEngine::SSyncSetup, selfpercent) == 40, "offsetof NRadEngine::SSyncSetup::selfpercent");
static_assert(offsetof(::NRadEngine::SSyncSetup, target) == 56, "offsetof NRadEngine::SSyncSetup::target");
static_assert(offsetof(::NRadEngine::SSyncSetup, targetjoint) == 64, "offsetof NRadEngine::SSyncSetup::targetjoint");
static_assert(offsetof(::NRadEngine::SSyncSetup, targetrefpoint) == 72, "offsetof NRadEngine::SSyncSetup::targetrefpoint");
static_assert(offsetof(::NRadEngine::SSyncSetup, targetgamespace) == 80, "offsetof NRadEngine::SSyncSetup::targetgamespace");
static_assert(offsetof(::NRadEngine::SSyncSetup, targettransform) == 88, "offsetof NRadEngine::SSyncSetup::targettransform");
static_assert(offsetof(::NRadEngine::SSyncSetup, targetpercent) == 120, "offsetof NRadEngine::SSyncSetup::targetpercent");
static_assert(offsetof(::NRadEngine::SSyncSetup, flags) == 136, "offsetof NRadEngine::SSyncSetup::flags");
static_assert(offsetof(::NRadEngine::SSyncSetup, time) == 140, "offsetof NRadEngine::SSyncSetup::time");
static_assert(offsetof(::NRadEngine::SSyncSetup, rotationfirstblendtime) == 144, "offsetof NRadEngine::SSyncSetup::rotationfirstblendtime");
static_assert(offsetof(::NRadEngine::SSyncSetup, pad_) == 148, "offsetof NRadEngine::SSyncSetup::pad_");
static_assert(offsetof(::NRadEngine::SSyncSetup, orijoint) == 152, "offsetof NRadEngine::SSyncSetup::orijoint");
static_assert(offsetof(::NRadEngine::SSyncSetup, xrange) == 160, "offsetof NRadEngine::SSyncSetup::xrange");
static_assert(offsetof(::NRadEngine::SSyncSetup, zrange) == 168, "offsetof NRadEngine::SSyncSetup::zrange");
namespace NRadEngine {
struct SSyncCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SSyncCD) == 1, "sizeof NRadEngine::SSyncCD");
struct NRadEngine::SSyncCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::SSyncCD::SProperties) == 32, "sizeof NRadEngine::SSyncCD::SProperties");
namespace NRadEngine {
struct SSyncCI {
public:
    struct SSyncParticipant;
    struct SSyncJoint;
    struct SSyncJoint {
    public:
        unsigned __int64 refpointindex;
        unsigned int jointindex;
        ::NRadEngine::CFlagsT<unsigned int,1> savedearlyupdate;
        SSyncJoint();
        unsigned int operator==(const ::NRadEngine::SSyncCI::SSyncJoint &) const;
    };
    struct SSyncParticipant {
    public:
        ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> model;
        ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> anim;
        ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> trans;
        ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> phys;
        ::NRadEngine::SSyncCI::SSyncJoint joint;
        ::NRadEngine::SSyncCI::SSyncJoint zerojoint;
        ::NRadEngine::CTransfQ interpfrom;
        ::NRadEngine::CTransfQ pos;
        ::NRadEngine::C3Vector newpos;
        unsigned int usepos;
        SSyncParticipant();
        void SaveEarlyUpdate(::NRadEngine::CSyncCS *);
        void RestoreEarlyUpdate(::NRadEngine::CSyncCS *);
    };
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 groupname;
    ::NRadEngine::SSyncCI::SSyncParticipant self;
    ::NRadEngine::SSyncCI::SSyncParticipant target;
    ::NRadEngine::CTransfQ center;
    ::NRadEngine::SCompromiseData compromisepercent;
    ::NRadEngine::SCompromiseData goalpercent;
    float curtime;
    float goaltimeinv;
    float rotblendtime;
    float rotblendtimeinv;
    ::NRadEngine::CSymbol64 matchdirrefpoint;
    float matchdirtimer;
    float matchdirduration;
    float matchdirstart;
    float matchdirtarget;
    unsigned int SyncTranslation() const;
    void SetSyncTranslation(unsigned int);
    unsigned int SyncRotation() const;
    void SetSyncRotation(unsigned int);
    unsigned int IsPrimary() const;
    void SetIsPrimary(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SSyncCI) == 728, "sizeof NRadEngine::SSyncCI");
static_assert(offsetof(::NRadEngine::SSyncCI, flags) == 0, "offsetof NRadEngine::SSyncCI::flags");
static_assert(offsetof(::NRadEngine::SSyncCI, pad_) == 4, "offsetof NRadEngine::SSyncCI::pad_");
static_assert(offsetof(::NRadEngine::SSyncCI, groupname) == 8, "offsetof NRadEngine::SSyncCI::groupname");
static_assert(offsetof(::NRadEngine::SSyncCI, self) == 16, "offsetof NRadEngine::SSyncCI::self");
static_assert(offsetof(::NRadEngine::SSyncCI, target) == 320, "offsetof NRadEngine::SSyncCI::target");
static_assert(offsetof(::NRadEngine::SSyncCI, center) == 624, "offsetof NRadEngine::SSyncCI::center");
static_assert(offsetof(::NRadEngine::SSyncCI, compromisepercent) == 656, "offsetof NRadEngine::SSyncCI::compromisepercent");
static_assert(offsetof(::NRadEngine::SSyncCI, goalpercent) == 672, "offsetof NRadEngine::SSyncCI::goalpercent");
static_assert(offsetof(::NRadEngine::SSyncCI, curtime) == 688, "offsetof NRadEngine::SSyncCI::curtime");
static_assert(offsetof(::NRadEngine::SSyncCI, goaltimeinv) == 692, "offsetof NRadEngine::SSyncCI::goaltimeinv");
static_assert(offsetof(::NRadEngine::SSyncCI, rotblendtime) == 696, "offsetof NRadEngine::SSyncCI::rotblendtime");
static_assert(offsetof(::NRadEngine::SSyncCI, rotblendtimeinv) == 700, "offsetof NRadEngine::SSyncCI::rotblendtimeinv");
static_assert(offsetof(::NRadEngine::SSyncCI, matchdirrefpoint) == 704, "offsetof NRadEngine::SSyncCI::matchdirrefpoint");
static_assert(offsetof(::NRadEngine::SSyncCI, matchdirtimer) == 712, "offsetof NRadEngine::SSyncCI::matchdirtimer");
static_assert(offsetof(::NRadEngine::SSyncCI, matchdirduration) == 716, "offsetof NRadEngine::SSyncCI::matchdirduration");
static_assert(offsetof(::NRadEngine::SSyncCI, matchdirstart) == 720, "offsetof NRadEngine::SSyncCI::matchdirstart");
static_assert(offsetof(::NRadEngine::SSyncCI, matchdirtarget) == 724, "offsetof NRadEngine::SSyncCI::matchdirtarget");
static_assert(sizeof(::NRadEngine::SSyncCI::SSyncJoint) == 16, "sizeof NRadEngine::SSyncCI::SSyncJoint");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncJoint, refpointindex) == 0, "offsetof NRadEngine::SSyncCI::SSyncJoint::refpointindex");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncJoint, jointindex) == 8, "offsetof NRadEngine::SSyncCI::SSyncJoint::jointindex");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncJoint, savedearlyupdate) == 12, "offsetof NRadEngine::SSyncCI::SSyncJoint::savedearlyupdate");
static_assert(sizeof(::NRadEngine::SSyncCI::SSyncParticipant) == 304, "sizeof NRadEngine::SSyncCI::SSyncParticipant");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, model) == 0, "offsetof NRadEngine::SSyncCI::SSyncParticipant::model");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, anim) == 48, "offsetof NRadEngine::SSyncCI::SSyncParticipant::anim");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, trans) == 96, "offsetof NRadEngine::SSyncCI::SSyncParticipant::trans");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, phys) == 144, "offsetof NRadEngine::SSyncCI::SSyncParticipant::phys");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, joint) == 192, "offsetof NRadEngine::SSyncCI::SSyncParticipant::joint");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, zerojoint) == 208, "offsetof NRadEngine::SSyncCI::SSyncParticipant::zerojoint");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, interpfrom) == 224, "offsetof NRadEngine::SSyncCI::SSyncParticipant::interpfrom");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, pos) == 256, "offsetof NRadEngine::SSyncCI::SSyncParticipant::pos");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, newpos) == 288, "offsetof NRadEngine::SSyncCI::SSyncParticipant::newpos");
static_assert(offsetof(::NRadEngine::SSyncCI::SSyncParticipant, usepos) == 300, "offsetof NRadEngine::SSyncCI::SSyncParticipant::usepos");
namespace NRadEngine {
class CSyncCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SSyncGroup {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CFixedTable<::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>,16> phys;
        ::NRadEngine::CFixedTable<::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>,16> trans;
        ::NRadEngine::CFixedTable<::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS>,16> anim;
        ::NRadEngine::C3Vector savedvel;
        unsigned int savedvelvalid;
        ::NRadEngine::CPhTarget collbody;
        ::NRadEngine::CSymbol64 pushjoint;
        ::NRadEngine::C3Vector attemptedpos;
        ::NRadEngine::SPad<4> pad_;
        SSyncGroup();
        void Reset();
    };
    const ::NRadEngine::CTableXT<::NRadEngine::SSyncCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SSyncCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTableXT<::NRadEngine::CSyncCS::SSyncGroup> syncgroups;
    unsigned __int64 eventlistener;
    ::NRadEngine::CLockFreeQueue<::NRadEngine::CPair<::NRadEngine::SCompactPoolHandle,::NRadEngine::SSyncSetup> > syncqueue;
protected:
    int InitSyncCI(::NRadEngine::SSyncCI &, const ::NRadEngine::SSyncCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    unsigned int IsSyncValid(::NRadEngine::SSyncCI &) const;
    void CalculateCenter(::NRadEngine::SSyncCI &, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &) const;
    void CalculateInterp(::NRadEngine::SSyncCI &, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &) const;
    ::NRadEngine::CTransfQ SyncTransform(const ::NRadEngine::SSyncCI::SSyncParticipant &) const;
    void ComputeSyncToWorldTransform(const ::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CTransfQ &) const;
    void ApplySync(::NRadEngine::SSyncCI &, ::NRadEngine::SSyncCI::SSyncParticipant &, float) const;
    void ApplySync(::NRadEngine::SSyncCI &, float) const;
    void SetupSyncTransforms(::NRadEngine::SSyncCI &) const;
    void SyncCompletion(::NRadEngine::SSyncCI &) const;
    ::NRadEngine::C3Vector GetRefPointDirection(::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CSymbol64);
    void UpdateMatchDir(::NRadEngine::SSyncCI &);
    void ApplyMatchDir(::NRadEngine::SSyncCI::SSyncParticipant &, const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    unsigned int AffectSelf(::NRadEngine::SSyncCI &) const;
    unsigned int AffectTarget(::NRadEngine::SSyncCI &) const;
    void ForceSyncComplete(::NRadEngine::SSyncCI &);
    void ExitSync(::NRadEngine::SSyncCI &);
public:
    void ExitSync(::NRadEngine::SCompactPoolHandle);
protected:
    float GetProgress(::NRadEngine::SSyncCI &) const;
    void QueueSyncCompletion(::NRadEngine::SSyncCI &);
    ::NRadEngine::CSyncCS::SSyncGroup * FindGroup(::NRadEngine::CSymbol64);
    void AddMember(::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CSyncCS::SSyncGroup &);
    void AddMember(::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CSymbol64);
    void RemoveMember(::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CSyncCS::SSyncGroup &);
    void RemoveMember(::NRadEngine::SSyncCI::SSyncParticipant &, ::NRadEngine::CSymbol64);
    void CopySetupParams(::NRadEngine::SSyncCI &, const ::NRadEngine::SSyncSetup &);
    void UpdateComponents();
    void UpdateSyncGroups();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SSyncCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSyncCS::Category_() && a1 == ::NRadEngine::CSyncCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    CDeferredMethodMarker DeferredMethodMarker() const { return gamespace->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CSyncCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CSyncCS::MT *> &);
    ::NRadEngine::CSyncCS * GetST();
    const ::NRadEngine::CSyncCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CSyncCS *> &);
    ::NRadEngine::CSyncCS * UnsafeGetST();
    const ::NRadEngine::CSyncCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SSyncCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SSyncCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SSyncCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SSyncCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SSyncCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSyncCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SSyncCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SSyncCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSyncCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SSyncCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SSyncCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SSyncCD>(*(CTableXT<SSyncCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SSyncCD>(*(CTableXT<SSyncCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SSyncCD::SProperties> *a0) { datatable = a0; }
    CSyncCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CSyncCS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned int HandleEvent(const ::NRadEngine::SComponentEvent &);
    void UpdatePrePhysics();
    void UpdatePostPhysics();
    unsigned int Syncing(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Synced(::NRadEngine::SCompactPoolHandle) const;
    void MatchDirection(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTable<::NRadEngine::SMatchDirData> &, const ::NRadEngine::C3Vector &, float);
    void StartPushOut(::NRadEngine::CSymbol64, ::NRadEngine::C2Vector, ::NRadEngine::C2Vector, ::NRadEngine::CSymbol64);
    void StopPushOut(::NRadEngine::CSymbol64);
    void SyncToTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SSyncSetup);
    void DeferredSyncToTarget(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SSyncSetup &);
    virtual void Translate(const ::NRadEngine::C3Vector &);
    void DeferredStartPushOut(::NRadEngine::CSymbol64, ::NRadEngine::C2Vector, ::NRadEngine::C2Vector, ::NRadEngine::CSymbol64);
    void DeferredStopPushOut(::NRadEngine::CSymbol64);
    void DeferredExitSync(SCompactPoolHandle h) {
        CDeferredMethodQueue::SFunctor1<void, CSyncCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CSyncCS::ExitSync, h);
    }
};
}
static_assert(sizeof(::NRadEngine::CSyncCS) == 696, "sizeof NRadEngine::CSyncCS");
static_assert(offsetof(::NRadEngine::CSyncCS, datatable) == 168, "offsetof NRadEngine::CSyncCS::datatable");
static_assert(offsetof(::NRadEngine::CSyncCS, components) == 176, "offsetof NRadEngine::CSyncCS::components");
static_assert(offsetof(::NRadEngine::CSyncCS, syncgroups) == 288, "offsetof NRadEngine::CSyncCS::syncgroups");
static_assert(offsetof(::NRadEngine::CSyncCS, eventlistener) == 344, "offsetof NRadEngine::CSyncCS::eventlistener");
static_assert(offsetof(::NRadEngine::CSyncCS, syncqueue) == 352, "offsetof NRadEngine::CSyncCS::syncqueue");
static_assert(sizeof(::NRadEngine::CSyncCS::SSyncGroup) == 2400, "sizeof NRadEngine::CSyncCS::SSyncGroup");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, name) == 0, "offsetof NRadEngine::CSyncCS::SSyncGroup::name");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, phys) == 8, "offsetof NRadEngine::CSyncCS::SSyncGroup::phys");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, trans) == 784, "offsetof NRadEngine::CSyncCS::SSyncGroup::trans");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, anim) == 1560, "offsetof NRadEngine::CSyncCS::SSyncGroup::anim");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, savedvel) == 2336, "offsetof NRadEngine::CSyncCS::SSyncGroup::savedvel");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, savedvelvalid) == 2348, "offsetof NRadEngine::CSyncCS::SSyncGroup::savedvelvalid");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, collbody) == 2352, "offsetof NRadEngine::CSyncCS::SSyncGroup::collbody");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, pushjoint) == 2376, "offsetof NRadEngine::CSyncCS::SSyncGroup::pushjoint");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, attemptedpos) == 2384, "offsetof NRadEngine::CSyncCS::SSyncGroup::attemptedpos");
static_assert(offsetof(::NRadEngine::CSyncCS::SSyncGroup, pad_) == 2396, "offsetof NRadEngine::CSyncCS::SSyncGroup::pad_");
struct NRadEngine::CSyncCS::MT : public ::NRadEngine::CSyncCS {
public:
};
static_assert(sizeof(::NRadEngine::CSyncCS::MT) == 696, "sizeof NRadEngine::CSyncCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
inline SCompromiseData::SCompromiseData(float v) : xz(v), y(v), s(v), rot(v) {}
}
namespace NRadEngine {

}
namespace NRadEngine {
inline SSyncSetup::SSyncSetup()
    : groupname(kEmptySymbol)
    , self(kEmptySymbol)
    , selfjoint(kEmptySymbol)
    , selfrefpoint(kEmptySymbol)
    , selfgamespace(CSymbol64(-1LL))
    , selfpercent(0.0f)
    , target(kEmptySymbol)
    , targetjoint(kEmptySymbol)
    , targetrefpoint(kEmptySymbol)
    , targetgamespace(CSymbol64(-1LL))
    , targettransform(C3Vector(0.0f), CQuaternion(), 1.0f)
    , targetpercent(0.0f)
    , flags(0)
    , time(0.0f)
    , rotationfirstblendtime(0.0f)
    , pad_(0)
    , orijoint(CSymbol64(-1LL))
    , xrange(0.0f)
    , zrange(0.0f)
{
}
}
namespace NRadEngine {
inline unsigned int CSyncCS::AffectTarget(SSyncCI &ci) const {
    return (ci.compromisepercent.y < 0.99999988f && ci.goalpercent.y > 1.1920929e-07f) ||
           (ci.compromisepercent.xz < 0.99999988f && ci.goalpercent.xz > 1.1920929e-07f) ||
           (ci.compromisepercent.rot < 0.99999988f && ci.goalpercent.rot > 1.1920929e-07f) ||
           (ci.compromisepercent.s < 0.99999988f && ci.goalpercent.s > 1.1920929e-07f);
}
}

namespace NRadEngine {
}

#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
inline unsigned int CSyncCS::AffectSelf(SSyncCI &ci) const {
    return ci.compromisepercent.y > 1.1920929e-07f || ci.compromisepercent.xz > 1.1920929e-07f || ci.compromisepercent.rot > 1.1920929e-07f ||
           ci.compromisepercent.s > 1.1920929e-07f;
}
inline float CSyncCS::GetProgress(SSyncCI &ci) const {
    if (ci.flags.True(0x800)) {
        float progress = CMath::Clamp(ci.curtime * ci.rotblendtimeinv, 0.0f, 1.0f);
        progress = CMathUtil::accelstep_(progress, 0.0f, 0.5f, 0.5f, 1.0f);
        return progress;
    } else {
        float progress = CMath::Clamp(ci.curtime * ci.goaltimeinv, 0.0f, 1.0f);
        progress = CMathUtil::accelstep_(progress, 0.0f, 0.5f, 0.5f, 1.0f);
        return progress;
    }
}
inline void CSyncCS::QueueSyncCompletion(SSyncCI &ci) { ci.flags.Set(0x400); }
inline void CSyncCS::SSyncGroup::Reset() {
    savedvelvalid = 0;
    name = pushjoint = kEmptySymbol;
    savedvel = attemptedpos = C3Vector::zero;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CSyncCS::Synced(SCompactPoolHandle h) const { return components.Get(h).flags.True(2); }
}

namespace NRadEngine {
inline CSyncCS::~CSyncCS() {}
}

#include "engine/libs/components/canimationcs.h"
namespace NRadEngine {
inline CSyncCS::SSyncGroup::SSyncGroup() : savedvel(0.0f), attemptedpos(0.0f), pad_(0)
{
    Reset();
}
}

namespace NRadEngine {
inline CSyncCS::CSyncCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr), eventlistener((unsigned __int64)-1) {}
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "components/cmodelcs.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SSyncCD::SProperties::SProperties() {}
inline NRadEngine::SSyncCI::SSyncJoint::SSyncJoint() : refpointindex(0xffffffffffffffff), jointindex(0xffffffff), savedearlyupdate(0) {}
inline NRadEngine::SSyncCI::SSyncParticipant::SSyncParticipant() : newpos(0.0f), usepos(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SSyncCD::SProperties::ComponentType() { return RAD_SYM("ncaSync"); }
inline unsigned int NRadEngine::SSyncCI::IsPrimary() const { return flags.True(4096); }
inline void NRadEngine::SSyncCI::SetIsPrimary(unsigned int a0) { flags.SetTo(4096, a0); }
inline void NRadEngine::SSyncCI::SetSyncRotation(unsigned int a0) { flags.SetTo(16384, a0); }
inline void NRadEngine::SSyncCI::SetSyncTranslation(unsigned int a0) { flags.SetTo(8192, a0); }
inline unsigned int NRadEngine::SSyncCI::SyncRotation() const { return flags.True(16384); }
inline unsigned int NRadEngine::SSyncCI::SyncTranslation() const { return flags.True(8192); }

inline void ::NRadEngine::CSyncCS::ExitSync(::NRadEngine::SCompactPoolHandle h) { ExitSync(components.Get(h)); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
