#include "error/errormacros.h"
#include "essentials/cstream.h"

#include <stdarg.h>
#include "os/csysstring.h"
#include "essentials/cstream.h"
#include "essentials/cmemory.h"
#include "containers/cstring.h"
#include "containers/cstringtable.h"
#include "containers/ctable.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine {
struct SStringTablePathUniquifier {
public:
    ::NRadEngine::CStringTable table;
    ::NRadEngine::CTable<unsigned __int64> sortedindex;
    void Grow(const char *);
    const char * operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::SStringTablePathUniquifier) == 176, "sizeof NRadEngine::SStringTablePathUniquifier");
static_assert(offsetof(::NRadEngine::SStringTablePathUniquifier, table) == 0, "offsetof NRadEngine::SStringTablePathUniquifier::table");
static_assert(offsetof(::NRadEngine::SStringTablePathUniquifier, sortedindex) == 120, "offsetof NRadEngine::SStringTablePathUniquifier::sortedindex");
namespace NRadEngine {

static const char kNullTerm = 0;

}
namespace NRadEngine {
unsigned __int64 CStringTable::InternalGrow(const char *string, unsigned __int64 length) {
    if (length == (unsigned __int64)-1)
        length = CSysString::Length(string);
    ++stringcount;
    const unsigned __int64 start = chararray.Used();
    for (unsigned __int64 i = 0; i < length; ++i) {
        if (!string[i]) {
            if (i == 0)
                return (unsigned __int64)-1;
            break;
        }
        chararray.Grow(string[i]);
    }
    chararray.Grow(kNullTerm);
    for (unsigned __int64 i = 0; i < indexmap.Used() && freeindices; ++i) {
        if (indexmap[i] == 0xffffffff) {
            indexmap[i] = (unsigned int)start;
            --freeindices;
            return i;
        }
    }
    indexmap.Grow((unsigned int)start);
    return indexmap.Used() - 1;
}

void CStringTable::Swap(CStringTable &rhs) {
    unsigned int t = stringcount;
    stringcount = rhs.stringcount;
    rhs.stringcount = t;
    t = freeindices;
    freeindices = rhs.freeindices;
    rhs.freeindices = t;
    indexmap.Swap(rhs.indexmap);
    chararray.Swap(rhs.chararray);
}
}

namespace NRadEngine {
void CStringTable::Reset() {
    stringcount = 0;
    freeindices = 0;
    indexmap.Reset();
    chararray.Reset();
}
}
namespace NRadEngine {

unsigned __int64 CStringTable::Grow(const char *s) { return InternalGrow(s, (unsigned __int64)-1); }
}
namespace NRadEngine {
unsigned __int64 CStringTable::SPrintF(const char *format, ...) {
    va_list args;
    va_start(args, format);
    CString string((CMemParmsT<unsigned __int64>()));
    string.VSPrintF(format, args);
    va_end(args);
    return Grow(string.Ascii());
}
}

