#pragma once
#include <new>
#include "essentials/csymbol64.h"
#include "essentials/padding.h"
#include "essentials/cmemory.h"
#include "containers/cfixedstring.h"
#include "environment/cenvdata.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class CSerializer;
template <class K, class V> class CMap;
class CErrorDb;

class CBaseErr {
public:
    int embeddederr;
    CSymbol64 errcode;
    CBaseErr(CSymbol64 code) : errcode(code) { embeddederr = -1; }
    CBaseErr(int, CSymbol64);
    virtual ~CBaseErr() {}
    virtual int Serialize(CSerializer &);
    virtual CSymbol64 TypeName() const = 0;
    virtual const char *Msg() const;
    int EmbeddedError() const;
    void SetEmbeddedError(int e) { embeddederr = e; }
    CSymbol64 ErrorCode() const;
    void SetErrorCode(CSymbol64 c) { errcode = c; }
    virtual void WriteError() const;
    virtual void UploadError() const;
};
static_assert(sizeof(::NRadEngine::CBaseErr) == 24, "sizeof NRadEngine::CBaseErr");

class CBasicErr : public CBaseErr {
public:
    CFixedStringT<1024> callstack;
    CFixedStringT<512> file;
    int line;
    SPad<4> padding;
    virtual CSymbol64 TypeName() const;
    static CSymbol64 StaticType();
    static void DeserializeErrorObject(CSerializer *, CErrorDb *, int &);
    virtual const char *Msg() const;
    CBasicErr();
    CBasicErr(const char *f, int l, CSymbol64 code);
    CBasicErr(const char *, int, CSymbol64, int);
    virtual int Serialize(CSerializer &);
    const char *File() const;
    int Line() const;
    virtual void WriteError() const;
};
static_assert(sizeof(::NRadEngine::CBasicErr) == 1568, "sizeof NRadEngine::CBasicErr");

class CErrorDb {
public:
    struct SErrRecord {
        CSymbol64 code;
        char *pos;
        unsigned int size;
        unsigned int inuse;
    };
    static CSymbol64 ID() { return RAD_SYM("CErrorDb"); }
    char stack[262144];
    SErrRecord records[32];
    char *top;
    unsigned int numerrors;
    SPad<4> padding;
protected:
    unsigned int IsRecordValid(const SErrRecord &) const;
    unsigned int RecordUsed(unsigned int) const;
    void ClearAllRecords();
    void ClearRecord(unsigned int);
    int AddRecordToTop(CSymbol64, unsigned int, unsigned int *);
public:
    CMap<CSymbol64, void (*)(CSerializer *, CErrorDb *, int &)> *typesregistry;
    CErrorDb();
    ~CErrorDb();
    void HandleError(int);
    void IgnoreRefCount(int);
    void ErrorData(CBaseErr *&, int) const;
    unsigned int NumErrors() const;
    unsigned int BreakOnError() const;
    void SetBreakOnError(unsigned int);
    void AddErrorType(CSymbol64, void (*)(CSerializer *, CErrorDb *, int &));
    void RemoveErrorType(CSymbol64);
    static void InstallBasicErrorTypes();
    static void ClearBasicErrorTypes();
    template <class T> int AddError(const T &errobj);
};

inline CErrorDb *ErrorDb_() { return CEnvData<CErrorDb, 0>::Instance(); }
inline void HandleError_(int err) {
    CErrorDb *db = ErrorDb_();
    if (db)
        db->HandleError(err);
}

void ProxyHandleError(const int &);
template <class T> int CErrorDb::AddError(const T &errobj) {
    const CBaseErr &baseerr = errobj;
    unsigned int recordindex = ~0u;
    int err = AddRecordToTop(errobj.ErrorCode(), sizeof(T), &recordindex);
    if (err == 0) {
        ProxyHandleError(err);
        T *newerr = (T *)records[recordindex].pos;
        CMemory::Construct<T>(newerr);
        *newerr = errobj;
        err = recordindex + 1;
    }
    return err;
}

CErrorDb *GetErrorDb();
template <class T> int AddErrorImpl(const T &err) {
    int retval = -1;
    CErrorDb *db = GetErrorDb();
    RAD_ASSERT(db != nullptr);
    if (db == nullptr)
        return retval;
    retval = db->AddError(err);
    return retval;
}

}
namespace NRadEngine {
enum EDBErrors : int { eErrBufferFull = -2, eErrDoesntExist = -3, eErrBufferEmpty = -4, eErrBufferTooSmall = -5, eReservedRange = -100 };
}

inline unsigned int NRadEngine::CErrorDb::BreakOnError() const { return 0; }

namespace NRadEngine {
inline CSymbol64 CBasicErr::TypeName() const { return RAD_SYM("CBasicErr"); }
inline const char *CBasicErr::File() const { return file.Ascii(); }
}

namespace NRadEngine {
inline void CErrorDb::SetBreakOnError(unsigned int) {}
}

namespace NRadEngine {
inline const char *CBasicErr::Msg() const { return ""; }
}

#include "engine/libs/essentials/csymbol64.h"
inline int NRadEngine::CBasicErr::Line() const { return line; }
inline ::NRadEngine::CSymbol64 NRadEngine::CBasicErr::StaticType() { return RAD_SYM("CBasicErr"); }
