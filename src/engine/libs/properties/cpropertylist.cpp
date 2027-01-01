#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
extern const CSymbol64 kRederivedFromMeta = RAD_SYM("$rederived_from$");
extern const CSymbol64 kMetadataProperty = RAD_SYM("$metadata$");
static const CSymbol64 kDeletedProperty = RAD_SYM("$deleted$property$");
}

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine {
class CRemapTable {
public:
    ::NRadEngine::CTable<unsigned int> storage;
    unsigned __int64 startindex;
    CRemapTable(unsigned __int64);
    unsigned __int64 Used() const;
    unsigned int operator[](unsigned __int64) const;
    unsigned int & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CRemapTable) == 64, "sizeof NRadEngine::CRemapTable");
static_assert(offsetof(::NRadEngine::CRemapTable, storage) == 0, "offsetof NRadEngine::CRemapTable::storage");
static_assert(offsetof(::NRadEngine::CRemapTable, startindex) == 56, "offsetof NRadEngine::CRemapTable::startindex");
