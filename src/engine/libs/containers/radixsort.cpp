#include "engine/libs/essentials/utils.h"
#include "essentials/cmemory.h"
#include "engine/libs/essentials/csymbol.h"
#include "containers/radixsort32_priv.h"

namespace NRadEngine {

void RadixSortData(unsigned int *__restrict inputdata, unsigned int *__restrict sorteddata, unsigned __int64 count)
{
    PrivSort32<unsigned int>(inputdata, sorteddata, count);
}

void RadixSortData(int *__restrict inputdata, int *__restrict sorteddata, unsigned __int64 count)
{
    PrivSort32<int>(inputdata, sorteddata, count);
}

void RadixSortData(float *__restrict inputdata, float *__restrict sorteddata, unsigned __int64 count)
{
    PrivSort32<float>(inputdata, sorteddata, count);
}

void RadixSortIndices(unsigned int *__restrict inputdata, unsigned int *__restrict indices, unsigned int *__restrict sortedindices, unsigned __int64 count,
                      unsigned int initindices)
{
    PrivSort32<unsigned int, unsigned int>(inputdata, indices, sortedindices, count, initindices);
}

void RadixSortIndices(int *__restrict inputdata, unsigned int *__restrict indices, unsigned int *__restrict sortedindices,
                      unsigned __int64 count, unsigned int initindices)
{
    PrivSort32<int, unsigned int>(inputdata, indices, sortedindices, count, initindices);
}

void RadixSortIndices(float *__restrict inputdata, unsigned int *__restrict indices, unsigned int *__restrict sortedindices, unsigned __int64 count,
                      unsigned int initindices)
{
    PrivSort32<float, unsigned int>(inputdata, indices, sortedindices, count, initindices);
}

}
