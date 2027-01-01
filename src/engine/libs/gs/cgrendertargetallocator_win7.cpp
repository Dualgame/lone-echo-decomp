#include "engine/libs/gs/cgrendertargetallocator.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
void CGRenderTargetAllocator::CreatePool(SPool &pool, CAllocator &alloc, unsigned __int64 size) { pool = SPool(); }
}

namespace NRadEngine {
void CGRenderTargetAllocator::DestroyPool(SPool &pool, CAllocator &alloc) { pool = SPool(); }
}
