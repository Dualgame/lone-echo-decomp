#include "engine/libs/numerics/srbftypes.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
}

namespace NRadEngine {
extern const float kLambdaSG12 = 8.209421f;
extern const float kLambdaSG9 = 6.217019f;
extern const float kLambdaSG6 = 4.260223f;
extern const float kLambdaSG5 = 3.627806f;
extern const float kLambdaSphereSG12 = 8.40755f;
extern const float kLambdaSphereSG9 = 3.53178f;
extern const float kLambdaSphereSG6 = 3.0f;
extern const float kLambdaSphereSG5 = 3.0f;
extern const C3Vector kLobeDirsSG12[12] = {C3Vector(-0.864459f, -0.5009737f, 0.04166667f), C3Vector(0.9690159f, -0.21303347f, 0.12500006f),
    C3Vector(-0.56251156f, 0.8001113f, 0.20833343f), C3Vector(-0.12292092f, -0.94858897f, 0.2916667f), C3Vector(0.70884717f, 0.59742004f, 0.37500003f),
    C3Vector(-0.88802147f, 0.03672022f, 0.45833343f), C3Vector(0.5958389f, -0.5929361f, 0.5416667f), C3Vector(-0.036060393f, 0.77979136f, 0.62500006f),
    C3Vector(-0.45226088f, -0.541963f, 0.70833343f), C3Vector(0.6054968f, 0.08147067f, 0.7916667f), C3Vector(-0.39739713f, 0.27649662f, 0.87500006f),
    C3Vector(0.06269624f, -0.27868658f, 0.95833343f)};
extern const C3Vector kLobeDirsSG9[9] = {C3Vector(-0.9229185f, 0.3809659f, 0.055555556f), C3Vector(0.41791913f, -0.8930654f, 0.16666672f),
    C3Vector(0.28750417f, 0.9166138f, 0.27777776f), C3Vector(-0.79710495f, -0.4619405f, 0.38888893f), C3Vector(0.8458264f, -0.18595086f, 0.5f),
    C3Vector(-0.45524204f, 0.6475321f, 0.61111116f), C3Vector(-0.08888431f, -0.68592614f, 0.7222222f), C3Vector(0.42267475f, 0.35623243f, 0.8333334f),
    C3Vector(-0.32839024f, 0.013579132f, 0.94444454f)};
extern const C3Vector kLobeDirsSG6[6] = {C3Vector(-0.2587022f, 0.96235585f, 0.083333336f), C3Vector(-0.4462704f, -0.8592687f, 0.25000012f),
    C3Vector(0.8538984f, 0.3118435f, 0.41666675f), C3Vector(-0.7507843f, 0.30991164f, 0.5833333f), C3Vector(0.28034863f, -0.5990864f, 0.75000006f),
    C3Vector(0.11960895f, 0.38133436f, 0.9166667f)};
extern const C3Vector kLobeDirsSG5[5] = {C3Vector(0.83952636f, -0.53403705f, 0.1f), C3Vector(-0.24764755f, 0.92123324f, 0.30000004f), C3Vector(-0.3991564f, -0.7685533f, 0.5f),
    C3Vector(0.67080927f, 0.24497938f, 0.7000001f), C3Vector(-0.40291294f, 0.16631596f, 0.9000001f)};
extern const C3Vector kLobeDirsSphereSG12[12] = {C3Vector(0.399653f, 0.0f, -0.916667f), C3Vector(-0.487724f, 0.446795f, -0.75f), C3Vector(0.0710103f, -0.809123f, -0.583333f),
    C3Vector(0.553107f, 0.72143f, -0.416667f), C3Vector(-0.953445f, -0.168652f, -0.25f), C3Vector(0.840821f, -0.534861f, -0.0833333f), C3Vector(-0.258702f, 0.962356f, 0.0833333f),
    C3Vector(-0.44627f, -0.859269f, 0.25f), C3Vector(0.853898f, 0.311844f, 0.416667f), C3Vector(-0.750784f, 0.309912f, 0.583333f), C3Vector(0.280349f, -0.599086f, 0.75f),
    C3Vector(0.119609f, 0.381334f, 0.916667f)};
extern const C3Vector kLobeDirsSphereSG9[9] = {
    C3Vector(0.458123f, 0.0f, -0.888889f),
    C3Vector(-0.549602f, 0.503481f, -0.666667f),
    C3Vector(0.0783168f, -0.892376f, -0.444444f),
    C3Vector(0.593225f, 0.773758f, -0.222222f),
    C3Vector(-0.984713f, -0.174183f, 7.45058e-09f),
    C3Vector(0.822658f, -0.523307f, 0.222222f),
    C3Vector(-0.232556f, 0.865094f, 0.444444f),
    C3Vector(-0.343539f, -0.661465f, 0.666667f),
    C3Vector(0.430324f, 0.157154f, 0.888889f),
};
extern const C3Vector kLobeDirsSphereSG6[6] = {C3Vector(0.552771f, 0.0f, -0.833333f), C3Vector(-0.63858f, 0.584992f, -0.5f), C3Vector(0.0862032f, -0.982238f, -0.166667f),
    C3Vector(0.599928f, 0.782501f, 0.166667f), C3Vector(-0.852787f, -0.150846f, 0.5f), C3Vector(0.466403f, -0.296687f, 0.833333f)};
extern const C3Vector kLobeDirsSphereSG5[5] = {C3Vector(0.6f, 0.0f, -0.8f), C3Vector(-0.67581f, 0.619097f, -0.4f), C3Vector(0.087426f, -0.996171f, 1.49012e-08f),
    C3Vector(0.557643f, 0.727347f, 0.4f), C3Vector(-0.590828f, -0.10451f, 0.8f)};
}
