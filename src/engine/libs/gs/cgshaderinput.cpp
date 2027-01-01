#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgshaderinput.h"

namespace NRadEngine {
int CGShaderInput::Initialize(const SShaderInputData *inputdata)
{
    sdata = inputdata;
    RAD_RETURN_ON_ERROR(texture.LoadAndInit(inputdata->textureassetid, 0));
    return 0;
}
}

namespace NRadEngine {
int CGShaderInput::Shutdown()
{
    RAD_RETURN_ON_ERROR(texture.UnloadAndShutdown());
    sdata = 0;
    return 0;
}
}
