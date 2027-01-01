#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/dyndata/cdynbase.h"
#include <stddef.h>
namespace NRadEngine { class CDynData; }
namespace NRadEngine { class CDynTargetT; }
namespace NRadEngine { class CDynTypeName; }
namespace NRadEngine { class CDynOffset; }
namespace NRadEngine { template <class T0> class CDynTarget; }
namespace NRadEngine { class CDynTypeNameArray; }
namespace NRadEngine { class CDynItemBlock; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CDynTargetT {
public:
    ::NRadEngine::CDynData * data;
    unsigned int offset;
    unsigned int pad;
protected:
    char *Pointer() const;
    void Clear();
public:
    CDynTargetT();
    CDynTargetT(const void *, ::NRadEngine::CDynData *);
    CDynTargetT(const ::NRadEngine::CDynTargetT &);
    ~CDynTargetT();
    const ::NRadEngine::CDynTargetT & operator=(const ::NRadEngine::CDynTargetT &);
    const ::NRadEngine::CDynTargetT & operator=(const void *);
    static unsigned int TypeAIsTypeB(const ::NRadEngine::CDynTypeName &, const ::NRadEngine::CDynTypeName &);
    unsigned int Valid() const;
    ::NRadEngine::CDynData * DynData() const;
    unsigned __int64 Offset() const;
};
}
static_assert(sizeof(::NRadEngine::CDynTargetT) == 16, "sizeof NRadEngine::CDynTargetT");
static_assert(offsetof(::NRadEngine::CDynTargetT, data) == 0, "offsetof NRadEngine::CDynTargetT::data");
static_assert(offsetof(::NRadEngine::CDynTargetT, offset) == 8, "offsetof NRadEngine::CDynTargetT::offset");
static_assert(offsetof(::NRadEngine::CDynTargetT, pad) == 12, "offsetof NRadEngine::CDynTargetT::pad");
namespace NRadEngine {
class CDynOffset {
public:
    __int64 offset;
    CDynOffset(void * = 0);
    CDynOffset(const ::NRadEngine::CDynOffset &);
    CDynOffset(const ::NRadEngine::CDynTargetT &);
    ::NRadEngine::CDynOffset & operator=(const void *);
    ::NRadEngine::CDynOffset & operator=(const ::NRadEngine::CDynOffset &);
    ::NRadEngine::CDynOffset & operator=(const ::NRadEngine::CDynTargetT &);
    unsigned int Valid() const;
    char *Pointer() const;
    __int64 & Offset();
};
}
static_assert(sizeof(::NRadEngine::CDynOffset) == 8, "sizeof NRadEngine::CDynOffset");
static_assert(offsetof(::NRadEngine::CDynOffset, offset) == 0, "offsetof NRadEngine::CDynOffset::offset");
typedef ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> NRadEngine_CDynTarget_NRadEngine_CDynTypeNameArray;
namespace NRadEngine {
template <> class CDynTarget<::NRadEngine::CDynTypeNameArray> : public ::NRadEngine::CDynTargetT {
public:
    CDynTarget();
    CDynTarget(const void *, ::NRadEngine::CDynData *);
    CDynTarget(const ::NRadEngine::CDynTargetT &);
    const ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> & operator=(const ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> &);
    const ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> & operator=(const void *);
    ::NRadEngine::CDynTypeNameArray * operator->() const;
    ::NRadEngine::CDynTypeNameArray & operator*() const;
};
}
static_assert(sizeof(::NRadEngine_CDynTarget_NRadEngine_CDynTypeNameArray) == 16, "sizeof NRadEngine_CDynTarget_NRadEngine_CDynTypeNameArray");
namespace NRadEngine {
class CDynData {
    friend class CDynList;
public:
    struct SSelectorEnvData {
    public:
        ::NRadEngine::CDynData * active;
        unsigned __int64 numrefs;
        static ::NRadEngine::CSymbol64 ID();
        SSelectorEnvData();
    };
    struct SMemMove {
    public:
        char *address;
        unsigned __int64 size;
        __int64 movement;
        unsigned int Contains(void *) const;
        char *Destination() const;
    };
    ::NRadEngine::CTable<unsigned int> offsets;
    ::NRadEngine::CTable<::NRadEngine::CDynTargetT *> targets;
    ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeNameArray> typenames;
    ::NRadEngine::CTable<char> mem;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int padding;
protected:
    void AdjustOffsets(const ::NRadEngine::CDynData::SMemMove *, unsigned __int64);
    void AddCopiedType(::NRadEngine::CDynTarget<::NRadEngine::CDynTypeName>, ::NRadEngine::CDynOffset &);
    void CopyDynItem(char *, char *, unsigned __int64, ::NRadEngine::CDynData *);
    char *Insert(unsigned __int64, unsigned __int64);
    void Remove(unsigned __int64, unsigned __int64);
    void InitRoot(const ::NRadEngine::CDynBase::CDef &);
    char *InsertDynamic(::NRadEngine::CDynItemBlock *, unsigned __int64, unsigned __int64, const ::NRadEngine::CDynBase::CDef &);
    void Swap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    void Move(unsigned __int64, unsigned __int64, unsigned __int64);
public:
    static void InitializeEnvData();
    static void ShutdownEnvData();
    static ::NRadEngine::CDynData * Active();
    static void SetActive(::NRadEngine::CDynData *);
    CDynData();
    ~CDynData();
    void Construct();
    char *Mem() const;
    unsigned __int64 MemSize() const;
    void Attach(char *, unsigned __int64);
    void Attach(const ::NRadEngine::CMemBlock &);
    void Detach();
    void RegisterOffset(::NRadEngine::CDynOffset *);
    void DeregisterOffset(::NRadEngine::CDynOffset *);
    void RegisterTarget(::NRadEngine::CDynTargetT *);
    void DeregisterTarget(::NRadEngine::CDynTargetT *);
    void AddType(const ::NRadEngine::CDynBase::CDef *, ::NRadEngine::CDynOffset &);
    void AddType(const ::NRadEngine::CDynBase::CDef *, ::NRadEngine::CDynTarget<::NRadEngine::CDynTypeName> &);
    ::NRadEngine::CSymbol64 RootType() const;
    unsigned int IsAttached() const;
    unsigned __int64 ByteOrder() const;
    unsigned __int64 TypesByteOrder() const;
    void Finalize(::NRadEngine::CTable<unsigned int> *);
    void Reinitialize(const ::NRadEngine::CTable<unsigned int> &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CDynData) == 192, "sizeof NRadEngine::CDynData");
static_assert(offsetof(::NRadEngine::CDynData, offsets) == 0, "offsetof NRadEngine::CDynData::offsets");
static_assert(offsetof(::NRadEngine::CDynData, targets) == 56, "offsetof NRadEngine::CDynData::targets");
static_assert(offsetof(::NRadEngine::CDynData, typenames) == 112, "offsetof NRadEngine::CDynData::typenames");
static_assert(offsetof(::NRadEngine::CDynData, mem) == 128, "offsetof NRadEngine::CDynData::mem");
static_assert(offsetof(::NRadEngine::CDynData, flags) == 184, "offsetof NRadEngine::CDynData::flags");
static_assert(offsetof(::NRadEngine::CDynData, padding) == 188, "offsetof NRadEngine::CDynData::padding");
static_assert(sizeof(::NRadEngine::CDynData::SMemMove) == 24, "sizeof NRadEngine::CDynData::SMemMove");
static_assert(offsetof(::NRadEngine::CDynData::SMemMove, address) == 0, "offsetof NRadEngine::CDynData::SMemMove::address");
static_assert(offsetof(::NRadEngine::CDynData::SMemMove, size) == 8, "offsetof NRadEngine::CDynData::SMemMove::size");
static_assert(offsetof(::NRadEngine::CDynData::SMemMove, movement) == 16, "offsetof NRadEngine::CDynData::SMemMove::movement");
static_assert(sizeof(::NRadEngine::CDynData::SSelectorEnvData) == 16, "sizeof NRadEngine::CDynData::SSelectorEnvData");
static_assert(offsetof(::NRadEngine::CDynData::SSelectorEnvData, active) == 0, "offsetof NRadEngine::CDynData::SSelectorEnvData::active");
static_assert(offsetof(::NRadEngine::CDynData::SSelectorEnvData, numrefs) == 8, "offsetof NRadEngine::CDynData::SSelectorEnvData::numrefs");
namespace NRadEngine {
class CDynDataSelect {
public:
    ::NRadEngine::CDynData * previous;
    CDynDataSelect(::NRadEngine::CDynData *);
    ~CDynDataSelect();
};
}
static_assert(sizeof(::NRadEngine::CDynDataSelect) == 8, "sizeof NRadEngine::CDynDataSelect");
static_assert(offsetof(::NRadEngine::CDynDataSelect, previous) == 0, "offsetof NRadEngine::CDynDataSelect::previous");

inline char *NRadEngine::CDynOffset::Pointer() const {
    if (!offset)
        return 0;
    return (char *)this + offset;
}

namespace NRadEngine {
inline unsigned int CDynOffset::Valid() const { return offset ? 1 : 0; }
}

#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine {
inline CDynData *CDynData::Active() { return CEnvData<SSelectorEnvData, 0>::Instance_().active; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CDynData::SSelectorEnvData::SSelectorEnvData() : active(nullptr), numrefs(1) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::CDynData::MemSize() const { return mem.Size(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynData::SSelectorEnvData::ID() { return RAD_SYM("SSelectorEnvData"); }
inline ::NRadEngine::CDynData * NRadEngine::CDynTargetT::DynData() const { return data; }
inline unsigned __int64 NRadEngine::CDynTargetT::Offset() const { return offset; }
