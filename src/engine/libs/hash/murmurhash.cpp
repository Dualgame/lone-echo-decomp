#include "hash/murmurhash.h"

namespace NRadEngine {
unsigned __int64 MurmurHash64(const void* key, __int64 len, unsigned __int64 seed)
{
    const unsigned __int64 m = 0xc6a4a7935bd1e995ui64;
    const int r = 47;

    unsigned __int64 h = seed ^ (len * m);

    const unsigned __int64* data = (const unsigned __int64*)key;
    const unsigned __int64* end = data + (len / 8);

    while (data != end)
    {
        unsigned __int64 k = *data++;

        k *= m;
        k ^= k >> r;
        k *= m;

        h ^= k;
        h *= m;
    }

    const unsigned char* data2 = (const unsigned char*)data;

    switch (len & 7)
    {
    case 7: h ^= (unsigned __int64)data2[6] << 48;
    case 6: h ^= (unsigned __int64)data2[5] << 40;
    case 5: h ^= (unsigned __int64)data2[4] << 32;
    case 4: h ^= (unsigned __int64)data2[3] << 24;
    case 3: h ^= (unsigned __int64)data2[2] << 16;
    case 2: h ^= (unsigned __int64)data2[1] << 8;
    case 1: h ^= (unsigned __int64)data2[0];
            h *= m;
    };

    h ^= h >> r;
    h *= m;
    h ^= h >> r;

    return h;
}
}
