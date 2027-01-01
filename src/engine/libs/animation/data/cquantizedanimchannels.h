#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { template <__int64 N0> struct SQuantizedChannel; }
namespace NRadEngine { struct SQuantizedBlockList; }
namespace NRadEngine { struct SAnimSampleContext; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
struct SQuantizedBlockList {
public:
    unsigned int blocksize;
    unsigned int firstblock;
    unsigned int blockmem;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SQuantizedBlockList) == 12, "sizeof NRadEngine::SQuantizedBlockList");
static_assert(offsetof(::NRadEngine::SQuantizedBlockList, blocksize) == 0, "offsetof NRadEngine::SQuantizedBlockList::blocksize");
static_assert(offsetof(::NRadEngine::SQuantizedBlockList, firstblock) == 4, "offsetof NRadEngine::SQuantizedBlockList::firstblock");
static_assert(offsetof(::NRadEngine::SQuantizedBlockList, blockmem) == 8, "offsetof NRadEngine::SQuantizedBlockList::blockmem");
typedef ::NRadEngine::SQuantizedChannel<1> NRadEngine_SQuantizedChannel_1;
namespace NRadEngine {
template <> struct SQuantizedChannel<1> {
public:
    unsigned int flags;
    unsigned int offset;
    unsigned int blockstart;
    float base[1];
    float delta[1];
    template <class T0> int Inspect(T0 &);
    float Unpack(const unsigned char * &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, unsigned __int64 &) const;
    SQuantizedChannel();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SQuantizedChannel_1) == 20, "sizeof NRadEngine_SQuantizedChannel_1");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_1, flags) == 0, "offsetof NRadEngine_SQuantizedChannel_1::flags");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_1, offset) == 4, "offsetof NRadEngine_SQuantizedChannel_1::offset");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_1, blockstart) == 8, "offsetof NRadEngine_SQuantizedChannel_1::blockstart");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_1, base) == 12, "offsetof NRadEngine_SQuantizedChannel_1::base");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_1, delta) == 16, "offsetof NRadEngine_SQuantizedChannel_1::delta");
namespace NRadEngine {
class SQuantizedRealChannel : public ::NRadEngine::SQuantizedChannel<1> {
public:
    void Evaluate(const char *, const ::NRadEngine::SAnimSampleContext &, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, float &) const;
};
}
static_assert(sizeof(::NRadEngine::SQuantizedRealChannel) == 20, "sizeof NRadEngine::SQuantizedRealChannel");
typedef ::NRadEngine::SQuantizedChannel<7> NRadEngine_SQuantizedChannel_7;
namespace NRadEngine {
template <> struct SQuantizedChannel<7> {
public:
    unsigned int flags;
    unsigned int offset;
    unsigned int blockstart;
    float base[7];
    float delta[7];
    template <class T0> int Inspect(T0 &);
    float Unpack(const unsigned char * &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, unsigned __int64 &) const;
    SQuantizedChannel();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SQuantizedChannel_7) == 68, "sizeof NRadEngine_SQuantizedChannel_7");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_7, flags) == 0, "offsetof NRadEngine_SQuantizedChannel_7::flags");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_7, offset) == 4, "offsetof NRadEngine_SQuantizedChannel_7::offset");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_7, blockstart) == 8, "offsetof NRadEngine_SQuantizedChannel_7::blockstart");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_7, base) == 12, "offsetof NRadEngine_SQuantizedChannel_7::base");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_7, delta) == 40, "offsetof NRadEngine_SQuantizedChannel_7::delta");
namespace NRadEngine {
class SQuantizedTransfQChannel : public ::NRadEngine::SQuantizedChannel<7> {
public:
    void Evaluate(const char *, const ::NRadEngine::SAnimSampleContext &, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, ::NRadEngine::CTransfQ &) const;
};
}
static_assert(sizeof(::NRadEngine::SQuantizedTransfQChannel) == 68, "sizeof NRadEngine::SQuantizedTransfQChannel");
typedef ::NRadEngine::SQuantizedChannel<9> NRadEngine_SQuantizedChannel_9;
namespace NRadEngine {
template <> struct SQuantizedChannel<9> {
public:
    unsigned int flags;
    unsigned int offset;
    unsigned int blockstart;
    float base[9];
    float delta[9];
    template <class T0> int Inspect(T0 &);
    float Unpack(const unsigned char * &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, unsigned __int64 &) const;
    SQuantizedChannel();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SQuantizedChannel_9) == 84, "sizeof NRadEngine_SQuantizedChannel_9");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_9, flags) == 0, "offsetof NRadEngine_SQuantizedChannel_9::flags");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_9, offset) == 4, "offsetof NRadEngine_SQuantizedChannel_9::offset");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_9, blockstart) == 8, "offsetof NRadEngine_SQuantizedChannel_9::blockstart");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_9, base) == 12, "offsetof NRadEngine_SQuantizedChannel_9::base");
