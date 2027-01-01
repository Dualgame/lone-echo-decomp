#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsHistoryState; }}
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsSimStateEvent; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsSimState; }}
namespace NRadEngine { template <class T0, class T1> class CCallback; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsPredictStep; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsFilterInput; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetPhysicsCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
enum ER14NetPhysicsSynchMode : unsigned int { eStateSynchronization = 0 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsSimState {
public:
    unsigned short ownerframe : 4;
    unsigned short warpframe : 4;
    unsigned short asleep : 1;
    unsigned short usescomphandle : 1;
    unsigned short heldbyowner : 1;
    unsigned short unused : 5;
    ::NRadEngine::SPad<2> pad;
    unsigned short index;
    unsigned short genidx;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::CQuaternion ori;
    ::NRadEngine::C3Vector v;
    ::NRadEngine::C3Vector w;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsSimState) == 60, "sizeof NRadEngine::NRadGame::SR14NetPhysicsSimState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, pad) == 2, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, index) == 4, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::index");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, genidx) == 6, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::genidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, com) == 8, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::com");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, ori) == 20, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::ori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, v) == 36, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimState, w) == 48, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimState::w");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsHistoryState : public ::NRadEngine::CLinkedNode<::NRadEngine::NRadGame::SR14NetPhysicsHistoryState> {
public:
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState simstate;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 recvtime;
    unsigned __int64 sendtime;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::SPad<4> pad2;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState) == 120, "sizeof NRadEngine::NRadGame::SR14NetPhysicsHistoryState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, simstate) == 32, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::simstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, pad) == 92, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, recvtime) == 96, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::recvtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, sendtime) == 104, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::sendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, ownerid) == 112, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsHistoryState, pad2) == 116, "offsetof NRadEngine::NRadGame::SR14NetPhysicsHistoryState::pad2");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsSimStateEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    unsigned int gamespace32;
    unsigned __int64 sendtime;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, ::NRadEngine::NRadGame::SR14NetPhysicsSimState *, unsigned __int64, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent) == 16, "sizeof NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent, ownerid) == 0, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent, gamespace32) == 4, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent::gamespace32");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent, sendtime) == 8, "offsetof NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent::sendtime");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsOwnershipTransfer {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::SActor actor;
    ::NRadEngine::NRadGame::SR14NetUserId from;
    ::NRadEngine::NRadGame::SR14NetUserId to;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer) == 24, "sizeof NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer, actor) == 8, "offsetof NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer, from) == 16, "offsetof NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer::from");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer, to) == 20, "offsetof NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer::to");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsPredictStep {
public:
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState in;
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState out;
    float extraptime;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep) == 124, "sizeof NRadEngine::NRadGame::SR14NetPhysicsPredictStep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep, in) == 0, "offsetof NRadEngine::NRadGame::SR14NetPhysicsPredictStep::in");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep, out) == 60, "offsetof NRadEngine::NRadGame::SR14NetPhysicsPredictStep::out");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep, extraptime) == 120, "offsetof NRadEngine::NRadGame::SR14NetPhysicsPredictStep::extraptime");
typedef ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void> NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void;
static_assert(sizeof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void) == 16, "sizeof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void, self) == 0, "offsetof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void::self");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void, fn) == 8, "offsetof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsPredictStep_void::fn");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsFilterInput {
public:
    const ::NRadEngine::NRadGame::SR14NetPhysicsSimState * state;
    ::NRadEngine::SCompactPoolHandle hcomp;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    unsigned __int64 sendtime;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput) == 24, "sizeof NRadEngine::NRadGame::SR14NetPhysicsFilterInput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput, state) == 0, "offsetof NRadEngine::NRadGame::SR14NetPhysicsFilterInput::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput, hcomp) == 8, "offsetof NRadEngine::NRadGame::SR14NetPhysicsFilterInput::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput, ownerid) == 12, "offsetof NRadEngine::NRadGame::SR14NetPhysicsFilterInput::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput, sendtime) == 16, "offsetof NRadEngine::NRadGame::SR14NetPhysicsFilterInput::sendtime");
