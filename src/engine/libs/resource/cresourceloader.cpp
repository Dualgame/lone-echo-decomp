#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/threading/cthreadselect.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/resource/cassetid.h"
#include "engine/libs/essentials/cglobal.h"

namespace NRadEngine {
static const CSymbol64 kResourceError = RAD_SYM("ResourceError:");
}

namespace NRadEngine {
#ifndef RAD_SRC
#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/resource/cresourceloader.cpp"
#endif
int CResourceLoader::GetPathForResource(CSymbol64 assettype, CSymbol64 name, CFixedStringT<512> &outpath) const {
    if (!CGlobal<CFileTypes, 0>::Instance()->BuildPath(assettype, name, outpath))
        return CErrMsg::CreateAndAddError(RAD_SRC, 63, RAD_SYM("RAD:CODE ERROR"), "Asset type %s wasn't registered with CFileTypes",
                                          assettype.String());
    CAssetID assetid(assettype, name);
    if (resourcepathcb)
        resourcepathcb(assetid, outpath);
    return 0;
}
}
namespace NRadEngine {
int CResourceLoader::LoadResource(CResource *&resource, const CPair<CSymbol64, CSymbol64> &id, const CSymbol64 *assettypes, CPresenceInit *init, unsigned __int64 flags)
{
    CArchive *archive = CThreadSelect<CArchive, 1>::Instance();
    unsigned int inarchive = 0;
    CArchive *containingarchive = 0;
    unsigned __int64 resourceidx = (unsigned __int64)-1;
    CResourceTable *restable = CThreadSelect<CResourceTable, 0x52455343>::Instance();
    if (!restable) {
        resource = 0;
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/resource/cresourceloader.cpp", 131, kResourceError, "No resource table selected");
    }
    if (archive)
        RAD_RETURN_ON_ERROR(archive->HasResource(assettypes, id.second, inarchive, containingarchive, resourceidx, 1));
    if (inarchive) {
        resource = containingarchive->GetResource(resourceidx);
        if (!resource)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/resource/cresourceloader.cpp", 167, RAD_SYM("RAD:CODE ERROR"),
                "Asset %s/%s being loaded from archive %s wasn't pre-loaded. This can happen for GPU assets when GS isn't initialized.",
                id.first.String(), id.second.String(), containingarchive->Name().String());
    } else
        RAD_RETURN_ON_ERROR(restable->LoadResource(id, assettypes, init, resource));
    resource->AddReference();
    return 0;
}
}
namespace NRadEngine {
int CResourceLoader::Initialize() { return 0; }
}
namespace NRadEngine {
int CResourceLoader::Shutdown() { return 0; }
}

namespace NRadEngine {
int CResourceLoader::Unload(CResource &resource) {
    CResourceTable *table = resource.resourcetable;
    if ((__int64)CSysThread::AtomicDecrementVariable32(&resource.refcount) - 1 <= 0 && table)
        table->ReleaseResource(resource);
    return 0;
}
}
