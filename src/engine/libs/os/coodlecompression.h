#pragma once

#include "engine/libs/containers/cmemblock.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
struct SCompressionHeader {
public:
    unsigned __int64 header;
    unsigned __int64 rawsize;
    unsigned __int64 compressedsz;
};
}
static_assert(sizeof(::NRadEngine::SCompressionHeader) == 24, "sizeof NRadEngine::SCompressionHeader");
static_assert(offsetof(::NRadEngine::SCompressionHeader, header) == 0, "offsetof NRadEngine::SCompressionHeader::header");
static_assert(offsetof(::NRadEngine::SCompressionHeader, rawsize) == 8, "offsetof NRadEngine::SCompressionHeader::rawsize");
static_assert(offsetof(::NRadEngine::SCompressionHeader, compressedsz) == 16, "offsetof NRadEngine::SCompressionHeader::compressedsz");
namespace NRadEngine {
struct SChunkHeader {
public:
    unsigned __int64 rawoffset;
    unsigned __int64 compressedsize;
};
}
static_assert(sizeof(::NRadEngine::SChunkHeader) == 16, "sizeof NRadEngine::SChunkHeader");
static_assert(offsetof(::NRadEngine::SChunkHeader, rawoffset) == 0, "offsetof NRadEngine::SChunkHeader::rawoffset");
static_assert(offsetof(::NRadEngine::SChunkHeader, compressedsize) == 8, "offsetof NRadEngine::SChunkHeader::compressedsize");
namespace NRadEngine {
class COodleCompression {
public:
    static void Initialize(unsigned __int64);
    static void Shutdown();
    static unsigned int CompressionAvailable();
    static unsigned __int64 StreamingBlockSize();
    static unsigned __int64 DecodeBufferSize(unsigned __int64);
    static unsigned int IsCompressed(const char *);
    static int Compress(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int Compress(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static int Decompress(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int Decompress(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static int Decompress(const ::NRadEngine::CMemBlock &, void *, unsigned __int64);
    static int GetUncompressedSize(const char *, unsigned __int64 &);
    static int GetDecodeSize(const char *, unsigned __int64 &);
    static int CompressForStreaming(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int CompressForStreaming(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static void DecompressStreamingChunk(char *, unsigned __int64, char *, unsigned __int64, char *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::COodleCompression) == 1, "sizeof NRadEngine::COodleCompression");
