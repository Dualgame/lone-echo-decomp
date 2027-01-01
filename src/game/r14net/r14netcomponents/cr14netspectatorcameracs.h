#pragma once

#include "engine/libs/numerics/cspring.h"

#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { namespace NRadGame { struct SR14NetCamera; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0> class CSpring; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14NetSpectatorCameraCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14FrisbeeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetTouchInteractCS; }}
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetSpectatorCameraCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetCamera {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::CTableXT<::NRadEngine::COBB> volumes;
    float fovy;
    int priority;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(transform);
        RAD_INSPECT_TABLE(volumes, "volumes");
        RAD_INSPECT(fovy);
        RAD_INSPECT(priority);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCamera) == 104, "sizeof NRadEngine::NRadGame::SR14NetCamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCamera, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetCamera::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCamera, transform) == 8, "offsetof NRadEngine::NRadGame::SR14NetCamera::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCamera, volumes) == 40, "offsetof NRadEngine::NRadGame::SR14NetCamera::volumes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCamera, fovy) == 96, "offsetof NRadEngine::NRadGame::SR14NetCamera::fovy");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCamera, priority) == 100, "offsetof NRadEngine::NRadGame::SR14NetCamera::priority");
namespace NRadEngine { namespace NRadGame {
struct SR14NetSpectatorCameraCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCD");
struct NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetCamera> cameras;
    ::NRadEngine::CTableXT<::NRadEngine::CTransfQ> pancameratransforms;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties) == 200, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties, cameras) == 88, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties::cameras");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties, pancameratransforms) == 144, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties::pancameratransforms");
