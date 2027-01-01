#pragma once

#include "engine/libs/essentials/callocator.h"
#include "engine/libs/essentials/utils.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
class CStream;
template <__int64 N0, __int64 N1> class CMemPoolA {
public:
    struct SBlock {
        SBlock *children[2];
        void *Entries() { return align<N1>(this + 1); }
        const void *Entries() const { return align<N1>(this + 1); }
    };
    CAllocator *alloc;
    SBlock *root;
    SBlock *current;
    unsigned __int64 nblocks;
    unsigned __int64 blocksize;
    unsigned __int64 blockcapacity;
    unsigned __int64 blockused;
    void *freelist;
protected:
    SBlock *Block(unsigned __int64 i);
    const SBlock *Block(unsigned __int64 i) const;
    SBlock *AllocBlock() {
        SBlock *block = alloc ? (SBlock *)alloc->AllocAligned(8, blocksize) : 0;
        if (block)
            block->children[0] = block->children[1] = 0;
        return block;
    }
    void FreeBlocks(SBlock *block);
    void NextBlock() {
        if (!root) {
            root = AllocBlock();
            if (!root)
                return;
            current = root;
        } else {
            SBlock *parent = Block((nblocks - 1) / 2);
            SBlock **block = &parent->children[nblocks & 1];
            if (!*block) {
                *block = AllocBlock();
                if (!*block)
                    return;
            }
            current = *block;
        }
        ++nblocks;
        blockused = 0;
    }
    CMemPoolA(const CMemPoolA &);
public:
    CMemPoolA() : alloc(0), root(0), current(0), nblocks(0), blocksize(0), blockcapacity(0), blockused(0), freelist(0) {}
    CMemPoolA(unsigned __int64, unsigned __int64, CAllocator &);
protected:
    CMemPoolA &operator=(const CMemPoolA &);
public:
    ~CMemPoolA() { Shutdown(); }
    void InitializeWithBlockSize(unsigned __int64 size, CAllocator &a) {
        RAD_ASSERT(blocksize == 0 || blocksize >= BlockOverhead());
        RAD_ASSERT(blockcapacity > 0);
        Shutdown();
        alloc = &a;
        if (size >= BlockOverhead()) {
            blockcapacity = (size - BlockOverhead()) / EntrySize();
            if (blockcapacity > 0)
                blocksize = size;
        }
    }
    void InitializeWithBlockCapacity(unsigned __int64 capacity, CAllocator &a) {
        InitializeWithBlockSize(BlockOverhead() + capacity * EntrySize(), a);
    }
    void Shutdown();
    void ReserveBlocks(unsigned __int64 count);
    void ReserveEntries(unsigned __int64);
    void Reset() {
        if (nblocks > 0) {
            current = root;
            nblocks = 1;
            blockused = 0;
            freelist = 0;
        }
    }
    void *Alloc();
    void Free(void *);
    static unsigned __int64 EntrySize() { return N0 > 8 ? N0 : 8; }
    static unsigned __int64 BlockOverhead() { return sizeof(SBlock) + (N1 > 8 ? N1 - 8 : 0); }
    CAllocator *Allocator() const { return alloc; }
    unsigned __int64 BlockSize() const { return blocksize; }
    unsigned __int64 BlockCapacity() const { return blockcapacity; }
    unsigned __int64 UsedBlocks() const;
    unsigned __int64 AllocatedBlocks() const;
    unsigned __int64 Size() const { return AllocatedBlocks() * BlockSize(); }
    int WriteToStream(CStream &) const;
    int ReadFromStream(CStream &);
};

