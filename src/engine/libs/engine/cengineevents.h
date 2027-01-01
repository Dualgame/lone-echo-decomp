#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { class CEngine; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLevelLoadOptions; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CEngineEvents {
public:
    ::NRadEngine::CEngine * engine;
    enum EMarker : int { eNoMarker = 1, eMarkerExecuted = 2 };
    ::NRadEngine::CEngineEvents::EMarker marker;
    unsigned int _pad;
    unsigned __int64 profiletime;
    ::NRadEngine::CFixedStringT<512> profilepath;
    CEngineEvents();
    virtual ~CEngineEvents();
    virtual void EnqueueMarker();
    virtual unsigned int MarkerExecuted();
    virtual int LoadLevel(::NRadEngine::CSymbol64, const ::NRadEngine::CLevelLoadOptions &);
    virtual int UnloadLevels();
    virtual int LoadObject(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &);
    virtual int LoadAttachedObject(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &, ::NRadEngine::CSymbol64);
    virtual int UnloadObjects();
    virtual int LoadGPUParticleSystem(::NRadEngine::CSymbol64);
    virtual int LoadParticleSystem(::NRadEngine::CSymbol64);
    virtual void SetSceneTransform(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    virtual void SetCamera(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    virtual int PlayAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, unsigned int, unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual int KillAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual void SetAnimBlender(::NRadEngine::CSymbol64, float);
    virtual int SetAnimatedCamera(::NRadEngine::CSymbol64);
    virtual int SceneSetCommand(::NRadEngine::CSymbol64, unsigned __int64);
    virtual void SetDeltaSeconds(float);
    virtual void PauseHeartBeat(unsigned int);
    virtual void PauseSimulation(unsigned int);
    virtual void HaltEngine(unsigned int);
    virtual void Step(unsigned int);
    virtual void UseMessageStepping(unsigned int);
    virtual void SetTimeScale(float);
    virtual int Resize(unsigned int, unsigned int);
    virtual int EnableAutomaticResize(unsigned int);
    virtual int SetOverrideMaterial(::NRadEngine::CSymbol64, unsigned int);
    virtual void EnableWorldAxis(unsigned int);
    virtual void EnableGrid(unsigned int);
    virtual void EnableDebugLights(unsigned int);
    virtual void EnableFPS(unsigned int);
    virtual void EnableWireframe(unsigned int);
    virtual void EnableNormals(unsigned int);
    virtual void EnableTangents(unsigned int);
    virtual void EnableBitangents(unsigned int);
    virtual void EnableDebugTexture(unsigned int);
    virtual void AddDebugPrim(unsigned int, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C4Vector, ::NRadEngine::C4Vector, const char *);
    virtual void RemoveDebugPrims();
    virtual unsigned int GetNumDebugPrims();
    virtual void UseGamepadInputStyle();
    virtual void UseMayaInputStyle();
    virtual void UseTrackballCamera();
    virtual void FocusCamera(unsigned int, unsigned int);
    virtual void UpdateCamera(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    virtual void ControlCamera(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    virtual int Capture(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual int Capture(::NRadEngine::CStream &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual int GetTargetInfo(::NRadEngine::CSymbol64, unsigned int &, unsigned int &, unsigned int &, unsigned int &);
    virtual int ProfileBegin(const ::NRadEngine::CFixedStringT<512> &);
    virtual int ProfileEnd(unsigned int);
    virtual int UpdateFlag(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
    virtual int UpdateInt(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    virtual int UpdateReal(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float);
    virtual int UpdateVector3(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::C3Vector);
    virtual int UpdateVector4(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector);
    virtual int LoadLensFlare(::NRadEngine::CSymbol64);
    virtual int UnloadLensFlare();
    virtual int SetCheckAppFocus(unsigned int);
    void SetEngine(::NRadEngine::CEngine *);
};
}
static_assert(sizeof(::NRadEngine::CEngineEvents) == 544, "sizeof NRadEngine::CEngineEvents");
static_assert(offsetof(::NRadEngine::CEngineEvents, engine) == 8, "offsetof NRadEngine::CEngineEvents::engine");
static_assert(offsetof(::NRadEngine::CEngineEvents, marker) == 16, "offsetof NRadEngine::CEngineEvents::marker");
static_assert(offsetof(::NRadEngine::CEngineEvents, _pad) == 20, "offsetof NRadEngine::CEngineEvents::_pad");
static_assert(offsetof(::NRadEngine::CEngineEvents, profiletime) == 24, "offsetof NRadEngine::CEngineEvents::profiletime");
static_assert(offsetof(::NRadEngine::CEngineEvents, profilepath) == 32, "offsetof NRadEngine::CEngineEvents::profilepath");

inline NRadEngine::CEngineEvents::CEngineEvents() : engine(nullptr), marker(eNoMarker), _pad(0) {}

inline NRadEngine::CEngineEvents::~CEngineEvents() {}

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
}

inline void NRadEngine::CEngineEvents::SetEngine(::NRadEngine::CEngine *a0) { engine = a0; }
