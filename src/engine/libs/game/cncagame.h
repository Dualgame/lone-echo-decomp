#pragma once

#include "engine/libs/components/ccomponentresourceloadcallbacks.h"
#include "engine/libs/components/ccomponentsystempriorities.h"
#include "engine/libs/components/ccomponentdataregistry.h"
#include "engine/libs/components/sactordata.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/game/cactorexchange.h"
#include "engine/libs/game/cgamesaveload.h"
#include "engine/libs/game/clevelloadset.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/game/sgamesettings.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cassetcontext.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/threading/clockfreequeue.h"
#include "engine/libs/ui2/cui2.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CMainArgs; }
namespace NRadEngine { class CArchiveInstance; }
namespace NRadEngine { class CClock; }
namespace NRadEngine { class CEventReg; }
namespace NRadEngine { class CArchiveLoader; }
namespace NRadEngine { class CGameSaveLoad; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CLevelLoadSet; }
namespace NRadEngine { class CGameSpaceInitFiber; }
namespace NRadEngine { class CGameSpaceShutdownFiber; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CViewerCameraMgr; }
namespace NRadEngine { class CMainArgSyntax; }
namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { struct CncaGameMT; }
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { class CDeferredMethodQueue; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CComponentDataRegistry; }
namespace NRadEngine { class CAssetContext; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CComponentResourceLoadCallbacks; }
namespace NRadEngine { class CComponentSystemPriorities; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { struct SBVHHit; }
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SDynRayQueryResults; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { struct SPhQueryCollisionRequest; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SGameSettings; }
namespace NRadEngine { struct SLevelLoad; }
namespace NRadEngine { struct SNodeGraph; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CUI2; }
namespace NRadEngine {
class CncaGame {
public:
    struct SGameExclusiveUpdate {
    public:
        void *self;
        void (* proxy)(void *);
    };
    struct SLoadGameTask;
    struct SSaveGameTask;
    struct SSaveGameTask {
    public:
        unsigned __int64 size;
        char *savebuff;
        ::NRadEngine::CMemBlock * savebuffer;
    };
    struct SLoadGameTask {
    public:
        ::NRadEngine::CMemBlock * savebuffer;
        char ** uncompressedbuffer;
        unsigned __int64 *uncompressedbufferlen;
    };
    ::NRadEngine::CLockFreeQueue<::NRadEngine::CncaGame::SGameExclusiveUpdate> exclusiveupdatequeue;
    int *displayhandle;
    const char * datadir;
    unsigned __int64 maxdeferredcalls;
    unsigned __int64 methodqueuesize;
    const ::NRadEngine::CMainArgs * args;
    ::NRadEngine::CAssetContext assetcontext;
    ::NRadEngine::CArchiveInstance * gamedataarchive;
    ::NRadEngine::CGlobal<::NRadEngine::CClock,0> clock;
    ::NRadEngine::CGlobal<::NRadEngine::CEventReg,0> eventreg;
    ::NRadEngine::CArchiveLoader * archiveloader;
    ::NRadEngine::CGameSaveLoad * saveload;
    ::NRadEngine::CMapXT<::NRadEngine::CSymbol64,::NRadEngine::CMemBlock> gamespacesavebuffers;
    ::NRadEngine::CFixedStringT<512> pendingsavefilename;
    unsigned __int64 savedframe;
    ::NRadEngine::CncaGame::SSaveGameTask savegametask;
    ::NRadEngine::CncaGame::SLoadGameTask loadgametask;
    char *loadgamebuffer;
    unsigned __int64 loadgamebufferlen;
    ::NRadEngine::TTaskGroup * saveloadtaskgroup;
    void (* saveloadcb)(::NRadEngine::CGameSaveLoad *);
    unsigned int saveloaderror;
    ::NRadEngine::C3Vector pendingtranslationoffset;
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    unsigned __int64 framecount;
    __int64 returncode;
    const char * appname;
    ::NRadEngine::SGameSettings gamesettings;
    ::NRadEngine::CMap<unsigned short,::NRadEngine::TTaskGroup *> updatetaskgroups;
    ::NRadEngine::CSymbol64 startlevel;
    ::NRadEngine::CSet<::NRadEngine::SLevelLoad,::NRadEngine::CTable> levelset;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> alreadyloadedlevels;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> requiredlevels;
    ::NRadEngine::CTableXT<::NRadEngine::CLevelLoadSet> levelsetstack;
    ::NRadEngine::CTable<::NRadEngine::CGameSpaceInitFiber *> gamespaceinit;
    ::NRadEngine::CTable<::NRadEngine::CGameSpaceShutdownFiber *> gamespaceshutdown;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CncaGameSpace *> gamespaces;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CncaGameSpace *> disabledgamespaces;
    ::NRadEngine::CActorExchange actorexchange;
    ::NRadEngine::CGFullScreenEffectSettings mostrecentlevelfssettings;
    ::NRadEngine::CSymbol64 activecheckpointgamespace;
    ::NRadEngine::CSymbol64 activecheckpoint;
    ::NRadEngine::CViewerCameraMgr * viewercammgr;
    ::NRadEngine::CTransfQ prevcamera;
    ::NRadEngine::CUI2 ui2;
    ::NRadEngine::CComponentDataRegistry componentdatareg;
    ::NRadEngine::CComponentResourceLoadCallbacks componentresourceloadcbs;
    ::NRadEngine::CComponentSystemPriorities compsysshutdownpriorities;
    ::NRadEngine::CComponentSystemPriorities compsysenablepriorities;
    ::NRadEngine::CComponentSystemPriorities compsysdisablepriorities;
    ::NRadEngine::CComponentSystemPriorities compsyssaveloadpriorities;
    ::NRadEngine::CDeferredMethodQueue methodqueue;
    unsigned __int64 invokeimmediatecount;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> invokeimmediategamespaces;
    unsigned __int64 minframetimeus;
    volatile __int64 fsfxlockid;
    ::NRadEngine::CSymbol64 fsfxlockedgamespace;
    unsigned int displayidx;
    unsigned int adapteridx;
    unsigned int fswidth;
    unsigned int fsheight;
protected:
    virtual int PreprocessCommandLine();
    virtual int ProcessCommandLine();
    virtual void BuildCmdLineSyntaxDefinitions(::NRadEngine::CMainArgSyntax &) const;
    virtual int Initialize();
    virtual int Shutdown();
    virtual int ConfigureEngine(::NRadEngine::CEngineConfig &);
    virtual int InitEngine();
    virtual int ShutdownEngine();
    virtual int InitFactories();
    virtual int ShutdownFactories();
    virtual int InitGameData();
    virtual int ShutdownGameData();
    virtual int InitCameras();
    virtual int ShutdownCameras();
    virtual int InitEvents();
    virtual int ShutdownEvents();
    virtual int InitScriptNodes();
    virtual int ShutdownScriptNodes();
    virtual int InitSaveLoad();
    virtual int ShutdownSaveLoad();
    virtual int InitComponentResourceLoadCallbacks();
    virtual int InitComponentPriorities();
    virtual int InitCreateGamespaces();
    virtual int ShutdownGamespaces();
    virtual int InitUI();
    virtual int ShutdownUI();
    virtual int InitProfilerUI();
    virtual int ShutdownProfilerUI();
    ::NRadEngine::CMemBlock & GameSpaceSaveBuffer(::NRadEngine::CSymbol64);
    virtual void OnLevelCreate(::NRadEngine::CncaGameSpace *);
    virtual void OnDynamicLevelCreate(::NRadEngine::CncaGameSpace *);
    virtual void OnLevelLoad(::NRadEngine::CncaGameSpace *);
    virtual void OnLevelUnload(::NRadEngine::CncaGameSpace *);
    void RunLoop();
    virtual void UpdateReset();
    virtual void UpdateSaveLoad();
    virtual unsigned int UpdateGameSpaceShutdown();
    virtual unsigned int UpdateGameSpaceInit();
    virtual void UpdateEngine(unsigned __int64);
    virtual void UpdateSceneGraph(unsigned __int64);
    virtual void UpdateCameras(unsigned __int64);
    virtual void UpdateGameSpaces(unsigned __int64);
    virtual void UpdateGame(unsigned __int64);
    virtual void UpdatePause(unsigned __int64);
    virtual void UpdateUI(unsigned __int64);
    void UpdateBeginTranslation();
    void UpdateEndTranslation();
    virtual void ExclusiveUpdateGameSpaces();
    void ExclusiveUpdateGame();
    void SetMethodQueueSize(unsigned __int64, unsigned __int64);
    void SetAllInvokeImmediate();
    void ClearAllInvokeImmediate();
    virtual void Render();
    virtual float GameSpaceInitFiberDurationOverride();
    virtual void PausedNotification();
    virtual void UnpausedNotification();
    void SetTranslationEnabled(unsigned int);
public:
    typedef ::NRadEngine::CncaGameMT MT;
    ::NRadEngine::CncaGameMT * GetMT();
    const ::NRadEngine::CncaGameMT * GetMT() const;
    unsigned int CanAccessST() const;
    ::NRadEngine::CncaGame * GetST();
    const ::NRadEngine::CncaGame * GetST() const;
    ::NRadEngine::CncaGame * UnsafeGetST();
    const ::NRadEngine::CncaGame * UnsafeGetST() const;
    CncaGame(const ::NRadEngine::CMainArgs &);
    virtual ~CncaGame();
    ::NRadEngine::CDeferredMethodQueue & MethodQueue();
    const ::NRadEngine::CDeferredMethodQueue & MethodQueue() const;
    ::NRadEngine::CDeferredMethodQueue & __MethodQueue() { return methodqueue; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    const ::NRadEngine::CComponentDataRegistry & ComponentDataRegistry() const;
    unsigned int UpdatingMT() const;
    unsigned int LoadingLevels() const;
    unsigned int LoadingActiveLevels() const;
    unsigned int ShuttingDown() const;
    virtual unsigned int Paused() const;
    virtual unsigned int NextPauseState() const;
    const ::NRadEngine::CAssetContext & AssetContext() const;
    unsigned int DisableLevelLoads() const;
    ::NRadEngine::CSymbol64 StartLevel() const;
    unsigned int LoadingSaveData() const;
    unsigned int SavingSaveData() const;
    ::NRadEngine::CGFullScreenEffectSettings MostRecentLevelFSSettings() const;
    const ::NRadEngine::CComponentResourceLoadCallbacks & ComponentResourceLoadCallbacks() const;
    const ::NRadEngine::CComponentSystemPriorities & ComponentSystemShutdownPriorities() const;
    const ::NRadEngine::CComponentSystemPriorities & ComponentSystemEnablePriorities() const;
    const ::NRadEngine::CComponentSystemPriorities & ComponentSystemDisablePriorities() const;
    const ::NRadEngine::CComponentSystemPriorities & ComponentSystemSaveLoadPriorities() const;
    virtual void RegisterComponentSystemInitMethods(::NRadEngine::CncaGameSpace &) const;
    virtual void RegisterComponentSystemUpdates(::NRadEngine::CncaGameSpace &) const;
    unsigned __int64 FrameCount() const;
    __int64 ReturnCode() const;
    const char * AppName() const;
    virtual unsigned __int64 NumPlayers() const;
    virtual void InputDevicesForActor(::NRadEngine::CSymbol64, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &) const;
    virtual unsigned int StaticRaycast(const ::NRadEngine::CRay &, ::NRadEngine::SBVHHit &, ::NRadEngine::CncaGameSpace::MT * &) const;
    virtual unsigned int StaticRaycastOccluded(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) const;
    unsigned int IntersectDynamicBody(::NRadEngine::CRay, ::NRadEngine::SDynRayQueryResults &, ::NRadEngine::CFlagsT<unsigned int,1>, ::NRadEngine::CPhId) const;
    unsigned int QueryCollision(::NRadEngine::SPhQueryCollisionRequest &, ::NRadEngine::CPhId) const;
    ::NRadEngine::CPhBody * ResolveBody(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhTarget PhTarget(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhZone * ResolveZone() const;
    void SaveGameSpaceSaveBuffers(const ::NRadEngine::CLevelLoadSet &);
    void ResetGameSpaceSaveBuffers();
    virtual void SaveProfile(::NRadEngine::CMemBlock &);
    virtual void LoadProfile(::NRadEngine::CMemBlock &);
    virtual void SaveGame(::NRadEngine::CMemBlock &, void (*)(::NRadEngine::CGameSaveLoad *));
    virtual void LoadGame(::NRadEngine::CMemBlock &, void (*)(::NRadEngine::CGameSaveLoad *));
    virtual void FinishSaveGame();
    virtual void FinishLoadGame();
    void SaveGameFile(const ::NRadEngine::CFixedStringT<512> &);
    void LoadGameFile(const ::NRadEngine::CFixedStringT<512> &);
    unsigned int QuickSave() const;
    virtual void OnSaveGame();
    virtual void OnLoadGame();
    virtual void OnSaveGameError();
    virtual void OnLoadGameError();
    virtual int ProfileSaveLoad(::NRadEngine::CGameSaveStream &);
    virtual int GameSaveLoad(::NRadEngine::CGameSaveStream &);
    virtual int PrepareForLoad();
    virtual void ProfileSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &);
    virtual void NewGameSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &);
    virtual void CurrentGameSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &);
    ::NRadEngine::SGameSettings & GameSettings();
    const ::NRadEngine::SGameSettings & GameSettingsReadOnly() const;
    virtual unsigned __int64 GetGameSpaceAllocatorSize(const ::NRadEngine::SLevelLoad &);
    virtual ::NRadEngine::CncaGameSpace * CreateGameSpace(const ::NRadEngine::SLevelLoad &, unsigned int, float);
    virtual ::NRadEngine::CncaGameSpace * CreateDynamicGameSpace(const ::NRadEngine::SLevelLoad &, const ::NRadEngine::CTable<::NRadEngine::SNodeGraph const *> *, const ::NRadEngine::SActorData::SResource &, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, const ::NRadEngine::CTable<void *> &, ::NRadEngine::CArchiveResource *, unsigned int, float);
    virtual void DestroyGameSpace(::NRadEngine::CncaGameSpace *, unsigned int);
    virtual void InitializeGameSpace(::NRadEngine::CncaGameSpace *);
    void EnableGameSpace(::NRadEngine::CncaGameSpace *);
    void DisableGameSpace(::NRadEngine::CncaGameSpace *);
    virtual void OnGameSpaceEnabled(::NRadEngine::CncaGameSpace *);
    virtual void OnGameSpaceDisabled(::NRadEngine::CncaGameSpace *);
    void RequireGameSpace(::NRadEngine::CSymbol64, unsigned int);
    virtual void LoadLevelSet(const ::NRadEngine::CLevelLoadSet &);
    void PushLevelSet(const ::NRadEngine::CLevelLoadSet &);
    void PopLevelSet();
    void RegisterGameSpaceLoadCallback(::NRadEngine::CncaGameSpace *, void (*)(void *, ::NRadEngine::CncaGameSpace *, unsigned int), void *);
    void RegisterGameSpaceUnloadCallback(::NRadEngine::CncaGameSpace *, void (*)(void *, ::NRadEngine::CSymbol64), void *);
    void SetMostRecentLevelFSSettings(const ::NRadEngine::CGFullScreenEffectSettings);
    void SetIgnoreViewerCamera(unsigned int);
    void DeferredSetMostRecentLevelFSSettings(CGFullScreenEffectSettings settings) {
        CDeferredMethodQueue::SFunctor1<void, CncaGame, CGFullScreenEffectSettings>::QueueMethod(__MethodQueue(), this, &CncaGame::SetMostRecentLevelFSSettings, settings);
    }
    void DeferredSetIgnoreViewerCamera(unsigned int ignore) {
        CDeferredMethodQueue::SFunctor1<void, CncaGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGame::SetIgnoreViewerCamera, ignore);
    }
    ::NRadEngine::C3Vector WorldOffset();
    void Translate(const ::NRadEngine::C3Vector &);
    unsigned int IsGameSpaceLoading(::NRadEngine::CSymbol64) const;
    unsigned int IsGameSpaceLoaded(::NRadEngine::CSymbol64) const;
    unsigned int IsGameSpaceEnabled(::NRadEngine::CSymbol64) const;
    unsigned int IsGameSpaceShuttingDown(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CArchive * GameDataArchive();
    ::NRadEngine::CncaGameSpace * GameSpace(::NRadEngine::CSymbol64);
    const ::NRadEngine::CncaGameSpace * GameSpace(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CncaGameSpace * GameSpace(unsigned __int64);
    const ::NRadEngine::CncaGameSpace * GameSpace(unsigned __int64) const;
    ::NRadEngine::CncaGameSpace::MT * GameSpaceMT(::NRadEngine::CSymbol64);
    const ::NRadEngine::CncaGameSpace::MT * GameSpaceMT(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CncaGameSpace * LoadedGameSpace(unsigned __int64);
    const ::NRadEngine::CncaGameSpace * LoadedGameSpace(unsigned __int64) const;
    ::NRadEngine::CncaGameSpace * LoadedGameSpace(::NRadEngine::CSymbol64);
    const ::NRadEngine::CncaGameSpace * LoadedGameSpace(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumGameSpaces() const;
    unsigned __int64 NumLoadedGameSpaces() const;
    ::NRadEngine::CSymbol64 ActiveCheckpointGamespace() const;
    ::NRadEngine::CSymbol64 ActiveCheckpoint() const;
    void SetActiveCheckpoint(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    ::NRadEngine::SActorGUID OriginalActorGUID(const ::NRadEngine::SActorGUID &) const;
    ::NRadEngine::SActorGUID CurrentActorGUID(const ::NRadEngine::SActorGUID &) const;
    void TransferActorInside(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorOutside(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorEnterPortal(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    void TransferActorExitPortal(const ::NRadEngine::SActorGUID &, ::NRadEngine::CSymbol64);
    virtual void WorldTeleport(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::SActor, const ::NRadEngine::CTransfQ &);
    ::NRadEngine::CArchiveLoader * ArchiveLoader() const;
    ::NRadEngine::CViewerCameraMgr * GetCameraMgr();
    const ::NRadEngine::CViewerCameraMgr * GetCameraMgrMT() const;
    ::NRadEngine::CTransfQ PreviousCameraTransform() const;
    ::NRadEngine::CTransfQ CameraTransform() const;
    ::NRadEngine::CUI2 * UI2();
    const ::NRadEngine::CClock * GlobalClock() const;
    virtual void Reset();
    void ScheduleReset();
    virtual void SetPaused(unsigned int);
    virtual void SetMaxElapsedUS(unsigned __int64);
    void SetReturnCode(__int64);
    void SetAppName(const char *);
    void SetMinFrameTime(unsigned __int64);
    virtual void Run();
    virtual void UpdateClock();
    virtual void Update(unsigned __int64);
    ::NRadEngine::TTaskGroup * AddUpdateTaskGroup(unsigned short);
    unsigned int LockFSFX(__int64, ::NRadEngine::CSymbol64, unsigned int);
    __int64 FSFXLockID() const;
    template <class T, void (T::*M)()> void RegisterExclusiveUpdate(T *);
protected:
    template <class T, void (T::*M)()> static void InvokeExclusiveUpdate(void *);
};
}
static_assert(sizeof(::NRadEngine::CncaGame) == 7040, "sizeof NRadEngine::CncaGame");
static_assert(offsetof(::NRadEngine::CncaGame, exclusiveupdatequeue) == 8, "offsetof NRadEngine::CncaGame::exclusiveupdatequeue");
static_assert(offsetof(::NRadEngine::CncaGame, displayhandle) == 352, "offsetof NRadEngine::CncaGame::displayhandle");
static_assert(offsetof(::NRadEngine::CncaGame, datadir) == 360, "offsetof NRadEngine::CncaGame::datadir");
static_assert(offsetof(::NRadEngine::CncaGame, maxdeferredcalls) == 368, "offsetof NRadEngine::CncaGame::maxdeferredcalls");
static_assert(offsetof(::NRadEngine::CncaGame, methodqueuesize) == 376, "offsetof NRadEngine::CncaGame::methodqueuesize");
static_assert(offsetof(::NRadEngine::CncaGame, args) == 384, "offsetof NRadEngine::CncaGame::args");
static_assert(offsetof(::NRadEngine::CncaGame, assetcontext) == 392, "offsetof NRadEngine::CncaGame::assetcontext");
static_assert(offsetof(::NRadEngine::CncaGame, gamedataarchive) == 416, "offsetof NRadEngine::CncaGame::gamedataarchive");
static_assert(offsetof(::NRadEngine::CncaGame, clock) == 424, "offsetof NRadEngine::CncaGame::clock");
static_assert(offsetof(::NRadEngine::CncaGame, eventreg) == 432, "offsetof NRadEngine::CncaGame::eventreg");
static_assert(offsetof(::NRadEngine::CncaGame, archiveloader) == 440, "offsetof NRadEngine::CncaGame::archiveloader");
static_assert(offsetof(::NRadEngine::CncaGame, saveload) == 448, "offsetof NRadEngine::CncaGame::saveload");
static_assert(offsetof(::NRadEngine::CncaGame, gamespacesavebuffers) == 456, "offsetof NRadEngine::CncaGame::gamespacesavebuffers");
static_assert(offsetof(::NRadEngine::CncaGame, pendingsavefilename) == 520, "offsetof NRadEngine::CncaGame::pendingsavefilename");
static_assert(offsetof(::NRadEngine::CncaGame, savedframe) == 1032, "offsetof NRadEngine::CncaGame::savedframe");
static_assert(offsetof(::NRadEngine::CncaGame, savegametask) == 1040, "offsetof NRadEngine::CncaGame::savegametask");
static_assert(offsetof(::NRadEngine::CncaGame, loadgametask) == 1064, "offsetof NRadEngine::CncaGame::loadgametask");
static_assert(offsetof(::NRadEngine::CncaGame, loadgamebuffer) == 1088, "offsetof NRadEngine::CncaGame::loadgamebuffer");
static_assert(offsetof(::NRadEngine::CncaGame, loadgamebufferlen) == 1096, "offsetof NRadEngine::CncaGame::loadgamebufferlen");
static_assert(offsetof(::NRadEngine::CncaGame, saveloadtaskgroup) == 1104, "offsetof NRadEngine::CncaGame::saveloadtaskgroup");
static_assert(offsetof(::NRadEngine::CncaGame, saveloadcb) == 1112, "offsetof NRadEngine::CncaGame::saveloadcb");
static_assert(offsetof(::NRadEngine::CncaGame, saveloaderror) == 1120, "offsetof NRadEngine::CncaGame::saveloaderror");
static_assert(offsetof(::NRadEngine::CncaGame, pendingtranslationoffset) == 1124, "offsetof NRadEngine::CncaGame::pendingtranslationoffset");
static_assert(offsetof(::NRadEngine::CncaGame, flags) == 1136, "offsetof NRadEngine::CncaGame::flags");
static_assert(offsetof(::NRadEngine::CncaGame, framecount) == 1144, "offsetof NRadEngine::CncaGame::framecount");
static_assert(offsetof(::NRadEngine::CncaGame, returncode) == 1152, "offsetof NRadEngine::CncaGame::returncode");
static_assert(offsetof(::NRadEngine::CncaGame, appname) == 1160, "offsetof NRadEngine::CncaGame::appname");
static_assert(offsetof(::NRadEngine::CncaGame, gamesettings) == 1168, "offsetof NRadEngine::CncaGame::gamesettings");
static_assert(offsetof(::NRadEngine::CncaGame, updatetaskgroups) == 1176, "offsetof NRadEngine::CncaGame::updatetaskgroups");
static_assert(offsetof(::NRadEngine::CncaGame, startlevel) == 1240, "offsetof NRadEngine::CncaGame::startlevel");
static_assert(offsetof(::NRadEngine::CncaGame, levelset) == 1248, "offsetof NRadEngine::CncaGame::levelset");
static_assert(offsetof(::NRadEngine::CncaGame, alreadyloadedlevels) == 1304, "offsetof NRadEngine::CncaGame::alreadyloadedlevels");
static_assert(offsetof(::NRadEngine::CncaGame, requiredlevels) == 1360, "offsetof NRadEngine::CncaGame::requiredlevels");
static_assert(offsetof(::NRadEngine::CncaGame, levelsetstack) == 1416, "offsetof NRadEngine::CncaGame::levelsetstack");
static_assert(offsetof(::NRadEngine::CncaGame, gamespaceinit) == 1472, "offsetof NRadEngine::CncaGame::gamespaceinit");
static_assert(offsetof(::NRadEngine::CncaGame, gamespaceshutdown) == 1528, "offsetof NRadEngine::CncaGame::gamespaceshutdown");
static_assert(offsetof(::NRadEngine::CncaGame, gamespaces) == 1584, "offsetof NRadEngine::CncaGame::gamespaces");
static_assert(offsetof(::NRadEngine::CncaGame, disabledgamespaces) == 1648, "offsetof NRadEngine::CncaGame::disabledgamespaces");
static_assert(offsetof(::NRadEngine::CncaGame, actorexchange) == 1712, "offsetof NRadEngine::CncaGame::actorexchange");
static_assert(offsetof(::NRadEngine::CncaGame, mostrecentlevelfssettings) == 4136, "offsetof NRadEngine::CncaGame::mostrecentlevelfssettings");
static_assert(offsetof(::NRadEngine::CncaGame, activecheckpointgamespace) == 5288, "offsetof NRadEngine::CncaGame::activecheckpointgamespace");
static_assert(offsetof(::NRadEngine::CncaGame, activecheckpoint) == 5296, "offsetof NRadEngine::CncaGame::activecheckpoint");
static_assert(offsetof(::NRadEngine::CncaGame, viewercammgr) == 5304, "offsetof NRadEngine::CncaGame::viewercammgr");
static_assert(offsetof(::NRadEngine::CncaGame, prevcamera) == 5312, "offsetof NRadEngine::CncaGame::prevcamera");
static_assert(offsetof(::NRadEngine::CncaGame, ui2) == 5344, "offsetof NRadEngine::CncaGame::ui2");
static_assert(offsetof(::NRadEngine::CncaGame, componentdatareg) == 6016, "offsetof NRadEngine::CncaGame::componentdatareg");
static_assert(offsetof(::NRadEngine::CncaGame, componentresourceloadcbs) == 6080, "offsetof NRadEngine::CncaGame::componentresourceloadcbs");
static_assert(offsetof(::NRadEngine::CncaGame, compsysshutdownpriorities) == 6144, "offsetof NRadEngine::CncaGame::compsysshutdownpriorities");
static_assert(offsetof(::NRadEngine::CncaGame, compsysenablepriorities) == 6216, "offsetof NRadEngine::CncaGame::compsysenablepriorities");
static_assert(offsetof(::NRadEngine::CncaGame, compsysdisablepriorities) == 6288, "offsetof NRadEngine::CncaGame::compsysdisablepriorities");
static_assert(offsetof(::NRadEngine::CncaGame, compsyssaveloadpriorities) == 6360, "offsetof NRadEngine::CncaGame::compsyssaveloadpriorities");
static_assert(offsetof(::NRadEngine::CncaGame, methodqueue) == 6432, "offsetof NRadEngine::CncaGame::methodqueue");
static_assert(offsetof(::NRadEngine::CncaGame, invokeimmediatecount) == 6936, "offsetof NRadEngine::CncaGame::invokeimmediatecount");
static_assert(offsetof(::NRadEngine::CncaGame, invokeimmediategamespaces) == 6944, "offsetof NRadEngine::CncaGame::invokeimmediategamespaces");
static_assert(offsetof(::NRadEngine::CncaGame, minframetimeus) == 7000, "offsetof NRadEngine::CncaGame::minframetimeus");
static_assert(offsetof(::NRadEngine::CncaGame, fsfxlockid) == 7008, "offsetof NRadEngine::CncaGame::fsfxlockid");
static_assert(offsetof(::NRadEngine::CncaGame, fsfxlockedgamespace) == 7016, "offsetof NRadEngine::CncaGame::fsfxlockedgamespace");
static_assert(offsetof(::NRadEngine::CncaGame, displayidx) == 7024, "offsetof NRadEngine::CncaGame::displayidx");
static_assert(offsetof(::NRadEngine::CncaGame, adapteridx) == 7028, "offsetof NRadEngine::CncaGame::adapteridx");
static_assert(offsetof(::NRadEngine::CncaGame, fswidth) == 7032, "offsetof NRadEngine::CncaGame::fswidth");
static_assert(offsetof(::NRadEngine::CncaGame, fsheight) == 7036, "offsetof NRadEngine::CncaGame::fsheight");
static_assert(sizeof(::NRadEngine::CncaGame::SLoadGameTask) == 24, "sizeof NRadEngine::CncaGame::SLoadGameTask");
static_assert(offsetof(::NRadEngine::CncaGame::SLoadGameTask, savebuffer) == 0, "offsetof NRadEngine::CncaGame::SLoadGameTask::savebuffer");
static_assert(offsetof(::NRadEngine::CncaGame::SLoadGameTask, uncompressedbuffer) == 8, "offsetof NRadEngine::CncaGame::SLoadGameTask::uncompressedbuffer");
static_assert(offsetof(::NRadEngine::CncaGame::SLoadGameTask, uncompressedbufferlen) == 16, "offsetof NRadEngine::CncaGame::SLoadGameTask::uncompressedbufferlen");
static_assert(sizeof(::NRadEngine::CncaGame::SSaveGameTask) == 24, "sizeof NRadEngine::CncaGame::SSaveGameTask");
static_assert(offsetof(::NRadEngine::CncaGame::SSaveGameTask, size) == 0, "offsetof NRadEngine::CncaGame::SSaveGameTask::size");
static_assert(offsetof(::NRadEngine::CncaGame::SSaveGameTask, savebuff) == 8, "offsetof NRadEngine::CncaGame::SSaveGameTask::savebuff");
static_assert(offsetof(::NRadEngine::CncaGame::SSaveGameTask, savebuffer) == 16, "offsetof NRadEngine::CncaGame::SSaveGameTask::savebuffer");
static_assert(sizeof(::NRadEngine::CncaGame::SGameExclusiveUpdate) == 16, "sizeof NRadEngine::CncaGame::SGameExclusiveUpdate");
static_assert(offsetof(::NRadEngine::CncaGame::SGameExclusiveUpdate, self) == 0, "offsetof NRadEngine::CncaGame::SGameExclusiveUpdate::self");
static_assert(offsetof(::NRadEngine::CncaGame::SGameExclusiveUpdate, proxy) == 8, "offsetof NRadEngine::CncaGame::SGameExclusiveUpdate::proxy");
namespace NRadEngine {
struct CncaGameMT : public ::NRadEngine::CncaGame {
public:
private:
    CncaGameMT(const ::NRadEngine::CMainArgs &);
};
}
static_assert(sizeof(::NRadEngine::CncaGameMT) == 7040, "sizeof NRadEngine::CncaGameMT");
namespace NRadEngine {
inline CncaGameMT *CncaGame::GetMT() { return static_cast<CncaGameMT *>(this); }
}

namespace NRadEngine {
inline CncaGameSpace::MT *CncaGame::GameSpaceMT(CSymbol64 name) {
    CncaGameSpace *gs = GameSpace(name);
    return gs ? gs->GetMT() : 0;
}
inline const CncaGameSpace::MT *CncaGame::GameSpaceMT(CSymbol64 name) const {
    const CncaGameSpace *gs = GameSpace(name);
    return gs ? gs->GetMT() : 0;
}
}

namespace NRadEngine {
extern const float kDefaultPrimaryLevelLoadTimeSlice;
extern const float kDefaultLevelLoadTimeSlice;
extern const float kDefaultLevelShutdownTimeSlice;
}

#include "engine/libs/archive/carchiveinstance.h"
namespace NRadEngine { inline CArchive *CncaGame::GameDataArchive() { return gamedataarchive ? &gamedataarchive->Archive() : nullptr; } }

inline const NRadEngine::CComponentSystemPriorities &NRadEngine::CncaGame::ComponentSystemShutdownPriorities() const { return compsysshutdownpriorities; }

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
inline CDeferredMethodQueue &CncaGame::MethodQueue() { return methodqueue; }
inline const CDeferredMethodQueue &CncaGame::MethodQueue() const { return methodqueue; }
inline unsigned int CncaGame::LoadingLevels() const { return gamespaceinit.Used() > 0; }
inline unsigned __int64 CncaGame::NumGameSpaces() const { return gamespaces.Used(); }
inline unsigned __int64 CncaGame::NumLoadedGameSpaces() const { return gamespaces.Used() + disabledgamespaces.Used(); }
inline CSymbol64 CncaGame::StartLevel() const { return startlevel; }
inline CSymbol64 CncaGame::ActiveCheckpoint() const { return activecheckpoint; }
inline void CncaGame::SetPaused(unsigned int paused) { flags.SetTo(0x1000, paused); }
inline void CncaGame::SetTranslationEnabled(unsigned int enabled) { flags.SetTo(0x20000000, !enabled); }
inline const CComponentDataRegistry &CncaGame::ComponentDataRegistry() const { return componentdatareg; }
inline CGFullScreenEffectSettings CncaGame::MostRecentLevelFSSettings() const { return mostrecentlevelfssettings; }
inline const CComponentResourceLoadCallbacks &CncaGame::ComponentResourceLoadCallbacks() const { return componentresourceloadcbs; }
inline const CComponentSystemPriorities &CncaGame::ComponentSystemEnablePriorities() const { return compsysenablepriorities; }
inline const CComponentSystemPriorities &CncaGame::ComponentSystemDisablePriorities() const { return compsysdisablepriorities; }
inline const CComponentSystemPriorities &CncaGame::ComponentSystemSaveLoadPriorities() const { return compsyssaveloadpriorities; }
inline CncaGame *CncaGame::GetST() { return this; }
inline const CncaGame *CncaGame::GetST() const { return this; }
inline CncaGame *CncaGame::UnsafeGetST() { return this; }
inline const CncaGame *CncaGame::UnsafeGetST() const { return this; }

template <class T, void (T::*M)()> void CncaGame::InvokeExclusiveUpdate(void *self) { (static_cast<T *>(self)->*M)(); }
template <class T, void (T::*M)()> void CncaGame::RegisterExclusiveUpdate(T *self) {
    SGameExclusiveUpdate update;
    update.self = self;
    update.proxy = &InvokeExclusiveUpdate<T, M>;
    exclusiveupdatequeue.Enqueue(update);
}
}

namespace NRadEngine { inline const CClock *CncaGame::GlobalClock() const { return CGlobal<CClock>::Instance(); } }

namespace NRadEngine { inline CViewerCameraMgr *CncaGame::GetCameraMgr() { return viewercammgr; } }

namespace NRadEngine {
inline CSymbol64 CncaGame::ActiveCheckpointGamespace() const { return activecheckpointgamespace; }
}

inline const ::NRadEngine::CAssetContext &NRadEngine::CncaGame::AssetContext() const { return assetcontext; }

namespace NRadEngine {
inline unsigned int CncaGame::Paused() const { return flags.True(0x800); }
inline unsigned int CncaGame::NextPauseState() const { return flags.True(0x1000); }
}

namespace NRadEngine {
inline CUI2 *CncaGame::UI2() { return flags.False(0x100000000ull) ? &ui2 : nullptr; }
}

namespace NRadEngine {
inline int CncaGame::InitGameData() { return 0; }
inline unsigned __int64 CncaGame::NumPlayers() const { return 0; }
inline void CncaGame::InputDevicesForActor(::NRadEngine::CSymbol64, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &) const {}
}

inline const char * NRadEngine::CncaGame::AppName() const { return appname; }
inline ::NRadEngine::CArchiveLoader * NRadEngine::CncaGame::ArchiveLoader() const { return archiveloader; }
inline unsigned int NRadEngine::CncaGame::DisableLevelLoads() const { return flags.True(67108864); }
inline unsigned __int64 NRadEngine::CncaGame::FrameCount() const { return framecount; }
inline unsigned int NRadEngine::CncaGame::LoadingSaveData() const { return flags.True(16); }
inline unsigned int NRadEngine::CncaGame::QuickSave() const { return flags.True(64); }
inline __int64 NRadEngine::CncaGame::ReturnCode() const { return returncode; }
inline unsigned int NRadEngine::CncaGame::SavingSaveData() const { return flags.True(8); }
inline void NRadEngine::CncaGame::ScheduleReset() { flags.Set(4); }
inline void NRadEngine::CncaGame::SetAppName(const char *a0) { appname = a0; }
inline unsigned int NRadEngine::CncaGame::ShuttingDown() const { return flags.True(1024); }
inline unsigned int NRadEngine::CncaGame::UpdatingMT() const { return flags.True(128); }
