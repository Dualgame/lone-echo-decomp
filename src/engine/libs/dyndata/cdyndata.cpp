#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("DynData: ");
}

#include "engine/libs/dyndata/cdyndata.h"
namespace NRadEngine {
void CDynData::InitializeEnvData() {
    if (CEnvData<SSelectorEnvData, 0>::Instance())
        ++CEnvData<SSelectorEnvData, 0>::Instance()->numrefs;
    else
        CEnvData<SSelectorEnvData, 0>::InitData((CEnvData<SSelectorEnvData, 0>::EInitMode)1);
}
void CDynData::ShutdownEnvData() {
    if (CEnvData<SSelectorEnvData, 0>::Instance() && CEnvData<SSelectorEnvData, 0>::Instance()->numrefs > 1) {
        --CEnvData<SSelectorEnvData, 0>::Instance()->numrefs;
    } else {
        --CEnvData<SSelectorEnvData, 0>::Instance()->numrefs;
        CEnvData<SSelectorEnvData, 0>::ShutdownData();
    }
}
}

#include "engine/libs/dyndata/cdyndata.h"
namespace NRadEngine {
void CDynData::RegisterOffset(CDynOffset *offset) { offsets.Grow((unsigned int)((char *)offset - mem.GetString())); }
}

#include "engine/libs/dyndata/cdynfixed.h"
namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_cdyndata(void *p, CSymbol64 name) { CDynFixed::CDef *def = new (p) CDynFixed::CDef(name, name); def->CDynFixed::CDef::~CDef(); }
#pragma inline_depth()
}
namespace NRadEngine {
CSymbol64 StandIn_cdyndata_names(int i) {
    switch (i) {
    case 0: return RAD_SYM("CDynTypeName");
    case 1: return RAD_SYM("DynTypeName");
    case 2: return RAD_SYM("CDynTypeNameArray");
    default: return RAD_SYM("DynTypeNameArray");
    }
}
}
