#include "components/clightcs.h"
#include "components/ccomponentsystem.h"
#include "containers/ccompactpool.h"
#include "nodes/clight.h"
#include "numerics/c3vector.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "components/ctransformcs.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include "error/cerrmsg.h"
#include "essentials/csymbol64.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
#include <utility>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitLightCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitLightCI) == 8, "sizeof NRadEngine::SInitLightCI");
static_assert(offsetof(::NRadEngine::SInitLightCI, tcs) == 0, "offsetof NRadEngine::SInitLightCI::tcs");
#include "game/cgamesavestream.h"
#include "gs/cglight.h"
#include "gs/cglightinstance.h"

namespace NRadEngine {
int SLightCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle)
{
    s.Copy(color);
    s.Copy(intensity);
    if (s.Loading())
        light->LightInstance().SetPrimaryColor(color * intensity);

    unsigned char enabled = light->Light().Enabled() ? 1 : 0;
    s.Copy(enabled);
    if (s.Loading())
        light->Light().SetEnabled(enabled);

    s.Copy(light->Light().LightParams().attenmethod);

    C3Vector offset = light->ToLocal().T();
    s.Copy(offset);
    if (s.Loading())
        light->SetT(offset);
    return 0;
}
}

namespace NRadEngine {
int CLightCS::InitLightCI(SLightCI &ci, const SLightCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.light = RAD_NEW_IN_(*mspace, CLight)(CLight::DefaultInit());
    ci.light->SetT(cd.offset);
    ci.light->light.Reset();
    ci.light->light.SetPrimaryColor(cd.color * cd.intensity);
    ci.light->light.params.attenmethod = cd.attenuation;
    ci.light->Initialize();
    ci.color = cd.color;
    ci.intensity = cd.intensity;
    SCompactPoolHandle tranf = ((CTransformCS **)context)[0]->Component(compid.actor, kEmptySymbol);
    ((CTransformCS **)context)[0]->Attach(tranf, *ci.light);
    return 0;
}
}

namespace NRadEngine {
int CLightCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CLightCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
CLightCS::CLightCS(const ::NRadEngine::CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components() {}
}

namespace NRadEngine {
CLightCS::~CLightCS() {}
}

namespace NRadEngine {

int CLightCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    CTransformCS *compinit = GameSpaceMT()->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/clightcs.cpp", 125,
                                          RAD_SYM("RAD:CODE ERROR"),
                                          "CTransformCS not found in game space during CLightCS::Initialize");

    return InitializeComponentsFromData(datatable, components, &CLightCS::InitLightCI, &compinit);
}

}

namespace NRadEngine {
int CLightCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CLight *&light = components.entries[i].light;
        if (light) {
            light->Shutdown();
            CAllocator *prev = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(mspace);
            char *mem = CMemory::Destruct(light);
            mspace->Free(mem);
            CMemoryContext::SetCurrent(prev);
            light = nullptr;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CLightCS::SetEnabled(SCompactPoolHandle component, unsigned int enabled)
{
    components.Get(component).light->light.SetEnabled(enabled);
}
}

namespace NRadEngine {
void CLightCS::SetColor(SCompactPoolHandle component, float r, float g, float b) {
    SLightCI &ci = components.Get(component);
    ci.color.x = r;
    ci.color.y = g;
    ci.color.z = b;
    ci.light->LightInstance().SetPrimaryColor(ci.color * ci.intensity);
}
}

namespace NRadEngine {
void CLightCS::SetIntensity(SCompactPoolHandle component, float intensity) {
    SLightCI &ci = components.Get(component);
    ci.intensity = intensity;
    ci.light->LightInstance().SetPrimaryColor(ci.color * ci.intensity);
}
}

namespace NRadEngine {
void CLightCS::SetAttenuation(SCompactPoolHandle h, float v) { components.Get(h).light->light.params.attenmethod = v; }
}

namespace NRadEngine {
void CLightCS::SetOffset(SCompactPoolHandle component, float x, float y, float z) {
    SLightCI & comp = components.Get(component);
    comp.light->SetT(C3Vector(x, y, z));
}
}

namespace NRadEngine {
float CLightCS::Intensity(SCompactPoolHandle component) const { return components.Get(component).intensity; }
}
