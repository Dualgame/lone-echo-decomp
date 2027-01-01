#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGPermutationTable {
public:
    ::NRadEngine::SGTextureData gradtabletex;
    unsigned __int64 memsz;
    CGPermutationTable();
    void Initialize(::NRadEngine::CAllocator &);
    void Shutdown();
    const ::NRadEngine::SGTexture & GetTexture() const;
};
}
static_assert(sizeof(::NRadEngine::CGPermutationTable) == 16, "sizeof NRadEngine::CGPermutationTable");
static_assert(offsetof(::NRadEngine::CGPermutationTable, gradtabletex) == 0, "offsetof NRadEngine::CGPermutationTable::gradtabletex");
static_assert(offsetof(::NRadEngine::CGPermutationTable, memsz) == 8, "offsetof NRadEngine::CGPermutationTable::memsz");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGPermutationTable::CGPermutationTable() : memsz(0) {}

inline const ::NRadEngine::SGTexture & NRadEngine::CGPermutationTable::GetTexture() const { return gradtabletex.Texture(); }
