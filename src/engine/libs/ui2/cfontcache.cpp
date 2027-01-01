#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kDefaultFontStyleName = RAD_SYM("FontStyleDefault");
static const CSymbol64 kDefaultFontName = RAD_SYM("DefaultFont");
}
#include "engine/libs/ui2/cfontcache.h"
#include "engine/libs/font/cfont2.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/ui2/sui2textstyle.h"

namespace NRadEngine {
}

namespace NRadEngine {
CFontCache::CFontCache()
{
}
}

namespace NRadEngine {
NRadEngine::CFontCache::~CFontCache() {}
}

namespace NRadEngine { unsigned __int64 ActiveLanguage(); }
namespace NRadEngine {
int CFontCache::Shutdown()
{
    for (unsigned __int64 i = 0; i < fonts.Count(); ++i) {
        RAD_RETURN_ON_ERROR(fonts[i].Shutdown());
        RAD_RETURN_ON_ERROR(fonts[i].Unload(1));
    }
    fonts.RemoveAll();
    return 0;
}
}
namespace NRadEngine {
int CFontCache::AddFont(CSymbol64 assetname, CSymbol64 fontname, CSymbol64 stylename, unsigned __int64 languageid)
{
    CFont2 newfont;
    fonts.Grow(newfont);
    CFont2 *newfont2 = &fonts.GetLast();
    int erval = newfont2->Load(assetname, 1);
    if (erval == 0) {
        erval = newfont2->Initialize();
        if (erval == 0) {
            newfont2->SetFontName(fontname);
            newfont2->SetStyleName(stylename);
            newfont2->SetLanguageID(languageid);
        }
    }
    return erval;
}
}

namespace NRadEngine {
const CFont2 *CFontCache::Font(CSymbol64 name) const {
    const unsigned __int64 currentlanguageid = ActiveLanguage();
    for (unsigned __int64 i = 0; i < fonts.Used(); ++i) {
        if (fonts[i].FontName() == name && fonts[i].LanguageID() == currentlanguageid)
            return &fonts[i];
    }
    for (unsigned __int64 i = 0; i < fonts.Used(); ++i) {
        if (fonts[i].FontName() == name && fonts[i].LanguageID() == 0)
            return &fonts[i];
    }
    return 0;
}
}
