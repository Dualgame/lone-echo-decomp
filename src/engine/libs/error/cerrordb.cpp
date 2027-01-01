#include "engine/libs/error/cerrordb.h"
#include "error/errormacros.h"
#include "io/serialize.h"
#include "containers/cmap.h"
#include "essentials/cmemorycontext.h"
#include "error/cerrmsg.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {

int CBaseErr::Serialize(CSerializer &serializer) {
    CErrorDb *errordb = CEnvData<CErrorDb, 0>::Instance();
    __int64 code = (__int64)errcode;
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, code, RAD_SYM("errorcode")));
    errcode = CSymbol64(code);
    if (embeddederr > 0) {
        CBaseErr *err;
        errordb->ErrorData(err, embeddederr);
        if (err)
            RAD_RETURN_ON_ERROR(SerializeItem(serializer, *err, err->TypeName()));
    }
    return 0;
}
}

namespace NRadEngine {
const char *CBaseErr::Msg() const { return ""; }
}

namespace NRadEngine {
int CBaseErr::EmbeddedError() const { return embeddederr; }
}

namespace NRadEngine {
CSymbol64 CBaseErr::ErrorCode() const { return errcode; }
}

namespace NRadEngine {

void CBaseErr::WriteError() const { do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%#016llx", (__int64)ErrorCode()); } while (0); }
}
namespace NRadEngine {
void CBaseErr::UploadError() const {}
}

namespace NRadEngine {
void CBasicErr::DeserializeErrorObject(CSerializer *serializer, CErrorDb *errordb, int &errid) {
    CBasicErr *err = RAD_NEW(CBasicErr);
    do {
        CSuppressErrorBreakSelect sbs_(1);
        int erval = SerializeItem(*serializer, *err, RAD_SYM("deserializeerror"));
        if (erval != 0)
            do { ProxyHandleError(erval); } while (0);
    } while (0);
    errid = errordb->AddError(*err);
    RAD_DELETE(err);
}
}
namespace NRadEngine {
CBasicErr::CBasicErr() : CBaseErr(kEmptySymbol), line(0) {}
}
namespace NRadEngine {

CBasicErr::CBasicErr(const char *file_, int line_, CSymbol64 code) : CBaseErr(code), file(file_), line(line_), padding(0) {}
}
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
int CBasicErr::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, callstack, RAD_SYM("callstack")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, file, RAD_SYM("file")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, line, RAD_SYM("line")));
    return CBaseErr::Serialize(serializer);
}
}

namespace NRadEngine {
void CBasicErr::WriteError() const { do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%#016llx in %s at line %d", (__int64)ErrorCode(), File(), Line()); } while (0); }
}

namespace NRadEngine {
unsigned int CErrorDb::IsRecordValid(const SErrRecord &record) const { return record.size && record.pos && record.inuse; }
}

namespace NRadEngine {
unsigned int CErrorDb::RecordUsed(unsigned int index) const { RAD_ASSERT(bitnumber < eMaxErrors); return IsRecordValid(records[index]); }
}

namespace NRadEngine {
void CErrorDb::ClearAllRecords() {
    numerrors = 0;
    top = stack;
    CMemory::Fill32(stack, 0, sizeof(stack));
    CMemory::Fill32(records, 0, sizeof(records));
}
}

namespace NRadEngine {
void CErrorDb::ClearRecord(unsigned int internalindex) {
    SErrRecord &record = records[internalindex];
    if (record.pos) {
        CBaseErr *e = (CBaseErr *)record.pos;
        int embedederr = e->EmbeddedError();
        if (embedederr != kEmptySymbol)
            if (embedederr)
                ProxyHandleError(embedederr);
    }
    CMemory::Fill32(record.pos, 0, record.size);
    record.inuse = 0;
    record.code = kEmptySymbol;
    numerrors--;
}
}

namespace NRadEngine {
int CErrorDb::AddRecordToTop(CSymbol64 code, unsigned int size, unsigned int *newindex) {
    int returnval = -1;
    unsigned int index = (unsigned int)-1;
    unsigned int lastusedslot = (unsigned int)-1;
    unsigned int found = 0;
    for (unsigned int i = 0; i < 32; ++i) {
        SErrRecord &record = records[i];
        if (IsRecordValid(record)) {
            lastusedslot = i;
        } else if (record.code == kEmptySymbol && record.size >= size) {
            record.code = code;
            record.inuse = 1;
            ++numerrors;
            returnval = 0;
            index = i;
            found = 1;
            break;
        }
    }
    if (!found) {
        if (numerrors < 32) {
            const char *end = (const char *)records;
            if (top + size <= end && top + size >= top) {
                index = lastusedslot != (unsigned int)-1 ? lastusedslot + 1 : 0;
                SErrRecord &record = records[index];
                record.code = code;
                record.inuse = 1;
                record.pos = top;
                record.size = size;
                top = records[index].pos + size;
                ++numerrors;
                returnval = 0;
            } else {
                returnval = -5;
            }
        } else {
            returnval = -2;
        }
    }
    *newindex = index;
    return returnval;
}
}

namespace NRadEngine {
CErrorDb::CErrorDb() : top(stack), numerrors(0), padding() {
    ClearAllRecords();
    typesregistry = new (CMemoryContext::System().Alloc(sizeof(CMap<CSymbol64, void (*)(CSerializer *, CErrorDb *, int &)>))) CMap<CSymbol64, void (*)(CSerializer *, CErrorDb *, int &)>(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
}
}

namespace NRadEngine {
CErrorDb::~CErrorDb() {
    RAD_DELETE_IN_(CMemoryContext::System(), typesregistry);
}
}

namespace NRadEngine {

void CErrorDb::HandleError(int errindex) {
    int internalindex = errindex - 1;
    if (internalindex < 0)
        return;
    if (RecordUsed(internalindex))
        ClearRecord(internalindex);
}
}
namespace NRadEngine {
void CErrorDb::IgnoreRefCount(int) {}
}

namespace NRadEngine {
void CErrorDb::ErrorData(CBaseErr *&data, int errindex) const {
    RAD_ASSERT(top >= records[errindex].pos + records[errindex].size);
    data = 0;
    --errindex;
    if (RecordUsed(errindex))
        data = reinterpret_cast<CBaseErr *>(records[errindex].pos);
}
}

namespace NRadEngine {
void CErrorDb::AddErrorType(CSymbol64 name, void (*creationfunc)(CSerializer *, CErrorDb *, int &)) {
    typesregistry->AddKey(name, creationfunc);
}
}
namespace NRadEngine {
void CErrorDb::RemoveErrorType(CSymbol64 name) {
    unsigned __int64 index = typesregistry->FindKey(name);
    if (index != (unsigned __int64)-1)
        typesregistry->Remove(index, 1);
}
}
namespace NRadEngine {
void CErrorDb::InstallBasicErrorTypes() {
    CErrorDb *errordb = CEnvData<CErrorDb, 0>::Instance();
    errordb->AddErrorType(CBasicErr::StaticType(), &CBasicErr::DeserializeErrorObject);
    errordb->AddErrorType(CErrMsg::StaticType(), &CErrMsg::DeserializeErrorObject);
}
}

namespace NRadEngine {
void CErrorDb::ClearBasicErrorTypes() {
    CErrorDb *errordb = CEnvData<CErrorDb, 0>::Instance();
    if (errordb) {
        errordb->RemoveErrorType(CBasicErr::StaticType());
        errordb->RemoveErrorType(CErrMsg::StaticType());
    }
}
}
