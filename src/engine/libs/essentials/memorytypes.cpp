#include "types.h"
#include "essentials/memorytypes.h"

namespace NRadEngine {

SSharedAllocatorInterface::SSharedAllocatorInterface()
    : alloc(nullptr), realloc(nullptr)
    , calloc(nullptr), recalloc(nullptr)
    , allocaligned(nullptr), free(nullptr)
    , freealigned(nullptr), create(nullptr)
    , destroy(nullptr), writeallocations(nullptr)
    , memused(nullptr), stats(nullptr)
{
}

void SSharedAllocatorInterface::Validate()
{
}

}
