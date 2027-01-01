#include "gs/cguirenderpool.h"
#include "containers/radixsort.h"
#include "essentials/utils.h"

namespace NRadEngine {
void CGUIRenderPool::AddRenderData(const SGUIDrawData &drawdata, const realuint32 &key)
{
    const unsigned int idx = (unsigned int)CSysThread::AtomicIncrementVariable64(&used);
    if (idx < primkeys.Allocated()) {
        primkeys[idx] = key;
        pooldata[idx] = drawdata;
        indices1[idx] = idx;
        indices2[idx] = idx;
    }
}
void CGUIRenderPool::EndRendering()
{
    const unsigned int count = (unsigned int)used;
    primkeys.SetUsed(count);
    pooldata.SetUsed(count);
    indices1.SetUsed(count);
    indices2.SetUsed(count);
}
}

namespace NRadEngine {
extern const unsigned __int64 kUIMaxPrimitivesPerPool;

void CGUIRenderPool::Reset()
{
    used = 0;

    primkeys.RemoveAll();
    pooldata.RemoveAll();
    indices1.RemoveAll();
    indices2.RemoveAll();

    primkeys.Reserve(kUIMaxPrimitivesPerPool);
    pooldata.Reserve(kUIMaxPrimitivesPerPool);
    indices1.Reserve(kUIMaxPrimitivesPerPool);
    indices2.Reserve(kUIMaxPrimitivesPerPool);

    primkeys.SetUsed(kUIMaxPrimitivesPerPool, 0);
    pooldata.SetUsed(kUIMaxPrimitivesPerPool, 0);
    indices1.SetUsed(kUIMaxPrimitivesPerPool, 0);
    indices2.SetUsed(kUIMaxPrimitivesPerPool, 0);
}
}

namespace NRadEngine {
void CGUIRenderPool::SortDescendingReal()
{
    const unsigned __int64 primcount = primkeys.Used();
    if (primcount >= 2) {
        CTable<unsigned int> &sorted = (&indices1 == renderorder) ? indices2 : indices1;
        CTable<unsigned int> &unsorted = *renderorder;
        float *data = (float *)primkeys.Get();
        for (unsigned __int64 i = 0; i < primcount; ++i) {
            realuint32 copydata;
            copydata.f = data[i];
            const unsigned int mask = (unsigned int)-(int)(copydata.u >> 31) | 0x80000000;
            copydata.u ^= mask;
            data[i] = copydata.f;
        }
        RadixSortIndices(data, unsorted.Get(), sorted.Get(), primcount, 0);
        renderorder = &sorted;
    }
}
}
