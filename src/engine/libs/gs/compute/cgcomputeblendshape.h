#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CGCachedBuffer; }
namespace NRadEngine { struct SBlendShapeWeightIndex; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { struct SComputeBlendShapeEntry; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine {
struct SBlendShapeWeightIndex {
public:
    float weight;
    unsigned int index;
    SBlendShapeWeightIndex(float, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SBlendShapeWeightIndex) == 8, "sizeof NRadEngine::SBlendShapeWeightIndex");
static_assert(offsetof(::NRadEngine::SBlendShapeWeightIndex, weight) == 0, "offsetof NRadEngine::SBlendShapeWeightIndex::weight");
static_assert(offsetof(::NRadEngine::SBlendShapeWeightIndex, index) == 4, "offsetof NRadEngine::SBlendShapeWeightIndex::index");
namespace NRadEngine {
struct SGBlendShapeConstants {
public:
    unsigned int numverts;
    unsigned int activetargets;
    unsigned int totaltargets;
    unsigned int flags;
    SGBlendShapeConstants();
};
}
static_assert(sizeof(::NRadEngine::SGBlendShapeConstants) == 16, "sizeof NRadEngine::SGBlendShapeConstants");
static_assert(offsetof(::NRadEngine::SGBlendShapeConstants, numverts) == 0, "offsetof NRadEngine::SGBlendShapeConstants::numverts");
static_assert(offsetof(::NRadEngine::SGBlendShapeConstants, activetargets) == 4, "offsetof NRadEngine::SGBlendShapeConstants::activetargets");
static_assert(offsetof(::NRadEngine::SGBlendShapeConstants, totaltargets) == 8, "offsetof NRadEngine::SGBlendShapeConstants::totaltargets");
static_assert(offsetof(::NRadEngine::SGBlendShapeConstants, flags) == 12, "offsetof NRadEngine::SGBlendShapeConstants::flags");
typedef ::NRadEngine::CGCachedBuffer<::NRadEngine::SBlendShapeWeightIndex> NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex;
namespace NRadEngine {
template <> class CGCachedBuffer<::NRadEngine::SBlendShapeWeightIndex> {
public:
    ::NRadEngine::CGBuffer buffer;
    ::NRadEngine::CSimpleTable<::NRadEngine::SBlendShapeWeightIndex> elements;
    unsigned int dirty;
    ::NRadEngine::SPad<4> _pad;
    CGCachedBuffer();
    void Initialize(unsigned __int64, const ::NRadEngine::SBlendShapeWeightIndex &, ::NRadEngine::CAllocator &);
    void Shutdown();
    unsigned int SubmitBuffer();
    const ::NRadEngine::SGBufferInput & Buffer();
    unsigned __int64 Count() const;
    const ::NRadEngine::SBlendShapeWeightIndex & Get(unsigned __int64) const;
    void Set(unsigned __int64, const ::NRadEngine::SBlendShapeWeightIndex &);
    void Set(unsigned __int64, const ::NRadEngine::SBlendShapeWeightIndex *);
    void SetAll(const ::NRadEngine::SBlendShapeWeightIndex &);
};
}
static_assert(sizeof(::NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex) == 88, "sizeof NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex");
static_assert(offsetof(::NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex, buffer) == 0, "offsetof NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex::buffer");
static_assert(offsetof(::NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex, elements) == 48, "offsetof NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex::elements");
static_assert(offsetof(::NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex, dirty) == 80, "offsetof NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex::dirty");
static_assert(offsetof(::NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex, _pad) == 84, "offsetof NRadEngine_CGCachedBuffer_NRadEngine_SBlendShapeWeightIndex::_pad");
namespace NRadEngine {
struct SComputeBlendShapeEntry {
public:
    unsigned int visible;
    unsigned int tgcount;
    ::NRadEngine::SGBlendShapeConstants constants;
    const ::NRadEngine::CGBuffer * blendshapebuffer;
    const ::NRadEngine::CGBuffer * blendshapeindexbuffer;
    ::NRadEngine::CGCachedBuffer<::NRadEngine::SBlendShapeWeightIndex> weightindexbuffer;
    ::NRadEngine::CGBuffer constantbuffer;
    ::NRadEngine::CGBuffer outputbuffer;
    SComputeBlendShapeEntry() : visible(0), tgcount(0), blendshapebuffer(nullptr), blendshapeindexbuffer(nullptr) {}
    void Initialize(unsigned int, unsigned int, const ::NRadEngine::CGBuffer *, const ::NRadEngine::CGBuffer *);
    void Submit();
    void Shutdown();
};
}
static_assert(sizeof(::NRadEngine::SComputeBlendShapeEntry) == 224, "sizeof NRadEngine::SComputeBlendShapeEntry");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, visible) == 0, "offsetof NRadEngine::SComputeBlendShapeEntry::visible");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, tgcount) == 4, "offsetof NRadEngine::SComputeBlendShapeEntry::tgcount");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, constants) == 8, "offsetof NRadEngine::SComputeBlendShapeEntry::constants");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, blendshapebuffer) == 24, "offsetof NRadEngine::SComputeBlendShapeEntry::blendshapebuffer");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, blendshapeindexbuffer) == 32, "offsetof NRadEngine::SComputeBlendShapeEntry::blendshapeindexbuffer");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, weightindexbuffer) == 40, "offsetof NRadEngine::SComputeBlendShapeEntry::weightindexbuffer");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, constantbuffer) == 128, "offsetof NRadEngine::SComputeBlendShapeEntry::constantbuffer");
static_assert(offsetof(::NRadEngine::SComputeBlendShapeEntry, outputbuffer) == 176, "offsetof NRadEngine::SComputeBlendShapeEntry::outputbuffer");
namespace NRadEngine {
class CGComputeBlendShape {
public:
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CTable<::NRadEngine::SComputeBlendShapeEntry *> computelist;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> blendshapeshader;
    CGComputeBlendShape()
        : flags(0)
        , computelist(CMemParmsT<unsigned __int64>(0, 32))
        , blendshapeshader() {}
    int Initialize();
    int Shutdown();
    unsigned int Register(::NRadEngine::SComputeBlendShapeEntry *);
    unsigned int UnRegister(::NRadEngine::SComputeBlendShapeEntry *);
    void RunCompute(::NRadEngine::SGThreadContext &);
    void UnregisterAll();
};
}
static_assert(sizeof(::NRadEngine::CGComputeBlendShape) == 96, "sizeof NRadEngine::CGComputeBlendShape");
static_assert(offsetof(::NRadEngine::CGComputeBlendShape, flags) == 0, "offsetof NRadEngine::CGComputeBlendShape::flags");
static_assert(offsetof(::NRadEngine::CGComputeBlendShape, computelist) == 8, "offsetof NRadEngine::CGComputeBlendShape::computelist");
static_assert(offsetof(::NRadEngine::CGComputeBlendShape, blendshapeshader) == 64, "offsetof NRadEngine::CGComputeBlendShape::blendshapeshader");
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
inline unsigned int CGCachedBuffer<SBlendShapeWeightIndex>::SubmitBuffer()
{
    const unsigned int submitted = dirty;
    if (dirty) {
        void *memory = buffer.Map();
        CMemory::Copy(memory, &elements[0], elements.Used() * sizeof(SBlendShapeWeightIndex));
        buffer.Unmap();
        dirty = 0;
    }
    return submitted;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const SGBufferInput &CGCachedBuffer<SBlendShapeWeightIndex>::Buffer() { return buffer.BufferInput(); }
}

inline NRadEngine::SBlendShapeWeightIndex::SBlendShapeWeightIndex(float w, unsigned int i) : weight(w), index(i) {}

namespace NRadEngine {
inline void CGCachedBuffer<SBlendShapeWeightIndex>::Set(unsigned __int64 idx, const SBlendShapeWeightIndex &value)
{
    elements[idx] = value;
    dirty = 1;
}
}
inline void NRadEngine::CGCachedBuffer<NRadEngine::SBlendShapeWeightIndex>::Shutdown() {
    elements.Reset(0);
    buffer.Shutdown();
    dirty = 0;
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGBlendShapeConstants::SGBlendShapeConstants() : numverts(0), activetargets(0), totaltargets(0), flags(0) {}

inline void NRadEngine::CGComputeBlendShape::UnregisterAll() { computelist.RemoveAll(); }
