#include "io/cstreamingioprocessordata.h"
#include "engine/libs/os/utilities/csyssavedata.h"
namespace NRadEngine {

void ReportStreamingErrors(const CFixedStringT<512> &, SStreamingRequestData &)
{
}
}

namespace NRadEngine {
SInternalStreamingRequest::SInternalStreamingRequest()
    : filedata(nullptr, -1, 0, 0, 0), requestdata(nullptr, 0, nullptr, nullptr, 0, 16, 0), synccallback(nullptr), asynccallback(nullptr), assetserverrequest(0)
{
}
}

namespace NRadEngine {

SFileRequestData::SFileRequestData(CFixedStringT<512> filename_, __int64 filehandle_, unsigned int readuncompressed_, unsigned __int64 readoffset_, unsigned __int64 readsize_)
    : filehandle(filehandle_), filename(filename_), currpos(0), readuncompressed(readuncompressed_), subtype(0), name(kEmptySymbol), type(kEmptySymbol), version(0),
      readoffset(readoffset_), readsize(readsize_)
{
}

SStreamingRequestData::SStreamingRequestData(void *userdata_, unsigned __int64 userindex_, CAllocator *memspace_, char *resultaddr_, unsigned __int64 resultdatasize_, unsigned __int64 alignment_, unsigned int suppressbreakonerr_)
    : status(0), userdata(userdata_), userindex(userindex_), memspace(memspace_), alignment(alignment_), resultaddr(resultaddr_), resultdatasize(resultdatasize_),
      suppressbreakonerr(suppressbreakonerr_), pad(0)
{
}

}
