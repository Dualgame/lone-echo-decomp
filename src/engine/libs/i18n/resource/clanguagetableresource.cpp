#include "i18n/resource/clanguagetableresource.h"
#include "resource/cresource.h"

namespace NRadEngine {
void RemoveLanguageTableResource(CLanguageTableResource *);

void CLanguageTableResource::Reset() { RemoveLanguageTableResource(this); }
}

namespace NRadEngine {
void SetLanguageTableResource(CLanguageTableResource *);

int CLanguageTableResource::Load(SResourceLoadContext &context) {
    int erval = data.AttachToStream(context.data[0]);
    if (erval != 0)
        return erval;
    SetLanguageTableResource(this);
    SetLanguageTableResource(this);
    return 0;
}
}

namespace NRadEngine {
static const char *kInvalidLocalizedText = "INVALID_LOCALIZED_TEXT";

unsigned int CLanguageTableResource::GetLocalizedText(CSymbol64 id, const char *&text) {
    unsigned __int64 index = (unsigned __int64)-1;
    if (data.indexlookup.FindKey(id, index)) {
        text = data.stringtable[data.indexlookup.GetValue(index)];
        return 1;
    }
    text = kInvalidLocalizedText;
    return 0;
}
}
