#pragma once

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sactordata.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { struct SNodeGraph; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CArchiveInstance; }
namespace NRadEngine {
class CActorExchange {
public:
    struct SGameSpaceData {
    public:
        ::NRadEngine::SActorData::SResource actordata;
        ::NRadEngine::CTable<::NRadEngine::CSymbol64> cs;
        ::NRadEngine::CTable<void *> csdata;
        ::NRadEngine::CTable<void *(__cdecl *)(void *)> csdatacloners;
        ::NRadEngine::CTable<void(__cdecl *)(void *)> csdatadestructors;
    };
    struct SActor {
    public:
        ::NRadEngine::SActorGUID from;
        ::NRadEngine::SActorGUID to;
        unsigned short prevactoridx;
        ::NRadEngine::SPad<6> pad_;
        unsigned int transferred;
        ::NRadEngine::CFlagsN<32> inside;
        ::NRadEngine::CFixedTable<unsigned char,32> entered;
        ::NRadEngine::CArchiveInstance * archive;
        static __int64 Compare(const ::NRadEngine::CActorExchange::SActor &, const ::NRadEngine::SActorGUID &);
    };
    static const ::NRadEngine::CSymbol64 kDynamicGameSpaceName;
    ::NRadEngine::CncaGame * game;
    ::NRadEngine::CSymbol64 gamespaces[32];
    ::NRadEngine::CTableXT<::NRadEngine::SNodeGraph> gsnodegraphs[32];
    ::NRadEngine::CTable<::NRadEngine::SNodeGraph const *> nodegraphs;
    ::NRadEngine::CTable<::NRadEngine::CActorExchange::SActor> actors;
    ::NRadEngine::CTable<::NRadEngine::SActorGUID> actorstotransfer;
    ::NRadEngine::CTable<::NRadEngine::SActorGUID> actorstoremove;
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CSymbol64 dyngsname;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> prevdyngsnames;
    ::NRadEngine::CActorExchange::SGameSpaceData * gsdata;
    ::NRadEngine::CTable<::NRadEngine::CActorExchange::SGameSpaceData*> prevgsdata;
    ::NRadEngine::CArchiveResource * dynarchive;
protected:
    ::NRadEngine::CSymbol64 CorrectOwner(const ::NRadEngine::SActorGUID &) const;
    void TransferActor(const ::NRadEngine::SActorGUID &);
    void AddActorToDynamicGameSpace(::NRadEngine::CActorExchange::SActor &);
    void RemoveActorFromDynamicGameSpace(::NRadEngine::CActorExchange::SActor &);
    void RemoveUnusedRecords();
    static void OnGameSpaceLoadedCB(void *, ::NRadEngine::CncaGameSpace *, unsigned int);
    void OnGameSpaceLoaded(::NRadEngine::CncaGameSpace *, unsigned int);
    static void OnGameSpaceUnloadedCB(void *, ::NRadEngine::CSymbol64);
    void OnGameSpaceUnloaded(::NRadEngine::CSymbol64);
    void ExclusiveUpdateTransferActors();
    void ExclusiveUpdateRemoveActors();
    void FlattenNodeGraphs();
public:
    CActorExchange();
    ~CActorExchange();
    void Initialize();
    void Shutdown();
    int SaveLoad(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::CncaGame * Game();
    void SetGame(::NRadEngine::CncaGame *);
    void OnGameSpaceEnabled(::NRadEngine::CncaGameSpace *);
    void OnGameSpaceDisabled(::NRadEngine::CncaGameSpace *);
    unsigned __int64 GamespaceIdx(::NRadEngine::CSymbol64);
    unsigned __int64 AddGamespace(::NRadEngine::CSymbol64);
    unsigned __int64 RemoveGamespace(::NRadEngine::CSymbol64);
    unsigned __int64 ActorIdx(const ::NRadEngine::SActorGUID &);
    unsigned __int64 AddActor(const ::NRadEngine::SActorGUID &);
    unsigned __int64 RemoveActor(const ::NRadEngine::SActorGUID &);
    ::NRadEngine::SActorGUID OriginalGUID(const ::NRadEngine::SActorGUID &) const;
    ::NRadEngine::SActorGUID CurrentGUID(const ::NRadEngine::SActorGUID &) const;
    ::NRadEngine::CSymbol64 Owner(const ::NRadEngine::SActorGUID &) const;
    void TransferActorInside(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorOutside(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorEnterPortal(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorExitPortal(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CActorExchange) == 2424, "sizeof NRadEngine::CActorExchange");
static_assert(offsetof(::NRadEngine::CActorExchange, game) == 0, "offsetof NRadEngine::CActorExchange::game");
static_assert(offsetof(::NRadEngine::CActorExchange, gamespaces) == 8, "offsetof NRadEngine::CActorExchange::gamespaces");
static_assert(offsetof(::NRadEngine::CActorExchange, gsnodegraphs) == 264, "offsetof NRadEngine::CActorExchange::gsnodegraphs");
static_assert(offsetof(::NRadEngine::CActorExchange, nodegraphs) == 2056, "offsetof NRadEngine::CActorExchange::nodegraphs");
static_assert(offsetof(::NRadEngine::CActorExchange, actors) == 2112, "offsetof NRadEngine::CActorExchange::actors");
static_assert(offsetof(::NRadEngine::CActorExchange, actorstotransfer) == 2168, "offsetof NRadEngine::CActorExchange::actorstotransfer");
static_assert(offsetof(::NRadEngine::CActorExchange, actorstoremove) == 2224, "offsetof NRadEngine::CActorExchange::actorstoremove");
static_assert(offsetof(::NRadEngine::CActorExchange, flags) == 2280, "offsetof NRadEngine::CActorExchange::flags");
static_assert(offsetof(::NRadEngine::CActorExchange, dyngsname) == 2288, "offsetof NRadEngine::CActorExchange::dyngsname");
static_assert(offsetof(::NRadEngine::CActorExchange, prevdyngsnames) == 2296, "offsetof NRadEngine::CActorExchange::prevdyngsnames");
static_assert(offsetof(::NRadEngine::CActorExchange, gsdata) == 2352, "offsetof NRadEngine::CActorExchange::gsdata");
static_assert(offsetof(::NRadEngine::CActorExchange, prevgsdata) == 2360, "offsetof NRadEngine::CActorExchange::prevgsdata");
static_assert(offsetof(::NRadEngine::CActorExchange, dynarchive) == 2416, "offsetof NRadEngine::CActorExchange::dynarchive");
static_assert(sizeof(::NRadEngine::CActorExchange::SActor) == 96, "sizeof NRadEngine::CActorExchange::SActor");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, from) == 0, "offsetof NRadEngine::CActorExchange::SActor::from");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, to) == 16, "offsetof NRadEngine::CActorExchange::SActor::to");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, prevactoridx) == 32, "offsetof NRadEngine::CActorExchange::SActor::prevactoridx");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, pad_) == 34, "offsetof NRadEngine::CActorExchange::SActor::pad_");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, transferred) == 40, "offsetof NRadEngine::CActorExchange::SActor::transferred");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, inside) == 44, "offsetof NRadEngine::CActorExchange::SActor::inside");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, entered) == 48, "offsetof NRadEngine::CActorExchange::SActor::entered");
static_assert(offsetof(::NRadEngine::CActorExchange::SActor, archive) == 88, "offsetof NRadEngine::CActorExchange::SActor::archive");
static_assert(sizeof(::NRadEngine::CActorExchange::SGameSpaceData) == 752, "sizeof NRadEngine::CActorExchange::SGameSpaceData");
static_assert(offsetof(::NRadEngine::CActorExchange::SGameSpaceData, actordata) == 0, "offsetof NRadEngine::CActorExchange::SGameSpaceData::actordata");
static_assert(offsetof(::NRadEngine::CActorExchange::SGameSpaceData, cs) == 528, "offsetof NRadEngine::CActorExchange::SGameSpaceData::cs");
static_assert(offsetof(::NRadEngine::CActorExchange::SGameSpaceData, csdata) == 584, "offsetof NRadEngine::CActorExchange::SGameSpaceData::csdata");
static_assert(offsetof(::NRadEngine::CActorExchange::SGameSpaceData, csdatacloners) == 640, "offsetof NRadEngine::CActorExchange::SGameSpaceData::csdatacloners");
static_assert(offsetof(::NRadEngine::CActorExchange::SGameSpaceData, csdatadestructors) == 696, "offsetof NRadEngine::CActorExchange::SGameSpaceData::csdatadestructors");

#include "engine/libs/components/sactor.h"
inline __int64 NRadEngine::CActorExchange::SActor::Compare(const SActor &a, const SActorGUID &b) { return SActorGUID::Compare(a.from, b); }

#include "engine/libs/components/sactor.h"
namespace NRadEngine {
inline unsigned __int64 CActorExchange::GamespaceIdx(CSymbol64 gs) {
    for (unsigned __int64 i = 0; i < 32; ++i) {
        if (gamespaces[i] == gs)
            return i;
    }
    return (unsigned __int64)-1;
}
inline unsigned __int64 CActorExchange::ActorIdx(const SActorGUID &guid) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (actors.BinarySearch<SActor>(guid, idx))
        return idx;
    return (unsigned __int64)-1;
}
inline CSymbol64 CActorExchange::Owner(const SActorGUID &guid) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (!actors.BinarySearch<SActor>(guid, idx))
        return guid.gamespace;
    return actors[idx].to.gamespace;
}
}

inline void NRadEngine::CActorExchange::SetGame(::NRadEngine::CncaGame *a0) { game = a0; }