typedef ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsFilterInput &,unsigned int> NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int;
static_assert(sizeof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int) == 16, "sizeof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int, self) == 0, "offsetof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int::self");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int, fn) == 8, "offsetof NRadEngine_CCallback_NRadEngine_NRadGame_SR14NetPhysicsFilterInput_unsigned_int::fn");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetPhysicsCD");
struct NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int mode;
    ::NRadEngine::SPad<4> pad;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties, mode) == 32, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties::mode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties, pad) == 36, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPhysicsCI {
public:
    unsigned short dataidx;
    unsigned short ownerframe : 4;
    unsigned short warpframe : 4;
    unsigned short asleep : 1;
    unsigned short nosmooth : 1;
    unsigned short hasr14body : 1;
    unsigned short enabledbg : 1;
    unsigned short enabletimeoffsets : 1;
    unsigned short enableprojblending : 1;
    unsigned short paused : 1;
    unsigned short heldlocal : 1;
    ::NRadEngine::SCompactPoolHandle hmodel;
    ::NRadEngine::SCompactPoolHandle hphysics;
    ::NRadEngine::SCompactPoolHandle hxf;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::C3Vector originalcom;
    ::NRadEngine::C3Vector comerror;
    ::NRadEngine::CQuaternion orierror;
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState blendstartstate;
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState blendprevstate;
    unsigned int blendtointerp;
    float projblendtimer;
    float blendposdur;
    float blendposnextdur;
    float blendveldur;
    float blendvelnextdur;
    float timeoffsetgoal;
    float timeoffsetcurr;
    float timeoffsetprev;
    float maxpredicttime;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 ignoresynctime;
    unsigned __int64 remotetimestamp;
    unsigned __int64 localtimestamp;
    ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void> predictstepcb;
    ::NRadEngine::CLinkedList<::NRadEngine::NRadGame::SR14NetPhysicsHistoryState> * statehistory;
    unsigned __int64 historysize;
    ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsFilterInput &,unsigned int> statefiltercb;
    ::NRadEngine::SPad<4> pad2;
    unsigned int interpdatafound;
    unsigned int interpdatamiss;
    unsigned int extrapdatamiss;
    unsigned __int64 interpmisstotaltime;
    unsigned __int64 extrapmisstotaltime;
    unsigned __int64 interpfoundtotaltime;
    ::NRadEngine::NRadGame::SR14NetPhysicsSimState lastsyncstate;
    float timeoffsetblendspeed;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPhysicsCI) == 400, "sizeof NRadEngine::NRadGame::SR14NetPhysicsCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, hmodel) == 4, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, hphysics) == 8, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, hxf) == 12, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, ownerid) == 16, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, originalcom) == 20, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::originalcom");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, comerror) == 32, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::comerror");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, orierror) == 44, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::orierror");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendstartstate) == 60, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendstartstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendprevstate) == 120, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendprevstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendtointerp) == 180, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendtointerp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, projblendtimer) == 184, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::projblendtimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendposdur) == 188, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendposdur");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendposnextdur) == 192, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendposnextdur");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendveldur) == 196, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendveldur");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, blendvelnextdur) == 200, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::blendvelnextdur");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, timeoffsetgoal) == 204, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::timeoffsetgoal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, timeoffsetcurr) == 208, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::timeoffsetcurr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, timeoffsetprev) == 212, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::timeoffsetprev");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, maxpredicttime) == 216, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::maxpredicttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, pad) == 220, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, ignoresynctime) == 224, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::ignoresynctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, remotetimestamp) == 232, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::remotetimestamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, localtimestamp) == 240, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::localtimestamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, predictstepcb) == 248, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::predictstepcb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, statehistory) == 264, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::statehistory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, historysize) == 272, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::historysize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, statefiltercb) == 280, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::statefiltercb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, pad2) == 296, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::pad2");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, interpdatafound) == 300, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::interpdatafound");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, interpdatamiss) == 304, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::interpdatamiss");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, extrapdatamiss) == 308, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::extrapdatamiss");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, interpmisstotaltime) == 312, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::interpmisstotaltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, extrapmisstotaltime) == 320, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::extrapmisstotaltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, interpfoundtotaltime) == 328, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::interpfoundtotaltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, lastsyncstate) == 336, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::lastsyncstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPhysicsCI, timeoffsetblendspeed) == 396, "offsetof NRadEngine::NRadGame::SR14NetPhysicsCI::timeoffsetblendspeed");
