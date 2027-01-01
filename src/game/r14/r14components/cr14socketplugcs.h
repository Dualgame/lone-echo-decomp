#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/sr14graboffset.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include <stddef.h>
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14SocketQuery; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { namespace NRadGame { struct SR14SocketPlugCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14SocketQuery {
public:
    enum ESocketRequirements : int { eSyncRequirements = 0, eUnsyncRequirements = 1, eLinkRequirements = 2, eUnlinkRequirements = 3, eInitialLinkRequirements = 4, eNoRequirements = 5 };
    ::NRadEngine::CTransfQ plugworldtf;
    ::NRadEngine::CncaGameSpace::MT * gamespace;
    unsigned __int64 mask;
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::NRadGame::SR14SocketQuery::ESocketRequirements requirements;
    ::NRadEngine::SActor actor;
    float distsqd;
    unsigned int sockettype;
    unsigned short tfindex;
    ::NRadEngine::SPad<2> pad_;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hsocket;
    void Transfer(const ::NRadEngine::NRadGame::SR14SocketQuery &);
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CncaGame &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketQuery) == 128, "sizeof NRadEngine::NRadGame::SR14SocketQuery");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, plugworldtf) == 0, "offsetof NRadEngine::NRadGame::SR14SocketQuery::plugworldtf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, gamespace) == 32, "offsetof NRadEngine::NRadGame::SR14SocketQuery::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, mask) == 40, "offsetof NRadEngine::NRadGame::SR14SocketQuery::mask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, category) == 48, "offsetof NRadEngine::NRadGame::SR14SocketQuery::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, requirements) == 56, "offsetof NRadEngine::NRadGame::SR14SocketQuery::requirements");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, actor) == 60, "offsetof NRadEngine::NRadGame::SR14SocketQuery::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, distsqd) == 68, "offsetof NRadEngine::NRadGame::SR14SocketQuery::distsqd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, sockettype) == 72, "offsetof NRadEngine::NRadGame::SR14SocketQuery::sockettype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, tfindex) == 76, "offsetof NRadEngine::NRadGame::SR14SocketQuery::tfindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, pad_) == 78, "offsetof NRadEngine::NRadGame::SR14SocketQuery::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketQuery, hsocket) == 80, "offsetof NRadEngine::NRadGame::SR14SocketQuery::hsocket");
namespace NRadEngine { namespace NRadGame {
struct SR14SocketPlugCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketPlugCD) == 1, "sizeof NRadEngine::NRadGame::SR14SocketPlugCD");
struct NRadEngine::NRadGame::SR14SocketPlugCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned __int64 mask;
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::CSymbol64 linkevent;
    ::NRadEngine::CSymbol64 linkbyplayerevent;
    ::NRadEngine::CSymbol64 unlinkevent;
    ::NRadEngine::CSymbol64 unlinkbyplayerevent;
    unsigned int startsocketed;
    unsigned int usephysics;
    unsigned int requireholdsockettounlink;
    unsigned int syncusephysicsconstraints;
    float synclerptime;
    float linklerptime;
    float lerpsmoothin;
    float lerpsmoothout;
    float syncswitchmindist;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(mask);
        RAD_INSPECT(category);
        RAD_INSPECT(linkevent);
        RAD_INSPECT(linkbyplayerevent);
        RAD_INSPECT(unlinkevent);
        RAD_INSPECT(unlinkbyplayerevent);
        RAD_INSPECT(startsocketed);
        RAD_INSPECT(usephysics);
        RAD_INSPECT(requireholdsockettounlink);
        RAD_INSPECT(syncusephysicsconstraints);
        RAD_INSPECT(synclerptime);
        RAD_INSPECT(linklerptime);
        RAD_INSPECT(lerpsmoothin);
        RAD_INSPECT(lerpsmoothout);
        RAD_INSPECT(syncswitchmindist);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties) == 120, "sizeof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, mask) == 32, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::mask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, category) == 40, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, linkevent) == 48, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::linkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, linkbyplayerevent) == 56, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::linkbyplayerevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, unlinkevent) == 64, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::unlinkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, unlinkbyplayerevent) == 72, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::unlinkbyplayerevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, startsocketed) == 80, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::startsocketed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, usephysics) == 84, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::usephysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, requireholdsockettounlink) == 88, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::requireholdsockettounlink");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, syncusephysicsconstraints) == 92, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::syncusephysicsconstraints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, synclerptime) == 96, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::synclerptime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, linklerptime) == 100, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::linklerptime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, lerpsmoothin) == 104, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::lerpsmoothin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, lerpsmoothout) == 108, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::lerpsmoothout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, syncswitchmindist) == 112, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::syncswitchmindist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties, pad_) == 116, "offsetof NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14SocketPlugCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 uid;
    unsigned int state;
    unsigned short switched;
    unsigned short linkstate;
    unsigned short socketindex;
    unsigned short prevsocketindex;
    unsigned int sockettype;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hself;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hdetachsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hlinkedsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hclosestsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hsyncsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hpreferredsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hprevioussocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> prevcansyncsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> prevcanlinksocket;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hpower;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> hconstraint;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> touchinteract;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hmysocket;
    float prioritywhenlocked;
    unsigned int exclusionflagswhenlocked;
    ::NRadEngine::CTransfQ lerpworldstart;
    ::NRadEngine::CTransfQ lerpworldend;
    float lerpelapsed;
    ::NRadEngine::CTransfQ savedgraboffset;
    ::NRadEngine::CTransfQ lerplocalstart;
    ::NRadEngine::CTransfQ lerplocalend;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float prevsyncpct;
    unsigned int linkreason;
    float lastmag;
    unsigned int endrumble;
    ::NRadEngine::C3Vector lastsyncposls;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    ::NRadEngine::SComponentEvent rtevents[4];
    ::NRadEngine::NRadGame::SR14SocketQuery query;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    SR14SocketPlugCI();
    int PrepareForLoad(::NRadEngine::NRadGame::CR14SocketPlugCS &, ::NRadEngine::SCompactPoolHandle);
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    void Unlock();
    void Lock(unsigned int);
    void EnableGrabWhenLocked(unsigned int);
    void Transfer(const ::NRadEngine::NRadGame::SR14SocketPlugCI &);
    unsigned int FinishedLinkChange() const;
    unsigned int RestoreGrabOffset() const;
    void SetRestoreGrabOffset(unsigned int);
    unsigned int PrevCanSync() const;
    void SetPrevCanSync(unsigned int);
    unsigned int PrevCanLink() const;
    void SetPrevCanLink(unsigned int);
    unsigned int LinkStartRequired() const;
    void SetLinkStartRequired(unsigned int);
    unsigned int LinkEndRequired() const;
    void SetLinkEndRequired(unsigned int);
    unsigned int UnlinkRequired() const;
    void SetUnlinkRequired(unsigned int);
    unsigned int PreviouslyLinked() const;
    void SetPreviouslyLinked(unsigned int);
    unsigned int Locked() const;
    void SetLocked(unsigned int);
    unsigned int LockedWithPhysics() const;
    void SetLockedWithPhysics(unsigned int);
    unsigned int PullsFromPhysics() const;
    void SetPullsFromPhysics(unsigned int);
    unsigned int LoadingSaveVersion0() const;
    void SetLoadingSaveVersion0(unsigned int);
    unsigned int LoadingSaveGame() const;
    void SetLoadingSaveGame(unsigned int);
    unsigned int NeedsDetach() const;
    void SetNeedsDetach(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketPlugCI) == 1232, "sizeof NRadEngine::NRadGame::SR14SocketPlugCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, uid) == 8, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::uid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, state) == 16, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, switched) == 20, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::switched");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, linkstate) == 22, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::linkstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, socketindex) == 24, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::socketindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, prevsocketindex) == 26, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::prevsocketindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, sockettype) == 28, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::sockettype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hself) == 32, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hdetachsocket) == 80, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hdetachsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hlinkedsocket) == 128, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hlinkedsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hclosestsocket) == 176, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hclosestsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hsyncsocket) == 224, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hsyncsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hpreferredsocket) == 272, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hpreferredsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hprevioussocket) == 320, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hprevioussocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, prevcansyncsocket) == 368, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::prevcansyncsocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, prevcanlinksocket) == 416, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::prevcanlinksocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hpower) == 464, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hphysics) == 480, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, htransform) == 496, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hconstraint) == 512, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hconstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, touchinteract) == 528, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, hmysocket) == 544, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::hmysocket");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, prioritywhenlocked) == 560, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::prioritywhenlocked");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, exclusionflagswhenlocked) == 564, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::exclusionflagswhenlocked");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lerpworldstart) == 568, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lerpworldstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lerpworldend) == 600, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lerpworldend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lerpelapsed) == 632, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lerpelapsed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, savedgraboffset) == 636, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::savedgraboffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lerplocalstart) == 668, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lerplocalstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lerplocalend) == 700, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lerplocalend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, flags) == 732, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, prevsyncpct) == 736, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::prevsyncpct");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, linkreason) == 740, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::linkreason");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lastmag) == 744, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lastmag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, endrumble) == 748, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::endrumble");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, lastsyncposls) == 752, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::lastsyncposls");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, pad_) == 764, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, shakeid) == 768, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::shakeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, rtevents) == 816, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::rtevents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, query) == 1040, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::query");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketPlugCI, graboffset) == 1168, "offsetof NRadEngine::NRadGame::SR14SocketPlugCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14SocketPlugCS : public ::NRadEngine::CComponentSystem {
