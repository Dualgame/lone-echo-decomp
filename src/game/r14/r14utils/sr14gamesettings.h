#pragma once

#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { class CViewerCamera; }
namespace NRadEngine { namespace NRadGame { class CR14Game; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine {
class CViewerCameraMgr {
public:
    ::NRadEngine::CViewerCamera * cameras[8];
    CViewerCameraMgr();
    ~CViewerCameraMgr();
    void UseRawCam();
    void UseFreeCam(float);
    void UseTrackballCam();
    void UseMayaTrackballCam();
    void UseTouchCam();
    void UseVRCam();
    void UseDefaultCam();
    ::NRadEngine::CViewerCamera & Camera(unsigned __int64);
    const ::NRadEngine::CViewerCamera & Camera(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CViewerCameraMgr) == 64, "sizeof NRadEngine::CViewerCameraMgr");
static_assert(offsetof(::NRadEngine::CViewerCameraMgr, cameras) == 0, "offsetof NRadEngine::CViewerCameraMgr::cameras");
namespace NRadEngine { namespace NRadGame {
struct SR14GameSettings {
public:
    ::NRadEngine::NRadGame::CR14Game * game;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float announcer;
    float music;
    float sfx;
    float voip;
    float smoothrotationspeed;
    unsigned int languagetextid;
    unsigned int languageaudioid;
    unsigned int HUD() const;
    void SetHUD(unsigned int);
    unsigned int Vibration() const;
    void SetVibration(unsigned int);
    unsigned int EnableYaw() const;
    void SetEnableYaw(unsigned int);
    unsigned int EnablePitch() const;
    void SetEnablePitch(unsigned int);
    unsigned int EnableRoll() const;
    void SetEnableRoll(unsigned int);
    unsigned int EnableSmoothRotation() const;
    void SetEnableSmoothRotation(unsigned int);
    unsigned int VOIPAlwaysOn() const;
    void SetVOIPAlwaysOn(unsigned int);
    unsigned int VOIPPushToTalk() const;
    void SetVOIPPushToTalk(unsigned int);
    unsigned int VOIPPushToMute() const;
    void SetVOIPPushToMute(unsigned int);
    unsigned int HighPerformanceMode() const;
    void SetHighPerformanceMode(unsigned int);
    SR14GameSettings(::NRadEngine::NRadGame::CR14Game *);
    int FromJson(const ::NRadEngine::CJson &, const char *);
    int ToJson(::NRadEngine::CJson &, const char *);
    void Apply();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_FLAG(flags, 0x1u, "HUD");
        RAD_INSPECT_FLAG(flags, 0x2u, "Vibration");
        RAD_INSPECT_FLAG(flags, 0x4u, "EnableYaw");
        RAD_INSPECT_FLAG(flags, 0x8u, "EnablePitch");
        RAD_INSPECT_FLAG(flags, 0x10u, "EnableRoll");
        RAD_INSPECT_FLAG(flags, 0x20u, "EnableSmoothRotation");
        RAD_INSPECT_FLAG(flags, 0x40u, "VOIPAlwaysOn");
        RAD_INSPECT_FLAG(flags, 0x80u, "VOIPPushToTalk");
        RAD_INSPECT_FLAG(flags, 0x100u, "VOIPPushToMute");
        RAD_INSPECT_FLAG(flags, 0x200u, "HighPerformanceMode");
        RAD_INSPECT(announcer);
        RAD_INSPECT(music);
        RAD_INSPECT(sfx);
        RAD_INSPECT(voip);
        RAD_INSPECT(smoothrotationspeed);
        RAD_INSPECT(languagetextid);
        RAD_INSPECT(languageaudioid);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GameSettings) == 40, "sizeof NRadEngine::NRadGame::SR14GameSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, game) == 0, "offsetof NRadEngine::NRadGame::SR14GameSettings::game");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, flags) == 8, "offsetof NRadEngine::NRadGame::SR14GameSettings::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, announcer) == 12, "offsetof NRadEngine::NRadGame::SR14GameSettings::announcer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, music) == 16, "offsetof NRadEngine::NRadGame::SR14GameSettings::music");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, sfx) == 20, "offsetof NRadEngine::NRadGame::SR14GameSettings::sfx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, voip) == 24, "offsetof NRadEngine::NRadGame::SR14GameSettings::voip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, smoothrotationspeed) == 28, "offsetof NRadEngine::NRadGame::SR14GameSettings::smoothrotationspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, languagetextid) == 32, "offsetof NRadEngine::NRadGame::SR14GameSettings::languagetextid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GameSettings, languageaudioid) == 36, "offsetof NRadEngine::NRadGame::SR14GameSettings::languageaudioid");

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14GameSettings::EnableSmoothRotation() const { return flags.True(0x20); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14GameSettings::HUD() const { return flags.True(0x1); }
inline void SR14GameSettings::SetHUD(unsigned int enabled) { flags.SetTo(0x1, enabled); }
inline unsigned int SR14GameSettings::EnableYaw() const { return flags.True(0x4); }
inline void SR14GameSettings::SetEnableYaw(unsigned int enabled) { flags.SetTo(0x4, enabled); }
inline unsigned int SR14GameSettings::EnablePitch() const { return flags.True(0x8); }
inline void SR14GameSettings::SetEnablePitch(unsigned int enabled) { flags.SetTo(0x8, enabled); }
inline unsigned int SR14GameSettings::EnableRoll() const { return flags.True(0x10); }
inline void SR14GameSettings::SetEnableRoll(unsigned int enabled) { flags.SetTo(0x10, enabled); }
inline void SR14GameSettings::SetEnableSmoothRotation(unsigned int enabled) { flags.SetTo(0x20, enabled); }
inline unsigned int SR14GameSettings::VOIPAlwaysOn() const { return flags.True(0x40); }
inline void SR14GameSettings::SetVOIPAlwaysOn(unsigned int enabled) { flags.SetTo(0x40, enabled); }
inline unsigned int SR14GameSettings::VOIPPushToTalk() const { return flags.True(0x80); }
inline void SR14GameSettings::SetVOIPPushToTalk(unsigned int enabled) { flags.SetTo(0x80, enabled); }
inline unsigned int SR14GameSettings::VOIPPushToMute() const { return flags.True(0x100); }
inline void SR14GameSettings::SetVOIPPushToMute(unsigned int enabled) { flags.SetTo(0x100, enabled); }
inline unsigned int SR14GameSettings::HighPerformanceMode() const { return flags.True(0x200); }
inline void SR14GameSettings::SetHighPerformanceMode(unsigned int enabled) { flags.SetTo(0x200, enabled); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