static_assert(offsetof(::NRadEngine_SQuantizedChannel_9, delta) == 48, "offsetof NRadEngine_SQuantizedChannel_9::delta");
namespace NRadEngine {
class SQuantizedTransfQSChannel : public ::NRadEngine::SQuantizedChannel<9> {
public:
    void Evaluate(const char *, const ::NRadEngine::SAnimSampleContext &, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> &, const ::NRadEngine::CTable<unsigned int> &, ::NRadEngine::CTransfQS &) const;
};
}
static_assert(sizeof(::NRadEngine::SQuantizedTransfQSChannel) == 84, "sizeof NRadEngine::SQuantizedTransfQSChannel");

#include "engine/libs/numerics/cquaternion.h"
namespace NRadEngine {
inline void ExpandQuaternion(CQuaternion &q)
{
    const float magsq = q.x * q.x + q.y * q.y + q.z * q.z;
    if (magsq <= 1.0f)
        q.w = CMath::Sqrt(1.0f - magsq);
    else {
        q.w = 0.0f;
        q.Normalize();
    }
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SQuantizedBlockList::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(blocksize);
    RAD_INSPECT(firstblock);
    RAD_INSPECT(blockmem);
    return 0;
}
}

namespace NRadEngine {
template <class I> int SQuantizedChannel<1>::Inspect(I &inspector) {
    RAD_INSPECT(flags);
    RAD_INSPECT(offset);
    RAD_INSPECT(blockstart);
    RAD_INSPECT(base);
    RAD_INSPECT(delta);
    return 0;
}
template <class I> int SQuantizedChannel<7>::Inspect(I &inspector) {
    RAD_INSPECT(flags);
    RAD_INSPECT(offset);
    RAD_INSPECT(blockstart);
    RAD_INSPECT(base);
    RAD_INSPECT(delta);
    return 0;
}
template <class I> int SQuantizedChannel<9>::Inspect(I &inspector) {
    RAD_INSPECT(flags);
    RAD_INSPECT(offset);
    RAD_INSPECT(blockstart);
    RAD_INSPECT(base);
    RAD_INSPECT(delta);
    return 0;
}
}

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
inline float SQuantizedChannel<1>::Unpack(const unsigned char *&data, unsigned __int64 channel, unsigned __int64 frame, unsigned __int64 bit, unsigned __int64 framecount,
                                          const CTable<SQuantizedBlockList> &blocklists, const CTable<unsigned int> &blocks, unsigned __int64 &blockidx) const {
    if (!(flags & (0x201 << bit))) {
        const float scale = 1.0f / 255.0f;
        const float out = delta[channel] * (data[frame] * scale) + base[channel];
        data += framecount;
        return out;
    } else if (flags & (0x200 << bit)) {
        const SQuantizedBlockList &blocklist = blocklists[blockstart + blockidx];
        blockidx++;
        const unsigned int &block = blocks[blocklist.firstblock + frame / blocklist.blocksize];
        unsigned char val = 0;
        if (block & 0x80000000)
            val = (unsigned char)(block & 0xff);
        else
            val = data[block + frame % blocklist.blocksize];
        data += blocklist.blockmem;
        const float scale = 1.0f / 255.0f;
        return delta[channel] * (val * scale) + base[channel];
    } else {
        return base[channel];
    }
}
inline float SQuantizedChannel<7>::Unpack(const unsigned char *&data, unsigned __int64 channel, unsigned __int64 frame, unsigned __int64 bit, unsigned __int64 framecount,
                                          const CTable<SQuantizedBlockList> &blocklists, const CTable<unsigned int> &blocks, unsigned __int64 &blockidx) const {
    if (!(flags & (0x201 << bit))) {
        const float scale = 1.0f / 255.0f;
        const float out = delta[channel] * (data[frame] * scale) + base[channel];
        data += framecount;
        return out;
    } else if (flags & (0x200 << bit)) {
        const SQuantizedBlockList &blocklist = blocklists[blockstart + blockidx];
        blockidx++;
        const unsigned __int64 blockindex = blocklist.firstblock + frame / blocklist.blocksize;
        const unsigned int &block = blocks[blockindex];
        unsigned char val = 0;
        if (block & 0x80000000)
            val = (unsigned char)(block & 0xff);
        else {
            const unsigned __int64 blockframe = frame % blocklist.blocksize;
            val = data[block + blockframe];
        }
        data += blocklist.blockmem;
        const float scale = 1.0f / 255.0f;
        return delta[channel] * (val * scale) + base[channel];
    } else {
        return base[channel];
    }
}
}

