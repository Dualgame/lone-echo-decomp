#include "engine/libs/gs/data/cgvertexformat.h"
namespace NRadEngine {
const char * const CGVertexFormat::kUsageSemantics[12] = {"POSITION", "COLOR", "NORMAL", "TANGENT", "TEXCOORD", "BLENDINDICES", "BLENDWEIGHT", "SO_POSITION", "SO_NORMAL", "SO_TANGENT", "INSTANCEDATA", "NEVERUSAGE"};
}
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
CGVertexFormat::CGVertexFormat() { Reset(); }
}

namespace NRadEngine {
unsigned __int64 CGVertexFormat::CountUsed() const { return used; }
}

namespace NRadEngine {
unsigned __int64 CGVertexFormat::CountStreams() const
{
    unsigned int streamsused[4] = { 0 };
    unsigned __int64 count = 0;
    for (unsigned __int64 i = 0; i < CountUsed(); ++i) {
        const unsigned __int64 streamidx = data[i].stream;
        if (!streamsused[streamidx]) {
            streamsused[streamidx] = 1;
            ++count;
        }
    }
    return count;
}
}

namespace NRadEngine {
unsigned __int64 CGVertexFormat::VertexSize(unsigned __int64 stream) const {
    unsigned __int64 size = 0;
    const unsigned __int64 count = CountUsed();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 elementstream = data[i].stream;
        if (elementstream == stream)
            size += BytesUsed((EType)data[i].type, data[i].count);
    }
    return size;
}
}

namespace NRadEngine {
unsigned __int64 MurmurHash64(const void *key, __int64 len, unsigned __int64 seed);
void CGVertexFormat::GetElement(unsigned __int64 index, SVertexElement &value) const
{
    value = data[index];
}
unsigned int CGVertexFormat::GetElement(EUsage usage, SVertexElement &value) const
{
    for (unsigned __int64 i = 0; i < CountUsed(); ++i) {
        if (data[i].usage == usage) {
            GetElement(i, value);
            return 1;
        }
    }
    return 0;
}
unsigned __int64 CGVertexFormat::FormatID() const
{
    return MurmurHash64(data, used * sizeof(SVertexElement), 0);
}
}

namespace NRadEngine {
ETextureFormat CGVertexFormat::GetBufferFormat(EType type, unsigned __int64 count) {
    if (type == eU8) {
        return (ETextureFormat)0xb;
    } else if (type == eU8n) {
        return (ETextureFormat)9;
    } else if (type == eU16) {
        if (count == 1)
            return (ETextureFormat)0x14;
        else if (count == 2)
            return (ETextureFormat)0x19;
        else if (count == 4)
            return (ETextureFormat)0x1e;
    } else if (type == eU16n) {
        if (count == 1)
            return (ETextureFormat)0x12;
        else if (count == 2)
            return (ETextureFormat)0x17;
        else if (count == 4)
            return (ETextureFormat)0x1c;
    } else if (type == eS16) {
        if (count == 1)
            return (ETextureFormat)0x15;
        else if (count == 2)
            return (ETextureFormat)0x1a;
        else if (count == 4)
            return (ETextureFormat)0x1f;
    } else if (type == eS16n) {
        if (count == 1)
            return (ETextureFormat)0x13;
        else if (count == 2)
            return (ETextureFormat)0x18;
        else if (count == 4)
            return (ETextureFormat)0x1d;
    } else if (type == eF16) {
        if (count == 1)
            return (ETextureFormat)0x16;
        else if (count == 2)
            return (ETextureFormat)0x1b;
        else if (count == 4)
            return (ETextureFormat)0x20;
    } else if (type == eCmp) {
        return (ETextureFormat)0x2d;
    } else if (type == eF32) {
        if (count == 1)
            return (ETextureFormat)0x23;
        else if (count == 2)
            return (ETextureFormat)0x26;
        else if (count == 3)
            return (ETextureFormat)0x29;
        else if (count == 4)
            return (ETextureFormat)0x2c;
    } else if (type == eSphN) {
        return (ETextureFormat)0x18;
    } else if (type == eSphT) {
        return (ETextureFormat)0x18;
    }
    return (ETextureFormat)9;
}
}

