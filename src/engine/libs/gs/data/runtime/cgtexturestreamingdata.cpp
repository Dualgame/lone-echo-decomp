#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
#include "gs/data/cgtexturestreamingdata.h"
#include "essentials/cmemorycontext.h"
#include "numerics/cobb.h"

namespace NRadEngine {
int SSectorTSData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(requirements.AttachToStream(stream));
    return 0;
}
}
namespace NRadEngine {
CGTextureStreamingData::CGTextureStreamingData()
    : packfilename(-1LL)
    , textures(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , packfilelayouts(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , objecttsdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , sectorobbs(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , sectortsdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) {}
}

namespace NRadEngine {
int CGTextureStreamingData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &packfilename));
    RAD_RETURN_ON_ERROR(textures.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(packfilelayouts.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(objecttsdata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(sectorobbs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(sectortsdata.AttachElementsToStream(stream));
    return 0;
}
}

namespace NRadEngine {
unsigned int CGTextureStreamingData::Valid() const { return textures.Used() > 0; }
}
namespace NRadEngine {
void CGTextureStreamingData::Reset()
{
    textures.Reset();
    objecttsdata.Reset();
    sectorobbs.Reset();
    for (unsigned __int64 i = 0, count = sectortsdata.Used(); i < count; ++i)
        sectortsdata[i].requirements.Reset();
    sectortsdata.Reset();
}
}

namespace NRadEngine {
const SSectorTSData &CGTextureStreamingData::SectorTexRequirements(unsigned __int64 index) const
{
    return sectortsdata[index];
}
}
