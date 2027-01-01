#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CFixedArray; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipTransferReliable; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipTransferMailbox; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchStateEvent; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipTransferReq; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipGranted; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipDeclined; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTouchOwnershipTransferData; }}
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsFilterInput; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsOwnershipTransfer; }}
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetTouchInteractCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CTransfQ; }
typedef ::NRadEngine::CFixedArray<unsigned short,2> NRadEngine_CFixedArray_unsigned_short_2;
namespace NRadEngine {
template <> class CFixedArray<unsigned short,2> {
public:
    unsigned short entries[2];
    operator ::NRadEngine::CArrayView<unsigned short,2>();
    operator ::NRadEngine::CArrayView<unsigned short const,2>() const;
    operator ::NRadEngine::CArrayView<unsigned short,0>();
    operator ::NRadEngine::CArrayView<unsigned short const,0>() const;
    unsigned int operator==(const ::NRadEngine::CFixedArray<unsigned short,2> &) const;
    unsigned int operator!=(const ::NRadEngine::CFixedArray<unsigned short,2> &) const;
    static unsigned __int64 Count();
    static unsigned __int64 EntrySize();
    static unsigned __int64 Size();
    unsigned short & operator[](unsigned __int64);
    const unsigned short & operator[](unsigned __int64) const;
    unsigned short *Get();
    const unsigned short * Get() const;
    unsigned short *GetEnd();
    const unsigned short * GetEnd() const;
    char *GetString();
    const char * GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned short *begin();
    const unsigned short * begin() const;
    unsigned short *end();
    const unsigned short * end() const;
};
}
static_assert(sizeof(::NRadEngine_CFixedArray_unsigned_short_2) == 4, "sizeof NRadEngine_CFixedArray_unsigned_short_2");
static_assert(offsetof(::NRadEngine_CFixedArray_unsigned_short_2, entries) == 0, "offsetof NRadEngine_CFixedArray_unsigned_short_2::entries");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipTransferData {
public:
    unsigned int gamespace32;
    unsigned short requestid;
    ::NRadEngine::SPad<2> pad;
    ::NRadEngine::NRadGame::SR14NetUserId requestinguser;
    ::NRadEngine::NRadGame::SR14NetUserId newownerid;
    ::NRadEngine::NRadGame::SR14NetUserId prevownerid;
    ::NRadEngine::SCompactPoolHandle hcomp;
    unsigned __int64 peertime;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData) == 32, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, gamespace32) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::gamespace32");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, requestid) == 4, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::requestid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, pad) == 6, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, requestinguser) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::requestinguser");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, newownerid) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::newownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, prevownerid) == 16, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::prevownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, hcomp) == 20, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData, peertime) == 24, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData::peertime");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipTransferReliable {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData data;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable) == 32, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable, data) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable::data");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipTransferMailbox {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData data;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox) == 32, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox, data) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox::data");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchStateEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchStateEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 frame;
    unsigned int gamespace32;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::CFixedArray<unsigned short,2> helditems;
    ::NRadEngine::SPad<4> pad;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchStateEvent) == 24, "sizeof NRadEngine::NRadGame::SR14NetTouchStateEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchStateEvent, frame) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchStateEvent::frame");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchStateEvent, gamespace32) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchStateEvent::gamespace32");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchStateEvent, userid) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchStateEvent::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchStateEvent, helditems) == 16, "offsetof NRadEngine::NRadGame::SR14NetTouchStateEvent::helditems");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchStateEvent, pad) == 20, "offsetof NRadEngine::NRadGame::SR14NetTouchStateEvent::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipTransferReq {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::SCompactPoolHandle hcomp;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq) == 16, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq, ownerid) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq, hcomp) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq::hcomp");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipGranted {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::SCompactPoolHandle hcomp;
    unsigned short ownerframe : 4;
    unsigned short unused : 12;
    unsigned short requestid;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted) == 24, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted, ownerid) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted, hcomp) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted, requestid) == 18, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::requestid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted, pad) == 20, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchOwnershipDeclined {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::SCompactPoolHandle hcomp;
    unsigned short ownerframe;
    unsigned short requestid;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined) == 24, "sizeof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, ownerid) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, hcomp) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, ownerframe) == 16, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::ownerframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, requestid) == 18, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::requestid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined, pad) == 20, "offsetof NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetTouchInteractCD");