template <__int64 N0, __int64 N1> typename CMemPoolA<N0, N1>::SBlock *CMemPoolA<N0, N1>::Block(unsigned __int64 i) {
    RAD_ASSERT(i < nblocks);
    if (i == 0)
        return root;
    SBlock *parent = Block((i - 1) / 2);
    return parent->children[i & 1];
}
template <__int64 N0, __int64 N1> const typename CMemPoolA<N0, N1>::SBlock *CMemPoolA<N0, N1>::Block(unsigned __int64 i) const {
    RAD_ASSERT(i < nblocks);
    if (i == 0)
        return root;
    const SBlock *parent = Block((i - 1) / 2);
    return parent->children[i & 1];
}
template <__int64 N0, __int64 N1> void CMemPoolA<N0, N1>::FreeBlocks(SBlock *block) {
    if (!block)
        return;
    FreeBlocks(block->children[0]);
    FreeBlocks(block->children[1]);
    alloc->FreeAligned(block);
}
template <__int64 N0, __int64 N1> void CMemPoolA<N0, N1>::Shutdown() {
    if (alloc) {
        FreeBlocks(root);
        alloc = 0;
        current = 0;
        root = 0;
        blockused = 0;
        blockcapacity = 0;
        blocksize = 0;
        nblocks = 0;
        freelist = 0;
    }
}
template <__int64 N0, __int64 N1> void CMemPoolA<N0, N1>::ReserveBlocks(unsigned __int64 count) {
    if (count > 0) {
        const unsigned __int64 oldblocks = nblocks;
        const unsigned __int64 oldused = blockused;
        while (count--)
            NextBlock();
        if (oldblocks > 0) {
            nblocks = oldblocks;
            current = Block(oldblocks - 1);
        } else {
            nblocks = 1;
            current = root;
        }
        blockused = oldused;
    }
}
template <__int64 N0, __int64 N1> void *CMemPoolA<N0, N1>::Alloc() {
    void *item = 0;
    if (freelist) {
        item = freelist;
        freelist = ((void **)freelist)[0];
    } else {
        if (nblocks == 0 || blockused >= blockcapacity)
            NextBlock();
        if (current) {
            item = (char *)current->Entries() + EntrySize() * blockused;
            ++blockused;
        }
    }
    return item;
}
}

