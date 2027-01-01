#include "engine/libs/i18n/data/slanguagetabledata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cstream.h"
namespace NRadEngine {
int SLanguageTableData::AttachToStream(CStream &stream) {
    RAD_RETURN_ON_ERROR(indexlookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stringtable.AttachToStream(stream));
    return 0;
}
}
