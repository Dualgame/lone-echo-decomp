#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/padding.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "error/cerrmsg.h"
#include "containers/cpair.h"
#include "containers/cstringtable.h"
#include "containers/cmainargs.h"
#include "containers/cmainargsyntax.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargsyntax.cpp"

namespace NRadEngine {

const CSymbol64 kErrorCode = RAD_SYM("CMainArgSyntax: ");

CMainArgSyntax::SMainArgSyntaxElement::SMainArgSyntaxElement(const char *argstr, unsigned __int64 minparms,
                                                             unsigned __int64 maxparms, unsigned int validateparms)
    : minnumparms(minparms), maxnumparms(maxparms), mustvalidateparms(validateparms), padding(0)
{
    arg.first = CSymbol64(CSymbol64::CalculateSymbolValue(argstr, kEmptySymbol, 0, (unsigned __int64)-1, 1));
    arg.second = argstr;
}

int CMainArgSyntax::ArgIsValid(const char *arg, SMainArgSyntaxElement *&argelement) const
{
    const CSymbol64 argsym = CSymbol64(CSymbol64::CalculateSymbolValue(arg, kEmptySymbol, 0, (unsigned __int64)-1, 1));
    for (unsigned __int64 i = 0; i < syntaxrules.Used(); ++i) {
        if (syntaxrules[i] && syntaxrules[i]->arg.first == argsym) {
            argelement = syntaxrules[i];
            return 0;
        }
    }
    return CErrMsg::CreateAndAddError(RAD_SRC, 54, kErrorCode, "%s is not a valid command.", arg);
}

}
namespace NRadEngine {
int CMainArgSyntax::ArgNumParametersIsValid(SMainArgSyntaxElement *argelement, unsigned __int64 numparms) const
{
    if (argelement->maxnumparms >= numparms && argelement->minnumparms <= numparms)
        return 0;
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s expected different syntax, help entry is:", argelement->arg.second); } while (0);
    PrintHelpInfoForArg(argelement);
    return CErrMsg::CreateAndAddError(RAD_SRC, 75, kErrorCode,
                                      "Wrong number of parameters passed to %s (%u), was expecting in range [%u,%u]",
                                      argelement->arg.second, (unsigned int)numparms, (unsigned int)argelement->minnumparms,
                                      (unsigned int)argelement->maxnumparms);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
int CMainArgSyntax::ParamIsValidForArg(SMainArgSyntaxElement *argelement, CSymbol64 param) const
{
    if (!argelement->mustvalidateparms)
        return 0;
    for (unsigned __int64 i = 0; i < argelement->validparms.Used(); ++i) {
        if (param == argelement->validparms[i].first)
            return 0;
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s expected different syntax, help entry is:", argelement->arg.second); } while (0);
    PrintHelpInfoForArg(argelement);
    return CErrMsg::CreateAndAddError(RAD_SRC, 97, kErrorCode, "'%s' is not a valid parameter for argument %s",
                                      param.String(), argelement->arg.second);
}
}
namespace NRadEngine {

void CMainArgSyntax::PrintHelpInfoForArg(SMainArgSyntaxElement *argelement) const
{
    if (!argelement)
        return;
    if (argelement->maxnumparms != argelement->minnumparms) {
        if (argelement->maxnumparms == 0x7fffffff)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "     * %s: takes at least %u argument%s.", argelement->arg.second,
                                (unsigned int)argelement->minnumparms, argelement->minnumparms == 1 ? "" : "s"); } while (0);
        else
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "     * %s: takes between %u and %u arguments.", argelement->arg.second,
                                (unsigned int)argelement->minnumparms, (unsigned int)argelement->maxnumparms); } while (0);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "     * %s: takes %u argument%s.", argelement->arg.second,
                            (unsigned int)argelement->minnumparms, argelement->minnumparms == 1 ? "" : "s"); } while (0);
    }
    if (argelement->validparms.Used() > 0) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Possible params: "); } while (0);
        for (unsigned __int64 i = 0; i < argelement->validparms.Used(); ++i)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "       *  %s", argelement->validparms[i].second); } while (0);
    }
    for (unsigned __int64 j = 0; j < argelement->helpstrings.Used(); ++j)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%*c%s", 9, ' ', argelement->helpstrings[j]); } while (0);
}

}
namespace NRadEngine {
CMainArgSyntax::CMainArgSyntax()
{
    AddArgSyntax("-help", 0, 0, 0);
    AddArgHelpString("-help", "Displays cmd line help information.");
}
}
namespace NRadEngine {

}
namespace NRadEngine {
CMainArgSyntax::~CMainArgSyntax()
{
    for (unsigned __int64 i = 0; i < syntaxrules.Used(); ++i)
        RAD_DELETE(syntaxrules[i]);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CMainArgSyntax::AddArgSyntax(const char *arg, unsigned __int64 minnumoptions, unsigned __int64 maxnumoptions,
                                  unsigned int validateparms)
{
    if (!IsArgDelimiter(arg[0])) {
        RAD_ASSERT(0);
    }
    SMainArgSyntaxElement *newelem =
        RAD_NEW(SMainArgSyntaxElement)(arg, minnumoptions, maxnumoptions, validateparms);
    syntaxrules.Grow(newelem);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CMainArgSyntax::AddArgHelpString(const char *arg, const char *helpstr)
{
    const CSymbol64 argsym = CSymbol64(CSymbol64::CalculateSymbolValue(arg, kEmptySymbol, 0, (unsigned __int64)-1, 1));
    SMainArgSyntaxElement *argelement = 0;
    for (unsigned __int64 i = 0; i < syntaxrules.Used(); ++i) {
        if (syntaxrules[i] && syntaxrules[i]->arg.first == argsym) {
            argelement = syntaxrules[i];
            break;
        }
    }
    if (argelement)
        argelement->helpstrings.Grow(helpstr);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CMainArgSyntax::AddParamToArg(const char *arg, const char *param)
{
    const CSymbol64 paramsym = CSymbol64(CSymbol64::CalculateSymbolValue(param, kEmptySymbol, 0, (unsigned __int64)-1, 1));
    const CSymbol64 argsym = CSymbol64(CSymbol64::CalculateSymbolValue(arg, kEmptySymbol, 0, (unsigned __int64)-1, 1));
    const CPair<CSymbol64, const char *> newparam(paramsym, param);
    for (unsigned __int64 i = 0; i < syntaxrules.Used(); ++i) {
        if (syntaxrules[i] && syntaxrules[i]->arg.first == argsym) {
            syntaxrules[i]->validparms.Grow(newparam);
            return;
        }
    }
}
}
namespace NRadEngine {

int CMainArgSyntax::ValidateMainArgs(const CMainArgs *mainargs) const
{
    if (!mainargs)
        return 0;
    const unsigned __int64 numargs = mainargs->NumArgs();
    for (unsigned __int64 curargnum = 1; curargnum < numargs; ++curargnum) {
        const char *curarg = mainargs->Arg(curargnum);
        if (!IsArgDelimiter(*curarg))
            return CErrMsg::CreateAndAddError(RAD_SRC, 252, kErrorCode, "'%s' is not a valid command line argument.", curarg);
        SMainArgSyntaxElement *thiselem = 0;
        RAD_CHECK(ArgIsValid(curarg, thiselem));
        const unsigned __int64 numparams = mainargs->GetNumParameters(curarg);
        RAD_CHECK(ArgNumParametersIsValid(thiselem, numparams));
        const char *curparm = 0;
        for (unsigned __int64 i = 0; i < numparams; ++i) {
            ++curargnum;
            RAD_CHECK(mainargs->GetParameter(curarg, curparm, i));
            if (thiselem && thiselem->mustvalidateparms)
                RAD_CHECK(ParamIsValidForArg(thiselem, CSymbol64(CSymbol64::CalculateSymbolValue(curparm, kEmptySymbol, 0, (unsigned __int64)-1, 1))));
        }
    }
    return 0;
}

}
namespace NRadEngine {
void CMainArgSyntax::PrintHelpInfo() const
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Command Help: \n"); } while (0);
    for (unsigned __int64 i = 0; i < syntaxrules.Used(); ++i) {
        if (syntaxrules[i]) {
            PrintHelpInfoForArg(syntaxrules[i]);
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, ""); } while (0);
        }
    }
}
}
namespace NRadEngine {

}