struct NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTouchInteractCI {
public:
    enum ETransferState : int { eNone = 1, eWaitingForResponse = 2, eWaitingForPhysicsState = 3, eDeclinePredicted = 4 };
    unsigned short dataidx;
    unsigned short lastownerteamid;
    ::NRadEngine::SCompactPoolHandle hph;
    ::NRadEngine::SCompactPoolHandle hnetph;
    ::NRadEngine::SCompactPoolHandle hti;
    unsigned __int64 possessionstart;
    unsigned int haspossession;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float timesincelastheld;
    float timeheld;
    float ownertime;
    ::NRadEngine::NRadGame::SR14NetUserId lastownerid;
    unsigned __int64 transferpeertime;
    ::NRadEngine::NRadGame::SR14NetTouchInteractCI::ETransferState transferstate;
    unsigned int transferhadpossession;
    unsigned short currtransferid;
    ::NRadEngine::SPad<6> pad;
    unsigned int HeldLastFrame() const;
    void SetHeldLastFrame(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTouchInteractCI) == 72, "sizeof NRadEngine::NRadGame::SR14NetTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, lastownerteamid) == 2, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::lastownerteamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, hph) == 4, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::hph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, hnetph) == 8, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::hnetph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, hti) == 12, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::hti");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, possessionstart) == 16, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::possessionstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, haspossession) == 24, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::haspossession");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, flags) == 28, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, timesincelastheld) == 32, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::timesincelastheld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, timeheld) == 36, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::timeheld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, ownertime) == 40, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::ownertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, lastownerid) == 44, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::lastownerid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, transferpeertime) == 48, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::transferpeertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, transferstate) == 56, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::transferstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, transferhadpossession) == 60, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::transferhadpossession");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, currtransferid) == 64, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::currtransferid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTouchInteractCI, pad) == 66, "offsetof NRadEngine::NRadGame::SR14NetTouchInteractCI::pad");
