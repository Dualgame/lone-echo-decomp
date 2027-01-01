#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { namespace NRadGame { struct SR14FrisbeeCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsPredictStep; }}
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14FrisbeeCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame { struct SR14FrisbeeTweaks; }}
namespace NRadEngine { namespace NRadGame {
struct SR14FrisbeeCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FrisbeeCD) == 1, "sizeof NRadEngine::NRadGame::SR14FrisbeeCD");
struct NRadEngine::NRadGame::SR14FrisbeeCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FrisbeeCD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14FrisbeeCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14FrisbeeCD::SProperties::inputs");
namespace NRadEngine { namespace NRadGame {
struct SR14FrisbeeTweaks {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float aimassitminangle;
    float aimassitmaxangle;
    float aimassitminanglepercent;
    float aimassitmaxanglepercent;
    float frisbeegrabrange;
    float firstslowdownspeed;
    float secondslowdownspeed;
    float startslowdownafter;
    float timetoslowdown;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FrisbeeTweaks) == 40, "sizeof NRadEngine::NRadGame::SR14FrisbeeTweaks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, flags) == 0, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, aimassitminangle) == 4, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::aimassitminangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, aimassitmaxangle) == 8, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::aimassitmaxangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, aimassitminanglepercent) == 12, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::aimassitminanglepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, aimassitmaxanglepercent) == 16, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::aimassitmaxanglepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, frisbeegrabrange) == 20, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::frisbeegrabrange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, firstslowdownspeed) == 24, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::firstslowdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, secondslowdownspeed) == 28, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::secondslowdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, startslowdownafter) == 32, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::startslowdownafter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeTweaks, timetoslowdown) == 36, "offsetof NRadEngine::NRadGame::SR14FrisbeeTweaks::timetoslowdown");
namespace NRadEngine { namespace NRadGame {
struct SDiscState2 {
    struct SAux;
    struct SIntegratedState;
    struct SDerivatives;
    struct SConstantState;
    struct SConstantState {
    public:
        ::NRadEngine::C33Matrix ibody;
        ::NRadEngine::C33Matrix invibody;
        float mass;
        float enablecurveshot;
    };
    ::NRadEngine::NRadGame::SDiscState2::SConstantState cstate;
    struct SDerivatives {
    public:
        ::NRadEngine::C3Vector vel;
        ::NRadEngine::CQuaternion spin;
        ::NRadEngine::C3Vector force;
        ::NRadEngine::C3Vector torque;
        ::NRadEngine::NRadGame::SDiscState2::SDerivatives operator+(const ::NRadEngine::NRadGame::SDiscState2::SDerivatives &) const;
        ::NRadEngine::NRadGame::SDiscState2::SDerivatives operator*(float) const;
    };
    ::NRadEngine::NRadGame::SDiscState2::SDerivatives dstate;
    struct SIntegratedState {
    public:
        ::NRadEngine::C3Vector position;
        ::NRadEngine::CQuaternion ori;
        ::NRadEngine::C3Vector linearmomentum;
        ::NRadEngine::C3Vector angularmomentum;
        ::NRadEngine::NRadGame::SDiscState2::SIntegratedState operator+(const ::NRadEngine::NRadGame::SDiscState2::SDerivatives &) const;
    };
    ::NRadEngine::NRadGame::SDiscState2::SIntegratedState istate;
    struct SAux {
    public:
        float liftstrength;
        float dragstrength;
        ::NRadEngine::C3Vector discforward;
        ::NRadEngine::C3Vector discup;
        ::NRadEngine::C3Vector discright;
        ::NRadEngine::C33Matrix localframe;
        ::NRadEngine::C33Matrix invframe;
        float angleofattack;
    };
    ::NRadEngine::NRadGame::SDiscState2::SAux aux;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState2) == 304, "sizeof NRadEngine::NRadGame::SDiscState2");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2, cstate) == 0, "offsetof NRadEngine::NRadGame::SDiscState2::cstate");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2, dstate) == 80, "offsetof NRadEngine::NRadGame::SDiscState2::dstate");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2, istate) == 132, "offsetof NRadEngine::NRadGame::SDiscState2::istate");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2, aux) == 184, "offsetof NRadEngine::NRadGame::SDiscState2::aux");
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState2::SAux) == 120, "sizeof NRadEngine::NRadGame::SDiscState2::SAux");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, liftstrength) == 0, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::liftstrength");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, dragstrength) == 4, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::dragstrength");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, discforward) == 8, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::discforward");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, discup) == 20, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::discup");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, discright) == 32, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::discright");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, localframe) == 44, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::localframe");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, invframe) == 80, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::invframe");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SAux, angleofattack) == 116, "offsetof NRadEngine::NRadGame::SDiscState2::SAux::angleofattack");
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState2::SIntegratedState) == 52, "sizeof NRadEngine::NRadGame::SDiscState2::SIntegratedState");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SIntegratedState, position) == 0, "offsetof NRadEngine::NRadGame::SDiscState2::SIntegratedState::position");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SIntegratedState, ori) == 12, "offsetof NRadEngine::NRadGame::SDiscState2::SIntegratedState::ori");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SIntegratedState, linearmomentum) == 28, "offsetof NRadEngine::NRadGame::SDiscState2::SIntegratedState::linearmomentum");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SIntegratedState, angularmomentum) == 40, "offsetof NRadEngine::NRadGame::SDiscState2::SIntegratedState::angularmomentum");
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState2::SDerivatives) == 52, "sizeof NRadEngine::NRadGame::SDiscState2::SDerivatives");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SDerivatives, vel) == 0, "offsetof NRadEngine::NRadGame::SDiscState2::SDerivatives::vel");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SDerivatives, spin) == 12, "offsetof NRadEngine::NRadGame::SDiscState2::SDerivatives::spin");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SDerivatives, force) == 28, "offsetof NRadEngine::NRadGame::SDiscState2::SDerivatives::force");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SDerivatives, torque) == 40, "offsetof NRadEngine::NRadGame::SDiscState2::SDerivatives::torque");
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState2::SConstantState) == 80, "sizeof NRadEngine::NRadGame::SDiscState2::SConstantState");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SConstantState, ibody) == 0, "offsetof NRadEngine::NRadGame::SDiscState2::SConstantState::ibody");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SConstantState, invibody) == 36, "offsetof NRadEngine::NRadGame::SDiscState2::SConstantState::invibody");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SConstantState, mass) == 72, "offsetof NRadEngine::NRadGame::SDiscState2::SConstantState::mass");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState2::SConstantState, enablecurveshot) == 76, "offsetof NRadEngine::NRadGame::SDiscState2::SConstantState::enablecurveshot");
namespace NRadEngine { namespace NRadGame {
struct SR14FrisbeeCI {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> tihandle;
    ::NRadEngine::SCompactPoolHandle xfhandle;
    ::NRadEngine::SCompactPoolHandle phhandle;
    ::NRadEngine::SCompactPoolHandle netphhandle;
    ::NRadEngine::SCompactPoolHandle mhandle;
    ::NRadEngine::SCompactPoolHandle ihandle;
    ::NRadEngine::SCompactPoolHandle netihandle;
    ::NRadEngine::CTransfQ originalframe;
    ::NRadEngine::CTransfQ frame;
    ::NRadEngine::C3Vector vel;
    ::NRadEngine::C3Vector angvel;
    float meshtimer;
    float slowdowntimer;
    float startslowdowntimer;
    float originalspeed;
    float timesincelastheld;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned __int64 curveshotbinding;
    ::NRadEngine::NRadGame::SR14FrisbeeTweaks tweaks;
    ::NRadEngine::NRadGame::SDiscState2 discstate;
    unsigned __int64 dataidx;
    unsigned int ColEvtOccurred() const;
    void SetColEvtOccurred(unsigned int);
    unsigned int DiscIntegrationEnabled() const;
    void SetDiscIntegrationEnabled(unsigned int);
    unsigned int GrabbedThisFrame() const;
    void SetGrabbedThisFrame(unsigned int);
    unsigned int Held() const;
    void SetHeld(unsigned int);
    unsigned int ReleasedThisFrame() const;
    void SetReleasedThisFrame(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FrisbeeCI) == 544, "sizeof NRadEngine::NRadGame::SR14FrisbeeCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, tihandle) == 0, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::tihandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, xfhandle) == 48, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::xfhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, phhandle) == 52, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::phhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, netphhandle) == 56, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::netphhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, mhandle) == 60, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::mhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, ihandle) == 64, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::ihandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, netihandle) == 68, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::netihandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, originalframe) == 72, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::originalframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, frame) == 104, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::frame");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, vel) == 136, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::vel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, angvel) == 148, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::angvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, meshtimer) == 160, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::meshtimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, slowdowntimer) == 164, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::slowdowntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, startslowdowntimer) == 168, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::startslowdowntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, originalspeed) == 172, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::originalspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, timesincelastheld) == 176, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::timesincelastheld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, flags) == 180, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, curveshotbinding) == 184, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::curveshotbinding");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, tweaks) == 192, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::tweaks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, discstate) == 232, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::discstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FrisbeeCI, dataidx) == 536, "offsetof NRadEngine::NRadGame::SR14FrisbeeCI::dataidx");
