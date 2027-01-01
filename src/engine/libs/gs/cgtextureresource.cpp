#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgtexturecache.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "containers/cmemblock.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "resource/cresourceloader.h"
#include "io/cfile.h"

namespace NRadEngine {
static void LoadMip(const CMemBlock &packfile, unsigned __int64 packoffset, unsigned __int64 packsize, char *dest, unsigned __int64 decompressedsize)
{
    CMemory::Copy(dest, (const char *)packfile.Get() + packoffset, decompressedsize);
}
}

namespace NRadEngine {
void CGTextureResource::ComputeMipClampOffset() {
    if (data->streamingdisabled) {
        mipclampoffset = 0;
        return;
    }
    unsigned int w = CMath::RoundToPowerOf2(data->maxwidth);
    unsigned int h = CMath::RoundToPowerOf2(data->maxheight);
    if (w == h) {
        mipclampoffset = 0;
        return;
    }
    unsigned int mn = CMath::Min(w, h);
    unsigned int mx = CMath::Max(w, h);
    mipclampoffset = MostSignificantBit(mx) - MostSignificantBit(mn);
}
}

namespace NRadEngine {
int CGTextureResource::CreatePackfilePath(CSymbol64 rawtype, CSymbol64 name, CFixedStringT<512> &filepath)
{
    return CGlobal<CResourceLoader>::Instance()->GetPathForResource(rawtype, name, filepath);
}
}

namespace NRadEngine {
}
namespace NRadEngine {
unsigned __int64 CGTextureResource::CalculateSizeAtMipCount(const STextureStreamData &d, unsigned __int64 n) {
    unsigned __int64 size = 0;
    for (__int64 i = n - 1; i >= 0; --i)
        size += d.reversedmipsizes[i];
    return size;
}
}
namespace NRadEngine {

}

namespace NRadEngine {

int CGTextureResource::ForceLoadAllMips(CGTextureResource *resource)
{
    if (resource->MipCount() == resource->MaxMipCount())
        return 0;

    CSystemAllocatorSelect s_;
    CSymbol64 rawtype = CResource::ComputeAssetType(RAD_SYM("RawTexturePackfile"), (EAssetSubType)0);
    CFixedStringT<512> filepath;
    RAD_CHECK_RETURN(CreatePackfilePath(rawtype, resource->Name(), filepath));

    CMemBlock packfile;
    unsigned int load = 0;
    int err = -1;
    {
        CSuppressErrorBreakSelect sb_(load || !CEnvData<CErrorDb, 0>::Instance()->BreakOnError());
        err = ReadFileIntoMemBlock(packfile, filepath, 1);
    }
    do { do { if (err != 0) ProxyHandleError(err); } while (0); } while (0);

    const STextureStreamData &packfilelayout = resource->PackfileLayout();
    const unsigned __int64 curmip = resource->MipCount();
    const unsigned __int64 targetmip = resource->MaxMipCount();
    const unsigned __int64 totalsz = CalculateSizeAtMipCount(packfilelayout, targetmip);
    const unsigned __int64 width = resource->MaxWidth();
    const unsigned __int64 height = resource->MaxHeight();
    const unsigned __int64 pitchorlinearsize = packfilelayout.reversedmipsizes[targetmip - 1];

    CGSComputeContext &context = *CGlobal<CGTextureCache>::Instance()->ComputeContext();
    unsigned __int64 labelsrc = 0;
    volatile unsigned __int64 *label = &labelsrc;
    SDeviceTextureReplaceDesc replacedesc;
    if (!BeginMipLoad(context, resource, totalsz, width, height, targetmip, pitchorlinearsize, &replacedesc, label))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgtextureresource.cpp", 288, RAD_SYM("RAD:DATA ERROR"),
                                          "Failed to allocate texture memory. Do you have the '-notexturestreaming' command line flag set by accident?");

    unsigned __int64 texoffset = 0;
    for (unsigned __int64 i = targetmip - 1; i >= curmip; --i) {
        const unsigned __int64 packoffset = packfilelayout.reversedmipoffsets[i] + 4;
        const unsigned __int64 decompressedsize = packfilelayout.reversedmipsizes[i];
        LoadMip(packfile, packoffset, packfilelayout.reversedcmpmipsizes[i], replacedesc.gpuaddr + texoffset, decompressedsize);
        texoffset += decompressedsize;
    }

    while (*label != 1) {
    }

    RAD_CHECK_RETURN(FinalizeMipLoad(&replacedesc));
    resource->ReplaceDeviceTexture(&replacedesc);
    return 0;
}
}