namespace NRadEngine {
inline void SQuantizedRealChannel::Evaluate(const char *mem, const SAnimSampleContext &context, unsigned __int64 framecount, const CTable<SQuantizedBlockList> &blocklists,
                                            const CTable<unsigned int> &blocks, float &out) const {
    const unsigned char *data0 = (const unsigned char *)(mem + offset);
    unsigned __int64 block0 = 0;
    const float value0 = Unpack(data0, 0, context.frame, 0, framecount, blocklists, blocks, block0);
    const unsigned char *data1 = (const unsigned char *)(mem + offset);
    unsigned __int64 block1 = 0;
    const float value1 = Unpack(data1, 0, context.frame, 0, framecount, blocklists, blocks, block1);
    out = CMath::Lerp(context.frameblend, value0, value1);
}
}

namespace NRadEngine {
inline void SQuantizedTransfQChannel::Evaluate(const char *mem, const SAnimSampleContext &context, unsigned __int64 framecount, const CTable<SQuantizedBlockList> &blocklists,
                                                const CTable<unsigned int> &blocks, CTransfQ &out) const {
    CTransfQ transf0(0.0f, CQuaternion(), 1.0f);
    CTransfQ transf1(0.0f, CQuaternion(), 1.0f);
    const unsigned char *data0 = (const unsigned char *)(mem + offset);
    const unsigned int frame0 = context.frame;
    unsigned __int64 block0 = 0;
    transf0.R().x = Unpack(data0, 0, frame0, 0, framecount, blocklists, blocks, block0);
    transf0.R().y = Unpack(data0, 1, frame0, 1, framecount, blocklists, blocks, block0);
    transf0.R().z = Unpack(data0, 2, frame0, 2, framecount, blocklists, blocks, block0);
    transf0.T().x = Unpack(data0, 3, frame0, 3, framecount, blocklists, blocks, block0);
    transf0.T().y = Unpack(data0, 4, frame0, 4, framecount, blocklists, blocks, block0);
    transf0.T().z = Unpack(data0, 5, frame0, 5, framecount, blocklists, blocks, block0);
    transf0.S() = Unpack(data0, 6, frame0, 6, framecount, blocklists, blocks, block0);
    const unsigned char *data1 = (const unsigned char *)(mem + offset);
    const unsigned int frame1 = context.nextframe;
    unsigned __int64 block1 = 0;
    transf1.R().x = Unpack(data1, 0, frame1, 0, framecount, blocklists, blocks, block1);
    transf1.R().y = Unpack(data1, 1, frame1, 1, framecount, blocklists, blocks, block1);
    transf1.R().z = Unpack(data1, 2, frame1, 2, framecount, blocklists, blocks, block1);
    transf1.T().x = Unpack(data1, 3, frame1, 3, framecount, blocklists, blocks, block1);
    transf1.T().y = Unpack(data1, 4, frame1, 4, framecount, blocklists, blocks, block1);
    transf1.T().z = Unpack(data1, 5, frame1, 5, framecount, blocklists, blocks, block1);
    transf1.S() = Unpack(data1, 6, frame1, 6, framecount, blocklists, blocks, block1);
    ExpandQuaternion(transf0.R());
    ExpandQuaternion(transf1.R());
    out.T() = C3Vector::Lerp(context.frameblend, transf0.T(), transf1.T());
    out.R() = CQuaternion::Slerp(context.frameblend, transf0.R(), transf1.R());
    out.S() = CMath::Lerp(context.frameblend, transf0.S(), transf1.S());
}
}

