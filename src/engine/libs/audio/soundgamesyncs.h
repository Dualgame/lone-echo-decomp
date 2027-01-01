#pragma once

namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
struct SSoundGameSyncs {
public:
    static const ::NRadEngine::CSoundSymbol kMasterPause;
    static const ::NRadEngine::CSoundSymbol kMasterResume;
    static const ::NRadEngine::CSoundSymbol kEnvironmentSwitch;
    static const ::NRadEngine::CSoundSymbol kEnvironmentSwitchINT;
    static const ::NRadEngine::CSoundSymbol kEnvironmentSwitchEXT;
    static const ::NRadEngine::CSoundSymbol kMasterVolume;
    static const ::NRadEngine::CSoundSymbol kMusicVolume;
    static const ::NRadEngine::CSoundSymbol kPortalProgression;
    static const ::NRadEngine::CSoundSymbol kPortalVolume;
    static const ::NRadEngine::CSoundSymbol kSFXVolume;
    static const ::NRadEngine::CSoundSymbol kVoiceVolume;
    static const ::NRadEngine::CSoundSymbol kQuadAmbientVolume;
};
}
static_assert(sizeof(::NRadEngine::SSoundGameSyncs) == 1, "sizeof NRadEngine::SSoundGameSyncs");
