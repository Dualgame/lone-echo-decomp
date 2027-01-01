#include "engine/libs/components/scriptnodes/cinttosymbol.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
void CIntToSymbol::operator()(SOutput &output, SScriptThread &) const {
    CString str;
    str.SetAllocator(*CThreadData<CStackAllocator, 0>::Instance());
    str.SPrintF("%d", value_in);
    output.value_out = CSymbol64(CSymbol64::CalculateSymbolValue(str.Ascii(), -1, 1, (unsigned __int64)-1, 1));
}
}
