#include "animation/clightquantizeranimtrigger.h"
#include "animation/canimtrigger.h"
#include "gs/cglightinstance.h"
#include "animation/data/canimtriggerdata.h"
#include "gs/cglight.h"
#include "gs/cgscene.h"
#include "numerics/csignaltransform.h"

namespace NRadEngine {
CLightQuantizerAnimTrigger::CLightQuantizerAnimTrigger(const CAnimTriggerInit &init)
    : CAnimTrigger(init)
    , light(0)
{
    const CLightQuantizerAnimTriggerData &data = *static_cast<const CLightQuantizerAnimTriggerData *>(animtriggerdata);
    CTableXT<CGLightInstance> &lights = init.scene->lightinstances;
    for (unsigned __int64 lightiter = 0; light == 0 && lightiter < lights.Used(); ++lightiter)
    {
        CGLightInstance &light_ = lights[lightiter];
        SGLightParams &params = light_.light->params;
        if (params.name == data.light)
            light = &light_;
    }
}
}

namespace NRadEngine {
void CLightQuantizerAnimTrigger::Initialize(unsigned __int64 unow) { CAnimTrigger::Initialize(unow); }
}

namespace NRadEngine {
void CLightQuantizerAnimTrigger::Enter()
{
    if (light == 0)
        return;

    light->light->SetEnabled(1);
    if (light->light->LightShaftInitialized())
        light->light->EnableLightShaft(1);

    light->SetupIntensityQuantizer(static_cast<const CLightQuantizerAnimTriggerData *>(animtriggerdata)->quantizer);
    light->light->params.s.mode = CSignalTransform::eNormal;

    const CLightQuantizerAnimTriggerData &data = *static_cast<const CLightQuantizerAnimTriggerData *>(animtriggerdata);
    if (data.uend != (unsigned __int64)-1)
    {
        unsigned __int64 udur = data.uend - data.ustart;
        float dur = (float)udur * 0.000001f;
        float cps = dur < 1.1920928955078125e-07f ? 0.0f : 1.0f / dur;
        light->light->params.s.cps = cps;
    }
}
}

namespace NRadEngine {
void CLightQuantizerAnimTrigger::Exit() {
    if (light)
    {
        light->Light().SetEnabled(0);
        if (light->Light().LightShaftInitialized())
            light->Light().EnableLightShaft(0);
        if (!light->Light().Enabled())
            light->ShutdownIntensityQuantizer();
    }
}
}
