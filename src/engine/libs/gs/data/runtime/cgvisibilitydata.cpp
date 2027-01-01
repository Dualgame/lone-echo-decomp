#include "gs/data/cgvisibilitydata.h"
#include "essentials/cmemorycontext.h"
#include "numerics/cobb.h"
#include "numerics/c3vector.h"
#include "numerics/c3ivector.h"

#include "essentials/cstream.h"
#include "error/errormacros.h"
namespace NRadEngine {
CGVisibilityData::CGVisibilityData()
    : visdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , sectorcelldims(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , sectorobbs(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , regionboxes(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , shadowvisdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , cascadevisdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , cascadelights(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , cellstringsize(0)
    , numshadowlights(0) {}
}

namespace NRadEngine {
int CGVisibilityData::AttachToStream(CStream& stream)
{
    RAD_RETURN_ON_ERROR(visdata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(sectorcelldims.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(sectorobbs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(regionboxes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(shadowvisdata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(cascadevisdata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(cascadelights.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Read(1, &offsets));
    RAD_RETURN_ON_ERROR(stream.Read(1, &cellstringsize));
    RAD_RETURN_ON_ERROR(stream.Read(1, &numshadowlights));
    return 0;
}
}

namespace NRadEngine {
void CGVisibilityData::Reset()
{
    visdata.Reset();
    sectorcelldims.Reset();
    sectorobbs.Reset();
    regionboxes.Reset();
    shadowvisdata.Reset();
    cascadevisdata.Reset();
    offsets = SGVisOffsets();
    cellstringsize = 0;
    numshadowlights = 0;
}
}

namespace NRadEngine {
void CGVisibilityData::AddSectorData(const CTable<unsigned int> &sectorvisdata, const CTable<unsigned int> &sectorshadowvisdata, unsigned int cellresx, unsigned int cellresy, unsigned int cellresz, const COBB &sectorobb)
{
    RAD_ASSERT(sectorvisdata.Used() == cellstringsize * cellresx * cellresy * cellresz);
    sectorcelldims.Grow(C3iVector(cellresx, cellresy, cellresz));
    sectorobbs.Grow(sectorobb);
    visdata.Append(sectorvisdata);
    shadowvisdata.Append(sectorshadowvisdata);
}
}
#include "engine/libs/numerics/cobb.h"
namespace NRadEngine {
template void CTableA<COBB, 0>::SetExternalReadOnly(const void *, unsigned __int64);
}
