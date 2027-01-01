#include "error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine {
void ProxyHandleError(const int &err) {
    CErrorDb *db = CEnvData<CErrorDb, 0>::Instance();
    if (db)
        db->HandleError(err);
}
}

namespace NRadEngine {
void ProxyIgnoreRefCount(int idx) {
    CErrorDb *db = CEnvData<CErrorDb, 0>::Instance();
    if (db)
        db->IgnoreRefCount(idx);
}
}

namespace NRadEngine {
CErrorDb *GetErrorDb() { return CEnvData<CErrorDb, 0>::Instance(); }
CSuppressErrorBreakSelect::CSuppressErrorBreakSelect(unsigned int suppress) {
    CErrorDb *errordata = CEnvData<CErrorDb, 0>::Instance();
    if (!errordata)
        return;
    previous_ = errordata->BreakOnError();
    errordata->SetBreakOnError(!suppress);
}
}

namespace NRadEngine {
CSuppressErrorBreakSelect::~CSuppressErrorBreakSelect() { CEnvData<CErrorDb, 0>::Instance(); }
}
