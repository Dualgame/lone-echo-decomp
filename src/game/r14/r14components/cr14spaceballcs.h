#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/animation/data/sanimspecdata.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/smeteredcomponentevent.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14SpaceballCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationCS; }}
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { class CR14BioSporeSpawnerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerFieldSensorCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CLinearBlend; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14SpaceballCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SRealAnimatorUpdate; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { struct SMeteredComponentEvent; }
namespace NRadEngine { namespace NRadGame { struct SUpdateContext; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SpaceballCD : public ::NRadEngine::SncaComponentData {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpaceballCD) == 1, "sizeof NRadEngine::NRadGame::SR14SpaceballCD");
struct NRadEngine::NRadGame::SR14SpaceballCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 staticcollisionname;
    ::NRadEngine::CSymbol64 dynamiccollisionname;
    float maxhealth;
    unsigned int defaultstate;
    ::NRadEngine::SAnimSpecData animspecs[18];
    ::NRadEngine::SActorComponentPair explosionradiation;
    ::NRadEngine::SMeteredComponentEvent eventcystpoppedbyplayer;
    ::NRadEngine::SMeteredComponentEvent eventcystpoppedbyobject;
    ::NRadEngine::SMeteredComponentEvent eventcystpushedplayer;
    ::NRadEngine::SMeteredComponentEvent eventcystregrow;
    ::NRadEngine::CTransfQ initialxf;
    ::NRadEngine::CSymbol64 activelayeralias;
    ::NRadEngine::CSymbol64 aggressivelayeralias;
    ::NRadEngine::CSymbol64 activestemlayeralias;
    ::NRadEngine::CSymbol64 aggressivestemlayeralias;
    float laserdamagerate;
    float laserhealrate;
    float laserrespawntime;
    unsigned int laserradiatesonpop;
    unsigned int laserpushesonpop;
    unsigned int laseremitssporesonpop;
    SProperties() : name(::NRadEngine::CSymbol64((__int64)-1)), staticcollisionname(::NRadEngine::CSymbol64((__int64)-1)), dynamiccollisionname(::NRadEngine::CSymbol64((__int64)-1)), activelayeralias(::NRadEngine::CSymbol64((__int64)-1)), aggressivelayeralias(::NRadEngine::CSymbol64((__int64)-1)), activestemlayeralias(::NRadEngine::CSymbol64((__int64)-1)), aggressivestemlayeralias(::NRadEngine::CSymbol64((__int64)-1)), laserdamagerate(0.0f), laserhealrate(0.0f), laserrespawntime(0.0f), laserradiatesonpop(1), laserpushesonpop(1), laseremitssporesonpop(1) {}
    unsigned int StateLocked() const;
    void SetStateLocked(unsigned int);
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties) == 2016, "sizeof NRadEngine::NRadGame::SR14SpaceballCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, name) == 32, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, staticcollisionname) == 40, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::staticcollisionname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, dynamiccollisionname) == 48, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::dynamiccollisionname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, maxhealth) == 56, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::maxhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, defaultstate) == 60, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::defaultstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, animspecs) == 64, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::animspecs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, explosionradiation) == 1648, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::explosionradiation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, eventcystpoppedbyplayer) == 1672, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::eventcystpoppedbyplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, eventcystpoppedbyobject) == 1736, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::eventcystpoppedbyobject");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, eventcystpushedplayer) == 1800, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::eventcystpushedplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, eventcystregrow) == 1864, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::eventcystregrow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, initialxf) == 1928, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::initialxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, activelayeralias) == 1960, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::activelayeralias");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, aggressivelayeralias) == 1968, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::aggressivelayeralias");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, activestemlayeralias) == 1976, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::activestemlayeralias");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, aggressivestemlayeralias) == 1984, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::aggressivestemlayeralias");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laserdamagerate) == 1992, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laserdamagerate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laserhealrate) == 1996, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laserhealrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laserrespawntime) == 2000, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laserrespawntime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laserradiatesonpop) == 2004, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laserradiatesonpop");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laserpushesonpop) == 2008, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laserpushesonpop");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCD::SProperties, laseremitssporesonpop) == 2012, "offsetof NRadEngine::NRadGame::SR14SpaceballCD::SProperties::laseremitssporesonpop");
namespace NRadEngine { namespace NRadGame {
struct SR14SpaceballCI {
    enum ER14BulbCollision : unsigned __int64 { eNoBulb = 0, eStaticBulb = 1, eDynamicBulb = 2, eInvalidBulb = 3 };
    struct SAnimInfo;
    unsigned __int64 stateindex;
    unsigned __int64 dataidx;
    unsigned int state;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::NRadGame::SR14SpaceballCI::ER14BulbCollision collisionstate;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SpaceballCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RadiationCS> hradiation;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> hanimation;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS> hbiosporespawner;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PowerFieldSensorCS> hsensor;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hxf;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    float hp;
    float timer;
    float pitch;
    float yaw;
    float speed;
    float playerdistsqd;
    float powerdistsqd;
    ::NRadEngine::CTransfQ leveltf;
    ::NRadEngine::C3Vector tfoffset;
    float animprogress;
    float activity;
    ::NRadEngine::C2Vector mateffects;
    unsigned __int64 activechannel;
    unsigned __int64 aggressivechannel;
    unsigned __int64 activestemchannel;
    unsigned __int64 aggressivestemchannel;
    ::NRadEngine::CLinearBlend * pitchblender;
    ::NRadEngine::CLinearBlend * yawblender;
    ::NRadEngine::CLinearBlend * speedblender;
    ::NRadEngine::CSpring<float> yawspring;
    ::NRadEngine::CSpring<float> pitchspring;
    ::NRadEngine::CSpring<float> speedspring;
    struct SAnimInfo {
    public:
        ::NRadEngine::CAnimTreeTarget target;
        ::NRadEngine::CDeferredMethodMarker marker;
        SAnimInfo();
    };
    ::NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo animinfos[18];
    SR14SpaceballCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int Switched() const;
    void SetSwitched(unsigned int);
    unsigned int StateLocked() const;
    void SetStateLocked(unsigned int);
    unsigned int PlayerTriggered() const;
    void SetPlayerTriggered(unsigned int);
    unsigned int PowerChanged() const;
    void SetPowerChanged(unsigned int);
    unsigned int StaticEnabled() const;
    void SetStaticEnabled(unsigned int);
    unsigned int DynamicEnabled() const;
    void SetDynamicEnabled(unsigned int);
    unsigned int PoppedFromLaser() const;
    void SetPoppedFromLaser(unsigned int);
    unsigned int ShouldAim() const;
    void SetShouldAim(unsigned int);
    unsigned int CanTrigger() const;
    void SetCanTrigger(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpaceballCI) == 960, "sizeof NRadEngine::NRadGame::SR14SpaceballCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, stateindex) == 0, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::stateindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, dataidx) == 8, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, state) == 16, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, flags) == 20, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, collisionstate) == 24, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::collisionstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hself) == 32, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hradiation) == 80, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hradiation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hanimation) == 96, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hmodel) == 112, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hbiosporespawner) == 128, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hbiosporespawner");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hsensor) == 144, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hsensor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hxf) == 160, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hphysics) == 176, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, hp) == 192, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::hp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, timer) == 196, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::timer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, pitch) == 200, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::pitch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, yaw) == 204, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::yaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, speed) == 208, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::speed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, playerdistsqd) == 212, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::playerdistsqd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, powerdistsqd) == 216, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::powerdistsqd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, leveltf) == 220, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::leveltf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, tfoffset) == 252, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::tfoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, animprogress) == 264, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::animprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, activity) == 268, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::activity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, mateffects) == 272, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::mateffects");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, activechannel) == 280, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::activechannel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, aggressivechannel) == 288, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::aggressivechannel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, activestemchannel) == 296, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::activestemchannel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, aggressivestemchannel) == 304, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::aggressivestemchannel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, pitchblender) == 312, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::pitchblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, yawblender) == 320, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::yawblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, speedblender) == 328, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::speedblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, yawspring) == 336, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::yawspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, pitchspring) == 352, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::pitchspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, speedspring) == 368, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::speedspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI, animinfos) == 384, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::animinfos");
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo) == 32, "sizeof NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo, target) == 0, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo::target");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo, marker) == 16, "offsetof NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo::marker");
namespace NRadEngine { namespace NRadGame {
class CR14SpaceballCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SpaceballCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::SRealAnimatorUpdate> realanimatordata;
    enum ESpaceballState : int { eUnpowered = 0, ePoweringUp = 1, ePoweringDown = 2, eIdle = 3, eActive = 4, eAgitated = 5, eTriggered = 6, eExploding = 7, eDecaying = 8, eResting = 9, eRegenerating = 10, eStateCount = 11 };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SpaceballCD::SProperties> * datatable;
    ::NRadEngine::CTable<::NRadEngine::SCompactPoolHandle> statetable[11];
    __int64 toprocess[11];
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SMeteredComponentEvent> eventbuffer;
    unsigned __int64 heventcb;
    ::NRadEngine::NRadGame::SUpdateContext * context;
    unsigned __int64 lasered;
protected:
    int InitSpaceballCI(::NRadEngine::NRadGame::SR14SpaceballCI &, const ::NRadEngine::NRadGame::SR14SpaceballCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void UpdateBlenders(float);
    void UpdateSprings(::NRadEngine::NRadGame::SR14SpaceballCI &, float, float, float, float);
    void UpdateUnpowered();
    void UpdatePoweringUp();
    void UpdatePoweringDown();
    void UpdateIdle();
    void UpdateActive();
    void UpdateAgitated();
    void UpdateTriggered();
    void UpdateExploding();
    void UpdateDecaying();
    void UpdateResting();
    void UpdateRegenerating();
    ::NRadEngine::NRadGame::CR14SpaceballCS::ESpaceballState DetermineState(::NRadEngine::NRadGame::SR14SpaceballCI &) const;
    unsigned int SwitchState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SpaceballCS::ESpaceballState, unsigned int);
    unsigned int Energized(const ::NRadEngine::NRadGame::SR14SpaceballCI &) const;
public:
    unsigned int Energized(::NRadEngine::SCompactPoolHandle) const;
protected:
    void PlayAnim(::NRadEngine::NRadGame::SR14SpaceballCI &, unsigned __int64);
    unsigned int AnimAlmostFinished(::NRadEngine::NRadGame::SR14SpaceballCI &, unsigned __int64);
    void FireEvent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void SwitchToCollision(::NRadEngine::NRadGame::SR14SpaceballCI &, ::NRadEngine::NRadGame::SR14SpaceballCI::ER14BulbCollision) const;
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    void GenerateAnimators(::NRadEngine::NRadGame::SR14SpaceballCI &, const ::NRadEngine::NRadGame::SR14SpaceballCD::SProperties &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SpaceballCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SpaceballCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SpaceballCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SpaceballCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SpaceballCS * GetST();
    const ::NRadEngine::NRadGame::CR14SpaceballCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SpaceballCS *> &);
    ::NRadEngine::NRadGame::CR14SpaceballCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SpaceballCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SpaceballCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SpaceballCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SpaceballCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SpaceballCD, 0>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14SpaceballCD>(*(CTableXT<SR14SpaceballCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SpaceballCD>(*(CTableXT<SR14SpaceballCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SpaceballCD::SProperties> * p) { datatable = p; }
    CR14SpaceballCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SpaceballCS() {}
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    ::NRadEngine::C3Vector LocalPosition(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 Count() const;
    unsigned int Alive(::NRadEngine::SCompactPoolHandle) const;
    static ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger QueryDanger(const ::NRadEngine::NRadGame::SMeshHit &);
    void ForceState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SpaceballCS::ESpaceballState, unsigned int);
    void DeferredForceState(SCompactPoolHandle component, CR14SpaceballCS::ESpaceballState state, unsigned int lock) {
        CDeferredMethodQueue::SFunctor3<void,CR14SpaceballCS,SCompactPoolHandle,CR14SpaceballCS::ESpaceballState,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14SpaceballCS::ForceState, component, state, lock);
    }
    void ClearStateLock(::NRadEngine::SCompactPoolHandle);
    void DeferredClearStateLock(SCompactPoolHandle component) { CDeferredMethodQueue::SFunctor1<void, CR14SpaceballCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14SpaceballCS::ClearStateLock, component); }
    void Pop(::NRadEngine::SCompactPoolHandle);
    void DeferredPop(::NRadEngine::SCompactPoolHandle);
    void Damage(::NRadEngine::SCompactPoolHandle);
    void DeferredDamage(SCompactPoolHandle a1) { CDeferredMethodQueue::SFunctor1<void, CR14SpaceballCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14SpaceballCS::Damage, a1); }
    void EmitOnCystPoppedByLaser(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnCystPoppedByLaser"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnCystPoppedByPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnCystPoppedByPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnCystPoppedByObject(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnCystPoppedByObject"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnCystPushedPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnCystPushedPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnCystRegrow(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnCystRegrow"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpaceballCS) == 1184, "sizeof NRadEngine::NRadGame::CR14SpaceballCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, components) == 168, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, realanimatordata) == 280, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::realanimatordata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, datatable) == 336, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, statetable) == 344, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::statetable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, toprocess) == 960, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::toprocess");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, hplayernav) == 1048, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, eventbuffer) == 1096, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::eventbuffer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, heventcb) == 1160, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::heventcb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, context) == 1168, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::context");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpaceballCS, lasered) == 1176, "offsetof NRadEngine::NRadGame::CR14SpaceballCS::lasered");
