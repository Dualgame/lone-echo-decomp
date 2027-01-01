#pragma once
namespace NRadEngine {
void RadixSortIndices(unsigned int *__restrict inputdata, unsigned int *__restrict indices, unsigned int *__restrict sortedindices, unsigned __int64 count,
                      unsigned int initindices);
void RadixSortIndices(float *__restrict inputdata, unsigned int *__restrict indices, unsigned int *__restrict sortedindices, unsigned __int64 count,
                      unsigned int initindices);
}