#include <stddef.h>
namespace NRadEngine { template <__int64 N0, __int64 N1> class CMemPoolA; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CStream; }
typedef ::NRadEngine::CMemPoolA<128,64> NRadEngine_CMemPoolA_128_64;
typedef ::NRadEngine::CMemPoolA<16,8> NRadEngine_CMemPoolA_16_8;
typedef ::NRadEngine::CMemPoolA<1920,64> NRadEngine_CMemPoolA_1920_64;
typedef ::NRadEngine::CMemPoolA<32,4> NRadEngine_CMemPoolA_32_4;
typedef ::NRadEngine::CMemPoolA<4,4> NRadEngine_CMemPoolA_4_4;
typedef ::NRadEngine::CMemPoolA<56,8> NRadEngine_CMemPoolA_56_8;
typedef ::NRadEngine::CMemPoolA<64,64> NRadEngine_CMemPoolA_64_64;
typedef ::NRadEngine::CMemPoolA<64,8> NRadEngine_CMemPoolA_64_8;
typedef ::NRadEngine::CMemPoolA<8,8> NRadEngine_CMemPoolA_8_8;
static_assert(sizeof(::NRadEngine_CMemPoolA_128_64) == 64, "sizeof NRadEngine_CMemPoolA_128_64");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, alloc) == 0, "offsetof NRadEngine_CMemPoolA_128_64::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, root) == 8, "offsetof NRadEngine_CMemPoolA_128_64::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, current) == 16, "offsetof NRadEngine_CMemPoolA_128_64::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_128_64::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_128_64::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_128_64::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, blockused) == 48, "offsetof NRadEngine_CMemPoolA_128_64::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_128_64, freelist) == 56, "offsetof NRadEngine_CMemPoolA_128_64::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_16_8) == 64, "sizeof NRadEngine_CMemPoolA_16_8");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, alloc) == 0, "offsetof NRadEngine_CMemPoolA_16_8::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, root) == 8, "offsetof NRadEngine_CMemPoolA_16_8::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, current) == 16, "offsetof NRadEngine_CMemPoolA_16_8::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_16_8::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_16_8::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_16_8::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, blockused) == 48, "offsetof NRadEngine_CMemPoolA_16_8::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_16_8, freelist) == 56, "offsetof NRadEngine_CMemPoolA_16_8::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_1920_64) == 64, "sizeof NRadEngine_CMemPoolA_1920_64");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, alloc) == 0, "offsetof NRadEngine_CMemPoolA_1920_64::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, root) == 8, "offsetof NRadEngine_CMemPoolA_1920_64::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, current) == 16, "offsetof NRadEngine_CMemPoolA_1920_64::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_1920_64::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_1920_64::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_1920_64::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, blockused) == 48, "offsetof NRadEngine_CMemPoolA_1920_64::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_1920_64, freelist) == 56, "offsetof NRadEngine_CMemPoolA_1920_64::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_32_4) == 64, "sizeof NRadEngine_CMemPoolA_32_4");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, alloc) == 0, "offsetof NRadEngine_CMemPoolA_32_4::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, root) == 8, "offsetof NRadEngine_CMemPoolA_32_4::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, current) == 16, "offsetof NRadEngine_CMemPoolA_32_4::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_32_4::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_32_4::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_32_4::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, blockused) == 48, "offsetof NRadEngine_CMemPoolA_32_4::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_32_4, freelist) == 56, "offsetof NRadEngine_CMemPoolA_32_4::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_4_4) == 64, "sizeof NRadEngine_CMemPoolA_4_4");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, alloc) == 0, "offsetof NRadEngine_CMemPoolA_4_4::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, root) == 8, "offsetof NRadEngine_CMemPoolA_4_4::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, current) == 16, "offsetof NRadEngine_CMemPoolA_4_4::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_4_4::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_4_4::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_4_4::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, blockused) == 48, "offsetof NRadEngine_CMemPoolA_4_4::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_4_4, freelist) == 56, "offsetof NRadEngine_CMemPoolA_4_4::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_56_8) == 64, "sizeof NRadEngine_CMemPoolA_56_8");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, alloc) == 0, "offsetof NRadEngine_CMemPoolA_56_8::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, root) == 8, "offsetof NRadEngine_CMemPoolA_56_8::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, current) == 16, "offsetof NRadEngine_CMemPoolA_56_8::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_56_8::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_56_8::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_56_8::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, blockused) == 48, "offsetof NRadEngine_CMemPoolA_56_8::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_56_8, freelist) == 56, "offsetof NRadEngine_CMemPoolA_56_8::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_64_64) == 64, "sizeof NRadEngine_CMemPoolA_64_64");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, alloc) == 0, "offsetof NRadEngine_CMemPoolA_64_64::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, root) == 8, "offsetof NRadEngine_CMemPoolA_64_64::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, current) == 16, "offsetof NRadEngine_CMemPoolA_64_64::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_64_64::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_64_64::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_64_64::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, blockused) == 48, "offsetof NRadEngine_CMemPoolA_64_64::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_64, freelist) == 56, "offsetof NRadEngine_CMemPoolA_64_64::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_64_8) == 64, "sizeof NRadEngine_CMemPoolA_64_8");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, alloc) == 0, "offsetof NRadEngine_CMemPoolA_64_8::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, root) == 8, "offsetof NRadEngine_CMemPoolA_64_8::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, current) == 16, "offsetof NRadEngine_CMemPoolA_64_8::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_64_8::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_64_8::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_64_8::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, blockused) == 48, "offsetof NRadEngine_CMemPoolA_64_8::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_64_8, freelist) == 56, "offsetof NRadEngine_CMemPoolA_64_8::freelist");
static_assert(sizeof(::NRadEngine_CMemPoolA_8_8) == 64, "sizeof NRadEngine_CMemPoolA_8_8");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, alloc) == 0, "offsetof NRadEngine_CMemPoolA_8_8::alloc");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, root) == 8, "offsetof NRadEngine_CMemPoolA_8_8::root");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, current) == 16, "offsetof NRadEngine_CMemPoolA_8_8::current");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, nblocks) == 24, "offsetof NRadEngine_CMemPoolA_8_8::nblocks");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, blocksize) == 32, "offsetof NRadEngine_CMemPoolA_8_8::blocksize");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, blockcapacity) == 40, "offsetof NRadEngine_CMemPoolA_8_8::blockcapacity");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, blockused) == 48, "offsetof NRadEngine_CMemPoolA_8_8::blockused");
static_assert(offsetof(::NRadEngine_CMemPoolA_8_8, freelist) == 56, "offsetof NRadEngine_CMemPoolA_8_8::freelist");
namespace NRadEngine {
template <__int64 N0, __int64 N1> inline void CMemPoolA<N0, N1>::ReserveEntries(unsigned __int64 count) {
    const unsigned __int64 available = blockcapacity - blockused;
    if (count > available)
        ReserveBlocks((count - available + blockcapacity - 1) / blockcapacity);
}
}

#include <functional>
namespace NRadEngine {
typedef unsigned __int64 unint;
template <__int64 N0, __int64 N1> inline unint CMemPoolA<N0, N1>::AllocatedBlocks() const {
    std::function<unint(SBlock *)> blockcounter = [this, &blockcounter](SBlock *block) -> unint {
        if (block == nullptr)
            return 0;
        unint n = 1;
        n += blockcounter(block->children[0]);
        n += blockcounter(block->children[1]);
        return n;
    };
    return blockcounter(root);
}
}