namespace NRadEngine { namespace NRadGame {
class CR14NetPhysicsCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetPhysicsCI,::NRadEngine::SComponentID> components;
    unsigned short *masterownerframes;
    unsigned __int64 mailboxid;
    unsigned __int64 lastsendtime;
    unsigned __int64 lastsendoverflow;
    unsigned __int64 sendintervalhigh;
    unsigned __int64 sendintervallow;
    ::NRadEngine::CModelCS::MT * model;
    ::NRadEngine::CPhysicsCS::MT * physics;
    ::NRadEngine::CTransformCS::MT * xf;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPhysicsHistoryState> historyalloctable;
    ::NRadEngine::CLinkedList<::NRadEngine::NRadGame::SR14NetPhysicsHistoryState> freehistorylist;
    ::NRadEngine::CPhTarget playerphysicstgt;
protected:
    ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState * AddHistoryState(::NRadEngine::NRadGame::SR14NetPhysicsCI &);
    void RemoveHistoryState(::NRadEngine::NRadGame::SR14NetPhysicsCI &, ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState *);
    unsigned int ValidatePhysicsSimState(const ::NRadEngine::NRadGame::SR14NetPhysicsSimState *, unsigned __int64, ::NRadEngine::NRadGame::SR14NetUserId);
    unsigned int ValidatePhysicsSimState2(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &);
    void SimStateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent> &);
    void SimStateCB2(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent> &);
    void UpdateTargetState();
    void ExtrapolateState(::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void>, float, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &);
    void InterpolateState(const ::NRadEngine::NRadGame::SR14NetPhysicsHistoryState &, unsigned __int64, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &) const;
    void ProjectiveVelocityBlend(::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void>, float, float, float, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &, const ::NRadEngine::NRadGame::SR14NetPhysicsSimState &, ::NRadEngine::NRadGame::SR14NetPhysicsSimState &);
    void ClearStaleOwnerHistory(::NRadEngine::NRadGame::SR14NetPhysicsCI &, const ::NRadEngine::NRadGame::SR14NetUserId &, unsigned short);
    void ClearStaleWarpHistory(::NRadEngine::NRadGame::SR14NetPhysicsCI &, unsigned short);
    int InitNetPhysicsCI(::NRadEngine::NRadGame::SR14NetPhysicsCI &, const ::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    float EstimateCollisionTime(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    unsigned __int64 CalcTargetTimeForOffset(const ::NRadEngine::NRadGame::SR14NetPhysicsCI &, float) const;
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14NetPhysicsCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPhysicsCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPhysicsCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NetPhysicsCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPhysicsCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetPhysicsCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetPhysicsCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPhysicsCS *> &);
    ::NRadEngine::NRadGame::CR14NetPhysicsCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetPhysicsCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetPhysicsCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetPhysicsCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14NetPhysicsCD>(*(CTableXT<SR14NetPhysicsCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetPhysicsCD>(*(CTableXT<SR14NetPhysicsCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties> * p) { datatable = p; }
    CR14NetPhysicsCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetPhysicsCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    ::NRadEngine::CPhTarget Target(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetUserId Owner(::NRadEngine::SCompactPoolHandle) const;
    unsigned short OwnerFrame(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsLocallyControlled(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Transferable(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HeldByOwner(::NRadEngine::SCompactPoolHandle) const;
    float Speed(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector SmoothedWorldPosition(::NRadEngine::SCompactPoolHandle) const;
    float PredictionOffset(::NRadEngine::SCompactPoolHandle) const;
    float CurrentTimeOffset(::NRadEngine::SCompactPoolHandle) const;
    float GoalTimeOffset(::NRadEngine::SCompactPoolHandle) const;
    float TimeOffsetBlendSpeed(::NRadEngine::SCompactPoolHandle) const;
    float ServerPing(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsExtrapolating(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsServer() const;
    ::NRadEngine::C3Vector LastAppliedVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LastRecievedVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LastRecievedPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion LastRecievedOri(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 LastRecievedOwnerTime(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetStateHistoryAtTimeOffset(::NRadEngine::SCompactPoolHandle, float) const;
    unsigned short IncrementOwnerFrame(::NRadEngine::SCompactPoolHandle);
    void SetOwner(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14NetUserId, unsigned short);
    void SetOwner(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14NetUserId);
    void SetOwnerLocal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14NetUserId);
    void EnableSmoothing(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EnableDebugging(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EnableProjectiveBlending(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetProjectiveBlendTime(::NRadEngine::SCompactPoolHandle, float, float);
    void EnableTimeOffset(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetTimeOffsetBlendSpeed(::NRadEngine::SCompactPoolHandle, float);
    void SetTimeOffsetGoal(::NRadEngine::SCompactPoolHandle, float);
    void SnapTimeOffset(::NRadEngine::SCompactPoolHandle, float);
    void SetMaxPredictTime(::NRadEngine::SCompactPoolHandle, float);
    void SetPredictStepCB(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &,void>);
    void SetIgnoreSyncMarker(::NRadEngine::SCompactPoolHandle);
    void SetPaused(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetHeldLocal(::NRadEngine::SCompactPoolHandle, unsigned int);
    void ClearIgnoreSyncMarker(::NRadEngine::SCompactPoolHandle);
    void ClearOwnership(::NRadEngine::NRadGame::SR14NetUserId);
    void SetNetStateFilter(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CCallback<::NRadEngine::NRadGame::SR14NetPhysicsFilterInput &,unsigned int>);
    void ExcludePlayerCollision(::NRadEngine::SCompactPoolHandle);
    void DeferredSetOwner(SCompactPoolHandle a1, SR14NetUserId a2) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetOwner, a1, a2);
    }
    void DeferredSetOwnerLocal(SCompactPoolHandle a1, SR14NetUserId a2) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetOwnerLocal, a1, a2);
    }
    void DeferredEnableSmoothing(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetPaused(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetPaused, a0, a1);
    }
    void DeferredEnableProjectiveBlending(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetProjectiveBlendTime(::NRadEngine::SCompactPoolHandle, float, float);
    void DeferredEnableTimeOffset(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetTimeOffsetGoal(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSnapTimeOffset(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetPredictStepCB(SCompactPoolHandle a0, CCallback<SR14NetPhysicsPredictStep &, void> a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, CCallback<SR14NetPhysicsPredictStep &, void>>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetPredictStepCB, a0, a1);
    }
    void DeferredSetMaxPredictTime(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetMaxPredictTime, a0, a1);
    }
    void DeferredSetIgnoreSyncMarker(SCompactPoolHandle a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetPhysicsCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetIgnoreSyncMarker, a1); }
    void DeferredClearOwnership(SR14NetUserId a0) {
        CDeferredMethodQueue::SFunctor1<void, CR14NetPhysicsCS, SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::ClearOwnership, a0);
    }
    void DeferredClearIgnoreSyncMarker(SCompactPoolHandle a0) {
        CDeferredMethodQueue::SFunctor1<void, CR14NetPhysicsCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::ClearIgnoreSyncMarker, a0);
    }
    void DeferredSetNetStateFilter(SCompactPoolHandle a1, CCallback<SR14NetPhysicsFilterInput &, unsigned int> a2) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, CCallback<SR14NetPhysicsFilterInput &, unsigned int> >::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetNetStateFilter, a1, a2);
    }
    void DeferredExcludePlayerCollision(SCompactPoolHandle a1) {
        CDeferredMethodQueue::SFunctor1<void, CR14NetPhysicsCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::ExcludePlayerCollision, a1);
    }
    void DeferredSetTimeOffsetBlendSpeed(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetTimeOffsetBlendSpeed, a0, a1);
    }
    void UpdateBeforePhysics();
    void UpdateAfterPhysics();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPhysicsCS) == 464, "sizeof NRadEngine::NRadGame::CR14NetPhysicsCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, masterownerframes) == 288, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::masterownerframes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, mailboxid) == 296, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::mailboxid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, lastsendtime) == 304, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::lastsendtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, lastsendoverflow) == 312, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::lastsendoverflow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, sendintervalhigh) == 320, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::sendintervalhigh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, sendintervallow) == 328, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::sendintervallow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, model) == 336, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::model");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, physics) == 344, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::physics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, xf) == 352, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::xf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, historyalloctable) == 360, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::historyalloctable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, freehistorylist) == 416, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::freehistorylist");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPhysicsCS, playerphysicstgt) == 440, "offsetof NRadEngine::NRadGame::CR14NetPhysicsCS::playerphysicstgt");
struct NRadEngine::NRadGame::CR14NetPhysicsCS::MT : public ::NRadEngine::NRadGame::CR14NetPhysicsCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPhysicsCS::MT) == 464, "sizeof NRadEngine::NRadGame::CR14NetPhysicsCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14NetPhysicsCS *CR14NetPhysicsCS::GetST() { return GetSTInternal<CR14NetPhysicsCS>(); }
inline SR14NetUserId CR14NetPhysicsCS::Owner(SCompactPoolHandle hcomp) const { return components.Get(hcomp).ownerid; }
inline unsigned short CR14NetPhysicsCS::OwnerFrame(SCompactPoolHandle hcomp) const { return components.Get(hcomp).ownerframe; }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14NetPhysicsCS::EnableSmoothing(SCompactPoolHandle hcomp, unsigned int enable) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    if (ci.nosmooth == enable) {
        if (!enable) {
            ci.comerror = C3Vector::zero;
            ci.orierror = CQuaternion::identity;
        }
        ci.nosmooth = enable ? 0 : 1;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetPhysicsSimStateEvent::TypeId() { return RAD_SYM("SR14NetPhysicsSimStateEvent"); }
}}
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetPhysicsCD::SProperties::SProperties() : mode(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPhysicsCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(mode);
    RAD_INSPECT(pad);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer::TypeId() { return RAD_SYM("SR14NetPhysicsOwnershipTransfer"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent> { enum { value = 2 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetPhysicsSimStateEvent> { enum { value = 0 }; };
}

namespace NRadEngine { namespace NRadGame {
inline void CR14NetPhysicsCS::DeferredEnableTimeOffset(SCompactPoolHandle a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::EnableTimeOffset, a0, a1);
}
inline void CR14NetPhysicsCS::DeferredSetTimeOffsetGoal(SCompactPoolHandle a0, float a1) {
    CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetTimeOffsetGoal, a0, a1);
}
inline void CR14NetPhysicsCS::DeferredSnapTimeOffset(SCompactPoolHandle a0, float a1) {
    CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SnapTimeOffset, a0, a1);
}
inline void CR14NetPhysicsCS::EnableDebugging(SCompactPoolHandle hcomp, unsigned int enable) {
    SR14NetPhysicsCI &ci = components.Get(hcomp);
    ci.enabledbg = enable;
}
}}
#include "engine/libs/components/cphysicscs.h"
namespace NRadEngine { namespace NRadGame {
inline CPhTarget CR14NetPhysicsCS::Target(SCompactPoolHandle hcomp) const { return physics->PrimaryBody(components.Get(hcomp).hphysics); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
inline void CR14NetPhysicsCS::DeferredEnableProjectiveBlending(SCompactPoolHandle a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CR14NetPhysicsCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::EnableProjectiveBlending, a0, a1);
}
inline void CR14NetPhysicsCS::DeferredSetProjectiveBlendTime(SCompactPoolHandle a0, float a1, float a2) {
    CDeferredMethodQueue::SFunctor3<void, CR14NetPhysicsCS, SCompactPoolHandle, float, float>::QueueMethod(__MethodQueue(), this, &CR14NetPhysicsCS::SetProjectiveBlendTime, a0, a1, a2);
}
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14NetPhysicsCS::~CR14NetPhysicsCS() {}
} }

namespace NRadEngine { namespace NRadGame {
inline CR14NetPhysicsCS::CR14NetPhysicsCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), masterownerframes(nullptr), mailboxid((unsigned __int64)-1), model(nullptr), physics(nullptr), xf(nullptr)
{
}
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetPhysicsSimStateEvent::TypeName() { return "SR14NetPhysicsSimStateEvent"; }
inline const SMsgReg<NRadGame::SR14NetPhysicsSimStateEvent> &NRadGame::SR14NetPhysicsSimStateEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetPhysicsSimStateEvent>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPhysicsCD::SProperties::ComponentType() { return RAD_SYM("R14NetPhysics"); }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetPhysicsSimStateEvent::TypeSize() { return 16; }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}