typedef ::NRadEngine::CFixedQueue<unsigned short,4> NRadEngine_CFixedQueue_unsigned_short_4;
namespace NRadEngine {
template <> class CFixedQueue<unsigned short,4> {
public:
    unsigned short data[4];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const unsigned short &);
    unsigned int Dequeue();
    unsigned int Dequeue(unsigned short &);
    void Reset();
    unsigned short & GetFirst();
    const unsigned short & GetFirst() const;
    unsigned short & GetLast();
    const unsigned short & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const unsigned short & GetEntry(unsigned int) const;
    unsigned short & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_unsigned_short_4) == 24, "sizeof NRadEngine_CFixedQueue_unsigned_short_4");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_4, data) == 0, "offsetof NRadEngine_CFixedQueue_unsigned_short_4::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_4, current) == 8, "offsetof NRadEngine_CFixedQueue_unsigned_short_4::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_4, end) == 12, "offsetof NRadEngine_CFixedQueue_unsigned_short_4::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_4, count) == 16, "offsetof NRadEngine_CFixedQueue_unsigned_short_4::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_4, pad) == 20, "offsetof NRadEngine_CFixedQueue_unsigned_short_4::pad");
namespace NRadEngine { namespace NRadGame {
class CR14FrisbeeCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FrisbeeCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14FrisbeeCI,::NRadEngine::SComponentID> components;
    unsigned __int64 collcallback;
    ::NRadEngine::NRadGame::CR14PlayerNavCS::MT * navcs;
    ::NRadEngine::CModelCS::MT * mcs;
    ::NRadEngine::CInputCS::MT * inputcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS::MT * tics;
    ::NRadEngine::NRadGame::CR14NetTouchInteractCS::MT * nettics;
    ::NRadEngine::CTransformCS::MT * xfcs;
    ::NRadEngine::CPhysicsCS::MT * phcs;
    ::NRadEngine::NRadGame::CR14NetPhysicsCS::MT * netphcs;
    ::NRadEngine::SCompactPoolHandle navhandle;
    float updatedt;
    unsigned int dbgreleasedthisframe;
    unsigned int usedbgrelease;
    ::NRadEngine::C3Vector dbgreleasevel;
    ::NRadEngine::C3Vector dbgreleaseangvel;
    ::NRadEngine::CFixedQueue<unsigned short,4> heldqueue;
protected:
    void PredictFutureState(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &);
    ::NRadEngine::CTransfQ PredictRemoteHeldTrans(const ::NRadEngine::NRadGame::SR14FrisbeeCI &);
    int InitFrisbeeCI(::NRadEngine::NRadGame::SR14FrisbeeCI &, const ::NRadEngine::NRadGame::SR14FrisbeeCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void InitialFrisbeeVelocity(::NRadEngine::NRadGame::SR14FrisbeeCI &);
    void SetFrisbeeVelocity(const ::NRadEngine::NRadGame::SR14FrisbeeCI &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    ::NRadEngine::SCompactPoolHandle GetFrisbeeCompFromBody(::NRadEngine::CPhBody *);
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    void SetDiscIntegrationEnabled(::NRadEngine::NRadGame::SR14FrisbeeCI &, unsigned int);
    void RenderDebug();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14FrisbeeCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FrisbeeCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14FrisbeeCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FrisbeeCS::MT *> &);
    ::NRadEngine::NRadGame::CR14FrisbeeCS * GetST();
    const ::NRadEngine::NRadGame::CR14FrisbeeCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FrisbeeCS *> &);
    ::NRadEngine::NRadGame::CR14FrisbeeCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14FrisbeeCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14FrisbeeCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FrisbeeCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14FrisbeeCD>(*(CTableXT<SR14FrisbeeCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14FrisbeeCD>(*(CTableXT<SR14FrisbeeCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FrisbeeCD::SProperties> * p) { datatable = p; }
    CR14FrisbeeCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14FrisbeeCS();
    void PreUpdatePhysics();
    void PreUpdatePhysicsDisc(unsigned int, unsigned int);
    void PostUpdatePhysics();
    unsigned short NumEnabledComps() const;
    ::NRadEngine::SCompactPoolHandle HandleFromCompactIndex(unsigned short) const;
    ::NRadEngine::CTransfQ Transform(unsigned short) const;
    ::NRadEngine::CTransfQ Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetUserId Owner(::NRadEngine::SCompactPoolHandle) const;
    float TimeSinceLastHeld(::NRadEngine::SCompactPoolHandle) const;
    float TimeSinceLastHeldRemote(::NRadEngine::SCompactPoolHandle) const;
    unsigned int AttachedThisFrame(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ReleasedThisFrame(::NRadEngine::SCompactPoolHandle) const;
    float Speed(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector Velocity(::NRadEngine::SCompactPoolHandle) const;
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void ResetAllFrisbees();
    void DeferredResetAllFrisbees();
    void OverrideTweaks(const ::NRadEngine::NRadGame::SR14FrisbeeTweaks &);
    static void GlobalOverrideTweaks(::NRadEngine::CncaGameSpace::MT *, const ::NRadEngine::NRadGame::SR14FrisbeeTweaks &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeCS) == 424, "sizeof NRadEngine::NRadGame::CR14FrisbeeCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, collcallback) == 288, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, navcs) == 296, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::navcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, mcs) == 304, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::mcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, inputcs) == 312, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::inputcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, tics) == 320, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::tics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, nettics) == 328, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::nettics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, xfcs) == 336, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::xfcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, phcs) == 344, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::phcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, netphcs) == 352, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::netphcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, navhandle) == 360, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::navhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, updatedt) == 364, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::updatedt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, dbgreleasedthisframe) == 368, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::dbgreleasedthisframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, usedbgrelease) == 372, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::usedbgrelease");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, dbgreleasevel) == 376, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::dbgreleasevel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, dbgreleaseangvel) == 388, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::dbgreleaseangvel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeCS, heldqueue) == 400, "offsetof NRadEngine::NRadGame::CR14FrisbeeCS::heldqueue");
struct NRadEngine::NRadGame::CR14FrisbeeCS::MT : public ::NRadEngine::NRadGame::CR14FrisbeeCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeCS::MT) == 424, "sizeof NRadEngine::NRadGame::CR14FrisbeeCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
inline unsigned int CFixedQueue<unsigned short,4>::Full() const { return count == 4; }
inline unsigned int CFixedQueue<unsigned short,4>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<unsigned short,4>::GetFirstIndex() const {
    RAD_ASSERT(!IsEmpty());
    return current;
}
inline unsigned int CFixedQueue<unsigned short,4>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < 4);
    if (++curridx == 4)
        curridx = 0;
    if (curridx == end)
        return 0xffffffff;
    else
        return curridx;
}
inline unsigned short &CFixedQueue<unsigned short,4>::GetFirst() {
    RAD_ASSERT(!IsEmpty());
    return data[current];
}
inline unsigned short &CFixedQueue<unsigned short,4>::GetEntry(unsigned int index) {
    RAD_ASSERT(index < 4);
    return data[index];
}
inline void CFixedQueue<unsigned short,4>::Enqueue(const unsigned short &val) {
    RAD_ASSERT_LOG(!Full());
    data[end] = val;
    if (++end == 4)
        end = 0;
    ++count;
}
inline void CFixedQueue<unsigned short,4>::Remove(unsigned int index) {
    RAD_ASSERT(index < 4);
    RAD_ASSERT(!IsEmpty());
    unsigned int curindex = index;
    unsigned int nextindex = GetNextIndex(curindex);
    while (nextindex != 0xffffffff) {
        CMemory::Copy(&data[curindex], &data[nextindex], sizeof(unsigned short));
        curindex = nextindex;
        nextindex = GetNextIndex(nextindex);
    }
    --count;
    if (end > 0)
        --end;
    else
        end = 3;
}
}
namespace NRadEngine { namespace NRadGame {
inline SDiscState2::SDerivatives SDiscState2::SDerivatives::operator+(const SDiscState2::SDerivatives &rhs) const {
    SDerivatives out;
    out.vel = vel + rhs.vel;
    out.spin = CQuaternion(spin + rhs.spin);
    out.force = force + rhs.force;
    out.torque = torque + rhs.torque;
    return out;
}
inline SDiscState2::SDerivatives SDiscState2::SDerivatives::operator*(float s) const {
    SDerivatives out;
    out.vel = vel * s;
    out.spin = spin * s;
    out.force = force * s;
    out.torque = torque * s;
    return out;
}
}}