namespace NRadEngine {

unsigned __int64 CStringTable::Grow(unsigned __int64 n) {
    if (n) {
        unsigned int off = (unsigned int)chararray.Used();
        chararray.SetEntry(chararray.GrowBy(n), kNullTerm, n);
        indexmap.Grow(off);
        return indexmap.Used() - 1;
    }
    return (unsigned __int64)-1;
}

void CStringTable::RemoveAll() {
    stringcount = 0;
    freeindices = 0;
    indexmap.RemoveAll();
    chararray.RemoveAll();
}

const char *SStringTablePathUniquifier::operator[](unsigned __int64 i) const { return table.GetEntry(sortedindex[i]); }

void SStringTablePathUniquifier::Grow(const char *string) {
    RAD_ASSERT(table.Used() == sortedindex.Used());
    unsigned __int64 index;
    if (!BinarySearch<CompareCPointers<0>>(*this, table.Used(), string, index)) {
        sortedindex.Insert(index, table.Used());
        table.Grow(string);
    }
}

void CStringTable::RemoveDuplicates() {
    SStringTablePathUniquifier unique;
    for (unsigned __int64 i = 0; i < Used(); ++i) {
        const char *string = GetEntry(i);
        unique.Grow(string);
    }
    Swap(unique.table);
}

void CStringTable::SetupFromMemblock(const CMemBlock &mb) {
    const unsigned __int64 size = mb.Size();
    const unsigned __int64 headersize = 3 * sizeof(unsigned int);
    if (size <= headersize) {
        chararray.Reset();
        return;
    }
    const char *p = (const char *)mb.Get();
    stringcount = *(const unsigned int *)p;
    p += sizeof(unsigned int);
    freeindices = *(const unsigned int *)p;
    p += sizeof(unsigned int);
    const unsigned __int64 indexsize = *(const unsigned int *)p;
    p += sizeof(unsigned int);
    if (stringcount == 0 || indexsize == 0) {
        chararray.Reset(0, 0);
        return;
    }
    const unsigned __int64 charsize = size - headersize - indexsize;
    chararray.Reset(charsize, 0);
    chararray.SetExpansion(32);
    indexmap.Reset(indexsize / sizeof(unsigned int), 0);
    indexmap.SetExpansion(32);
    CMemory::Copy(chararray.GetString(), p, charsize);
    const char *indices = p + charsize;
    CMemory::Copy(indexmap.GetString(), indices, indexsize);
}

}
namespace NRadEngine {

void CStringTable::WriteToMemblock(CMemBlock &mb) const {
    if (Used()) {
        char *p = mb.GetString();
        unsigned int count = (unsigned int)indexmap.Used();
        CMemory::Copy(p, &count, sizeof(count));
        p += sizeof(count);
        CMemory::Copy(p, indexmap.GetString(), indexmap.UsedSize());
        p += count * sizeof(unsigned int);
        CMemory::Copy(p, chararray.GetString(), chararray.Used());
    }
}

#if RAD_STRINGTABLE_EXTERNAL

int CStringTable::AttachToStream(CStream &s) {
    RAD_CHECK(indexmap.AttachToStream(s));
    RAD_CHECK(chararray.AttachToStream(s));
    return 0;
}

unsigned __int64 CStringTable::AttemptGrow(const char *s, unsigned __int64 n) {
    if (indexmap.Used() < indexmap.Allocated() && chararray.Used() + n + 1 <= chararray.Allocated()) return Grow(s, n);
    return (unsigned __int64)-1;
}

unsigned __int64 CStringTable::AttemptGrow(const char *s) { return AttemptGrow(s, CSysString::Length(s)); }

void CStringTable::Insert(unsigned __int64 idx, const char *s, unsigned __int64 n) {
    if (idx >= indexmap.Used()) {
        Grow(s, n);
        return;
    }
    unsigned int off = indexmap[idx];
    chararray.Insert(off, (const char *)nullptr, n + 1);
    CMemory::Copy(chararray.GetEntry(off), s, n);
    chararray[off + n] = 0;
    indexmap.Insert(idx, &off, 1);
    for (unsigned __int64 i = idx + 1; i < indexmap.Used(); ++i) indexmap[i] += (unsigned int)(n + 1);
}

void CStringTable::Insert(unsigned __int64 idx, const char *s) { Insert(idx, s, CSysString::Length(s)); }

void CStringTable::SetExternalFixed(void *imap, unsigned __int64 icount, void *chars, unsigned __int64 ccount) {
    indexmap.SetExternalFixed(imap, icount);
    chararray.SetExternalFixed(chars, ccount);
}
#endif

}

namespace NRadEngine {
int CStringTable::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Read(1, &stringcount));
    RAD_RETURN_ON_ERROR(s.Read(1, &freeindices));
    RAD_RETURN_ON_ERROR(indexmap.AttachToStream(s));
    RAD_RETURN_ON_ERROR(chararray.AttachToStream(s));
    return 0;
}
}
namespace NRadEngine {

const char *CStringTable::GetEntry(unsigned __int64 i) const {
    if (i == (unsigned __int64)-1)
        return "";
    return chararray.GetEntry(indexmap[i]);
}
}
namespace NRadEngine {
char *CStringTable::GetEntry(unsigned __int64 i) {
    if (i == (unsigned __int64)-1)
        return nullptr;
    return chararray.GetEntry(indexmap[i]);
}
}
