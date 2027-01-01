#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CVxToken; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { class CVxCell; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxRecord; }
namespace NRadEngine {
class CVxToken {
public:
    unsigned short owner;
    unsigned short feature;
    unsigned int nextincell;
    unsigned int previncell;
    unsigned int next;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxToken) == 16, "sizeof NRadEngine::CVxToken");
static_assert(offsetof(::NRadEngine::CVxToken, owner) == 0, "offsetof NRadEngine::CVxToken::owner");
static_assert(offsetof(::NRadEngine::CVxToken, feature) == 2, "offsetof NRadEngine::CVxToken::feature");
static_assert(offsetof(::NRadEngine::CVxToken, nextincell) == 4, "offsetof NRadEngine::CVxToken::nextincell");
static_assert(offsetof(::NRadEngine::CVxToken, previncell) == 8, "offsetof NRadEngine::CVxToken::previncell");
static_assert(offsetof(::NRadEngine::CVxToken, next) == 12, "offsetof NRadEngine::CVxToken::next");
namespace NRadEngine {
class CVxTokens : public ::NRadEngine::CTable<::NRadEngine::CVxToken> {
public:
    unsigned int deadt;
    unsigned int pad;
    CVxTokens(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    unsigned int Add();
    void Remove(unsigned int);
    void Wipe();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxTokens) == 64, "sizeof NRadEngine::CVxTokens");
static_assert(offsetof(::NRadEngine::CVxTokens, deadt) == 56, "offsetof NRadEngine::CVxTokens::deadt");
static_assert(offsetof(::NRadEngine::CVxTokens, pad) == 60, "offsetof NRadEngine::CVxTokens::pad");
namespace NRadEngine {
class CVxCell {
public:
    ::NRadEngine::CVxAddress addr;
    unsigned int token;
    unsigned int next;
    unsigned int prev;
    unsigned int padding;
    CVxCell(::NRadEngine::CVxAddress, unsigned int, unsigned int);
    unsigned int Alive() const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxCell) == 32, "sizeof NRadEngine::CVxCell");
static_assert(offsetof(::NRadEngine::CVxCell, addr) == 0, "offsetof NRadEngine::CVxCell::addr");
static_assert(offsetof(::NRadEngine::CVxCell, token) == 16, "offsetof NRadEngine::CVxCell::token");
static_assert(offsetof(::NRadEngine::CVxCell, next) == 20, "offsetof NRadEngine::CVxCell::next");
static_assert(offsetof(::NRadEngine::CVxCell, prev) == 24, "offsetof NRadEngine::CVxCell::prev");
static_assert(offsetof(::NRadEngine::CVxCell, padding) == 28, "offsetof NRadEngine::CVxCell::padding");
namespace NRadEngine {
class CVxCells : public ::NRadEngine::CTable<::NRadEngine::CVxCell> {
public:
    unsigned int deadt;
    unsigned int livec;
    CVxCells(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    unsigned __int64 LiveCount() const;
    unsigned int Add(::NRadEngine::CSparseGrid *, ::NRadEngine::CVxAddress);
    void Remove(::NRadEngine::CSparseGrid *, unsigned int);
    unsigned int FindCell(const ::NRadEngine::CSparseGrid *, ::NRadEngine::CVxAddress) const;
    unsigned int NextByCluster(unsigned int) const;
    unsigned int FindCellByCluster(const ::NRadEngine::CSparseGrid *, ::NRadEngine::CVxAddress) const;
    void Wipe();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxCells) == 64, "sizeof NRadEngine::CVxCells");
static_assert(offsetof(::NRadEngine::CVxCells, deadt) == 56, "offsetof NRadEngine::CVxCells::deadt");
static_assert(offsetof(::NRadEngine::CVxCells, livec) == 60, "offsetof NRadEngine::CVxCells::livec");
namespace NRadEngine {
class CVxRecord {
public:
    unsigned short owner;
    unsigned short feature;
    unsigned int token;
    unsigned short next;
    unsigned short pad;
    CVxRecord(unsigned short, unsigned short, unsigned short);
    unsigned int Alive() const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxRecord) == 12, "sizeof NRadEngine::CVxRecord");
static_assert(offsetof(::NRadEngine::CVxRecord, owner) == 0, "offsetof NRadEngine::CVxRecord::owner");
static_assert(offsetof(::NRadEngine::CVxRecord, feature) == 2, "offsetof NRadEngine::CVxRecord::feature");
static_assert(offsetof(::NRadEngine::CVxRecord, token) == 4, "offsetof NRadEngine::CVxRecord::token");
static_assert(offsetof(::NRadEngine::CVxRecord, next) == 8, "offsetof NRadEngine::CVxRecord::next");
static_assert(offsetof(::NRadEngine::CVxRecord, pad) == 10, "offsetof NRadEngine::CVxRecord::pad");
namespace NRadEngine {
class CVxRecords : public ::NRadEngine::CTable<::NRadEngine::CVxRecord> {
public:
    unsigned short deadt;
    unsigned short livec;
    unsigned int pad;
    CVxRecords(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    unsigned __int64 LiveCount() const;
    unsigned short Add(unsigned short, unsigned short, unsigned short);
    void Remove(unsigned short);
    void Wipe();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CVxRecords) == 64, "sizeof NRadEngine::CVxRecords");
static_assert(offsetof(::NRadEngine::CVxRecords, deadt) == 56, "offsetof NRadEngine::CVxRecords::deadt");
static_assert(offsetof(::NRadEngine::CVxRecords, livec) == 58, "offsetof NRadEngine::CVxRecords::livec");
static_assert(offsetof(::NRadEngine::CVxRecords, pad) == 60, "offsetof NRadEngine::CVxRecords::pad");

inline unsigned __int64 NRadEngine::CVxCells::LiveCount() const { return livec; }
inline unsigned __int64 NRadEngine::CVxRecords::LiveCount() const { return livec; }
