#pragma once
#include "containers/radixsort_priv.h"

namespace NRadEngine {

static const unsigned __int64 kHistSize = 2048;

template <typename T, typename I, bool INITINDICES>
static unsigned int CreateHistogram32(void *h, const void *d, I *indices, unsigned __int64 count)
{
    unsigned int *h0 = (unsigned int *)h;
    unsigned int *h1 = h0 + kHistSize;
    unsigned int *h2 = h1 + kHistSize;
    const unsigned int *data = (const unsigned int *)d;
    CMemory::Fill(h, 0, kHistSize * 3 * sizeof(unsigned int));
    for (unsigned __int64 i = 0; i < count; ++i) {
        Prefetch(data + i + 64);
        const unsigned int val = ModifyBitsForSign<T>(data[i]);
        const unsigned int index0 = Radix0(val);
        const unsigned int index1 = Radix1(val);
        const unsigned int index2 = Radix2(val);
        h0[index0]++;
        h1[index1]++;
        h2[index2]++;
    }
    if (INITINDICES) {
        for (unsigned __int64 i = 0; i < count; ++i) {
            Prefetch(data + i + 128);
            indices[i] = (I)i;
        }
    }
    return 0;
}

static void CreateOffsets32(void *h)
{
    unsigned int *h0 = (unsigned int *)h;
    unsigned int *h1 = h0 + kHistSize;
    unsigned int *h2 = h1 + kHistSize;
    unsigned int sum0 = 0;
    unsigned int sum1 = 0;
    unsigned int sum2 = 0;
    for (unsigned __int64 i = 0; i < kHistSize; ++i) {
        Prefetch(h0 + i + 128);
        const unsigned int temp0 = h0[i] + sum0;
        h0[i] = sum0 - 1;
        sum0 = temp0;
    }
    for (unsigned __int64 i = 0; i < kHistSize; ++i) {
        Prefetch(h1 + i + 128);
        const unsigned int temp1 = h1[i] + sum1;
        h1[i] = sum1 - 1;
        sum1 = temp1;
    }
    for (unsigned __int64 i = 0; i < kHistSize; ++i) {
        Prefetch(h2 + i + 128);
        const unsigned int temp2 = h2[i] + sum2;
        h2[i] = sum2 - 1;
        sum2 = temp2;
    }
}

template <typename T>
static void PrivSort32(void *inputdata_, void *sorteddata_, unsigned __int64 count)
{
    if (count == 0)
        return;
    unsigned int *input = (unsigned int *)inputdata_;
    unsigned int *sorted = (unsigned int *)sorteddata_;
    if (count == 1) {
        sorted[0] = input[0];
        return;
    }
    unsigned int histogram[kHistSize * 3];
    unsigned int *h0 = histogram;
    unsigned int *h1 = h0 + kHistSize;
    unsigned int *h2 = h1 + kHistSize;
    CreateHistogram32<T, unsigned int, false>(histogram, inputdata_, (unsigned int *)0, count);
    CreateOffsets32(histogram);
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int val = ModifyBitsForSign<T>(input[i]);
        const unsigned int radix = Radix0(val);
        Prefetch(input + i + 128);
        sorted[++h0[radix]] = val;
    }
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int val = sorted[i];
        const unsigned int radix = Radix1(val);
        Prefetch(sorted + i + 128);
        input[++h1[radix]] = val;
    }
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int curr = input[i];
        const unsigned int radix = Radix2(curr);
        Prefetch(input + i + 128);
        sorted[++h2[radix]] = RestoreBits<T>(curr);
    }
}

template <typename T, typename I>
static void PrivSort32(const void *inputdata_, I *indices, I *sortedindices, unsigned __int64 count,
                       unsigned int initindices)
{
    if (count == 0)
        return;
    if (count == 1) {
        sortedindices[0] = 0;
        return;
    }
    const unsigned int *data = (const unsigned int *)inputdata_;
    unsigned int histogram[kHistSize * 3];
    unsigned int *h0 = histogram;
    unsigned int *h1 = h0 + kHistSize;
    unsigned int *h2 = h1 + kHistSize;
    if (initindices) {
        if (CreateHistogram32<T, I, true>(histogram, inputdata_, indices, count))
            return;
    } else {
        if (CreateHistogram32<T, I, false>(histogram, inputdata_, indices, count))
            return;
    }
    CreateOffsets32(histogram);
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int curridx = indices[i];
        const unsigned int radix = Radix0(ModifyBitsForSign<T>(data[curridx]));
        Prefetch(indices + i + 128);
        sortedindices[++h0[radix]] = curridx;
    }
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int curridx = sortedindices[i];
        const unsigned int radix = Radix1(ModifyBitsForSign<T>(data[curridx]));
        Prefetch(sortedindices + i + 128);
        indices[++h1[radix]] = curridx;
    }
    for (unsigned int i = 0; i < count; ++i) {
        const unsigned int curridx = indices[i];
        const unsigned int radix = Radix2(ModifyBitsForSign<T>(data[curridx]));
        Prefetch(indices + i + 128);
        sortedindices[++h2[radix]] = curridx;
    }
}

}
