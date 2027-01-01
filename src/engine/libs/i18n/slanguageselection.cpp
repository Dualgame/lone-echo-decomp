#include "engine/libs/i18n/slanguageselection.h"

#include "i18n/slanguageselection.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {
SLanguageSelection::SLanguageSelection() {
    english = kEmptySymbol;
    englishuk = kEmptySymbol;
    french = kEmptySymbol;
    italian = kEmptySymbol;
    german = kEmptySymbol;
    spanisheu = kEmptySymbol;
    dutch = kEmptySymbol;
    portugueseeu = kEmptySymbol;
    russian = kEmptySymbol;
    polish = kEmptySymbol;
    swedish = kEmptySymbol;
    norweign = kEmptySymbol;
    finnish = kEmptySymbol;
    danish = kEmptySymbol;
    czech = kEmptySymbol;
    turkish = kEmptySymbol;
    spanishlatam = kEmptySymbol;
    portugueselatam = kEmptySymbol;
    japanese = kEmptySymbol;
    korean = kEmptySymbol;
    chinesetranditional = kEmptySymbol;
    chinesesimplified = kEmptySymbol;
}
}

namespace NRadEngine {
CSymbol64 SLanguageSelection::LanguageArchiveName(unsigned int languageid) const {
    if (languageid == 0)
        return english;
    else if (languageid == 1)
        return englishuk;
    else if (languageid == 2)
        return french;
    else if (languageid == 3)
        return italian;
    else if (languageid == 4)
        return german;
    else if (languageid == 5)
        return spanisheu;
    else if (languageid == 6)
        return dutch;
    else if (languageid == 7)
        return portugueseeu;
    else if (languageid == 8)
        return russian;
    else if (languageid == 9)
        return polish;
    else if (languageid == 10)
        return swedish;
    else if (languageid == 11)
        return norweign;
    else if (languageid == 12)
        return finnish;
    else if (languageid == 13)
        return danish;
    else if (languageid == 14)
        return czech;
    else if (languageid == 15)
        return turkish;
    else if (languageid == 16)
        return spanishlatam;
    else if (languageid == 17)
        return portugueselatam;
    else if (languageid == 18)
        return japanese;
    else if (languageid == 19)
        return korean;
    else if (languageid == 20)
        return chinesesimplified;
    else if (languageid == 21)
        return chinesetranditional;
    return english;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
namespace NRadEngine {
int SLanguageSelection::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, english, RAD_SYM("English"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, englishuk, RAD_SYM("EnglishUK"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, french, RAD_SYM("French"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, italian, RAD_SYM("Italian"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, german, RAD_SYM("German"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, spanisheu, RAD_SYM("SpanishEU"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, dutch, RAD_SYM("Dutch"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, portugueseeu, RAD_SYM("PortugueseEU"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, russian, RAD_SYM("Russian"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, polish, RAD_SYM("Polish"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, swedish, RAD_SYM("Swedish"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, norweign, RAD_SYM("Norweign"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, finnish, RAD_SYM("Finnish"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, danish, RAD_SYM("Danish"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, czech, RAD_SYM("Czech"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, turkish, RAD_SYM("Turkish"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, spanishlatam, RAD_SYM("SpanishLATAM"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, portugueselatam, RAD_SYM("PortugueseLATAM"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, japanese, RAD_SYM("Japanese"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, korean, RAD_SYM("Korean"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, chinesetranditional, RAD_SYM("ChineseTraditional"), RAD_SYM("Name")));
    RAD_RETURN_ON_ERROR(SerializeChildItem(s, chinesesimplified, RAD_SYM("ChineseSimplified"), RAD_SYM("Name")));
    return 0;
}
}
