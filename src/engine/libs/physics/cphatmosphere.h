#pragma once

#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cunimotion.h"
#include <stddef.h>
namespace NRadEngine { class CRange; }
namespace NRadEngine { class CPlane; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CPhAtmosphere {
public:
    float density;
    ::NRadEngine::CRange turbr;
    float wlevel;
    float wdensity;
    ::NRadEngine::CRange wturbr;
    float magnitude;
    ::NRadEngine::C3Vector direction;
    ::NRadEngine::CRange devxz;
    ::NRadEngine::CRange devxy;
    ::NRadEngine::CRange strer;
    float agitation;
    ::NRadEngine::C3Vector windc;
    ::NRadEngine::CUniMotion dxz;
    ::NRadEngine::CUniMotion dxy;
    ::NRadEngine::CUniMotion str;
    CPhAtmosphere();
    float BaseDensity() const;
    float Density() const;
    const ::NRadEngine::CRange & Turbulence() const;
    void SetDensity(float);
    void SetTurbulence(const ::NRadEngine::CRange &);
    unsigned int HasWater() const;
    ::NRadEngine::CPlane MakeWaterPlane(const ::NRadEngine::C3Vector &) const;
    float WaterLevel() const;
    float WaterDensity() const;
    const ::NRadEngine::CRange & WaterTurbulence() const;
    void DisableWater();
    void SetWaterLevel(float);
    void SetWaterDensity(float);
    void SetWaterTurbulence(const ::NRadEngine::CRange &);
    float Magnitude() const;
    const ::NRadEngine::C3Vector & Direction() const;
    const ::NRadEngine::CRange & DeviationXZ() const;
    const ::NRadEngine::CRange & DeviationXY() const;
    const ::NRadEngine::CRange & Strength() const;
    float Agitation() const;
    const ::NRadEngine::C3Vector & WindConstant() const;
    void SetMagnitude(float);
    void SetDirection(const ::NRadEngine::C3Vector &);
    void SetDeviationXZ(const ::NRadEngine::CRange &);
    void SetDeviationXY(const ::NRadEngine::CRange &);
    void SetStrength(const ::NRadEngine::CRange &);
    void SetAgitation(float);
    void SetWindConstant(const ::NRadEngine::C3Vector &);
    ::NRadEngine::C3Vector Wind() const;
    void BeginSimulation();
    void AdvanceSimulation();
};
}
static_assert(sizeof(::NRadEngine::CPhAtmosphere) == 516, "sizeof NRadEngine::CPhAtmosphere");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, density) == 0, "offsetof NRadEngine::CPhAtmosphere::density");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, turbr) == 4, "offsetof NRadEngine::CPhAtmosphere::turbr");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, wlevel) == 12, "offsetof NRadEngine::CPhAtmosphere::wlevel");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, wdensity) == 16, "offsetof NRadEngine::CPhAtmosphere::wdensity");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, wturbr) == 20, "offsetof NRadEngine::CPhAtmosphere::wturbr");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, magnitude) == 28, "offsetof NRadEngine::CPhAtmosphere::magnitude");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, direction) == 32, "offsetof NRadEngine::CPhAtmosphere::direction");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, devxz) == 44, "offsetof NRadEngine::CPhAtmosphere::devxz");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, devxy) == 52, "offsetof NRadEngine::CPhAtmosphere::devxy");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, strer) == 60, "offsetof NRadEngine::CPhAtmosphere::strer");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, agitation) == 68, "offsetof NRadEngine::CPhAtmosphere::agitation");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, windc) == 72, "offsetof NRadEngine::CPhAtmosphere::windc");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, dxz) == 84, "offsetof NRadEngine::CPhAtmosphere::dxz");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, dxy) == 228, "offsetof NRadEngine::CPhAtmosphere::dxy");
static_assert(offsetof(::NRadEngine::CPhAtmosphere, str) == 372, "offsetof NRadEngine::CPhAtmosphere::str");
namespace NRadEngine {
inline void CPhAtmosphere::SetTurbulence(const CRange & v) { turbr = v; }
inline void CPhAtmosphere::SetWaterTurbulence(const CRange & v) { wturbr = v; }
inline void CPhAtmosphere::SetDeviationXZ(const CRange & v) { devxz = v; }
inline void CPhAtmosphere::SetDeviationXY(const CRange & v) { devxy = v; }
inline void CPhAtmosphere::SetStrength(const CRange & v) { strer = v; }
}

#include "engine/libs/numerics/cplane.h"
#include "engine/libs/numerics/c3vector.h"
#include "math.h"
namespace NRadEngine {
inline float CPhAtmosphere::Density() const { return density + density * turbr.Value(); }
inline float CPhAtmosphere::WaterDensity() const { return wdensity + wdensity * wturbr.Value(); }
inline CPlane CPhAtmosphere::MakeWaterPlane(const C3Vector &g) const {
    const float gmag = g.Mag();
    const float level = gmag < 1.1920929e-07f ? -INFINITY : wlevel;
    return CPlane(g * (-1.0f / gmag), level);
}
}

inline void NRadEngine::CPhAtmosphere::SetAgitation(float a0) { agitation = a0; }
inline void NRadEngine::CPhAtmosphere::SetDensity(float a0) { density = a0; }
inline void NRadEngine::CPhAtmosphere::SetDirection(const ::NRadEngine::C3Vector &a0) { direction = a0; }
inline void NRadEngine::CPhAtmosphere::SetMagnitude(float a0) { magnitude = a0; }
inline void NRadEngine::CPhAtmosphere::SetWaterDensity(float a0) { wdensity = a0; }
inline void NRadEngine::CPhAtmosphere::SetWaterLevel(float a0) { wlevel = a0; }
