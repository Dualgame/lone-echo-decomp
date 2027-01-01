#include "engine/libs/gs/cgpermutationtable.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/crandom.h"
namespace NRadEngine {
void CGPermutationTable::Initialize(CAllocator &allocator)
{
    unsigned short gradtable[256 * 256];
    CRandom r(0);
    unsigned char permtable[512];
    unsigned char permtable2D[256 * 256];

    permtable[0] = 0;
    for (unsigned __int64 i = 1; i < 256; ++i) {
        const unsigned char j = (unsigned char)r.dice_((unsigned int)i);
        permtable[i] = permtable[j];
        permtable[j] = (unsigned char)i;
    }
    for (unsigned __int64 i = 256; i < 512; ++i)
        permtable[i] = permtable[i - 256];

    for (unsigned __int64 y = 0; y < 256; ++y) {
        for (unsigned __int64 x = 0; x < 256; ++x)
            permtable2D[y * 256 + x] = permtable[permtable[x] + y];
    }

    C2Vector vecs[16] = {
        C2Vector(-1.0f, 0.0f), C2Vector(-1.0f, 1.0f), C2Vector(0.0f, 1.0f), C2Vector(1.0f, 1.0f),
        C2Vector(1.0f, 0.0f), C2Vector(1.0f, -1.0f), C2Vector(0.0f, -1.0f), C2Vector(-1.0f, -1.0f),
        C2Vector(C2Vector(-1.0f, 0.0f) + C2Vector(-1.0f, 1.0f)), C2Vector(C2Vector(-1.0f, 1.0f) + C2Vector(0.0f, 1.0f)),
        C2Vector(C2Vector(0.0f, 1.0f) + C2Vector(1.0f, 1.0f)), C2Vector(C2Vector(1.0f, 1.0f) + C2Vector(1.0f, 0.0f)),
        C2Vector(C2Vector(1.0f, 0.0f) + C2Vector(1.0f, -1.0f)), C2Vector(C2Vector(1.0f, -1.0f) + C2Vector(0.0f, -1.0f)),
        C2Vector(C2Vector(0.0f, -1.0f) + C2Vector(-1.0f, -1.0f)), C2Vector(C2Vector(-1.0f, -1.0f) + C2Vector(-1.0f, 0.0f))
    };
    for (unsigned __int64 i = 0; i < 16; ++i)
        vecs[i] = vecs[i].Normalized();

    for (unsigned __int64 y = 0; y < 256; ++y) {
        for (unsigned __int64 x = 0; x < 256; ++x) {
            const unsigned char idx = permtable2D[y * 256 + x] % 16;
            const C2Vector v = vecs[idx];
            const unsigned short hi = (unsigned short)((v.x * 0.5f + 0.5f) * 255.0f) << 8;
            const unsigned short lo = (unsigned short)((v.x * 0.5f + 0.5f) * 255.0f);
            const unsigned short value = hi | lo;
            gradtable[y + 256 + x] = value;
        }
    }

    memsz = 0;
    CGSurfaceManager::CreateTexture2D(gradtabletex, 256, 256, memsz, (ETextureFormat)6, 1, 0, 0, 0, 1, 0, 0, (EMSAAMode)0, (EEQAASamples)5, 0, allocator, gradtable, "2D permutation table");
}
}
#include "engine/libs/gs/cgresourcetracker.h"

#include "engine/libs/gs/cgpermutationtable.h"
#include "engine/libs/gs/cgsurfacemanager.h"
namespace NRadEngine {
void CGPermutationTable::Shutdown()
{
    CGSurfaceManager::DestroyTexture(gradtabletex, 0, 1);
    gradtabletex = SGTextureData();
    memsz = 0;
}
}
