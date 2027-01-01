#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/cengineevents.h"
#include "profile/ctimer.h"
#include "engine/libs/profile/ctimer.h"
#include "simulation/cclock.h"
#include "engine/cengine.h"

namespace NRadEngine {
void CEngineEvents::EnqueueMarker() { marker = eMarkerExecuted; }
}

namespace NRadEngine {
unsigned int CEngineEvents::MarkerExecuted() {
    if (marker == eMarkerExecuted) {
        marker = eNoMarker;
        return 1;
    }
    return 0;
}
}
#include "io/cfile.h"
#include "io/cfile.h"
#include "profile/ctimer.h"

#include "engine/libs/engine/cengine.h"
#include "engine/libs/engine/cenginedebug.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/engine/cenginedebug.h"

#include "engine/libs/engine/cengineevents.h"
namespace NRadEngine {
int CEngineEvents::LoadLevel(::NRadEngine::CSymbol64, const ::NRadEngine::CLevelLoadOptions &) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UnloadLevels() { return 0; }
}
namespace NRadEngine {
int CEngineEvents::LoadObject(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::LoadAttachedObject(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &, ::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UnloadObjects() { return 0; }
}
namespace NRadEngine {
int CEngineEvents::LoadGPUParticleSystem(::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::LoadParticleSystem(::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
void CEngineEvents::SetSceneTransform(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) {}
}
namespace NRadEngine {
void CEngineEvents::SetCamera(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) {}
}
namespace NRadEngine {
int CEngineEvents::PlayAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, unsigned int, unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::KillAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
void CEngineEvents::SetAnimBlender(::NRadEngine::CSymbol64, float) {}
}
namespace NRadEngine {
int CEngineEvents::SetAnimatedCamera(::NRadEngine::CSymbol64) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::SceneSetCommand(::NRadEngine::CSymbol64, unsigned __int64) { return 0; }
}

namespace NRadEngine {
void CEngineEvents::SetDeltaSeconds(float deltaseconds) { engine->deltaseconds = deltaseconds; }
}

namespace NRadEngine {
void CEngineEvents::PauseHeartBeat(unsigned int pause) {
    if (pause)
        engine->Pause(CEngine::ePauseHeartbeat, SSoundGameSyncs::kMasterPause);
    else
        engine->Unpause(CEngine::ePauseHeartbeat, SSoundGameSyncs::kMasterResume);
}
}

namespace NRadEngine {
void CEngineEvents::PauseSimulation(unsigned int pause) {
    if (pause)
        engine->Pause(CEngine::ePauseSimulation, SSoundGameSyncs::kMasterPause);
    else
        engine->Unpause(CEngine::ePauseSimulation, SSoundGameSyncs::kMasterResume);
}
}

namespace NRadEngine {
void CEngineEvents::HaltEngine(unsigned int s) {
    if (s != 0) {
        engine->flags.flags[0] |= 8;
        return;
    }
    engine->flags.flags[0] &= ~0x8u;
}
}

namespace NRadEngine {
void CEngineEvents::Step(unsigned int count) { engine->Step(count); }
}

namespace NRadEngine {
void CEngineEvents::UseMessageStepping(unsigned int enable) {
    engine->flags.SetTo(0x10u, enable);
}
}

namespace NRadEngine {
void CEngineEvents::SetTimeScale(float s) { if (CGlobal<CClock, 0>::Valid()) CGlobal<CClock, 0>::Instance()->timescale = s; }
}
namespace NRadEngine {
int CEngineEvents::Resize(unsigned int width, unsigned int height) {
    RAD_RETURN_ON_ERROR(engine->Resize(width, height));
    return 0;
}
}

namespace NRadEngine {
int CEngineEvents::EnableAutomaticResize(unsigned int enable) {
    engine->enableautomaticresize = enable;
    return 0;
}
}
namespace NRadEngine {
int CEngineEvents::SetOverrideMaterial(::NRadEngine::CSymbol64, unsigned int) { return 0; }
}
namespace NRadEngine {
void CEngineEvents::EnableWorldAxis(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableGrid(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableDebugLights(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableFPS(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableWireframe(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableNormals(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableTangents(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableBitangents(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::EnableDebugTexture(unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::UseGamepadInputStyle() {}
}
namespace NRadEngine {
void CEngineEvents::UseMayaInputStyle() {}
}
namespace NRadEngine {
void CEngineEvents::UseTrackballCamera() {}
}
namespace NRadEngine {
void CEngineEvents::FocusCamera(unsigned int, unsigned int) {}
}
namespace NRadEngine {
void CEngineEvents::UpdateCamera(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) {}
}
namespace NRadEngine {
void CEngineEvents::ControlCamera(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &) {}
}

namespace NRadEngine {
int CEngineEvents::Capture(const CFixedStringT<512> &savepath, CSymbol64 renderpass, CSymbol64 rendertarget) {
    CFixedStringT<512> path = savepath;
    int erval = engine->GetCapturePath(path, rendertarget, 0);
    if (erval == 0) {
        CFile file((CFixedStringT<512>()));
        erval = file.Open(path, CFlagsT<unsigned int, 1>(6));
        if (erval == 0) {
            erval = engine->Capture(file, renderpass, rendertarget, eCaptureFormatRaw, 0);
            if (erval == 0) {
                engine->Step(1);
                erval = file.Close();
            }
        }
    }
    return erval;
}
}

namespace NRadEngine {
int CEngineEvents::Capture(CStream &stream, CSymbol64 name, CSymbol64 layer) {
    int erval = engine->Capture(stream, name, layer, eCaptureFormatRaw, 0);
    if (erval != 0)
        return erval;
    engine->Step(1);
    return 0;
}
}

namespace NRadEngine {
int CEngineEvents::GetTargetInfo(CSymbol64 name, unsigned int &width, unsigned int &height, unsigned int &format, unsigned int &msaa) {
    return engine->GetTargetInfo(name, width, height, format, msaa);
}
}

namespace NRadEngine {
int CEngineEvents::ProfileBegin(const CFixedStringT<512> &savepath) {
    profilepath = savepath;
    profiletime = CTimer::MilliSeconds();
    return 0;
}
}

namespace NRadEngine {
int CEngineEvents::ProfileEnd(unsigned int maxmills) {
    unsigned int now = (unsigned int)CTimer::MilliSeconds();
    now -= (unsigned int)profiletime;
    unsigned int success = now <= maxmills ? ~0u : 0u;
    unsigned int desired = maxmills;
    unsigned int actual = now;
    CFile file((CFixedStringT<512>()));
    int erval = file.Open(profilepath, CFlagsT<unsigned int, 1>(6));
    if (erval == 0) {
        erval = file.Write(1, &success);
        if (erval == 0) {
            erval = file.Write(1, &desired);
            if (erval == 0) {
                erval = file.Write(1, &actual);
                if (erval == 0)
                    erval = file.Close();
            }
        }
    }
    return erval;
}
}
namespace NRadEngine {
int CEngineEvents::UpdateFlag(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UpdateInt(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UpdateReal(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UpdateVector3(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::C3Vector) { return 0; }
}
namespace NRadEngine {
int CEngineEvents::UpdateVector4(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector) { return 0; }
}

namespace NRadEngine {
void CEngineEvents::AddDebugPrim(unsigned int prim, C3Vector a, C3Vector b, C3Vector c, C3Vector d, C4Vector color, C4Vector color2, const char *text)
{
    engine->EngineDebug().AddDebugPrim((CEngineDebug::EDebugPrim)prim, a, b, c, d, color, color2, text);
}
}

namespace NRadEngine {
void CEngineEvents::RemoveDebugPrims() {
    CEngineDebug &debug = engine->EngineDebug();
    debug.RemoveDebugPrims();
}
}

namespace NRadEngine {
unsigned int CEngineEvents::GetNumDebugPrims() { return 0x1eu; }
}
namespace NRadEngine {
int CEngineEvents::LoadLensFlare(CSymbol64 assetid) {
    int erval = engine->LoadLensFlare(assetid);
    if (erval)
        return erval;
    return 0;
}
int CEngineEvents::UnloadLensFlare() {
    RAD_RETURN_ON_ERROR(engine->LoadLensFlare(kEmptySymbol));
    return 0;
}
}

namespace NRadEngine {
int CEngineEvents::SetCheckAppFocus(unsigned int) { return 0; }
}
