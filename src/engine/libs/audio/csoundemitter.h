#pragma once

#include "engine/libs/audio/csoundobject.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include <stddef.h>
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { struct SEmitterHandle; }
namespace NRadEngine { struct SSoundRaycastHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SReverbBusInfo; }
namespace NRadEngine { struct SSoundAuxSend; }
namespace NRadEngine { struct TParamRequestHandle; }
namespace NRadEngine {
class CSoundEmitter : public ::NRadEngine::CSoundObject {
public:
    static const unsigned __int64 kMaxInterpolatedPositions;
    static const unsigned __int64 kMaxAuxSendValues;
    ::NRadEngine::CSoundPlayer * soundplayer;
    ::NRadEngine::SEmitterHandle * handle;
    ::NRadEngine::SSoundRaycastHandle * raycasthandle;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> interpolatedpositions;
    ::NRadEngine::CTable<::NRadEngine::SSoundHandle *> sounds;
    ::NRadEngine::CTable<::NRadEngine::CSoundSymbol> overrideswitches;
    ::NRadEngine::CMap<::NRadEngine::CSoundSymbol,::NRadEngine::CSoundSymbol> switchvalues;
    float occlusion;
    float obstruction;
    float portalinfluence;
    float reverbinfluence;
    unsigned int listenermask;
    unsigned int interpolate;
    unsigned int interpolated;
    ::NRadEngine::SPad<4> pad;
    unsigned int objectid;
    unsigned int _pad;
protected:
    virtual void OnAttach();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundObject::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSoundEmitter(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundEmitter();
    virtual void Condemn();
    virtual void Initialize(const char *, unsigned int, unsigned int);
    virtual void Shutdown();
    virtual void Update();
    virtual void InitializeAs2D();
    virtual void LinkToParent(::NRadEngine::CNode *);
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    virtual void OnSimulationBefore(float);
    virtual void OnSimulationAfter(float);
    virtual void UpdateParameter(::NRadEngine::CSymbol64, ::NRadEngine::CSoundSymbol, float);
    unsigned __int64 SoundCount() const;
    void PauseAll(float);
    void ResumeAll(float);
    void StopAll(float);
    virtual ::NRadEngine::SSoundHandle * CreateSound(::NRadEngine::CSoundSymbol, unsigned int);
    virtual void DestroySound(::NRadEngine::SSoundHandle *);
    virtual void DestroyAllSounds();
    virtual unsigned int IsPlaying(::NRadEngine::CSoundSymbol) const;
    virtual unsigned int StopPlaying(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int SetSwitch(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    virtual CSoundSymbol GetSwitch(CSoundSymbol) const { return CSoundSymbol(0); }
    virtual unsigned int ResetSwitch(::NRadEngine::CSoundSymbol);
    virtual const CMap<CSoundSymbol, CSoundSymbol>&GetSwitchList() const { return switchvalues; }
    virtual unsigned int Trigger(::NRadEngine::CSoundSymbol);
    virtual unsigned int SetParameter(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SReverbBusInfo> &);
    virtual unsigned int SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SSoundAuxSend> &, unsigned int);
    virtual unsigned int ResetAuxSendValues();
    virtual unsigned int SetObstructionOcclusion(float a, float b) { obstruction = a; occlusion = b; return 0; }
    float GetOcclusion() const;
    float GetObstruction() const;
    void SetPortalInfluence(float);
    void SetReverbInfluence(float);
    float GetPortalInfluence() const;
    float GetReverbInfluence() const;
    virtual unsigned int SetVolume(float);
    virtual void SetFixedVolume(float, unsigned int);
    virtual unsigned int FixedVolume() const { return (flags.flags[0] >> 3) & 1; }
    virtual int SetListenerMask(unsigned int);
    virtual unsigned int SendSoundEvent(::NRadEngine::CSoundSymbol, unsigned int);
    virtual unsigned int HasPlayingEvents() const;
    virtual void SetInterpolate(unsigned int);
    virtual unsigned int GetInterpolate() const { return interpolate; }
    virtual void SetInterpolated(unsigned int);
    virtual void SetInterpolatedPosition(const ::NRadEngine::C3Vector &);
    virtual void SetInterpolatedPositions(const ::NRadEngine::CTable<::NRadEngine::C3Vector> &);
    virtual void AddInterpolatedPosition(const ::NRadEngine::C3Vector &);
    virtual void ClearInterpolatedPositions();
    virtual void AddOverrideSwitch(::NRadEngine::CSoundSymbol);
    virtual void ClearOverrideSwitches();
    virtual const CTable<CSoundSymbol> &GetOverrideSwitches() const { return overrideswitches; }
    virtual unsigned int ShouldOverrideSwitches() const { return overrideswitches.iused > 0; }
    virtual unsigned int NeedsToOverride(::NRadEngine::CSoundSymbol) const;
    void SetUnmanaged(unsigned int);
    unsigned int ObjectID() const;
    virtual void ResetSoundObject(unsigned int);
    void SetSoundPlayer(::NRadEngine::CSoundPlayer *);
    ::NRadEngine::CSoundPlayer * SoundPlayer() const;
    void SetHandle(::NRadEngine::SEmitterHandle *);
    virtual unsigned int IsParameterValid(::NRadEngine::TParamRequestHandle) const;
    virtual ::NRadEngine::TParamRequestHandle RegisterParameterRequest(::NRadEngine::CSoundSymbol);
    virtual void UnregisterParameterRequest(::NRadEngine::TParamRequestHandle);
    virtual unsigned int RetrieveParameter(::NRadEngine::TParamRequestHandle, float &) const;
};
}
static_assert(sizeof(::NRadEngine::CSoundEmitter) == 504, "sizeof NRadEngine::CSoundEmitter");
static_assert(offsetof(::NRadEngine::CSoundEmitter, soundplayer) == 208, "offsetof NRadEngine::CSoundEmitter::soundplayer");
static_assert(offsetof(::NRadEngine::CSoundEmitter, handle) == 216, "offsetof NRadEngine::CSoundEmitter::handle");
static_assert(offsetof(::NRadEngine::CSoundEmitter, raycasthandle) == 224, "offsetof NRadEngine::CSoundEmitter::raycasthandle");
static_assert(offsetof(::NRadEngine::CSoundEmitter, interpolatedpositions) == 232, "offsetof NRadEngine::CSoundEmitter::interpolatedpositions");
static_assert(offsetof(::NRadEngine::CSoundEmitter, sounds) == 288, "offsetof NRadEngine::CSoundEmitter::sounds");
static_assert(offsetof(::NRadEngine::CSoundEmitter, overrideswitches) == 344, "offsetof NRadEngine::CSoundEmitter::overrideswitches");
static_assert(offsetof(::NRadEngine::CSoundEmitter, switchvalues) == 400, "offsetof NRadEngine::CSoundEmitter::switchvalues");
static_assert(offsetof(::NRadEngine::CSoundEmitter, occlusion) == 464, "offsetof NRadEngine::CSoundEmitter::occlusion");
static_assert(offsetof(::NRadEngine::CSoundEmitter, obstruction) == 468, "offsetof NRadEngine::CSoundEmitter::obstruction");
static_assert(offsetof(::NRadEngine::CSoundEmitter, portalinfluence) == 472, "offsetof NRadEngine::CSoundEmitter::portalinfluence");
static_assert(offsetof(::NRadEngine::CSoundEmitter, reverbinfluence) == 476, "offsetof NRadEngine::CSoundEmitter::reverbinfluence");
static_assert(offsetof(::NRadEngine::CSoundEmitter, listenermask) == 480, "offsetof NRadEngine::CSoundEmitter::listenermask");
static_assert(offsetof(::NRadEngine::CSoundEmitter, interpolate) == 484, "offsetof NRadEngine::CSoundEmitter::interpolate");
static_assert(offsetof(::NRadEngine::CSoundEmitter, interpolated) == 488, "offsetof NRadEngine::CSoundEmitter::interpolated");
static_assert(offsetof(::NRadEngine::CSoundEmitter, pad) == 492, "offsetof NRadEngine::CSoundEmitter::pad");
static_assert(offsetof(::NRadEngine::CSoundEmitter, objectid) == 496, "offsetof NRadEngine::CSoundEmitter::objectid");
static_assert(offsetof(::NRadEngine::CSoundEmitter, _pad) == 500, "offsetof NRadEngine::CSoundEmitter::_pad");

namespace NRadEngine {
inline unsigned __int64 CSoundEmitter::SoundCount() const { return sounds.Used(); }
}

namespace NRadEngine {
inline CSymbol64 CSoundEmitter::Category_() { return CNode3D::Category_(); }
inline CSymbol64 CSoundEmitter::Identity_() { return RAD_SYM("CSoundEmitter"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CSoundEmitter::HasPlayingEvents() const { return 0; }
inline unsigned int CSoundEmitter::ResetAuxSendValues() { return 0; }
inline unsigned int CSoundEmitter::ResetParameter(::NRadEngine::CSoundSymbol, float) { return 0; }
inline unsigned int CSoundEmitter::ResetSwitch(::NRadEngine::CSoundSymbol) { return 0; }
inline unsigned int CSoundEmitter::SendSoundEvent(::NRadEngine::CSoundSymbol, unsigned int) { return 0; }
inline unsigned int CSoundEmitter::SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SReverbBusInfo> &) { return 0; }
inline unsigned int CSoundEmitter::SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SSoundAuxSend> &, unsigned int) { return 0; }
inline int CSoundEmitter::SetListenerMask(unsigned int) { return 0; }
inline unsigned int CSoundEmitter::SetParameter(::NRadEngine::CSoundSymbol, float, float) { return 0; }
inline unsigned int CSoundEmitter::SetSwitch(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol) { return 0; }
inline unsigned int CSoundEmitter::SetVolume(float) { return 0; }
inline unsigned int CSoundEmitter::Trigger(::NRadEngine::CSoundSymbol) { return 0; }
inline void CSoundEmitter::OnAttach() {}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline float NRadEngine::CSoundEmitter::GetPortalInfluence() const { return portalinfluence; }
inline unsigned int NRadEngine::CSoundEmitter::ObjectID() const { return objectid; }
inline void NRadEngine::CSoundEmitter::SetHandle(::NRadEngine::SEmitterHandle *a0) { handle = a0; }
inline void NRadEngine::CSoundEmitter::SetSoundPlayer(::NRadEngine::CSoundPlayer *a0) { soundplayer = a0; }
inline ::NRadEngine::CSoundPlayer * NRadEngine::CSoundEmitter::SoundPlayer() const { return soundplayer; }
inline void NRadEngine::CSoundEmitter::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundObject::Category_(); a1 = ::NRadEngine::CSoundObject::Identity_(); } else ::NRadEngine::CSoundObject::StaticParentInfo(a0, a1, a2 - 1); }
