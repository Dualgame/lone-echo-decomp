#pragma once

#include "engine/libs/os/utilities/sysservice_types.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine {
class CSysService {
public:
    enum ENotificationPosition : int { eTopLeft = 0, eTopRight = 1, eBottomLeft = 2, eBottomRight = 3 };
    static void Initialize(const char *);
    static void Shutdown();
    static void Update();
    static unsigned int InBackgroundExecution();
    static unsigned int AppResumed();
    static unsigned int EntitlementUpdate();
    static ::NRadEngine::CSymbol64 SystemLanguage();
    static const char * LanguageCode(const char *);
    static const char * LanguageCode(::NRadEngine::CSymbol64);
    static ::NRadEngine::EAppTrialStatus TrialStatus();
    static unsigned int IsTrialOwner(::NRadEngine::UserAccountID);
    static unsigned int SystemUIEnabled();
    static unsigned int SystemUIOverlaid();
    static void SetNotificationPosition(::NRadEngine::CSysService::ENotificationPosition);
};
}
static_assert(sizeof(::NRadEngine::CSysService) == 1, "sizeof NRadEngine::CSysService");

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kSysLangAfrikaans = RAD_SYM("Afrikaans");
static ::NRadEngine::CSymbol64 kSysLangAlbanian = RAD_SYM("Albanian");
static ::NRadEngine::CSymbol64 kSysLangArabic = RAD_SYM("Arabic");
static ::NRadEngine::CSymbol64 kSysLangBasque = RAD_SYM("Basque");
static ::NRadEngine::CSymbol64 kSysLangBelarusian = RAD_SYM("Belarusian");
static ::NRadEngine::CSymbol64 kSysLangBulgarian = RAD_SYM("Bulgarian");
static ::NRadEngine::CSymbol64 kSysLangCatalan = RAD_SYM("Catalan");
static ::NRadEngine::CSymbol64 kSysLangChineseS = RAD_SYM("ChineseS");
static ::NRadEngine::CSymbol64 kSysLangChineseT = RAD_SYM("ChineseT");
static ::NRadEngine::CSymbol64 kSysLangCroatian = RAD_SYM("Croatian");
static ::NRadEngine::CSymbol64 kSysLangCzech = RAD_SYM("Czech");
static ::NRadEngine::CSymbol64 kSysLangDanish = RAD_SYM("Danish");
static ::NRadEngine::CSymbol64 kSysLangDutch = RAD_SYM("Dutch");
static ::NRadEngine::CSymbol64 kSysLangEnglishUS = RAD_SYM("EnglishUS");
static ::NRadEngine::CSymbol64 kSysLangEnglishUK = RAD_SYM("EnglishUK");
static ::NRadEngine::CSymbol64 kSysLangEstonian = RAD_SYM("Estonian");
static ::NRadEngine::CSymbol64 kSysLangFaeroese = RAD_SYM("Faeroese");
static ::NRadEngine::CSymbol64 kSysLangFarsi = RAD_SYM("Farsi");
static ::NRadEngine::CSymbol64 kSysLangFinnish = RAD_SYM("Finnish");
static ::NRadEngine::CSymbol64 kSysLangFrench = RAD_SYM("French");
static ::NRadEngine::CSymbol64 kSysLangGerman = RAD_SYM("German");
static ::NRadEngine::CSymbol64 kSysLangGreek = RAD_SYM("Greek");
static ::NRadEngine::CSymbol64 kSysLangHebrew = RAD_SYM("Hebrew");
static ::NRadEngine::CSymbol64 kSysLangHungarian = RAD_SYM("Hungarian");
static ::NRadEngine::CSymbol64 kSysLangIcelandic = RAD_SYM("Icelandic");
static ::NRadEngine::CSymbol64 kSysLangIndonesian = RAD_SYM("Indonesian");
static ::NRadEngine::CSymbol64 kSysLangItalian = RAD_SYM("Italian");
static ::NRadEngine::CSymbol64 kSysLangJapanese = RAD_SYM("Japanese");
static ::NRadEngine::CSymbol64 kSysLangKorean = RAD_SYM("Korean");
static ::NRadEngine::CSymbol64 kSysLangLatvian = RAD_SYM("Latvian");
static ::NRadEngine::CSymbol64 kSysLangLithuanian = RAD_SYM("Lithuanian");
static ::NRadEngine::CSymbol64 kSysLangNorwegian = RAD_SYM("Norwegian");
static ::NRadEngine::CSymbol64 kSysLangPolish = RAD_SYM("Polish");
static ::NRadEngine::CSymbol64 kSysLangPortugueseBR = RAD_SYM("PortugueseBR");
static ::NRadEngine::CSymbol64 kSysLangPortuguesePT = RAD_SYM("PortuguesePT");
static ::NRadEngine::CSymbol64 kSysLangRomanian = RAD_SYM("Romanian");
static ::NRadEngine::CSymbol64 kSysLangRussian = RAD_SYM("Russian");
static ::NRadEngine::CSymbol64 kSysLangSerbian = RAD_SYM("Serbian");
static ::NRadEngine::CSymbol64 kSysLangSlovakian = RAD_SYM("Slovakian");
static ::NRadEngine::CSymbol64 kSysLangSlovenian = RAD_SYM("Slovenian");
static ::NRadEngine::CSymbol64 kSysLangSpanish = RAD_SYM("Spanish");
static ::NRadEngine::CSymbol64 kSysLangSpanishLA = RAD_SYM("SpanishLA");
static ::NRadEngine::CSymbol64 kSysLangSwedish = RAD_SYM("Swedish");
static ::NRadEngine::CSymbol64 kSysLangThai = RAD_SYM("Thai");
static ::NRadEngine::CSymbol64 kSysLangTurkish = RAD_SYM("Turkish");
static ::NRadEngine::CSymbol64 kSysLangUkrainian = RAD_SYM("Ukrainian");
static ::NRadEngine::CSymbol64 kSysLangVietnamese = RAD_SYM("Vietnamese");
}

inline unsigned int NRadEngine::CSysService::AppResumed() { return 0; }
inline unsigned int NRadEngine::CSysService::EntitlementUpdate() { return 0; }
inline unsigned int NRadEngine::CSysService::InBackgroundExecution() { return 0; }
