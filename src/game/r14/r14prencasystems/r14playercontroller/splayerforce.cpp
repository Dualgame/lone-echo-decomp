#include "game/r14/r14prencasystems/r14playercontroller/splayerforce.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine { namespace NRadGame {
C3Vector SPlayerForce::Integrate(float scale, C3Vector vel, float dt) {
    if (dir.Mag() == 0.0f)
        return vel;
    dir = dir.Normalized();
    if (AtMaxVelocity(scale, vel))
        state = eNone;
    if (state == eStart) {
        C3Vector dv = (scale * accel * dt) * dir;
        if (perpaxis.SquaredMag() > 4.76837158e-07f)
            dv = dv - C3Vector::Dot(dv, perpaxis) * perpaxis;
        vel += dv;
    }
    remainingtime -= dt;
    if (AtMaxVelocity(scale, vel) || remainingtime < 0.0f)
        state = eNone;
    return vel;
}
unsigned int SPlayerForce::AtMaxVelocity(float scale, const C3Vector &vel) {
    if (vel.Dot(dir * CMath::Sign<float>(scale)) > maxvel - 9.53674316e-07f)
        return 1;
    return 0;
}
}}
