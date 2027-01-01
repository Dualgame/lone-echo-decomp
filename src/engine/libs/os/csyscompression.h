#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cmemblock.h"
namespace NRadEngine {
class CSysCompression {
public:
    static void Initialize(unsigned __int64);
    static void Shutdown();
    static unsigned int CompressionAvailable();
    static unsigned __int64 StreamingBlockSize();
    static unsigned __int64 GetPlatformSectorAlignment();
    static unsigned __int64 DecodeBufferSize(unsigned __int64);
    static unsigned int IsCompressed(const char *);
    static int Compress(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int Compress(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static int Decompress(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int Decompress(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static int GetUncompressedSize(const char *, unsigned __int64 &);
    static int GetDecodeSize(const char *, unsigned __int64 &);
    static int CompressForStreaming(const ::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int CompressForStreaming(const ::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static void DecompressStreamingChunk(char *, unsigned __int64, char *, unsigned __int64, char *, unsigned __int64);
    static int CompressAndWriteFileSync(const ::NRadEngine::CMemBlockA<0> &, const ::NRadEngine::CFixedStringT<512> &);
    static int CompressAndWriteFileSync(const ::NRadEngine::CMemBlockA<16> &, const ::NRadEngine::CFixedStringT<512> &);
    static int DecompressAndReadFileSync(::NRadEngine::CMemBlockA<0> &, const ::NRadEngine::CFixedStringT<512> &);
    static int DecompressAndReadFileSync(::NRadEngine::CMemBlockA<16> &, const ::NRadEngine::CFixedStringT<512> &);
    static int DecompressAndReadFileSync(void *, unsigned __int64, const ::NRadEngine::CFixedStringT<512> &);
    static int StreamingCompressAndWriteFileSync(const ::NRadEngine::CMemBlockA<0> &, const ::NRadEngine::CFixedStringT<512> &);
    static int StreamingCompressAndWriteFileSync(const ::NRadEngine::CMemBlockA<16> &, const ::NRadEngine::CFixedStringT<512> &);
    static int StreamingDecompress(::NRadEngine::CMemBlockA<0> &, ::NRadEngine::CMemBlockA<0> &);
    static int StreamingDecompress(::NRadEngine::CMemBlockA<16> &, ::NRadEngine::CMemBlockA<16> &);
    static int StreamingDecompressAndReadFileSync(::NRadEngine::CMemBlockA<0> &, const ::NRadEngine::CFixedStringT<512> &);
    static int StreamingDecompressAndReadFileSync(::NRadEngine::CMemBlockA<16> &, const ::NRadEngine::CFixedStringT<512> &);
    static int LZ4CompressBound(int);
    static int LZ4Compress(const char *, char *, int);
    static int LZ4Decompress(const char *, char *, int, int);
    static unsigned __int64 DeflateBound(unsigned __int64);
    static int Deflate(char *, unsigned __int64 &, const char *, unsigned __int64);
    static int Inflate(char *, unsigned __int64 &, const char *, unsigned __int64);
    static int RawInflate(::NRadEngine::CMemBlockA<0> &, unsigned __int64 &, const char *, unsigned __int64, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSysCompression) == 1, "sizeof NRadEngine::CSysCompression");

inline unsigned __int64 NRadEngine::CSysCompression::GetPlatformSectorAlignment() { return 4096; }
