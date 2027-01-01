#include "engine/libs/resource/cfileresourcetable.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/os/csyscompression.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cspinlockptr.h"

namespace NRadEngine {
static int LoadFileData(const CFixedStringT<512> &filepath, CMemBlockA<16> &data, const CPair<CSymbol64, CSymbol64> &id, CAllocator *cpualloc)
{
    const CSymbol64 resourcetype = id.first;
    if (resourcetype == RAD_SYM("CWWiseSoundBankResource"))
    {
        CMemBlock unaligned(0, cpualloc);
        RAD_RETURN_ON_ERROR(CSysCompression::DecompressAndReadFileSync(unaligned, filepath));
        const unsigned __int64 size = unaligned.Size();
        void *alignedmem = CMemoryContext::Current().AllocAligned(256, size);
        CMemory::Copy(alignedmem, unaligned.Get(), size);
        data.Attach(alignedmem, size);
    }
    else
    {
        RAD_RETURN_ON_ERROR(CSysCompression::DecompressAndReadFileSync(data, filepath));
    }
    return 0;
}
}

namespace NRadEngine {
static int LoadGpuFileData(const CFixedStringT<512> &filepath, CMemBlockA<16> &data, CAllocator *cpualloc)
{
    CMemBlock unaligned(0, cpualloc);
    RAD_RETURN_ON_ERROR(CSysCompression::DecompressAndReadFileSync(unaligned, filepath));
    if (unaligned.Size() == 4)
        return 0;
    CAllocator &gpuallocator = CMemoryContext::Gpu();
    const unsigned __int64 totalsize = unaligned.Size() - 4;
    CMemBlockA<32768> aligned(totalsize, &gpuallocator);
    CMemory::Copy(aligned.Get(), unaligned.GetString() + 4, totalsize);
    data.Attach(aligned.Get(), totalsize, &gpuallocator);
    aligned.Detach();
    return 0;
}
}

#include "engine/libs/resource/cfileresourcetable.h"
#include "resource/cresource.h"
#include "essentials/callocatorselect.h"
#include "engine/libs/gs/cgrawinterface.h"
namespace NRadEngine {
void CFileResourceTable::DestroyFileResource(CFileResourceData *data) {
    if (!data)
        return;
    if (data->resource) {
        CAllocatorSelect select(data->resource->mspace);
        DestroyResource(*data->resource);
        data->resource = 0;
    }
    for (unsigned __int64 i = 0; i < 2; ++i) {
        CMemBlockA<16> &block = data->data[i];
        if (i == 1 && block.Size() > 0) {
            void *memory = block.Get();
            CAllocator &allocator = *block.Allocator();
            block.Detach();
            CGRawInterface::DeferredGpuFree(allocator, memory);
        } else {
            block.Resize(0, 0);
        }
    }
    RAD_DELETE_IN_(*data->memspace, data);
}
}

namespace NRadEngine {
CFileResourceTable::CFileResourceTable() : resources(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), lock(CMemoryContext::Current())
{
    memspace = &CMemoryContext::System();
    resources.SetAllocator(*memspace);
}
}

namespace NRadEngine {
CFileResourceTable::~CFileResourceTable()
{
    RAD_ASSERT(!resources.Used());
}
}

namespace NRadEngine {
unsigned int CFileResourceTable::ResourceExists(const CPair<CSymbol64, CSymbol64> &id) const
{
    return resources.FindKey(id) != ~0ull;
}
}

namespace NRadEngine {
int CFileResourceTable::LoadResource(const CPair<CSymbol64, CSymbol64> &id, const CSymbol64 *assettypes, CPresenceInit *init, CResource *&resource)
{
    CSpinLocker locker(lock, 0, 1);
    const CSymbol64 resourcename = id.second;
    const CSymbol64 primaryassettype = assettypes[ePrimarySubType];
    RAD_ASSERT(primaryassettype != kEmptySymbol);
    resource = nullptr;
    unsigned __int64 resindex;
    const unsigned int alreadyloaded = resources.FindKey(id, resindex);
    if (alreadyloaded)
    {
        resource = resources.GetValue(resindex)->resource;
        return 0;
    }
    CGlobal<CResourceLoader> loader(nullptr);
    CAllocatorSelect s_(memspace);
    CFileResourceData *filedata = RAD_NEW_IN_(*memspace, CFileResourceData)();
    filedata->memspace = memspace;
    const char *resourcemem[kNumAssetSubTypes] = {0};
    unsigned __int64 resourcesizes[kNumAssetSubTypes] = {0};
    CFixedStringT<512> filepath;
    for (unsigned int i = 0; i < kNumAssetSubTypes; ++i)
    {
        if (assettypes[i] == kEmptySymbol)
            continue;
        int result = loader->GetPathForResource(assettypes[i], resourcename, filepath);
        if (result != 0)
        {
            DestroyFileResource(filedata);
            return result;
        }
        do {
            if (result != 0)
                ProxyHandleError(result);
        } while (0);
        CMemBlockA<16> &block = filedata->data[i];
        block.SetAllocator(*memspace);
        if (i == 1)
        {
            {
                CSuppressErrorBreakSelect sb_(!CEnvData<CErrorDb, 0>::Instance_().BreakOnError());
                result = LoadGpuFileData(filepath, block, memspace);
            }
            if (result != 0)
            {
                DestroyFileResource(filedata);
                return result;
            }
            do {
                if (result != 0)
                    ProxyHandleError(result);
            } while (0);
        }
        else
        {
            {
                CSuppressErrorBreakSelect sb_(!CEnvData<CErrorDb, 0>::Instance_().BreakOnError());
                result = LoadFileData(filepath, block, id, memspace);
            }
            if (result != 0)
            {
                DestroyFileResource(filedata);
                return result;
            }
            do {
                if (result != 0)
                    ProxyHandleError(result);
            } while (0);
        }
        resourcemem[i] = block.GetString();
        resourcesizes[i] = block.Size();
    }
    resource = CreateResource(id, resourcemem, resourcesizes, init, this);
    if (!resource)
    {
        DestroyFileResource(filedata);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/resource/cfileresourcetable.cpp", 439, RAD_SYM("RAD:CODE ERROR"), "Unable to create resource %s with type %s", resourcename.String(), primaryassettype.String());
    }
    filedata->data[1].Resize(0, 0);
    filedata->resource = resource;
    resources.InsertSorted(id, filedata);
    return 0;
}
}

namespace NRadEngine {
void CFileResourceTable::ReleaseResource(CResource &resource)
{
    const CPair<CSymbol64, CSymbol64> &id = resource.GetID();
    CSpinLocker locker(lock, 0, 1);
    const unsigned __int64 idx = resources.FindKey(id);
    RAD_ASSERT(idx != ~0ull);
    CFileResourceData *filedata = resources.GetValue(idx);
    DestroyFileResource(filedata);
    resources.RemoveKey(id);
}
}
