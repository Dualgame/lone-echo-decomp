#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cstringtable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SLanguageTableData {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> indexlookup;
    ::NRadEngine::CStringTable stringtable;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SLanguageTableData) == 184, "sizeof NRadEngine::SLanguageTableData");
static_assert(offsetof(::NRadEngine::SLanguageTableData, indexlookup) == 0, "offsetof NRadEngine::SLanguageTableData::indexlookup");
static_assert(offsetof(::NRadEngine::SLanguageTableData, stringtable) == 64, "offsetof NRadEngine::SLanguageTableData::stringtable");
