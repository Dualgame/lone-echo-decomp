#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/csimpletable.h"

namespace NRadEngine {

class CBitMap {
public:
    CSimpleTable<unsigned __int64> bits;
    unsigned __int64 bitcnt;
    CBitMap() : bitcnt(0) {}
    CBitMap(CAllocator *alloc, unsigned __int64 nelem) : bitcnt(0) { Setup(alloc, nelem); }
    ~CBitMap() { Reset(); }
    void Setup(CAllocator *allocator, unsigned __int64 count) {
        RAD_ASSERT(allocator != 0);
        Reset();
        if (count > 0) {
            const unsigned __int64 words = WordCount(count);
            bits.Init(words, 0, allocator);
            bits.SetUsed(words);
            ClearAll();
        }
        bitcnt = count;
    }
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        Setup(parms.allocator, parms.Prealloc());
        bitcnt = 0;
    }
    void Reset() { bits.Reset(0); bitcnt = 0; }
    void AllocTemp(CStackAllocator &stack, unsigned __int64 count) {
        if (count == 0)
            return;
        const unsigned __int64 words = WordCount(count);
        bits.AllocTemp(stack, words);
        bits.SetUsed(words);
        bitcnt = count;
        ClearAll();
    }
    void FreeTemp(CStackAllocator &stack) { bits.FreeTemp(stack); }
    void Detach() { bits.Detach(); }
    void Grow(unsigned __int64 count) { RAD_ASSERT(WordCount(bitcnt + count) <= bits.Used()); bitcnt += count; }
    void Remove(unsigned __int64 at);
    void Append(const CBitMap &other);
    unsigned int True(unsigned __int64 bitn) const { RAD_ASSERT(bitn < bitcnt); const unsigned __int64 word = bitn >> 6; const unsigned __int64 mask = 1ULL << (bitn & 63); return (bits[word] & mask) ? 1 : 0; }
    unsigned int False(unsigned __int64 bitn) const { return !True(bitn); }
    void Set(unsigned __int64 bitn) { RAD_ASSERT(bitn < bitcnt); const unsigned __int64 word = bitn >> 6; const unsigned __int64 mask = 1ULL << (bitn & 63); bits[word] |= mask; }
    void Clear(unsigned __int64 bitn) { RAD_ASSERT(bitn < bitcnt); const unsigned __int64 word = bitn >> 6; const unsigned __int64 mask = 1ULL << (bitn & 63); bits[word] &= ~mask; }
    void SetTo(unsigned __int64 bitn, unsigned int value) { value ? Set(bitn) : Clear(bitn); }
    void ClearAll() { CMemory::Fill(bits.GetEntry(0), 0, bits.Used() * sizeof(unsigned __int64)); }
    unsigned __int64 Used() const { return bitcnt; }
    static unsigned __int64 WordCount(unsigned __int64 count) { return (count >> 6) + 1; }
    template <class T0> int Inspect(T0 &);
};

}
static_assert(sizeof(::NRadEngine::CBitMap) == 40, "sizeof NRadEngine::CBitMap");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CBitMap::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(bits);
    RAD_INSPECT(bitcnt);
    return 0;
}
}

namespace NRadEngine {
inline void CBitMap::Append(const CBitMap &other) {
    const unsigned __int64 needwords = WordCount(bitcnt + other.bitcnt);
    if (needwords > bits.Used())
        bits.Resize(needwords, 0);
    const unsigned __int64 oldbitcnt = bitcnt;
    Grow(other.bitcnt);
    for (unsigned __int64 i = 0; i < other.bitcnt; ++i) {
        if (other.True(i))
            Set(oldbitcnt + i);
        else
            Clear(oldbitcnt + i);
    }
}
inline void CBitMap::Remove(unsigned __int64 at) {
    RAD_ASSERT(at < bitcnt);
    unsigned __int64 word = at >> 6;
    unsigned __int64 mask = 0xffffffffffffffffull << (at & 63);
    bits[word] = (bits[word] & ~mask) | ((bits[word] >> 1) & mask);
    if (word + 1 < bits.Used()) {
        if (bits[word + 1] & 1)
            bits[word] |= 0x8000000000000000ull;
        else
            bits[word] &= 0x7fffffffffffffffull;
    }
    ++word;
    unsigned __int64 maxword = bitcnt >> 6;
    for (; word <= maxword && word < bits.Used(); ++word) {
        bits[word] >>= 1;
        if (word + 1 < bits.Used()) {
            if (bits[word + 1] & 1)
                bits[word] |= 0x8000000000000000ull;
            else
                bits[word] &= 0x7fffffffffffffffull;
        }
    }
    --bitcnt;
}
}
