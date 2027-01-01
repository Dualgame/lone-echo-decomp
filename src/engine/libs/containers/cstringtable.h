#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CString; }
namespace NRadEngine { class CStringTable; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CStringTable {
public:
    unsigned int stringcount;
    unsigned int freeindices;
    ::NRadEngine::CTable<unsigned int> indexmap;
    ::NRadEngine::CTable<char> chararray;
private:
    unsigned int VerifyValidIndex(unsigned __int64) const;
    unsigned __int64 InternalGrow(const char *, unsigned __int64);
public:
    CStringTable() : stringcount(0), freeindices(0) {}
    CStringTable(void *, unsigned __int64, void *, unsigned __int64);
    CStringTable(char, const ::NRadEngine::CString &);
    CStringTable(char, const char *);
    void Swap(::NRadEngine::CStringTable &);
    unsigned int operator==(const ::NRadEngine::CStringTable &) const;
    unsigned int operator!=(const ::NRadEngine::CStringTable &) const;
    unsigned __int64 MemorySize() const;
    unsigned int Used() const;
    const char * operator[](unsigned __int64) const;
    char *operator[](unsigned __int64);
    const char * GetEntry(unsigned __int64) const;
    char *GetEntry(unsigned __int64);
    const char * GetLast() const;
    char *GetLast();
    ::NRadEngine::CString StringCopy(unsigned __int64) const;
    unsigned __int64 Length(unsigned __int64) const;
    void Reset();
    unsigned __int64 Grow(const ::NRadEngine::CString &);
    unsigned __int64 Grow(const ::NRadEngine::CString &, char);
    unsigned __int64 Grow(const char *);
    unsigned __int64 Grow(const char *, char);
    unsigned __int64 Grow(unsigned __int64);
    void Grow(const ::NRadEngine::CStringTable &);
    void Grow(const ::NRadEngine::CMemBlock &);
    unsigned __int64 SPrintF(const char *, ...);
    unsigned __int64 GrowSubString(const char *, unsigned __int64);
    ::NRadEngine::CString Join(char) const;
    ::NRadEngine::CString Join(const char *) const;
    void Remove(unsigned __int64);
    void RemoveAll();
    void RemoveDuplicates();
    void SetAllocator(::NRadEngine::CAllocator &);
    void SetupFromMemblock(const ::NRadEngine::CMemBlock &);
    void WriteToMemblock(::NRadEngine::CMemBlock &) const;
    int AttachToStream(::NRadEngine::CStream &);
    void Detach();
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CStringTable) == 120, "sizeof NRadEngine::CStringTable");
static_assert(offsetof(::NRadEngine::CStringTable, stringcount) == 0, "offsetof NRadEngine::CStringTable::stringcount");
static_assert(offsetof(::NRadEngine::CStringTable, freeindices) == 4, "offsetof NRadEngine::CStringTable::freeindices");
static_assert(offsetof(::NRadEngine::CStringTable, indexmap) == 8, "offsetof NRadEngine::CStringTable::indexmap");
static_assert(offsetof(::NRadEngine::CStringTable, chararray) == 64, "offsetof NRadEngine::CStringTable::chararray");

#include "engine/libs/essentials/cstream.h"
namespace NRadEngine {
inline int SerializeToStream(const CStringTable &stringtable, CStream &stream, unsigned int flags)
{
    RAD_RETURN_ON_ERROR(SerializeToStream(stringtable.stringcount, stream, flags));
    RAD_RETURN_ON_ERROR(SerializeToStream(stringtable.freeindices, stream, flags));
    RAD_RETURN_ON_ERROR(SerializeToStream(stringtable.indexmap, stream, flags));
    RAD_RETURN_ON_ERROR(SerializeToStream(stringtable.chararray, stream, flags));
    return 0;
}
}
namespace NRadEngine {
inline int SerializeFromStream(CStringTable &table, CStream &stream, unsigned int flags)
{
    RAD_CHECK(SerializeFromStream(table.stringcount, stream, flags));
    RAD_CHECK(SerializeFromStream(table.freeindices, stream, flags));
    RAD_CHECK(SerializeFromStream(table.indexmap, stream, flags));
    RAD_CHECK(SerializeFromStream(table.chararray, stream, flags));
    return 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CStringTable::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(stringcount);
    RAD_INSPECT(freeindices);
    RAD_INSPECT_TABLE(indexmap, "indexmap");
    RAD_INSPECT_TABLE(chararray, "chararray");
    return 0;
}
}

inline const char *NRadEngine::CStringTable::operator[](unsigned __int64 i) const { return GetEntry(i); }
inline char *NRadEngine::CStringTable::operator[](unsigned __int64 i) { return GetEntry(i); }

inline unsigned int NRadEngine::CStringTable::Used() const { return stringcount; }

#include "engine/libs/essentials/csymbol64.h"