struct NRadEngine::NRadGame::CR14SpaceballCS::MT : public ::NRadEngine::NRadGame::CR14SpaceballCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpaceballCS::MT) == 1184, "sizeof NRadEngine::NRadGame::CR14SpaceballCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14SpaceballCI::SetStateLocked(unsigned int on) { flags.SetTo(2, on); }
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14SpaceballCS::UpdateSprings(SR14SpaceballCI &ci, float dt, float yaw, float pitch, float speed)
{
    ci.yawspring.SetGoal(yaw);
    ci.yawspring.TimeStep(dt);
    ci.yaw = ci.yawspring.Current();
    ci.pitchspring.SetGoal(pitch);
    ci.pitchspring.TimeStep(dt);
    ci.pitch = ci.pitchspring.Current();
    ci.speedspring.SetGoal(speed);
    ci.speedspring.TimeStep(dt);
    ci.speed = ci.speedspring.Current();
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SpaceballCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(name);
    RAD_INSPECT(staticcollisionname);
    RAD_INSPECT(dynamiccollisionname);
    RAD_INSPECT(maxhealth);
    RAD_INSPECT(defaultstate);
    RAD_INSPECT_FLAG(flags, 0x2u, "StateLocked");
    RAD_INSPECT_AS(animspecs[0], "DefaultPose");
    RAD_INSPECT_AS(animspecs[1], "SplitBodyAnim");
    RAD_INSPECT_AS(animspecs[2], "AimAnim");
    RAD_INSPECT_AS(animspecs[3], "IdleAnim");
    RAD_INSPECT_AS(animspecs[4], "ActiveAnim");
    RAD_INSPECT_AS(animspecs[5], "AgitatedAnim");
    RAD_INSPECT_AS(animspecs[6], "ExplodingAnim");
    RAD_INSPECT_AS(animspecs[7], "IdleExplodedAnim");
    RAD_INSPECT_AS(animspecs[8], "RegrowAnim");
    RAD_INSPECT_AS(animspecs[9], "PowerUpAnim");
    RAD_INSPECT_AS(animspecs[10], "PowerDownAnim");
    RAD_INSPECT_AS(animspecs[11], "PoweredDownAnim");
    RAD_INSPECT_AS(animspecs[12], "ExplodePowerDownAnim");
    RAD_INSPECT_AS(animspecs[13], "ExplodingNoFinishAnim");
    RAD_INSPECT_AS(animspecs[14], "RegrowNoFinishAnim");
    RAD_INSPECT_AS(animspecs[15], "PowerUpNoFinishAnim");
    RAD_INSPECT_AS(animspecs[16], "PowerDownNoFinishAnim");
    RAD_INSPECT_AS(animspecs[17], "ExplodePowerDownNoFinishAnim");
    RAD_INSPECT(explosionradiation);
    RAD_INSPECT(eventcystpoppedbyplayer);
    RAD_INSPECT(eventcystpoppedbyobject);
    RAD_INSPECT(eventcystpushedplayer);
    RAD_INSPECT(eventcystregrow);
    RAD_INSPECT_AS(initialxf, "InitialTransform");
    RAD_INSPECT(activelayeralias);
    RAD_INSPECT(aggressivelayeralias);
    RAD_INSPECT(activestemlayeralias);
    RAD_INSPECT(aggressivestemlayeralias);
    RAD_INSPECT(laserdamagerate);
    RAD_INSPECT(laserhealrate);
    RAD_INSPECT(laserrespawntime);
    RAD_INSPECT(laserradiatesonpop);
    RAD_INSPECT(laserpushesonpop);
    RAD_INSPECT(laseremitssporesonpop);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14SpaceballCS::Alive(SCompactPoolHandle handle) const { return components.Get(handle).state <= 7 ? 1 : 0; }
}}
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14SpaceballCS::Energized(const SR14SpaceballCI &ci) const { RAD_ASSERT(ci.hsensor.Valid());
    return ci.hsensor.Valid() && (lasered == ci.dataidx || ci.hsensor.ComponentSystem<CR14PowerFieldSensorCS>()->HasPower(ci.hsensor.Component()));
}
inline unsigned int CR14SpaceballCS::Energized(SCompactPoolHandle handle) const { return Energized(components.Get(handle)); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SpaceballCD::SProperties::StateLocked() const { return flags.True(2); }
inline unsigned int CR14SpaceballCS::SwitchState(SCompactPoolHandle component, ESpaceballState state, unsigned int force)
{
    SR14SpaceballCI &ci = components.Get(component);
    if (ci.state == (unsigned int)state || (ci.StateLocked() && !force))
        return 0;
    if (force) {
        ci.activity = state != ePoweringDown && state != eUnpowered ? 1.0f : 0.0f;
        ci.SetPowerChanged(1);
    }
    const unsigned __int64 last = statetable[ci.state].Last();
    statetable[ci.state].SwapEntries(last, ci.stateindex);
    components.Get(statetable[ci.state][ci.stateindex]).stateindex = ci.stateindex;
    statetable[ci.state].SetUsed(last);
    statetable[state].Grow(component);
    ci.state = state;
    ci.SetSwitched(1);
    ci.stateindex = statetable[state].Last();
    return 1;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cmodelcs.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14SpaceballCS::ClearStateLock(SCompactPoolHandle hpool) { components.Get(hpool).flags.flags[0] &= ~0x2u; }
inline void CR14SpaceballCS::Damage(SCompactPoolHandle hpool) { lasered = components.Get(hpool).dataidx; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14SpaceballCI::SAnimInfo::SAnimInfo() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SpaceballCD::SProperties::ComponentType() { return RAD_SYM("R14Spaceball"); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::CanTrigger() const { return flags.True(256); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::DynamicEnabled() const { return flags.True(32); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::PlayerTriggered() const { return flags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::PoppedFromLaser() const { return flags.True(64); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::PowerChanged() const { return flags.True(8); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetCanTrigger(unsigned int a0) { flags.SetTo(256, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetDynamicEnabled(unsigned int a0) { flags.SetTo(32, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetPlayerTriggered(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetPoppedFromLaser(unsigned int a0) { flags.SetTo(64, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetPowerChanged(unsigned int a0) { flags.SetTo(8, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetShouldAim(unsigned int a0) { flags.SetTo(128, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetStaticEnabled(unsigned int a0) { flags.SetTo(16, a0); }
inline void NRadEngine::NRadGame::SR14SpaceballCI::SetSwitched(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::ShouldAim() const { return flags.True(128); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::StateLocked() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::StaticEnabled() const { return flags.True(16); }
inline unsigned int NRadEngine::NRadGame::SR14SpaceballCI::Switched() const { return flags.True(1); }

namespace NRadEngine {
inline void NRadGame::CR14SpaceballCS::ForceState(SCompactPoolHandle component, ESpaceballState state, unsigned int lock)
{
    SR14SpaceballCI &ci = components.Get(component);
    SwitchState(component, state, 1);
    if (lock)
        ci.SetStateLocked(1);
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