namespace NRadEngine {
void CGVertexFormat::Reset()
{
    for (unsigned __int64 i = 0; i < 36; ++i) {
        data[i].usage = eNeverUsage;
        data[i].offset = 0xff;
        data[i].type = 0xff;
        data[i].count = 0xff;
        data[i].slot = 0xff;
        data[i].size = 0xff;
        data[i].stream = 0xff;
        data[i].instancerate = 0xff;
    }
    used = 0;
}
}
namespace NRadEngine {
inline void CGVertexFormat::AppendElement(const SVertexElement &element)
{
    data[used] = element;
    ++used;
}
}
namespace NRadEngine {
void CGVertexFormat::AppendElement(EUsage usage, EType type, unsigned __int64 count, unsigned __int64 slot, unsigned __int64 stream, unsigned int instancerate)
{
    unsigned __int64 offset = 0;
    for (unsigned __int64 i = 0; i < used; ++i) {
        if (data[i].stream == stream)
            offset += data[i].size;
    }
    if (usage == eInstanceData)
        instancerate = CMath::Max((int)instancerate, 1);
    SVertexElement element;
    element.usage = (unsigned char)usage;
    element.offset = (unsigned char)offset;
    element.type = (unsigned char)type;
    element.count = (unsigned char)count;
    element.slot = (unsigned char)slot;
    element.size = (unsigned char)BytesUsed(type, count);
    element.stream = (unsigned char)stream;
    element.instancerate = (unsigned char)instancerate;
    AppendElement(element);
}
}

namespace NRadEngine {
const char *const CGVertexFormat::kUsageNames[12] = {"Position", "Color", "Normal", "Tangent", "TexCoord", "Skin Indices", "Skin Weights", "Stream Out Position", "Stream Out Normal",
    "Stream Out Tangent", "Instance Data", "NeverUsage"};
}

namespace NRadEngine {
void PackRealCMP(const float *src, unsigned int *dst, unsigned __int64 srcstride, unsigned __int64 dststride, unsigned __int64 count)
{
    srcstride -= sizeof(float) * 3;
    dststride -= sizeof(unsigned int);
    for (unsigned __int64 i = 0; i < count; ++i) {
        *dst = 0;
        *dst |= (int)(*src * 1023.0f) & 0x7ff;
        ++src;
        *dst |= ((int)(*src * 1023.0f) & 0x7ff) << 11;
        ++src;
        *dst |= ((int)(*src * 511.0f) & 0x3ff) << 22;
        ++src;
        ++dst;
        src = (const float *)((const char *)src + srcstride);
        dst = (unsigned int *)((char *)dst + dststride);
    }
}

void UnpackRealCMP(const unsigned int *src, float *dst, unsigned __int64 srcstride, unsigned __int64 dststride, unsigned __int64 count)
{
    srcstride -= sizeof(unsigned int);
    dststride -= sizeof(float) * 3;
    for (unsigned __int64 i = 0; i < count; ++i) {
        int x = *src & 0x7ff;
        x |= ((x & 0x400) >> 10) * 0xfffff800;
        *dst = x / 1023.0f;
        ++dst;
        int y = (*src >> 11) & 0x7ff;
        y |= ((y & 0x400) >> 10) * 0xfffff800;
        *dst = y / 1023.0f;
        ++dst;
        int z = (*src >> 22) & 0x3ff;
        z |= ((z & 0x200) >> 9) * 0xfffffc00;
        *dst = z / 511.0f;
        ++dst;
        ++src;
        src = (const unsigned int *)((const char *)src + srcstride);
        dst = (float *)((char *)dst + dststride);
    }
}
}
namespace NRadEngine {
float StandIn_cgvertexformat(float x) { return x * 3.05185094e-05f; }
}
