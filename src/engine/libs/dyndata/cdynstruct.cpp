#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/dyndata/cdynitemblock.h"
namespace NRadEngine {
char *CDynStruct::GetPointer(unsigned __int64 index, CSymbol64) const
{
    return itemblock.Item(index);
}
}

namespace NRadEngine {
CDynStruct::CDef::CDef(CSymbol64 classname_, CSymbol64 type_) : CDynBase::CDef(classname_, type_) { construct = CDynStruct::Construct(); }
}

namespace NRadEngine {
CDynStruct::CDynStruct(const CDef &def, unsigned __int64 extra) : CDynBase(def) {
    if (extra == 0)
        itemblock.Initialize(0);
    else
        itemblock.Initialize((char *)this + extra);
}
}

namespace NRadEngine {
unsigned int CDynStruct::Valid(unsigned __int64 varname) const { return itemblock.Item(varname) ? 1 : 0; }
}