namespace NRadEngine { namespace NRadGame {
class CR14NetTouchInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetTouchInteractCI,::NRadEngine::SComponentID> components;
    unsigned __int64 mailboxid;
    unsigned __int64 transfermailboxid;
    unsigned __int64 lastrecvdframe[15];
    unsigned __int64 lastsendtime;
    unsigned __int64 lastsendoverflow;
    unsigned __int64 sendinterval;
    unsigned __int64 forcesendframes;
    ::NRadEngine::CPhysicsCS::MT * physics;
    ::NRadEngine::NRadGame::CR14NetPhysicsCS::MT * netphysics;
    ::NRadEngine::NRadGame::CR14TouchInteractCS::MT * touch;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    unsigned short transferrequest[15];
    ::NRadEngine::CFixedArray<unsigned short,2> held[15];
    ::NRadEngine::SPad<6> pad;
protected:
    int InitNetTouchInteractCI(::NRadEngine::NRadGame::SR14NetTouchInteractCI &, const ::NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    unsigned int PhContactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    void OwnershipTransferReqReliableCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable> &);
    void OwnershipTransferReqMailboxCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox> &);
    void ProcessTransferRequest(const ::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferData &, const ::NRadEngine::SPeer &);
    unsigned int FilterStateDuringTransfer(::NRadEngine::NRadGame::SR14NetPhysicsFilterInput &);
    void OwnershipTransferReqCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq> &);
    void OwnershipGrantedCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchOwnershipGranted> &);
    void OwnershipDeclinedCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined> &);
    unsigned int OwnershipTransferCB(const ::NRadEngine::NRadGame::SR14NetPhysicsOwnershipTransfer &);
    unsigned int ShouldChangePossession(unsigned int, unsigned int, float, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    void UpdatePossessionState(::NRadEngine::SCompactPoolHandle, unsigned int);
    void TouchStateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTouchStateEvent> &);
    void Detach(::NRadEngine::SCompactPoolHandle);
    unsigned int CanLocalPlayerRequestOwnership(::NRadEngine::SCompactPoolHandle);
    void ExcludePlayerCollision(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14NetTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetTouchInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetTouchInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    CDeferredMethodMarker DeferredMethodMarker() const { return GameSpaceMT()->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NetTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14NetTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetTouchInteractCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetTouchInteractCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NetTouchInteractCD>(*(CTableXT<SR14NetTouchInteractCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetTouchInteractCD>(*(CTableXT<SR14NetTouchInteractCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties> * p) { datatable = p; }
    CR14NetTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetTouchInteractCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    ::NRadEngine::CPhTarget PhTarget(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetUserId OwnerID(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SActorGUID OwnerActor(::NRadEngine::SCompactPoolHandle) const;
    unsigned short OwnerTeamID(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Held(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanPlayerMoveObject(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HasNetPhysics(::NRadEngine::SCompactPoolHandle) const;
    float TimeSinceLastHeld(::NRadEngine::SCompactPoolHandle) const;
    float TimeHeld(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LastHeldWorldPosition(::NRadEngine::SCompactPoolHandle) const;
    unsigned short LastOwnerTeamID(::NRadEngine::SCompactPoolHandle) const;
    void TransferOwnershipRequest(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14NetUserId);
    void SetOwnerLocal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14NetUserId);
    void TransferOwnershipToServer(::NRadEngine::SCompactPoolHandle);
    void StripOwnership(::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    static void StripOwnershipGlobal(::NRadEngine::CncaGameSpace *, ::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    void Disconnect(::NRadEngine::NRadGame::SR14NetUserId);
    static void Disconnect(::NRadEngine::CncaGameSpace *, ::NRadEngine::NRadGame::SR14NetUserId);
    void UpdateAfterPlayer();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void DeferredTransferOwnershipRequest(SCompactPoolHandle handle, SR14NetUserId toownerid) {
        CDeferredMethodQueue::SFunctor2<void,CR14NetTouchInteractCS,SCompactPoolHandle,SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetTouchInteractCS::TransferOwnershipRequest, handle, toownerid);
    }
    void DeferredTransferOwnershipToServer(SCompactPoolHandle handle) {
        CDeferredMethodQueue::SFunctor1<void, CR14NetTouchInteractCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14NetTouchInteractCS::TransferOwnershipToServer, handle);
    }
    void EmitOnGrab(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnGrab"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnRelease(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRelease"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnOwnershipDeclined(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnOwnershipDeclined"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractCS) == 624, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, mailboxid) == 288, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::mailboxid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, transfermailboxid) == 296, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::transfermailboxid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, lastrecvdframe) == 304, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::lastrecvdframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, lastsendtime) == 424, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::lastsendtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, lastsendoverflow) == 432, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::lastsendoverflow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, sendinterval) == 440, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::sendinterval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, forcesendframes) == 448, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::forcesendframes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, physics) == 456, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::physics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, netphysics) == 464, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::netphysics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, touch) == 472, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::touch");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, playernav) == 480, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, transferrequest) == 528, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::transferrequest");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, held) == 558, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::held");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTouchInteractCS, pad) == 618, "offsetof NRadEngine::NRadGame::CR14NetTouchInteractCS::pad");
struct NRadEngine::NRadGame::CR14NetTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14NetTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractCS::MT) == 624, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
inline float CR14NetTouchInteractCS::TimeSinceLastHeld(SCompactPoolHandle hcomponent) const { return components.Get(hcomponent).timesincelastheld; }
}}
namespace NRadEngine {
inline unsigned short &CFixedArray<unsigned short,2>::operator[](unsigned __int64 idx) { return entries[idx]; }
inline const unsigned short &CFixedArray<unsigned short,2>::operator[](unsigned __int64 idx) const { return entries[idx]; }
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetTouchInteractCS::HasNetPhysics(SCompactPoolHandle hcomp) const {
    return netphysics && netphysics->IsComponentValid(components.Get(hcomp).hnetph);
}
inline unsigned int SR14NetTouchInteractCI::HeldLastFrame() const { return flags.True(1); }
inline void SR14NetTouchInteractCI::SetHeldLastFrame(unsigned int on) { flags.SetTo(1, on); }
inline SR14NetUserId CR14NetTouchInteractCS::OwnerID(SCompactPoolHandle hcomp) const {
    if (HasNetPhysics(hcomp))
        return netphysics->Owner(components.Get(hcomp).hnetph);
    return SR14NetUserId::kInvalid;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTouchOwnershipDeclined::TypeId() { return RAD_SYM("SR14NetTouchOwnershipDeclined"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTouchOwnershipGranted::TypeId() { return RAD_SYM("SR14NetTouchOwnershipGranted"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTouchOwnershipTransferMailbox::TypeId() { return RAD_SYM("SR14NetTouchOwnershipTransferMailbox"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTouchOwnershipTransferReliable::TypeId() { return RAD_SYM("SR14NetTouchOwnershipTransferReliable"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTouchStateEvent::TypeId() { return RAD_SYM("SR14NetTouchStateEvent"); }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox> { enum { value = 2 }; };
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq::TypeId() { return RAD_SYM("SR14NetTouchOwnershipTransferReq"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetTouchStateEvent> { enum { value = 2 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetTouchOwnershipTransferMailbox> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetTouchStateEvent> { enum { value = 0 }; };
}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14NetTouchInteractCS::LastHeldWorldPosition(SCompactPoolHandle component) const { return touch->LastHeldWorldPosition(components.Get(component).hti); }
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned short CR14NetTouchInteractCS::LastOwnerTeamID(SCompactPoolHandle component) const { return components.Get(component).lastownerteamid; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetTouchInteractCS::CanPlayerMoveObject(SCompactPoolHandle component) const { return touch->CanPlayerMoveObject(components.Get(component).hti); }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14NetTouchInteractCS::CR14NetTouchInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components(), mailboxid((unsigned __int64)-1), netphysics(nullptr), touch(nullptr), playernav(), pad(0) {}
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetTouchOwnershipTransferReliable::TypeName() { return "SR14NetTouchOwnershipTransferReliable"; }
inline const SMsgReg<NRadGame::SR14NetTouchOwnershipTransferReliable> &NRadGame::SR14NetTouchOwnershipTransferReliable::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchOwnershipTransferReliable>::inst; }
inline const char *NRadGame::SR14NetTouchOwnershipTransferMailbox::TypeName() { return "SR14NetTouchOwnershipTransferMailbox"; }
inline const SMsgReg<NRadGame::SR14NetTouchOwnershipTransferMailbox> &NRadGame::SR14NetTouchOwnershipTransferMailbox::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchOwnershipTransferMailbox>::inst; }
inline const char *NRadGame::SR14NetTouchStateEvent::TypeName() { return "SR14NetTouchStateEvent"; }
inline const SMsgReg<NRadGame::SR14NetTouchStateEvent> &NRadGame::SR14NetTouchStateEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchStateEvent>::inst; }
inline const char *NRadGame::SR14NetTouchOwnershipTransferReq::TypeName() { return "SR14NetTouchOwnershipTransferReq"; }
inline const SMsgReg<NRadGame::SR14NetTouchOwnershipTransferReq> &NRadGame::SR14NetTouchOwnershipTransferReq::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchOwnershipTransferReq>::inst; }
inline const char *NRadGame::SR14NetTouchOwnershipGranted::TypeName() { return "SR14NetTouchOwnershipGranted"; }
inline const SMsgReg<NRadGame::SR14NetTouchOwnershipGranted> &NRadGame::SR14NetTouchOwnershipGranted::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchOwnershipGranted>::inst; }
inline const char *NRadGame::SR14NetTouchOwnershipDeclined::TypeName() { return "SR14NetTouchOwnershipDeclined"; }
inline const SMsgReg<NRadGame::SR14NetTouchOwnershipDeclined> &NRadGame::SR14NetTouchOwnershipDeclined::MsgReg() { return SMsgReg<NRadGame::SR14NetTouchOwnershipDeclined>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14NetTouchInteract"); }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchOwnershipDeclined::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchOwnershipGranted::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchOwnershipTransferMailbox::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReliable::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchOwnershipTransferReq::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTouchStateEvent::TypeSize() { return 24; }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetTouchInteractCS::~CR14NetTouchInteractCS() {}
}}