#include "engine/libs/input/data/sinputdata.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14FrisbeeCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(inputs, "inputs");
    return 0;
}
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FrisbeeCD::SProperties::ComponentType() { return RAD_SYM("R14Frisbee"); }
inline unsigned int NRadEngine::NRadGame::SR14FrisbeeCI::ColEvtOccurred() const { return flags.True(1); }
inline unsigned int NRadEngine::NRadGame::SR14FrisbeeCI::DiscIntegrationEnabled() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14FrisbeeCI::GrabbedThisFrame() const { return flags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14FrisbeeCI::Held() const { return flags.True(8); }
inline unsigned int NRadEngine::NRadGame::SR14FrisbeeCI::ReleasedThisFrame() const { return flags.True(16); }
inline void NRadEngine::NRadGame::SR14FrisbeeCI::SetColEvtOccurred(unsigned int a0) { flags.SetTo(1, a0); }
inline void NRadEngine::NRadGame::SR14FrisbeeCI::SetDiscIntegrationEnabled(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14FrisbeeCI::SetGrabbedThisFrame(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14FrisbeeCI::SetHeld(unsigned int a0) { flags.SetTo(8, a0); }
inline void NRadEngine::NRadGame::SR14FrisbeeCI::SetReleasedThisFrame(unsigned int a0) { flags.SetTo(16, a0); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