namespace NRadEngine { namespace NRadGame {
struct SR14NetSpectatorCameraCI {
    struct STeamId {
        STeamId();
        STeamId(unsigned short, unsigned short);
        unsigned int operator==(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId &) const;
        unsigned int operator!=(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId &) const;
        unsigned short teamidx;
        unsigned short teamslot;
    };
    enum EMode : unsigned int { ePoV = 0, eFollow = 1, eLevel = 2, eDisc = 3, eSideFieldCamera = 4 };
    enum EUIState : unsigned short { eUINone = 0, eUIMinimal = 1, eUIFull = 2 };
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EUIState uistate;
    enum EAutoCameraState : int { eBaseWaiting = 0, eBaseLaunch = 1, eBaseLaunchLevelCam = 2, eBaseLaunchPod = 3, eBaseLaunchFollowFirstPerson = 4, eBaseLaunchFollowSecondPerson = 5, eMainGame = 6, eMainGameLaunch = 7, eMainGameUpdate = 8, ePointScore = 9, eRoundEnd = 10, eNone = 11 };
    struct SMainBaseState;
    struct SBaseLaunchState;
    struct STeamId;
    unsigned short dataidx;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId curplayer;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId lastplayer;
    unsigned short curlvlcamera;
    ::NRadEngine::SPad<2> pad_;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EMode lastmode;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EMode curmode;
    float cameratimer;
    float autocamtimer;
    float fovy;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EAutoCameraState autocamstate;
    unsigned int autocameramode;
    unsigned int cameracut;
    float timesinceholdingfrisbee;
    struct SBaseLaunchState {
    public:
        ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EAutoCameraState substate;
        unsigned short randomteampicked;
        ::NRadEngine::SPad<2> pad;
    };
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState baselaunch;
    struct SMainBaseState {
    public:
        unsigned short followplayercount;
        ::NRadEngine::SPad<2> pad;
        unsigned int followcam;
        ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EAutoCameraState substate;
    };
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState mainupdate;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    unsigned __int64 inumbers[10];
    unsigned __int64 iautocamera;
    unsigned __int64 iswitchtopov;
    unsigned __int64 iswitchtofollow;
    unsigned __int64 iswitchtolvl;
    unsigned __int64 iswitchtodisc;
    unsigned __int64 iswitchtosidefieldcamera;
    unsigned __int64 idbgcam;
    unsigned __int64 itoggleuistate;
    unsigned __int64 iteleporttonextlevelcamera;
    unsigned __int64 iteleporttopreviouslevelcamera;
    ::NRadEngine::CTransfQ xform;
    ::NRadEngine::CSpring<::NRadEngine::C3Vector> spring;
    ::NRadEngine::CSpringQ rotspring;
    ::NRadEngine::CSpring<float> cameralen;
    ::NRadEngine::CSpring<float> rotsmoothtime;
    ::NRadEngine::CSpring<float> fovspring;
    unsigned int dbgcamenabled;
    SR14NetSpectatorCameraCI()
        : uistate(eUINone),
          dataidx(0xffff),
          curplayer(),
          lastplayer(),
          pad_(),
          input(),
          iswitchtopov(~0ull),
          iswitchtofollow(~0ull),
          iswitchtolvl(~0ull),
          iswitchtodisc(~0ull),
          iswitchtosidefieldcamera(~0ull),
          idbgcam(~0ull),
          itoggleuistate(~0ull),
          xform(),
          spring(0.0f),
          rotspring(0.0f),
          cameralen(0.0f),
          rotsmoothtime(0.0f),
          dbgcamenabled(0) {
        for (unsigned __int64 i = 0; i < 10; ++i)
            inumbers[i] = ~0ull;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI) == 424, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, uistate) == 0, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::uistate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, dataidx) == 2, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, curplayer) == 4, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::curplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, lastplayer) == 8, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::lastplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, curlvlcamera) == 12, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::curlvlcamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, pad_) == 14, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, lastmode) == 16, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::lastmode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, curmode) == 20, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::curmode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, cameratimer) == 24, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::cameratimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, autocamtimer) == 28, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::autocamtimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, fovy) == 32, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::fovy");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, autocamstate) == 36, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::autocamstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, autocameramode) == 40, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::autocameramode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, cameracut) == 44, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::cameracut");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, timesinceholdingfrisbee) == 48, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::timesinceholdingfrisbee");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, baselaunch) == 52, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::baselaunch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, mainupdate) == 60, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::mainupdate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, input) == 72, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, inumbers) == 88, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::inumbers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iautocamera) == 168, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iautocamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iswitchtopov) == 176, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iswitchtopov");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iswitchtofollow) == 184, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iswitchtofollow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iswitchtolvl) == 192, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iswitchtolvl");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iswitchtodisc) == 200, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iswitchtodisc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iswitchtosidefieldcamera) == 208, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iswitchtosidefieldcamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, idbgcam) == 216, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::idbgcam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, itoggleuistate) == 224, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::itoggleuistate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iteleporttonextlevelcamera) == 232, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iteleporttonextlevelcamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, iteleporttopreviouslevelcamera) == 240, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::iteleporttopreviouslevelcamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, xform) == 248, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::xform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, spring) == 280, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::spring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, rotspring) == 320, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::rotspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, cameralen) == 372, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::cameralen");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, rotsmoothtime) == 388, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::rotsmoothtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, fovspring) == 404, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::fovspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI, dbgcamenabled) == 420, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::dbgcamenabled");
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState) == 12, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState, followplayercount) == 0, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState::followplayercount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState, pad) == 2, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState, followcam) == 4, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState::followcam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState, substate) == 8, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SMainBaseState::substate");
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState) == 8, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState, substate) == 0, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState::substate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState, randomteampicked) == 4, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState::randomteampicked");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState, pad) == 6, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::SBaseLaunchState::pad");
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId) == 4, "sizeof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId, teamidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId::teamidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId, teamslot) == 2, "offsetof NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId::teamslot");
namespace NRadEngine { namespace NRadGame {
class CR14NetSpectatorCameraCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetSpectatorCameraCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CInputCS::MT * inputcs;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14FrisbeeCS> frisbeeh;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetTouchInteractCS> frisbeeneth;
    ::NRadEngine_CncaGameSpace_MT * globalgs;
    unsigned short activecamera;
    ::NRadEngine::SPad<6> pad;
protected:
    int InitSpectatorCameraCI(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &, const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int EnableRemoteHead(::NRadEngine::SActor, unsigned int);
    void EnableRemoteUI(::NRadEngine::SActor, unsigned int);
    void EnableRemoteUI();
    void EnableRemoteHeads();
    void EnableRemoteBodies();
    void HideShowPlayers(const ::NRadEngine::C3Vector &);
    unsigned short FindLevelCamera(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &, const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, const ::NRadEngine::C3Vector &, unsigned short, unsigned int) const;
    float DistancePlayerToDisc(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId, const ::NRadEngine::C3Vector &);
    int ProximityCountToPlayer(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId, float);
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId FindClosestPlayerToDisc(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId &, const ::NRadEngine::C3Vector &, unsigned short) const;
    void EnterStateLogic(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &);
    void SwitchAutoCameraState(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &);
    void ExitCameraMode(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &);
    void UpdateAutoCamera(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties &, ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &, const ::NRadEngine::C3Vector &);
    unsigned int QueryCollision(::NRadEngine::NRadGame::SR14NetSpectatorCameraCI &, const ::NRadEngine::CRay &, float &, ::NRadEngine::C3Vector &, float);
    unsigned int PlayerHoldingFrisbee(const ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::STeamId &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetSpectatorCameraCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetSpectatorCameraCS *> &);
    ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetSpectatorCameraCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetSpectatorCameraCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14NetSpectatorCameraCD>(*(CTableXT<SR14NetSpectatorCameraCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14NetSpectatorCameraCD>(*(CTableXT<SR14NetSpectatorCameraCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties> * p) { datatable = p; }
    CR14NetSpectatorCameraCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetSpectatorCameraCS();
    virtual int Initialize();
    virtual int Shutdown();
    static void EnableSystem(::NRadEngine::CncaGameSpace::MT *);
    static void DisableSystem(::NRadEngine::CncaGameSpace::MT *);
    static void SetSpectatorInVR(::NRadEngine::CncaGameSpace::MT *, unsigned int);
    static unsigned int SystemEnabled();
    void UpdateSpectatorInVR();
    void Update();
    ::NRadEngine::CTransfQ CameraTransform(::NRadEngine::SCompactPoolHandle) const;
    unsigned short SelectedPlayerTeamSlot(::NRadEngine::SCompactPoolHandle) const;
    unsigned short SelectedPlayerTeamId(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EMode CameraMode(::NRadEngine::SCompactPoolHandle) const;
    unsigned short UIState(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS) == 408, "sizeof NRadEngine::NRadGame::CR14NetSpectatorCameraCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, inputcs) == 288, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::inputcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, frisbeeh) == 296, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::frisbeeh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, frisbeeneth) == 344, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::frisbeeneth");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, globalgs) == 392, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::globalgs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, activecamera) == 400, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::activecamera");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS, pad) == 402, "offsetof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::pad");
struct NRadEngine::NRadGame::CR14NetSpectatorCameraCS::MT : public ::NRadEngine::NRadGame::CR14NetSpectatorCameraCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCS::MT) == 408, "sizeof NRadEngine::NRadGame::CR14NetSpectatorCameraCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {

inline SR14NetSpectatorCameraCI::STeamId::STeamId() : teamidx(0xffff), teamslot(0xffff) {}
inline SR14NetSpectatorCameraCI::STeamId::STeamId(unsigned short team, unsigned short slot) : teamidx(team), teamslot(slot) {}
inline unsigned int SR14NetSpectatorCameraCI::STeamId::operator==(const STeamId &rhs) const { return teamidx == rhs.teamidx && teamslot == rhs.teamslot; }
inline unsigned int SR14NetSpectatorCameraCI::STeamId::operator!=(const STeamId &rhs) const { return teamidx != rhs.teamidx || teamslot != rhs.teamslot; }

}}

namespace NRadEngine {
inline NRadEngine::NRadGame::CR14NetSpectatorCameraCS::CR14NetSpectatorCameraCS(const NRadEngine::CComponentSystemInit &init)
    : NRadEngine::CComponentSystem(init), datatable(0), components(), frisbeeh(), frisbeeneth(), pad(0) {}
}
#include "engine/libs/input/data/sinputdata.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetSpectatorCameraCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(inputs, "inputs");
    RAD_INSPECT_TABLE(cameras, "cameras");
    RAD_INSPECT_TABLE(pancameratransforms, "pancameratransforms");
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

#include "game/r14/r14components/cr14frisbeecs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/numerics/ctransf.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetSpectatorCameraCD::SProperties::ComponentType() { return RAD_SYM("R14NetSpectatorCamera"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetSpectatorCameraCS::~CR14NetSpectatorCameraCS() {}
}}
