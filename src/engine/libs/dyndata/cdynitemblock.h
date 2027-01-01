#pragma once

#include "engine/libs/dyndata/cdyndata.h"
#include <stddef.h>
namespace NRadEngine { class CDynOffset; }
namespace NRadEngine { class CDynTypeName; }
namespace NRadEngine {
class CDynItemBlock {
public:
    struct SItemHeader {
    public:
        ::NRadEngine::CDynOffset type;
        ::NRadEngine::CDynTypeName * Type() const;
    };
    struct SEndMarker {
    public:
        unsigned short count;
        unsigned short blockoffset;
    };
    ::NRadEngine::CDynOffset end;
protected:
    ::NRadEngine::CDynItemBlock::SEndMarker & Marker() const;
    char *ItemRaw(unsigned __int64) const;
    ::NRadEngine::CDynItemBlock::SItemHeader * Header(unsigned __int64) const;
    unsigned __int64 ItemSizeRaw(unsigned __int64) const;
public:
    static unsigned __int64 ExtraBytes();
    void Initialize(char *);
    ::NRadEngine::CDynOffset & Offset(unsigned __int64) const;
    char *OffsetsEnd() const;
    char *Item(unsigned __int64) const;
    char *ItemSwapped(unsigned __int64) const;
    unsigned __int64 ItemSize(unsigned __int64) const;
    const ::NRadEngine::CDynTypeName * ItemType(unsigned __int64) const;
    char *ItemsEnd() const;
    char *MemoryEnd() const;
    unsigned __int64 Count() const;
    unsigned int Valid() const;
    void SetCount(unsigned __int64);
    void Swap(unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CDynItemBlock) == 8, "sizeof NRadEngine::CDynItemBlock");
static_assert(offsetof(::NRadEngine::CDynItemBlock, end) == 0, "offsetof NRadEngine::CDynItemBlock::end");
static_assert(sizeof(::NRadEngine::CDynItemBlock::SEndMarker) == 4, "sizeof NRadEngine::CDynItemBlock::SEndMarker");
static_assert(offsetof(::NRadEngine::CDynItemBlock::SEndMarker, count) == 0, "offsetof NRadEngine::CDynItemBlock::SEndMarker::count");
static_assert(offsetof(::NRadEngine::CDynItemBlock::SEndMarker, blockoffset) == 2, "offsetof NRadEngine::CDynItemBlock::SEndMarker::blockoffset");
static_assert(sizeof(::NRadEngine::CDynItemBlock::SItemHeader) == 8, "sizeof NRadEngine::CDynItemBlock::SItemHeader");
static_assert(offsetof(::NRadEngine::CDynItemBlock::SItemHeader, type) == 0, "offsetof NRadEngine::CDynItemBlock::SItemHeader::type");

namespace NRadEngine {
inline CDynOffset &CDynOffset::operator=(const void *ptr) {
    if (!ptr)
        offset = 0;
    else
        offset = (int)((char *)ptr - (char *)this);
    return *this;
}
inline CDynOffset::CDynOffset(void *ptr) { *this = ptr; }
}

namespace NRadEngine {
inline CDynItemBlock::SEndMarker &CDynItemBlock::Marker() const { return *(SEndMarker *)end.Pointer(); }
inline unsigned __int64 CDynItemBlock::Count() const { return end.Valid() ? Marker().count : 0; }
inline CDynOffset &CDynItemBlock::Offset(unsigned __int64 idx) const { return ((CDynOffset *)((char *)this + Marker().blockoffset))[idx]; }
inline char *CDynItemBlock::ItemRaw(unsigned __int64 idx) const {
    if (idx >= Count())
        return 0;
    return Offset(idx).Pointer();
}
inline CDynItemBlock::SItemHeader *CDynItemBlock::Header(unsigned __int64 idx) const { return (SItemHeader *)ItemRaw(idx); }
inline char *CDynItemBlock::Item(unsigned __int64 idx) const {
    SItemHeader *header = Header(idx);
    if (!header)
        return 0;
    return (char *)(header + 1);
}
}

inline unsigned __int64 NRadEngine::CDynItemBlock::ExtraBytes() { return 4; }
inline char * NRadEngine::CDynItemBlock::ItemsEnd() const { return end.Pointer(); }
inline unsigned int NRadEngine::CDynItemBlock::Valid() const { return end.Valid(); }
