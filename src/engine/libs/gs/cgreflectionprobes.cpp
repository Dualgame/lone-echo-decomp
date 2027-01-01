#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CGReflectionProbes::kReflectionProbeCubemapName = RAD_SYM("k_ambient_spec_cubemaps");
}
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/data/cgreflectionprobemetadata.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/halfvectors.h"
#include "engine/libs/gs/data/cgreflectionprobedata.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgreflectionproberesource.h"

namespace NRadEngine {
void CGReflectionProbes::InitCommon(const SReflectionProbeMetaData &metadata, unsigned int validprobes) {
    data = &metadata;
    if (metadata.NumProbes() && validprobes) {
        const unsigned __int64 numboxes = CMath::Max(metadata.boundingboxes.Used(), (unsigned __int64)64);
        SGConstantBufferInit init;
        init.size = numboxes * sizeof(SGReflectionProbeBox);
        init.name = "probe box buffer";
        init.dynamic = 1;
        init.lifetime = ePersistent;
        init.slot = 7;
        boundingboxes.Initialize(init, CMemoryContext::Gpu());
        proberesources.cubemaps = cubemaps.texture;
        proberesources.boundingboxes = &boundingboxes;
    } else {
        proberesources = *CGlobal<CGEngineResources>(0)->DefaultProbeResources();
    }
}
}
namespace NRadEngine {
unsigned int GetReflectionProbeIndex(const SReflectionProbeMetaData &, unsigned int, const CSphere &, float &);
}
namespace NRadEngine {
const SGProbeResources *CGReflectionProbes::GetReflectionProbe(const CSphere &sphere, unsigned int checkvolumes, unsigned __int64 &probeidx, float &mindist) const
{
    if (!data)
        return 0;
    const unsigned int idx = GetReflectionProbeIndex(*data, checkvolumes, sphere, mindist);
    if (idx != 0xffffffff) {
        probeidx = idx;
        return &proberesources;
    }
    return 0;
}
}

namespace NRadEngine {
CGReflectionProbes::CGReflectionProbes() : data(0), attached(0), padding(0)
{
}
}

namespace NRadEngine {
CGReflectionProbes::~CGReflectionProbes() {}
}

namespace NRadEngine {
int CGReflectionProbes::Initialize(const CGReflectionProbeResource *resource)
{
    cubemaps = resource->cubemaps;
    InitCommon(resource->data->metadata, 1);
    attached = 1;
    return 0;
}
}

namespace NRadEngine {
int CGReflectionProbes::Shutdown()
{
    proberesources = SGProbeResources();
    if (data) {
        if (attached)
            cubemaps = SGTextureData();
        else
            CGSurfaceManager::DestroyTexture(cubemaps, 0, 1);
        boundingboxes.Shutdown();
    }
    data = 0;
    attached = 0;
    return 0;
}
}

namespace NRadEngine {
void CGReflectionProbes::UpdateProbeTransforms(const C44Matrix &transform)
{
    if (data == nullptr)
        return;
    const unsigned __int64 numboxes = data->boundingboxes.Used();
    if (numboxes == 0)
        return;

    C33Matrix transform33;
    transform.ConvertTo33_(transform33);
    SGReflectionProbeBox *mapped = boundingboxes.Map<SGReflectionProbeBox>();
    for (unsigned __int64 i = 0; i < numboxes; ++i) {
        const SGProbeBoundingBox &pb = data->boundingboxes[i];
        C3Vector probepos = pb.probepos;
        C33Matrix proberotation = pb.rotation;
        proberotation *= transform33;
        probepos += transform.Row3AsVec3();

        SGReflectionProbeBox box;
        box.rotation = C4VectorS16N(CQuaternion::QFromRotationMatrix(proberotation).Normalized());
        box.probepos = probepos;
        box.minxyz_maxx = C4HVector(pb.min.x, pb.min.y, pb.min.z, pb.max.x);
        box.maxyz = C2HVector(pb.max.y, pb.max.z);
        mapped[i] = box;
    }
    boundingboxes.Unmap();
    proberesources.boundingboxes = &boundingboxes;
}
}

namespace NRadEngine {
const SGProbeResources *CGReflectionProbes::GetDefaultProbeBinding(unsigned __int64 &probeidx)
{
    probeidx = 0;
    return CGlobal<CGEngineResources>::Instance()->DefaultProbeResources();
}
}