public:
    enum ER14LinkReason : unsigned int { eLinkedByNone = 0, eLinkedByPlayer = 1, eLinkedByScript = 2, eLinkedByStartup = 3, eLinkedByLoad = 4, eLinkedByEnable = 5 };
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SocketPlugCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    unsigned __int64 respawncbid;
    unsigned int eupdaterequired;
    unsigned int savefileloaded;
    struct SPendingCustomEnableChange {
    public:
        ::NRadEngine::SCompactPoolHandle hpool;
        unsigned int enable;
    };
    ::NRadEngine::CFixedTable16<::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange> updatependingcustomenablechange;
    ::NRadEngine::CTable<::NRadEngine::SCompactPoolHandle> awaitingrelink;
    ::NRadEngine::CTableXT<::NRadEngine::CFixedTable<float,3> > cirumblesamples;
protected:
    void UpdateLink(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, float);
    void UpdateSync(::NRadEngine::NRadGame::SR14SocketPlugCI &, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhBody *, float);
    unsigned int UpdateCanLinkStatus(::NRadEngine::NRadGame::SR14SocketPlugCI &);
    unsigned int UpdateCanSyncStatus(::NRadEngine::NRadGame::SR14SocketPlugCI &);
    unsigned int RestoreGrabOffset(::NRadEngine::NRadGame::SR14SocketPlugCI &, ::NRadEngine::NRadGame::EArm);
    static void SetExclusionRecord(::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> &, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> &, unsigned int);
    void SwitchState(::NRadEngine::NRadGame::SR14SocketPlugCI &, unsigned int);
    int InitSocketPlugCI(::NRadEngine::NRadGame::SR14SocketPlugCI &, const ::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void SendEvent(::NRadEngine::SCompactPoolHandle, unsigned short);
    ::NRadEngine::CFixedTable<float,3> & RumbleSamples(unsigned __int64);
    const ::NRadEngine::CFixedTable<float,3> & RumbleSamples(unsigned __int64) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SocketPlugCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SocketPlugCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SocketPlugCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SocketPlugCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SocketPlugCS * GetST();
    const ::NRadEngine::NRadGame::CR14SocketPlugCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SocketPlugCS *> &);
    ::NRadEngine::NRadGame::CR14SocketPlugCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SocketPlugCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SocketPlugCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SocketPlugCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SocketPlugCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SocketPlugCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14SocketPlugCD>(*(CTableXT<SR14SocketPlugCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SocketPlugCD>(*(CTableXT<SR14SocketPlugCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties> * p) { datatable = p; }
    CR14SocketPlugCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SocketPlugCS();
    virtual int Initialize();
    int InitializeLinks();
    virtual int Shutdown();
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledBeforeComponents();
    virtual int PrepareForLoad();
    unsigned int SocketReadyForRelink(const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> &);
    static void GlobalSocketReadyForRelink(const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> &);
    void Update();
    void UpdateExclusive();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 ComponentName(::NRadEngine::SCompactPoolHandle) const;
    const char * ComponentDisplayName(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Linked(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> & LinkedSocket(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 Mask(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> & ClosestSocket(::NRadEngine::SCompactPoolHandle) const;
    unsigned short ClosestSocketIndex(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> PowerComponent(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UsePhysics(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> PhysicsConstraint(::NRadEngine::SCompactPoolHandle);
    unsigned int FinishedLinkChange(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PullsFromPhysics(::NRadEngine::SCompactPoolHandle) const;
    unsigned int SaveFileLoaded() const;
    unsigned int Link(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS>, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    CFuture<unsigned int> DeferredLink(SCompactPoolHandle hpool, CComponentHandle<CR14SocketCS> htarget, CR14SocketPlugCS::ER14LinkReason reason) {
        return CDeferredMethodQueue::SFunctor3<unsigned int,CR14SocketPlugCS,SCompactPoolHandle,CComponentHandle<CR14SocketCS>,CR14SocketPlugCS::ER14LinkReason>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::Link, hpool, htarget, reason);
    }
    void StartLink(::NRadEngine::SCompactPoolHandle);
    void DeferredStartLink(SCompactPoolHandle hpool) {
        CDeferredMethodQueue::SFunctor1<void, CR14SocketPlugCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::StartLink, hpool);
    }
    void CompleteLink(::NRadEngine::SCompactPoolHandle);
    void DeferredCompleteLink(SCompactPoolHandle hpool) {
        CDeferredMethodQueue::SFunctor1<void, CR14SocketPlugCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::CompleteLink, hpool);
    }
    void Unlink(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    void DeferredUnlink(SCompactPoolHandle component, ER14LinkReason reason) { CDeferredMethodQueue::SFunctor2<void, CR14SocketPlugCS, SCompactPoolHandle, ER14LinkReason>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::Unlink, component, reason); }
    void CompleteUnlink(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    void DeferredCompleteUnlink(SCompactPoolHandle hpool, ER14LinkReason reason) {
        CDeferredMethodQueue::SFunctor2<void, CR14SocketPlugCS, SCompactPoolHandle, ER14LinkReason>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::CompleteUnlink, hpool, reason);
    }
    void EnableGrabWhenLocked(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableGrabWhenLocked(SCompactPoolHandle hpool, unsigned int enable) {
        CDeferredMethodQueue::SFunctor2<void,CR14SocketPlugCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14SocketPlugCS::EnableGrabWhenLocked, hpool, enable);
    }
    void QueueEnableCustomDuringUpdate(::NRadEngine::SCompactPoolHandle, unsigned int);
    void RespawnCB(const ::NRadEngine::NRadGame::CRxRespawnCS::SRespawnParams &);
    void OnRespawn(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    unsigned int State(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ShouldRestoreGrabOffset(::NRadEngine::SCompactPoolHandle) const;
    void QueueRelink(::NRadEngine::SCompactPoolHandle);
    void EmitCanSync(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CanSync"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCannotSync(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CannotSync"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCanLink(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CanLink"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCannotLink(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CannotLink"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinked(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinked"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinkedByPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinkedByPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnUnlinked(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnUnlinked"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnUnlinkedByPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnUnlinkedByPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinkChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinkChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange) == 8, "sizeof ::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange, hpool) == 0, "offsetof ::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange::hpool");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange, enable) == 4, "offsetof ::NRadEngine::NRadGame::CR14SocketPlugCS::SPendingCustomEnableChange::enable");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketPlugCS) == 648, "sizeof NRadEngine::NRadGame::CR14SocketPlugCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, hplayer) == 288, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, rumble) == 336, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, respawncbid) == 384, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::respawncbid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, eupdaterequired) == 392, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::eupdaterequired");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, savefileloaded) == 396, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::savefileloaded");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, updatependingcustomenablechange) == 400, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::updatependingcustomenablechange");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, awaitingrelink) == 536, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::awaitingrelink");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketPlugCS, cirumblesamples) == 592, "offsetof NRadEngine::NRadGame::CR14SocketPlugCS::cirumblesamples");
struct NRadEngine::NRadGame::CR14SocketPlugCS::MT : public ::NRadEngine::NRadGame::CR14SocketPlugCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketPlugCS::MT) == 648, "sizeof NRadEngine::NRadGame::CR14SocketPlugCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14SocketPlugCS *CR14SocketPlugCS::GetST() { return GetSTInternal<CR14SocketPlugCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketPlugCI::FinishedLinkChange() const { return linkstate == 1; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14SocketPlugCD::SProperties::SProperties() {}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
inline CComponentHandle<NRadGame::CR14SocketCS> &NRadGame::CR14SocketPlugCS::LinkedSocket(SCompactPoolHandle hcomp) const { return components.Get(hcomp).hlinkedsocket; }
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketPlugCI::RestoreGrabOffset() const { return flags.True(0x1); }
inline void SR14SocketPlugCI::SetRestoreGrabOffset(unsigned int on) { flags.SetTo(0x1, on); }
inline unsigned int SR14SocketPlugCI::PrevCanSync() const { return flags.True(0x2); }
inline void SR14SocketPlugCI::SetPrevCanSync(unsigned int on) { flags.SetTo(0x2, on); }
inline unsigned int SR14SocketPlugCI::PrevCanLink() const { return flags.True(0x4); }
inline void SR14SocketPlugCI::SetPrevCanLink(unsigned int on) { flags.SetTo(0x4, on); }
inline unsigned int SR14SocketPlugCI::LinkStartRequired() const { return flags.True(0x8); }
inline void SR14SocketPlugCI::SetLinkStartRequired(unsigned int on) { flags.SetTo(0x8, on); }
inline unsigned int SR14SocketPlugCI::LinkEndRequired() const { return flags.True(0x10); }
inline void SR14SocketPlugCI::SetLinkEndRequired(unsigned int on) { flags.SetTo(0x10, on); }
inline unsigned int SR14SocketPlugCI::UnlinkRequired() const { return flags.True(0x20); }
inline void SR14SocketPlugCI::SetUnlinkRequired(unsigned int on) { flags.SetTo(0x20, on); }
inline unsigned int SR14SocketPlugCI::PreviouslyLinked() const { return flags.True(0x40); }
inline void SR14SocketPlugCI::SetPreviouslyLinked(unsigned int on) { flags.SetTo(0x40, on); }
inline unsigned int SR14SocketPlugCI::Locked() const { return flags.True(0x80); }
inline void SR14SocketPlugCI::SetLocked(unsigned int on) { flags.SetTo(0x80, on); }
inline unsigned int SR14SocketPlugCI::LockedWithPhysics() const { return flags.True(0x100); }
inline void SR14SocketPlugCI::SetLockedWithPhysics(unsigned int on) { flags.SetTo(0x100, on); }
inline unsigned int SR14SocketPlugCI::PullsFromPhysics() const { return flags.True(0x200); }
inline unsigned int SR14SocketPlugCI::LoadingSaveVersion0() const { return flags.True(0x400); }
inline void SR14SocketPlugCI::SetLoadingSaveVersion0(unsigned int on) { flags.SetTo(0x400, on); }
inline unsigned int SR14SocketPlugCI::LoadingSaveGame() const { return flags.True(0x800); }
inline void SR14SocketPlugCI::SetLoadingSaveGame(unsigned int on) { flags.SetTo(0x800, on); }
inline unsigned int SR14SocketPlugCI::NeedsDetach() const { return flags.True(0x1000); }
inline void SR14SocketPlugCI::SetNeedsDetach(unsigned int on) { flags.SetTo(0x1000, on); }
inline const char *CR14SocketPlugCS::ActorDisplayName(SCompactPoolHandle hpool) const {
    const SR14SocketPlugCI &ci = components.Get(hpool);
    const SR14SocketPlugCD::SProperties &cd = (*datatable)[ci.dataidx];
    return gamespace->ActorShortDisplayName(cd.lookup.actorid);
}
inline CFixedTable<float, 3> &CR14SocketPlugCS::RumbleSamples(unsigned __int64 dataidx) { RAD_ASSERT(dataidx < datatable->Used()); return cirumblesamples[dataidx]; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14SocketPlugCS::ShouldRestoreGrabOffset(SCompactPoolHandle h) const { return components.Get(h).RestoreGrabOffset(); }
inline unsigned int CR14SocketPlugCS::State(SCompactPoolHandle h) const { return components.Get(h).state; }
inline unsigned int CR14SocketPlugCS::PullsFromPhysics(SCompactPoolHandle h) const { return components.Get(h).PullsFromPhysics(); }
}}

namespace NRadEngine { inline void NRadGame::SR14SocketPlugCI::SetPullsFromPhysics(unsigned int on) { flags.SetTo(0x200, on); } }

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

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
inline unsigned int CR14SocketPlugCS::FinishedLinkChange(SCompactPoolHandle component) const { return components.Get(component).FinishedLinkChange(); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14SocketPlugCS::QueueRelink(SCompactPoolHandle hpool) { awaitingrelink.Grow(hpool); }
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::ComponentType() { return RAD_SYM("R14SocketPlug"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14SocketPlugCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
