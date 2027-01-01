#pragma once

#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CMainArgs; }
namespace NRadEngine {
class CMainArgSyntax {
public:
    struct SMainArgSyntaxElement {
    public:
        ::NRadEngine::CPair<::NRadEngine::CSymbol64,char const *> arg;
        unsigned __int64 minnumparms;
        unsigned __int64 maxnumparms;
        ::NRadEngine::CTable<::NRadEngine::CPair<::NRadEngine::CSymbol64,char const *> > validparms;
        ::NRadEngine::CTable<char const *> helpstrings;
        unsigned int mustvalidateparms;
        unsigned int padding;
        SMainArgSyntaxElement(const char *, unsigned __int64, unsigned __int64, unsigned int);
    };
    ::NRadEngine::CTable<::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement*> syntaxrules;
protected:
    int ArgIsValid(const char *, ::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement * &) const;
    int ArgNumParametersIsValid(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement *, unsigned __int64) const;
    int ParamIsValidForArg(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement *, ::NRadEngine::CSymbol64) const;
    void PrintHelpInfoForArg(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement *) const;
    void PrintHelpInfoForArg(const char *) const;
public:
    CMainArgSyntax();
    ~CMainArgSyntax();
    void AddArgSyntax(const char *, unsigned __int64, unsigned __int64, unsigned int);
    void AddArgSyntax(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned int);
    void AddArgHelpString(const char *, const char *);
    void AddParamToArg(const char *, const char *);
    int ValidateMainArgs(const ::NRadEngine::CMainArgs *) const;
    void PrintHelpInfo() const;
};
}
static_assert(sizeof(::NRadEngine::CMainArgSyntax) == 56, "sizeof NRadEngine::CMainArgSyntax");
static_assert(offsetof(::NRadEngine::CMainArgSyntax, syntaxrules) == 0, "offsetof NRadEngine::CMainArgSyntax::syntaxrules");
static_assert(sizeof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement) == 152, "sizeof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, arg) == 0, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::arg");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, minnumparms) == 16, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::minnumparms");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, maxnumparms) == 24, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::maxnumparms");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, validparms) == 32, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::validparms");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, helpstrings) == 88, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::helpstrings");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, mustvalidateparms) == 144, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::mustvalidateparms");
static_assert(offsetof(::NRadEngine::CMainArgSyntax::SMainArgSyntaxElement, padding) == 148, "offsetof NRadEngine::CMainArgSyntax::SMainArgSyntaxElement::padding");
