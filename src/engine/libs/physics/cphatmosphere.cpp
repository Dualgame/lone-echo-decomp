#include "physics/cphatmosphere.h"
#include "engine/libs/numerics/srbftypes.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
CPhAtmosphere::CPhAtmosphere()
    : density(1.2754f),
      turbr(-0.3f, 0.3f),
      wlevel(-INFINITY),
      wdensity(1000.0f),
      wturbr(0.0f, 0.0f),
      magnitude(0.0f),
      direction(0.70710677f, 0.0f, 0.70710677f),
      devxz(-0.7f, 0.7f),
      devxy(-0.1f, 0.15f),
      strer(0.2f, 1.0f),
      agitation(1.0f),
      windc(0.0f),
      dxz(0.0f, CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CUniMotion::EAccType(0), 0),
      dxy(0.0f, CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CUniMotion::EAccType(0), 0),
      str(0.0f, CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CRange(0.0f), CUniMotion::EAccType(0), 0)
{
    BeginSimulation();
}
}

namespace NRadEngine {
C3Vector CPhAtmosphere::Wind() const
{
    if (magnitude == 0.0f)
        return windc;

    C3Vector wind = direction * str.position * magnitude;

    C3Vector axis = C3Vector::Cross(direction, C3Vector::unity);
    float amag = axis.Mag();
    if (amag < 1.1920929e-07f)
    {
        axis = C3Vector::unitx;
        amag = 1.0f;
    }
    axis = axis * (1.0f / amag);

    {
        CQuaternion q(0.0f, 0.0f, 0.0f, 0.0f);
        q.FromAngleAxis(dxy.position, axis);
        wind = wind * q;
    }
    {
        CQuaternion q(0.0f, 0.0f, 0.0f, 0.0f);
        q.FromAngleAxis(dxz.position, C3Vector::unity);
        wind = wind * q;
    }

    return wind;
}
}

namespace NRadEngine {
static const CRange kVxz(0.005f, 0.4f);
static const CRange kAxz(0.00005f, 0.001f);
static const CRange kVxy(0.003f, 0.3f);
static const CRange kAxy(0.00004f, 0.0008f);
static const CRange kVst(0.005f, 0.4f);
static const CRange kAst(0.00005f, 0.001f);
static const CRange kSlo(20.0f, 90.0f);
static const CRange kShi(40.0f, 120.0f);
void CPhAtmosphere::BeginSimulation()
{
    CRange vxz = kVxz * agitation;
    CRange axz = kAxz * agitation;
    CRange vxy = kVxy * agitation;
    CRange axy = kAxy * agitation;
    CRange vst = kVst * agitation;
    CRange ast = kAst * agitation;
    CRange stlow(strer.l, strer.l + strer.Magnitude() * 0.3f);
    CRange sthigh(strer.h - strer.Magnitude() * 0.5f, strer.h);
    dxz = CUniMotion(0.0f, devxz, devxz, devxz, vxz, axz, CUniMotion::eDual, 1);
    dxy = CUniMotion(0.0f, devxy, devxy, devxy, vxy, axy, CUniMotion::eDual, 1);
    str = CUniMotion(strer.l, stlow, 0.0f, sthigh, vst, ast, CUniMotion::ePositive, 0);
    str.SetUMStabilityLow(kSlo);
    str.SetUMStabilityHigh(kShi);
}
}

namespace NRadEngine {
void CPhAtmosphere::AdvanceSimulation()
{
    if (magnitude != 0.0f)
    {
        dxz.TimeUnit();
        dxy.TimeUnit();
        str.TimeUnit();
    }
}
}