namespace NRadEngine {
inline float SQuantizedChannel<9>::Unpack(const unsigned char *&data, unsigned __int64 channel, unsigned __int64 frame, unsigned __int64 bit, unsigned __int64 framecount,
                                          const CTable<SQuantizedBlockList> &blocklists, const CTable<unsigned int> &blocks, unsigned __int64 &blockidx) const {
    if (!(flags & (0x201 << bit))) {
        const float scale = 1.0f / 255.0f;
        const float out = delta[channel] * (data[frame] * scale) + base[channel];
        data += framecount;
        return out;
    } else if (flags & (0x200 << bit)) {
        const SQuantizedBlockList &blocklist = blocklists[blockstart + blockidx];
        blockidx++;
        const unsigned __int64 blockindex = blocklist.firstblock + frame / blocklist.blocksize;
        const unsigned int &block = blocks[blockindex];
        unsigned char val = 0;
        if (block & 0x80000000)
            val = (unsigned char)(block & 0xff);
        else
        {
            const unsigned __int64 blockframe = frame % blocklist.blocksize;
            val = data[block + blockframe];
        }
        data += blocklist.blockmem;
        const float scale = 1.0f / 255.0f;
        return delta[channel] * (val * scale) + base[channel];
    } else {
        return base[channel];
    }
}
}

namespace NRadEngine {
inline void SQuantizedTransfQSChannel::Evaluate(const char *mem, const SAnimSampleContext &context, unsigned __int64 framecount, const CTable<SQuantizedBlockList> &blocklists,
                                                const CTable<unsigned int> &blocks, CTransfQS &out) const {
    CTransfQS transf0(false);
    CTransfQS transf1(false);
    const unsigned char *data0 = (const unsigned char *)(mem + offset);
    const unsigned int frame0 = context.frame;
    unsigned __int64 block0 = 0;
    transf0.R().x = Unpack(data0, 0, frame0, 0, framecount, blocklists, blocks, block0);
    transf0.R().y = Unpack(data0, 1, frame0, 1, framecount, blocklists, blocks, block0);
    transf0.R().z = Unpack(data0, 2, frame0, 2, framecount, blocklists, blocks, block0);
    transf0.T().x = Unpack(data0, 3, frame0, 3, framecount, blocklists, blocks, block0);
    transf0.T().y = Unpack(data0, 4, frame0, 4, framecount, blocklists, blocks, block0);
    transf0.T().z = Unpack(data0, 5, frame0, 5, framecount, blocklists, blocks, block0);
    transf0.S().x = Unpack(data0, 6, frame0, 6, framecount, blocklists, blocks, block0);
    if (flags & 0x40000) {
        transf0.S().y = transf0.S().x;
        transf0.S().z = transf0.S().x;
    } else {
        transf0.S().y = Unpack(data0, 7, frame0, 7, framecount, blocklists, blocks, block0);
        transf0.S().z = Unpack(data0, 8, frame0, 8, framecount, blocklists, blocks, block0);
    }
    const unsigned char *data1 = (const unsigned char *)(mem + offset);
    const unsigned int frame1 = context.nextframe;
    unsigned __int64 block1 = 0;
    transf1.R().x = Unpack(data1, 0, frame1, 0, framecount, blocklists, blocks, block1);
    transf1.R().y = Unpack(data1, 1, frame1, 1, framecount, blocklists, blocks, block1);
    transf1.R().z = Unpack(data1, 2, frame1, 2, framecount, blocklists, blocks, block1);
    transf1.T().x = Unpack(data1, 3, frame1, 3, framecount, blocklists, blocks, block1);
    transf1.T().y = Unpack(data1, 4, frame1, 4, framecount, blocklists, blocks, block1);
    transf1.T().z = Unpack(data1, 5, frame1, 5, framecount, blocklists, blocks, block1);
    transf1.S().x = Unpack(data1, 6, frame1, 6, framecount, blocklists, blocks, block1);
    if (flags & 0x40000) {
        transf1.S().y = transf1.S().x;
        transf1.S().z = transf1.S().x;
    } else {
        transf1.S().y = Unpack(data1, 7, frame1, 7, framecount, blocklists, blocks, block1);
        transf1.S().z = Unpack(data1, 8, frame1, 8, framecount, blocklists, blocks, block1);
    }
    ExpandQuaternion(transf0.R());
    ExpandQuaternion(transf1.R());
    out.T() = C3Vector::Lerp(context.frameblend, transf0.T(), transf1.T());
    out.R() = CQuaternion::Slerp(context.frameblend, transf0.R(), transf1.R());
    out.S() = C3Vector::Lerp(context.frameblend, transf0.S(), transf1.S());
}
}
