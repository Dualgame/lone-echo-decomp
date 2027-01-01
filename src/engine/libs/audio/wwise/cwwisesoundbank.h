#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemblock.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { template <__int64 N0> struct SWWiseSoundBankA; }
namespace NRadEngine {
struct SWwiseSoundBankHeader {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int bankid;
    unsigned int IsInitBank() const;
    void SetIsInitBank(unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SWwiseSoundBankHeader) == 8, "sizeof NRadEngine::SWwiseSoundBankHeader");
static_assert(offsetof(::NRadEngine::SWwiseSoundBankHeader, flags) == 0, "offsetof NRadEngine::SWwiseSoundBankHeader::flags");
static_assert(offsetof(::NRadEngine::SWwiseSoundBankHeader, bankid) == 4, "offsetof NRadEngine::SWwiseSoundBankHeader::bankid");
typedef ::NRadEngine::SWWiseSoundBankA<16> NRadEngine_SWWiseSoundBankA_16;
namespace NRadEngine {
template <> struct SWWiseSoundBankA<16> {
public:
    ::NRadEngine::CMemBlockA<16> rawbank;
    ::NRadEngine::SWwiseSoundBankHeader header;
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine_SWWiseSoundBankA_16) == 32, "sizeof NRadEngine_SWWiseSoundBankA_16");
static_assert(offsetof(::NRadEngine_SWWiseSoundBankA_16, rawbank) == 0, "offsetof NRadEngine_SWWiseSoundBankA_16::rawbank");
static_assert(offsetof(::NRadEngine_SWWiseSoundBankA_16, header) == 24, "offsetof NRadEngine_SWWiseSoundBankA_16::header");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serializers.h"
inline int NRadEngine::SWwiseSoundBankHeader::AttachToStream(::NRadEngine::CStream &stream) {
    RAD_RETURN_ON_ERROR(::NRadEngine::ReadFromStream(stream, flags, 0));
    RAD_RETURN_ON_ERROR(::NRadEngine::ReadFromStream(stream, bankid, 0));
    return 0;
}
inline int NRadEngine::SWWiseSoundBankA<16>::AttachToStream(::NRadEngine::CStream &stream) {
    RAD_RETURN_ON_ERROR(rawbank.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(header.AttachToStream(stream));
    return 0;
}

namespace NRadEngine {
inline void SWWiseSoundBankA<16>::Reset() { rawbank.Detach(); }
}

inline unsigned int NRadEngine::SWwiseSoundBankHeader::IsInitBank() const { return flags.True(1); }
