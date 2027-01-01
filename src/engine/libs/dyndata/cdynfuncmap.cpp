#include "engine/libs/dyndata/cdynfuncmap.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/threading/clockreadwrite.h"

namespace NRadEngine {
void CDynFuncMap::InitializeEnvData() {
    if (CEnvData<CDynFuncMap, 0>::Instance()) {
        ++CEnvData<CDynFuncMap, 0>::Instance()->numrefs;
        return;
    }
    CEnvData<CDynFuncMap, 0>::InitData((CEnvData<CDynFuncMap, 0>::EInitMode)1);
    RegisterType<CDynBase>();
    RegisterType<CDynFixed>();
    RegisterType<CDynStruct>();
    RegisterType<CDynList>();
    RegisterType<CDynArray>();
    RegisterType<CDynDataRoot>();
    RegisterType<CDynTypeNameArray>();
    RegisterType<CDynTypeName>();
}
}

namespace NRadEngine {
void CDynFuncMap::ShutdownEnvData() {
    typedef CEnvData<CDynFuncMap, 0> CGlobalDynFuncMap;
    if (CGlobalDynFuncMap::Instance() && CGlobalDynFuncMap::Instance()->numrefs > 1) {
        --CGlobalDynFuncMap::Instance()->numrefs;
        return;
    }
    RAD_ASSERT(CGlobalDynFuncMap::Instance() && CGlobalDynFuncMap::Instance()->numrefs == 1);
    --CGlobalDynFuncMap::Instance()->numrefs;
    UnregisterType<CDynTypeName>();
    UnregisterType<CDynTypeNameArray>();
    UnregisterType<CDynDataRoot>();
    UnregisterType<CDynArray>();
    UnregisterType<CDynList>();
    UnregisterType<CDynStruct>();
    UnregisterType<CDynFixed>();
    UnregisterType<CDynBase>();
    CGlobalDynFuncMap::ShutdownData();
}
}

namespace NRadEngine {
void CDynFuncMap::RegisterFunctionData(SDynFunction & func) {
    CDynFuncMap *map = CEnvData<CDynFuncMap, 0>::Instance();
    CWriteLockerT<CLockReadWrite> locker(map->readwritelock);
    unsigned __int64 index;
    if (map->funcmap.BinarySearch(func, index))
        map->funcmap[index].header.references++;
    else
        map->funcmap.Insert(index, func, 1);
}
}
namespace NRadEngine {
void CDynFuncMap::UnregisterFunctionData(CSymbol64 s) {
    CDynFuncMap *funcmap = CEnvData<CDynFuncMap, 0>::Instance();
    CWriteLockerT<CLockReadWrite> w_(funcmap->readwritelock);
    unsigned __int64 index;
    if (funcmap->funcmap.BinarySearch(SDynFunction(s, kEmptySymbol, 0, 0), index)) {
        if (--funcmap->funcmap[index].header.references == 0)
            funcmap->funcmap.Remove(index, 1);
    } else {
        RAD_ASSERT(false);
    }
}
}
