#include "archive/carchiveresource.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/io/cfiletypes.h"

namespace NRadEngine {
int CArchiveResource::ValidateVersions()
{
    CGlobal<CFileTypes> filetypes(0);
    const CArchiveHeaderData &data = archive.Data(ePrimarySubType);
    for (unsigned __int64 i = 0, iused = data.versions.Used(); i < iused; ++i) {
        CSymbol64 restype = data.versions.GetKeyID(i);
        unsigned __int64 aversion = data.versions.GetValue(i);
        unsigned __int64 rversion = (unsigned __int64)-1;
        if (!filetypes->GetVersion(restype, rversion)) {
            if (!CArchive::IsAssetTypeIgnored(restype))
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "unknown resource type %s in archive %s", restype.String(), NameString()); } while (0);
            continue;
        }
        if (aversion != rversion)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveresource.cpp", 58, RAD_SYM("RAD:DATA ERROR"),
                                              "version mismatch for assets in archive %s, make sure your archive is up to date\n\tAsset Type: %s\n\tExpected Version: %llu\n\tArchive Version: %llu",
                                              archive.Name().String(), restype.String(), rversion, aversion);
    }
    return 0;
}
}

namespace NRadEngine {
void CArchiveResource::SetName(CSymbol64 name_) {
    name = name_;
    archive.archivename = name_;
}
}

namespace NRadEngine {
void CArchiveResource::Reset() { archive.Reset(); }
}

namespace NRadEngine {
int CArchiveResource::Load(SResourceLoadContext &context)
{
    RAD_RETURN_ON_ERROR(archive.Load(context));
    RAD_RETURN_ON_ERROR(ValidateVersions());
    return 0;
}
}

namespace NRadEngine {
const unsigned __int64 CArchiveResource::kDataVersion = 0x31c899470ULL;
}
