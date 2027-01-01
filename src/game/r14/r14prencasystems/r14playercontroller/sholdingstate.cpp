#include "game/r14/r14prencasystems/r14playercontroller/sholdingstate.h"
namespace NRadEngine { namespace NRadGame {
static C3Vector kLeftArmColor(1.0f, 0.0f, 0.0f);
static C3Vector kRightArmColor(0.0f, 1.0f, 0.0f);
} }
namespace NRadEngine { namespace NRadGame {
SHoldingState::SHoldingState() : armcolor(kLeftArmColor), trinormal(0.0f), deltacampos(0.0f), hasstopped(0), prevhandposvr(0.0f), prevhandvelvr(0.0f) {}
}}

namespace NRadEngine {
C3Vector NRadGame::SHoldingState::UpdateState(float dt, C3Vector pos, C3Vector vel, float deaccelbase, float deaccelstopped) {
    float vmag = vel.Mag();
    if (vmag < 2.38418579e-07f) {
        hasstopped = 1;
        return vel;
    }
    float deaccelrate = deaccelbase;
    if (hasstopped) deaccelrate = deaccelstopped;
    float deaccel = deaccelrate * dt;
    if (vmag > 4.76837158e-07f) {
        vmag = CMath::Max(vmag - deaccel, 0.0f);
        vel = vel.Normalized() * vmag;
    }
    return vel;
}
}
