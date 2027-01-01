#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
void CGIrradianceVolumesData::Detach() {
    volumes.Detach();
    texturenames.Detach();
    dirshadowvolumenames.Detach();
    lightshadowvolumenames.Detach();
    diffusetexturenames.Detach();
    samples.Detach();
    dirshadowsamples.Detach();
    lightshadowsamples.Detach();
    diffusesamples.Detach();
    attached=0;
}
}

namespace NRadEngine {
int CGIrradianceVolumesData::AttachToStream(CStream& stream)
{
    RAD_RETURN_ON_ERROR(volumes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(texturenames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(dirshadowvolumenames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(lightshadowvolumenames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(diffusetexturenames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(samples.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(dirshadowsamples.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(lightshadowsamples.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(diffusesamples.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Read(1, &attached));
    attached = 1;
    return 0;
}
}

#include "engine/libs/io/serialize.h"
#include "engine/libs/io/cserializer.h"
namespace NRadEngine {
int SGIrradianceVolumeData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, sampleoffset, RAD_SYM("sampleoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, diffusesampleoffset, RAD_SYM("diffusesampleoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirshadowsampleoffset, RAD_SYM("dirshadowsampleoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightshadowsampleoffset, RAD_SYM("lightshadowsampleoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, samplecount, RAD_SYM("samplecount")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, textureoffset, RAD_SYM("textureoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowbake, RAD_SYM("shadowbake")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, primarylighttype, RAD_SYM("primarylighttype")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirlightidx, RAD_SYM("dirlightidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, xstep, RAD_SYM("xstep")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, ystep, RAD_SYM("ystep")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, zstep, RAD_SYM("zstep")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, basistype, RAD_SYM("basistype")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, obb, RAD_SYM("obb")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, ignoredynamic, RAD_SYM("ignoredynamic")));
    return 0;
}

int CGIrradianceVolumesData::Serialize(CSerializer &serializer) {
    CSerializerEnableBulk bulk(serializer, 1);
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volumes, RAD_SYM("volumes")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, texturenames, RAD_SYM("texturenames")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirshadowvolumenames, RAD_SYM("dirshadowvolumenames")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightshadowvolumenames, RAD_SYM("lightshadowvolumenames")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, diffusetexturenames, RAD_SYM("diffusetexturenames")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, samples, RAD_SYM("samples")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirshadowsamples, RAD_SYM("dirshadowsamples")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightshadowsamples, RAD_SYM("lightshadowsamples")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, diffusesamples, RAD_SYM("diffusesamples")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, attached, RAD_SYM("attached")));
    return 0;
}
}

namespace NRadEngine {
template void CTableA<CSymbol64, 0>::Append(const CTable<CSymbol64> &);
}
namespace NRadEngine {
float StandIn_sgirradiancevolumedata(float x) { return x * 0.111111112f; }
}
