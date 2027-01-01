#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ciquad.h"
#include "engine/libs/scene/ccanvasdisplay.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderPass; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEngineEvents; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CiQuad; }
namespace NRadEngine { class CNodeUI; }
namespace NRadEngine { class CCameraNode; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CEngineDebug; }
namespace NRadEngine { class CResourceLoader; }
namespace NRadEngine { class CResourceCallbackRegistry; }
namespace NRadEngine { class CPresenceFactory; }
namespace NRadEngine { class CFileTypes; }
namespace NRadEngine { class CArchiveLoader; }
namespace NRadEngine { class CFileResourceTable; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CParticleSystemCyclePool; }
namespace NRadEngine { class CTaskScheduler; }
namespace NRadEngine { class CStreamingIOProcessor; }
namespace NRadEngine { class CClock; }
namespace NRadEngine { class C3DSceneGraph; }
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { enum EWindowMode : int; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CScene; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { enum ECaptureFormat : int; }
namespace NRadEngine { class CCanvasDisplay; }
namespace NRadEngine {
struct SCustomRenderPass {
public:
    ::NRadEngine::CGRenderPass * pass;
    ::NRadEngine::CSymbol64 insertafter;
    SCustomRenderPass();
    SCustomRenderPass(::NRadEngine::CGRenderPass *, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::SCustomRenderPass) == 16, "sizeof NRadEngine::SCustomRenderPass");
static_assert(offsetof(::NRadEngine::SCustomRenderPass, pass) == 0, "offsetof NRadEngine::SCustomRenderPass::pass");
static_assert(offsetof(::NRadEngine::SCustomRenderPass, insertafter) == 8, "offsetof NRadEngine::SCustomRenderPass::insertafter");
namespace NRadEngine {
struct SLogCallback {
public:
    void (* callback)(::NRadEngine::NWriteLog::ELogLevel, unsigned __int64, const char *) = 0;
    ::NRadEngine::CFlagsT<unsigned int,1> loglevels = 14;
    unsigned short overrideoptions = 0;
    unsigned short remote = 0;
};
}
static_assert(sizeof(::NRadEngine::SLogCallback) == 16, "sizeof NRadEngine::SLogCallback");
static_assert(offsetof(::NRadEngine::SLogCallback, callback) == 0, "offsetof NRadEngine::SLogCallback::callback");
static_assert(offsetof(::NRadEngine::SLogCallback, loglevels) == 8, "offsetof NRadEngine::SLogCallback::loglevels");
static_assert(offsetof(::NRadEngine::SLogCallback, overrideoptions) == 12, "offsetof NRadEngine::SLogCallback::overrideoptions");
static_assert(offsetof(::NRadEngine::SLogCallback, remote) == 14, "offsetof NRadEngine::SLogCallback::remote");
namespace NRadEngine {
class CEngineConfig {
public:
    ::NRadEngine::CFixedStringT<64> appid;
    ::NRadEngine::CiQuad extents;
    int versionfortelemetry;
    ::NRadEngine::CFlagsT<unsigned int,1> sections;
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CEngineEvents * eventhandler;
    ::NRadEngine::CSymbol64 soundbank;
    unsigned int numviews;
    unsigned int numtaskthreads;
    ::NRadEngine::C3Vector netacceleration;
    ::NRadEngine::CFlagsT<unsigned int,1> soundengineconfig;
    unsigned int syncinterval;
    ::NRadEngine::EMSAAMode msaamode;
    ::NRadEngine::EWindowMode initwindowmode;
    unsigned int targetfswidth;
    unsigned int targetfsheight;
    unsigned int targetfsrefreshnum;
    unsigned int targetfsrefreshdenom;
    unsigned int displayidx;
    const char * datadir;
    unsigned int currentlanguageid;
    ::NRadEngine::ESplitScreenMode splitscreenmode;
    ::NRadEngine::CSymbol64 gamearchivename;
    ::NRadEngine::CAllocator * gamearchiveallocator;
    ::NRadEngine::CFixedTable<::NRadEngine::SCustomRenderPass,4> customrenderpasses;
    void (* guifproc)(void *);
    void *guifcxt;
    ::NRadEngine::SGInitialRenderConfig renderconfig;
    ::NRadEngine::CFixedTable<::NRadEngine::SLogCallback,4> logcallbacks;
    void InitPlatformDefaults();
    CEngineConfig(::NRadEngine::CiQuad, ::NRadEngine::CFlagsT<unsigned int,1>);
    ~CEngineConfig();
};
}
static_assert(sizeof(::NRadEngine::CEngineConfig) == 488, "sizeof NRadEngine::CEngineConfig");
static_assert(offsetof(::NRadEngine::CEngineConfig, appid) == 0, "offsetof NRadEngine::CEngineConfig::appid");
static_assert(offsetof(::NRadEngine::CEngineConfig, extents) == 64, "offsetof NRadEngine::CEngineConfig::extents");
static_assert(offsetof(::NRadEngine::CEngineConfig, versionfortelemetry) == 80, "offsetof NRadEngine::CEngineConfig::versionfortelemetry");
static_assert(offsetof(::NRadEngine::CEngineConfig, sections) == 84, "offsetof NRadEngine::CEngineConfig::sections");
static_assert(offsetof(::NRadEngine::CEngineConfig, flags) == 88, "offsetof NRadEngine::CEngineConfig::flags");
static_assert(offsetof(::NRadEngine::CEngineConfig, eventhandler) == 96, "offsetof NRadEngine::CEngineConfig::eventhandler");
static_assert(offsetof(::NRadEngine::CEngineConfig, soundbank) == 104, "offsetof NRadEngine::CEngineConfig::soundbank");
static_assert(offsetof(::NRadEngine::CEngineConfig, numviews) == 112, "offsetof NRadEngine::CEngineConfig::numviews");
static_assert(offsetof(::NRadEngine::CEngineConfig, numtaskthreads) == 116, "offsetof NRadEngine::CEngineConfig::numtaskthreads");
static_assert(offsetof(::NRadEngine::CEngineConfig, netacceleration) == 120, "offsetof NRadEngine::CEngineConfig::netacceleration");
static_assert(offsetof(::NRadEngine::CEngineConfig, soundengineconfig) == 132, "offsetof NRadEngine::CEngineConfig::soundengineconfig");
static_assert(offsetof(::NRadEngine::CEngineConfig, syncinterval) == 136, "offsetof NRadEngine::CEngineConfig::syncinterval");
static_assert(offsetof(::NRadEngine::CEngineConfig, msaamode) == 140, "offsetof NRadEngine::CEngineConfig::msaamode");
static_assert(offsetof(::NRadEngine::CEngineConfig, initwindowmode) == 144, "offsetof NRadEngine::CEngineConfig::initwindowmode");
static_assert(offsetof(::NRadEngine::CEngineConfig, targetfswidth) == 148, "offsetof NRadEngine::CEngineConfig::targetfswidth");
static_assert(offsetof(::NRadEngine::CEngineConfig, targetfsheight) == 152, "offsetof NRadEngine::CEngineConfig::targetfsheight");
static_assert(offsetof(::NRadEngine::CEngineConfig, targetfsrefreshnum) == 156, "offsetof NRadEngine::CEngineConfig::targetfsrefreshnum");
static_assert(offsetof(::NRadEngine::CEngineConfig, targetfsrefreshdenom) == 160, "offsetof NRadEngine::CEngineConfig::targetfsrefreshdenom");
static_assert(offsetof(::NRadEngine::CEngineConfig, displayidx) == 164, "offsetof NRadEngine::CEngineConfig::displayidx");
static_assert(offsetof(::NRadEngine::CEngineConfig, datadir) == 168, "offsetof NRadEngine::CEngineConfig::datadir");
static_assert(offsetof(::NRadEngine::CEngineConfig, currentlanguageid) == 176, "offsetof NRadEngine::CEngineConfig::currentlanguageid");
static_assert(offsetof(::NRadEngine::CEngineConfig, splitscreenmode) == 180, "offsetof NRadEngine::CEngineConfig::splitscreenmode");
static_assert(offsetof(::NRadEngine::CEngineConfig, gamearchivename) == 184, "offsetof NRadEngine::CEngineConfig::gamearchivename");
static_assert(offsetof(::NRadEngine::CEngineConfig, gamearchiveallocator) == 192, "offsetof NRadEngine::CEngineConfig::gamearchiveallocator");
static_assert(offsetof(::NRadEngine::CEngineConfig, customrenderpasses) == 200, "offsetof NRadEngine::CEngineConfig::customrenderpasses");
static_assert(offsetof(::NRadEngine::CEngineConfig, guifproc) == 272, "offsetof NRadEngine::CEngineConfig::guifproc");
static_assert(offsetof(::NRadEngine::CEngineConfig, guifcxt) == 280, "offsetof NRadEngine::CEngineConfig::guifcxt");
static_assert(offsetof(::NRadEngine::CEngineConfig, renderconfig) == 288, "offsetof NRadEngine::CEngineConfig::renderconfig");
static_assert(offsetof(::NRadEngine::CEngineConfig, logcallbacks) == 416, "offsetof NRadEngine::CEngineConfig::logcallbacks");
namespace NRadEngine {
class CEngine {
public:
    enum EPauseFlags : int { ePauseAll = 0, ePauseSimulation = 1, ePauseHeartbeat = 2 };
protected:
    static const ::NRadEngine::CSymbol64 kEngineArchiveName;
    static const ::NRadEngine::CSymbol64 kDebugEngineArchiveName;
public:
    ::NRadEngine::CCanvasDisplay canvas;
    int *displayhandle;
    ::NRadEngine::CNodeUI * root2d;
    ::NRadEngine::CCameraNode * camnode[8];
    ::NRadEngine::CPhysicsNode * root3d;
    unsigned int uid;
    unsigned int initialized;
    unsigned int shouldexit;
    float deltaseconds;
    ::NRadEngine::CFlagsT<unsigned int,1> enginestate;
    unsigned int enableautomaticresize;
    ::NRadEngine::CEngineDebug * enginedebug;
    unsigned short enablevr;
    unsigned short switchtofullscreen;
    ::NRadEngine::EWindowMode wndmode;
    unsigned short windowactive;
    unsigned short handlealtenter;
    unsigned int quitonescape;
    unsigned int physicsenabled;
    unsigned int physicscloth;
    ::NRadEngine::CResourceLoader * globalresourceloader;
    ::NRadEngine::CResourceCallbackRegistry * globalresourcecallbacks;
    ::NRadEngine::CPresenceFactory * globalpresencefactory;
    ::NRadEngine::CFileTypes * globalfiletypes;
    ::NRadEngine::CArchiveLoader * globalarchiveloader;
    ::NRadEngine::CFileResourceTable * globalresourcetable;
    ::NRadEngine::CArchiveResource * globalarchive;
    ::NRadEngine::CParticleSystemCyclePool * globalcyclepool;
    ::NRadEngine::CTaskScheduler * globaltaskscheduler;
    ::NRadEngine::CStreamingIOProcessor * globalstreamingioprocessor;
    ::NRadEngine::CClock * globalclock;
    ::NRadEngine::C3DSceneGraph * globalscenegraph;
    ::NRadEngine::C3DSceneGraph * global2dscenegraph;
    ::NRadEngine::CAllocator * physicsparentheap;
    ::NRadEngine::CAllocator * physicsheap;
    ::NRadEngine::CAllocator * ioheap;
    ::NRadEngine::CAllocator * jsonheap;
    ::NRadEngine::CSoundPlayer * soundsystem;
    ::NRadEngine::TTaskGroup renderoverlapgroup;
    ::NRadEngine::CEngineConfig config;
    ::NRadEngine::CEngineEvents * eventhandler;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int calledrenderbefore;
    unsigned __int64 exclusivemutex;
protected:
    void Construct();
    ::NRadEngine::CNodeUI * InitRootNode2D();
    ::NRadEngine::CCameraNode * InitCameraNode(::NRadEngine::CNode *);
    ::NRadEngine::CPhysicsNode * InitRootNode3D();
    int InitGlobals();
    int LoadGlobalArchive();
    int LoadGameArchive(const ::NRadEngine::CEngineConfig &);
    static unsigned int InitEnvironment(unsigned int);
    void InitInput();
    void InitPhysics();
    void InitJson();
    int InitAudio(::NRadEngine::CFlagsT<unsigned int,1>, unsigned int);
    int InitCGS();
    int InitRenderer(int *);
    int InitSimulation();
    int ShutdownSimulation();
    void ShutdownRenderer();
    int ShutdownCGS();
    int ShutdownAudio();
    void ShutdownPhysics();
    void ShutdownJson();
    void ShutdownInput();
    void UnloadGlobalArchive();
    int ShutdownGlobals();
    static unsigned int ShutdownEnvironment(unsigned int);
    virtual void InitScriptBindings();
public:
    CEngine();
    virtual ~CEngine();
    static ::NRadEngine::CSymbol64 ID();
    virtual int Initialize(const ::NRadEngine::CEngineConfig &, int *);
    virtual int Shutdown();
    virtual int Resize(unsigned __int64, unsigned __int64);
    virtual int Resize(unsigned __int64, unsigned __int64, ::NRadEngine::EWindowMode);
    void HaltEngine();
    void UnHaltEngine();
    void UseMessageStepping(unsigned int);
    unsigned int UsingMessageStepping() const;
    unsigned int ControllerPollingEnabled() const;
    void SetControllerPollingEnabled(unsigned int);
    void Pause(::NRadEngine::CEngine::EPauseFlags, ::NRadEngine::CSoundSymbol);
    void Unpause(::NRadEngine::CEngine::EPauseFlags, ::NRadEngine::CSoundSymbol);
    unsigned int IsPaused(::NRadEngine::CEngine::EPauseFlags);
    void Step(unsigned int);
    void SetDeltaSeconds(float);
    virtual void FlattenSceneGraph();
    virtual void SimulationBefore();
    virtual void Simulation();
    virtual void SimulationAfter();
    virtual void HeartbeatBefore(::NRadEngine::CScene *);
    virtual void Heartbeat();
    virtual void HeartbeatAfter();
    virtual void HeartbeatDebug();
    virtual void RenderBefore();
    virtual void Render();
    int CheckForResize();
    int Capture(::NRadEngine::CStream &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::ECaptureFormat, unsigned __int64);
    int GetCapturePath(::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CSymbol64, unsigned int);
    int GetTargetInfo(::NRadEngine::CSymbol64, unsigned int &, unsigned int &, unsigned int &, unsigned int &);
    unsigned int Running() const;
    int LoadLensFlare(::NRadEngine::CSymbol64);
    int LoadFogRamps(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetEngineState(const ::NRadEngine::CFlagsT<unsigned int,1> &);
    void EnableAutomaticResize(unsigned int);
    void SetWindowMode(::NRadEngine::EWindowMode);
    void EnableAltEnterHandling(unsigned int);
    void SetShouldExit(unsigned int);
    void SetQuitOnEscape(unsigned int);
    unsigned int UID() const;
    const ::NRadEngine::CFlagsT<unsigned int,1> & EngineState() const;
    int *DisplayHandle() const;
    const ::NRadEngine::CCanvasDisplay & Canvas() const;
    ::NRadEngine::CCanvasDisplay & Canvas();
    ::NRadEngine::CNodeUI * RootNode2D() const;
    ::NRadEngine::CCameraNode * CameraNode(unsigned __int64) const;
    ::NRadEngine::CPhysicsNode * RootNode3D() const;
    unsigned int IsInitialized() const;
    unsigned int ShouldExit() const;
    const ::NRadEngine::CEngineDebug & EngineDebug() const;
    ::NRadEngine::CEngineDebug & EngineDebug();
    ::NRadEngine::EWindowMode WindowMode() const;
    unsigned int DisableCloth();
    ::NRadEngine::CSoundPlayer * SoundSystem() const;
    ::NRadEngine::CEngineEvents * EventHandler();
    const ::NRadEngine::CAllocator * PhysicsHeap() const;
    ::NRadEngine::CAllocator * PhysicsHeap();
    const ::NRadEngine::CAllocator * IOHeap() const;
    ::NRadEngine::CAllocator * IOHeap();
    const ::NRadEngine::CEngineConfig & Config() const;
    ::NRadEngine::CParticleSystemCyclePool * DefaultCyclePool() const;
};
}
static_assert(sizeof(::NRadEngine::CEngine) == 61856, "sizeof NRadEngine::CEngine");
static_assert(offsetof(::NRadEngine::CEngine, canvas) == 8, "offsetof NRadEngine::CEngine::canvas");
static_assert(offsetof(::NRadEngine::CEngine, displayhandle) == 61048, "offsetof NRadEngine::CEngine::displayhandle");
static_assert(offsetof(::NRadEngine::CEngine, root2d) == 61056, "offsetof NRadEngine::CEngine::root2d");
static_assert(offsetof(::NRadEngine::CEngine, camnode) == 61064, "offsetof NRadEngine::CEngine::camnode");
static_assert(offsetof(::NRadEngine::CEngine, root3d) == 61128, "offsetof NRadEngine::CEngine::root3d");
static_assert(offsetof(::NRadEngine::CEngine, uid) == 61136, "offsetof NRadEngine::CEngine::uid");
static_assert(offsetof(::NRadEngine::CEngine, initialized) == 61140, "offsetof NRadEngine::CEngine::initialized");
static_assert(offsetof(::NRadEngine::CEngine, shouldexit) == 61144, "offsetof NRadEngine::CEngine::shouldexit");
static_assert(offsetof(::NRadEngine::CEngine, deltaseconds) == 61148, "offsetof NRadEngine::CEngine::deltaseconds");
static_assert(offsetof(::NRadEngine::CEngine, enginestate) == 61152, "offsetof NRadEngine::CEngine::enginestate");
static_assert(offsetof(::NRadEngine::CEngine, enableautomaticresize) == 61156, "offsetof NRadEngine::CEngine::enableautomaticresize");
static_assert(offsetof(::NRadEngine::CEngine, enginedebug) == 61160, "offsetof NRadEngine::CEngine::enginedebug");
static_assert(offsetof(::NRadEngine::CEngine, enablevr) == 61168, "offsetof NRadEngine::CEngine::enablevr");
static_assert(offsetof(::NRadEngine::CEngine, switchtofullscreen) == 61170, "offsetof NRadEngine::CEngine::switchtofullscreen");
static_assert(offsetof(::NRadEngine::CEngine, wndmode) == 61172, "offsetof NRadEngine::CEngine::wndmode");
static_assert(offsetof(::NRadEngine::CEngine, windowactive) == 61176, "offsetof NRadEngine::CEngine::windowactive");
static_assert(offsetof(::NRadEngine::CEngine, handlealtenter) == 61178, "offsetof NRadEngine::CEngine::handlealtenter");
static_assert(offsetof(::NRadEngine::CEngine, quitonescape) == 61180, "offsetof NRadEngine::CEngine::quitonescape");
static_assert(offsetof(::NRadEngine::CEngine, physicsenabled) == 61184, "offsetof NRadEngine::CEngine::physicsenabled");
static_assert(offsetof(::NRadEngine::CEngine, physicscloth) == 61188, "offsetof NRadEngine::CEngine::physicscloth");
static_assert(offsetof(::NRadEngine::CEngine, globalresourceloader) == 61192, "offsetof NRadEngine::CEngine::globalresourceloader");
static_assert(offsetof(::NRadEngine::CEngine, globalresourcecallbacks) == 61200, "offsetof NRadEngine::CEngine::globalresourcecallbacks");
static_assert(offsetof(::NRadEngine::CEngine, globalpresencefactory) == 61208, "offsetof NRadEngine::CEngine::globalpresencefactory");
static_assert(offsetof(::NRadEngine::CEngine, globalfiletypes) == 61216, "offsetof NRadEngine::CEngine::globalfiletypes");
static_assert(offsetof(::NRadEngine::CEngine, globalarchiveloader) == 61224, "offsetof NRadEngine::CEngine::globalarchiveloader");
static_assert(offsetof(::NRadEngine::CEngine, globalresourcetable) == 61232, "offsetof NRadEngine::CEngine::globalresourcetable");
static_assert(offsetof(::NRadEngine::CEngine, globalarchive) == 61240, "offsetof NRadEngine::CEngine::globalarchive");
static_assert(offsetof(::NRadEngine::CEngine, globalcyclepool) == 61248, "offsetof NRadEngine::CEngine::globalcyclepool");
static_assert(offsetof(::NRadEngine::CEngine, globaltaskscheduler) == 61256, "offsetof NRadEngine::CEngine::globaltaskscheduler");
static_assert(offsetof(::NRadEngine::CEngine, globalstreamingioprocessor) == 61264, "offsetof NRadEngine::CEngine::globalstreamingioprocessor");
static_assert(offsetof(::NRadEngine::CEngine, globalclock) == 61272, "offsetof NRadEngine::CEngine::globalclock");
static_assert(offsetof(::NRadEngine::CEngine, globalscenegraph) == 61280, "offsetof NRadEngine::CEngine::globalscenegraph");
static_assert(offsetof(::NRadEngine::CEngine, global2dscenegraph) == 61288, "offsetof NRadEngine::CEngine::global2dscenegraph");
static_assert(offsetof(::NRadEngine::CEngine, physicsparentheap) == 61296, "offsetof NRadEngine::CEngine::physicsparentheap");
static_assert(offsetof(::NRadEngine::CEngine, physicsheap) == 61304, "offsetof NRadEngine::CEngine::physicsheap");
static_assert(offsetof(::NRadEngine::CEngine, ioheap) == 61312, "offsetof NRadEngine::CEngine::ioheap");
static_assert(offsetof(::NRadEngine::CEngine, jsonheap) == 61320, "offsetof NRadEngine::CEngine::jsonheap");
static_assert(offsetof(::NRadEngine::CEngine, soundsystem) == 61328, "offsetof NRadEngine::CEngine::soundsystem");
static_assert(offsetof(::NRadEngine::CEngine, renderoverlapgroup) == 61336, "offsetof NRadEngine::CEngine::renderoverlapgroup");
static_assert(offsetof(::NRadEngine::CEngine, config) == 61344, "offsetof NRadEngine::CEngine::config");
static_assert(offsetof(::NRadEngine::CEngine, eventhandler) == 61832, "offsetof NRadEngine::CEngine::eventhandler");
static_assert(offsetof(::NRadEngine::CEngine, flags) == 61840, "offsetof NRadEngine::CEngine::flags");
static_assert(offsetof(::NRadEngine::CEngine, calledrenderbefore) == 61844, "offsetof NRadEngine::CEngine::calledrenderbefore");
static_assert(offsetof(::NRadEngine::CEngine, exclusivemutex) == 61848, "offsetof NRadEngine::CEngine::exclusivemutex");

namespace NRadEngine {
inline unsigned int CEngine::IsInitialized() const { return initialized; }
inline CAllocator *CEngine::PhysicsHeap() { return physicsheap; }
inline CPhysicsNode *CEngine::RootNode3D() const { return root3d; }
inline CSoundPlayer *CEngine::SoundSystem() const { return soundsystem; }
inline CCanvasDisplay &CEngine::Canvas() { return canvas; }
}

namespace NRadEngine {
inline CCameraNode *CEngine::CameraNode(unsigned __int64 idx) const { return camnode[idx]; }
}

namespace NRadEngine { inline void CEngine::SetShouldExit(unsigned int exit) { shouldexit = exit; } }

namespace NRadEngine { inline SCustomRenderPass::SCustomRenderPass(CGRenderPass *p, CSymbol64 after) : pass(p), insertafter(after) {} }
namespace NRadEngine { inline unsigned int CEngine::ShouldExit() const { return shouldexit; } }

inline unsigned int NRadEngine::CEngine::DisableCloth() { return !physicscloth; }

namespace NRadEngine { inline EWindowMode CEngine::WindowMode() const { return wndmode; } }

namespace NRadEngine { inline CNodeUI *CEngine::RootNode2D() const { return root2d; } }

#include "engine/libs/gs/gstypes.h"
namespace NRadEngine {
inline void CEngine::SetWindowMode(EWindowMode mode) {
    wndmode = mode;
    if (wndmode == eFullScreen)
        switchtofullscreen = 1;
    else if (wndmode == eBorderless)
        switchtofullscreen = 0;
}
}

inline int *NRadEngine::CEngine::DisplayHandle() const { return displayhandle; }

inline const ::NRadEngine::CEngineDebug &NRadEngine::CEngine::EngineDebug() const { return *enginedebug; }
inline ::NRadEngine::CEngineDebug &NRadEngine::CEngine::EngineDebug() { return *enginedebug; }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SCustomRenderPass::SCustomRenderPass() : pass(nullptr), insertafter(::NRadEngine::CSymbol64((__int64)-1)) {}
