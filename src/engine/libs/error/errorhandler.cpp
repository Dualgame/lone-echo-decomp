#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/io/cconsolestream.h"
#include "engine/libs/io/cserializer.h"
#include "engine/libs/io/ctextstreamserializerwrite.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/os/csysstring.h"

namespace NRadEngine {
unsigned int OutputError(int err_, NWriteLog::ELogLevel loglevel)
{
    int err = err_;
    if (err == -1)
        return 0;
    if (err == 0)
        return 0;
    if (loglevel & NWriteLog::eError)
        NWriteLog::WriteLog(loglevel, "\nEncountered an error:");
    else if (loglevel & NWriteLog::eWarning)
        NWriteLog::WriteLog(loglevel, "\nEncountered a warning:");
    {
        CAllocatorSelect alloc_(&CMemoryContext::System());
        CConsoleStream stream(loglevel, &CMemoryContext::Current());
        CTextStreamSerializerWrite serializer(stream, 1);
        CErrorDb *db = CEnvData<CErrorDb, 0>::Instance();
        CBaseErr *errbase = nullptr;
        db->ErrorData(errbase, err);
        RAD_ASSERT(errbase != 0);
        RAD_CHECK_NOBREAK(SerializeItem(serializer, *errbase, errbase->TypeName()));
        errbase->UploadError();
    }
    do {
        if (err != 0)
            ProxyHandleError(err);
    } while (0);
    return 1;
}
}

namespace NRadEngine {
unsigned int OutputError(int err, const char *context, NWriteLog::ELogLevel)
{
    CErrorDb *db = CEnvData<CErrorDb, 0>::Instance();
    if (err == 0) {
        db->HandleError(err);
        return 0;
    }
    CConsoleStream stream(NWriteLog::eError, &CMemoryContext::Current());
    RAD_CHECK_NOBREAK(stream.Write(CSysString::Length(context, (unsigned __int64)-1), context));
    CBaseErr *errbase = nullptr;
    db->ErrorData(errbase, err);
    RAD_ASSERT(errbase != 0);
    CTextStreamSerializerWrite serializer(stream, 1);
    RAD_CHECK_NOBREAK(SerializeItem(serializer, *errbase, errbase->TypeName()));
    errbase->UploadError();
    do {
        if (err != 0)
            ProxyHandleError(err);
    } while (0);
    return 1;
}
}
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "environment/cenvdata.h"
#include "essentials/cmemorycontext.h"
#include "io/cconsolestream.h"
#include "io/ctextstreamserializerwrite.h"
#include "io/cserializer.h"
#include "io/serialize.h"

#include "engine/libs/error/cerrmsg.h"
namespace NRadEngine {
void HandleSuccess(int) {}
}

namespace NRadEngine {
template <class T> unsigned int ExtractErrorMessage_(int err, unsigned int handle, unsigned int verbose, T &message) {
    CErrorDb *db = CEnvData<CErrorDb, 0>::Instance();
    if (err == 0) {
        if (handle)
            db->HandleError(err);
        return 0;
    }
    CBaseErr *errobj = 0;
    db->ErrorData(errobj, err);
    if (errobj == 0)
        return 0;
    if (verbose) {
        CConsoleStream console(NWriteLog::eError, &CMemoryContext::Current());
        CTextStreamSerializerWrite serializer(console, 1);
        do {
            CSuppressErrorBreakSelect sbs_(1);
            int erval = SerializeItem(serializer, *errobj, errobj->TypeName());
            if (erval != 0)
                do { ProxyHandleError(erval); } while (0);
        } while (0);
    }
    while (errobj) {
        if (message.Length() != 0 && message.Last() != '\n')
            message.Append('\n');
        message.Append(errobj->Msg(), (unsigned __int64)-1);
        int embedded = errobj->EmbeddedError();
        errobj = 0;
        if (embedded != -1)
            db->ErrorData(errobj, embedded);
    }
    if (handle)
        db->HandleError(err);
    return 1;
}
}
namespace NRadEngine {
unsigned int ExtractErrorMessage(int err, unsigned int handleerror, unsigned int printerror, CFixedStringT<2048> &outmessage) { return ExtractErrorMessage_(err, handleerror, printerror, outmessage); }
}
