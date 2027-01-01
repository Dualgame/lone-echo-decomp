#include "i18n/resource/clanguagetableresource.h"

namespace NRadEngine {
static unsigned __int64 kActiveLocalizedIndex = (unsigned __int64)-1;
static unsigned __int64 kActiveLocalization;
static CLanguageTableResource *kActiveLocalizedResource;
static CLanguageTableResource *kLocalizedResources[6];
}

#include "engine/libs/i18n/resource/clanguagetableresource.h"
#include "engine/libs/i18n/data/slanguagetabledata.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/logging/writelog.h"
namespace NRadEngine {
extern const unsigned __int64 kReportUnlocalizedString;
const char *TranslateText(const char *original) {
    if (!original)
        return 0;
    if (!kActiveLocalizedResource) {
        if (kActiveLocalizedIndex > 0 && kActiveLocalizedIndex < (unsigned __int64)-1)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find the localized version of %s as the resource was not setup", original); } while (0);
        return original;
    }
    const unsigned __int64 strlength = CSysString::Length(original);
    if (strlength == 0 || (strlength == 1 && original[0] == ' '))
        return original;
    const CSymbol64 symbol(CSymbol64::CalculateSymbolValue(original, -1, 0, (unsigned __int64)-1, 1));
    const SLanguageTableData &data = kActiveLocalizedResource->data;
    const unsigned __int64 translatedindex = data.indexlookup.FindKey(symbol);
    if (translatedindex == (unsigned __int64)-1) {
        if (kReportUnlocalizedString)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find the localized version of %s", original); } while (0);
        return original;
    }
    const unsigned __int64 stringtableidx = data.indexlookup.GetValue(translatedindex);
    return data.stringtable[stringtableidx];
}

unsigned int TranslateText(const char *original, const char *&destination) {
    if (!original) {
        destination = original;
        return 1;
    }
    if (!kActiveLocalizedResource) {
        destination = original;
        if (kActiveLocalizedIndex > 0 && kActiveLocalizedIndex < (unsigned __int64)-1) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find the localized version of %s as the resource was not setup", original); } while (0);
            return 0;
        }
        return 1;
    }
    const unsigned __int64 strlength = CSysString::Length(original);
    if (strlength == 0 || (strlength == 1 && original[0] == ' ')) {
        destination = original;
        return 1;
    }
    const CSymbol64 symbol(CSymbol64::CalculateSymbolValue(original, -1, 0, (unsigned __int64)-1, 1));
    const SLanguageTableData &data = kActiveLocalizedResource->data;
    const unsigned __int64 translatedindex = data.indexlookup.FindKey(symbol);
    if (translatedindex == (unsigned __int64)-1) {
        if (kReportUnlocalizedString)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find the localized version of %s", original); } while (0);
        destination = original;
        return 0;
    }
    const unsigned __int64 stringtableidx = data.indexlookup.GetValue(translatedindex);
    destination = data.stringtable[stringtableidx];
    return 1;
}
}

namespace NRadEngine {
void SetLanguageTableResource(CLanguageTableResource *resource)
{
    if (resource->Name() == RAD_SYM("localizedtext_FR")) {
        kLocalizedResources[0] = resource;
        if (kActiveLocalizedIndex == 0)
            kActiveLocalizedResource = resource;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_DE")) {
        kLocalizedResources[1] = resource;
        if (kActiveLocalizedIndex == 1)
            kActiveLocalizedResource = resource;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_MX")) {
        kLocalizedResources[2] = resource;
        if (kActiveLocalizedIndex == 2)
            kActiveLocalizedResource = resource;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_JP")) {
        kLocalizedResources[3] = resource;
        if (kActiveLocalizedIndex == 3)
            kActiveLocalizedResource = resource;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_KO")) {
        kLocalizedResources[4] = resource;
        if (kActiveLocalizedIndex == 4)
            kActiveLocalizedResource = resource;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_ZH")) {
        kLocalizedResources[5] = resource;
        if (kActiveLocalizedIndex == 5)
            kActiveLocalizedResource = resource;
    }
}
}

namespace NRadEngine {
void RemoveLanguageTableResource(CLanguageTableResource *resource)
{
    if (resource->Name() == RAD_SYM("localizedtext_FR")) {
        kLocalizedResources[0] = 0;
        if (kActiveLocalizedIndex == 0)
            kActiveLocalizedResource = 0;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_DE")) {
        kLocalizedResources[1] = 0;
        if (kActiveLocalizedIndex == 1)
            kActiveLocalizedResource = 0;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_MX")) {
        kLocalizedResources[2] = 0;
        if (kActiveLocalizedIndex == 2)
            kActiveLocalizedResource = 0;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_JP")) {
        kLocalizedResources[3] = 0;
        if (kActiveLocalizedIndex == 3)
            kActiveLocalizedResource = 0;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_KO")) {
        kLocalizedResources[4] = 0;
        if (kActiveLocalizedIndex == 4)
            kActiveLocalizedResource = 0;
    }
    else if (resource->Name() == RAD_SYM("localizedtext_ZH")) {
        kLocalizedResources[5] = 0;
        if (kActiveLocalizedIndex == 5)
            kActiveLocalizedResource = 0;
    }
}
}

#include "engine/libs/logging/writelog.h"
namespace NRadEngine {
void SetActiveLanguageIndex(unsigned __int64 i)
{
    if (i == 0) {
        kActiveLocalizedIndex = -1;
        kActiveLocalizedResource = 0;
        kActiveLocalization = 0;
    } else if (i == 2) {
        kActiveLocalizedIndex = 0;
        kActiveLocalizedResource = kLocalizedResources[0];
        kActiveLocalization = i;
    } else if (i == 4) {
        kActiveLocalizedIndex = 1;
        kActiveLocalizedResource = kLocalizedResources[1];
        kActiveLocalization = i;
    } else if (i == 16) {
        kActiveLocalizedIndex = 2;
        kActiveLocalizedResource = kLocalizedResources[2];
        kActiveLocalization = i;
    } else if (i == 18) {
        kActiveLocalizedIndex = 3;
        kActiveLocalizedResource = kLocalizedResources[3];
        kActiveLocalization = i;
    } else if (i == 19) {
        kActiveLocalizedIndex = 4;
        kActiveLocalizedResource = kLocalizedResources[4];
        kActiveLocalization = i;
    } else if (i == 20) {
        kActiveLocalizedIndex = 5;
        kActiveLocalizedResource = kLocalizedResources[5];
        kActiveLocalization = i;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The language index of %llu is not currently supported", i); } while (0);
    }
}

unsigned __int64 ActiveLanguage()
{
    return kActiveLocalization;
}
}
