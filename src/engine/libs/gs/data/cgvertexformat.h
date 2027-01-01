#pragma once

#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine {
class CGVertexFormat {
public:
    enum EUsage : int { ePosition = 0, eColor = 1, eNormal = 2, eTangent = 3, eTexCoord = 4, eSkinIndices = 5, eSkinWeights = 6, eSOPosition = 7, eSONormal = 8, eSOTangent = 9, eInstanceData = 10, eNeverUsage = 11, eUseCount = 12 };
    enum EType : int { eU8 = 0, eU8n = 1, eU16 = 2, eU16n = 3, eS16 = 4, eS16n = 5, eF16 = 6, eCmp = 7, eF32 = 8, eSphN = 9, eSphT = 10, eTypeCount = 11 };
    struct SVertexElement;
    struct SVertexElement {
    public:
        unsigned char usage;
        unsigned char offset;
        unsigned char type;
        unsigned char count;
        unsigned char slot;
        unsigned char size;
        unsigned char stream;
        unsigned char instancerate;
        template <class T0> int Inspect(T0 &);
    };
    static const char * const kUsageNames[12];
    static const char * const kUsageSemantics[12];
    ::NRadEngine::CGVertexFormat::SVertexElement data[36];
    unsigned __int64 used;
protected:
    unsigned __int64 BytesUsed(::NRadEngine::CGVertexFormat::EType, unsigned __int64) const;
public:
    CGVertexFormat();
    CGVertexFormat(unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
    unsigned __int64 CountUsed() const;
    unsigned __int64 CountStreams() const;
    void GetElement(unsigned __int64, ::NRadEngine::CGVertexFormat::SVertexElement &) const;
    const ::NRadEngine::CGVertexFormat::SVertexElement & GetElement(unsigned __int64) const;
    unsigned int GetElement(::NRadEngine::CGVertexFormat::EUsage, ::NRadEngine::CGVertexFormat::SVertexElement &) const;
    unsigned int GetElement(::NRadEngine::CGVertexFormat::EUsage, unsigned __int64, ::NRadEngine::CGVertexFormat::SVertexElement &) const;
    unsigned __int64 VertexSize(unsigned __int64) const;
    unsigned __int64 CountComponents() const;
    unsigned __int64 FormatID() const;
    unsigned int Unpack(const void *, ::NRadEngine::CGVertexFormat::EUsage, float *) const;
    unsigned int Unpack(const void *, ::NRadEngine::CGVertexFormat::EUsage, unsigned __int64, float *) const;
    unsigned int Pack(const float *, void *, ::NRadEngine::CGVertexFormat::EUsage) const;
    unsigned int Pack(const float *, void *, ::NRadEngine::CGVertexFormat::EUsage, unsigned __int64) const;
    static ::NRadEngine::ETextureFormat GetBufferFormat(::NRadEngine::CGVertexFormat::EType, unsigned __int64);
    void Reset();
    void AppendElement(const ::NRadEngine::CGVertexFormat::SVertexElement &);
    void AppendElement(::NRadEngine::CGVertexFormat::EUsage, ::NRadEngine::CGVertexFormat::EType, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
    unsigned int IsStreamInstanced(unsigned __int64) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGVertexFormat) == 296, "sizeof NRadEngine::CGVertexFormat");
static_assert(offsetof(::NRadEngine::CGVertexFormat, data) == 0, "offsetof NRadEngine::CGVertexFormat::data");
static_assert(offsetof(::NRadEngine::CGVertexFormat, used) == 288, "offsetof NRadEngine::CGVertexFormat::used");
static_assert(sizeof(::NRadEngine::CGVertexFormat::SVertexElement) == 8, "sizeof NRadEngine::CGVertexFormat::SVertexElement");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, usage) == 0, "offsetof NRadEngine::CGVertexFormat::SVertexElement::usage");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, offset) == 1, "offsetof NRadEngine::CGVertexFormat::SVertexElement::offset");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, type) == 2, "offsetof NRadEngine::CGVertexFormat::SVertexElement::type");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, count) == 3, "offsetof NRadEngine::CGVertexFormat::SVertexElement::count");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, slot) == 4, "offsetof NRadEngine::CGVertexFormat::SVertexElement::slot");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, size) == 5, "offsetof NRadEngine::CGVertexFormat::SVertexElement::size");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, stream) == 6, "offsetof NRadEngine::CGVertexFormat::SVertexElement::stream");
static_assert(offsetof(::NRadEngine::CGVertexFormat::SVertexElement, instancerate) == 7, "offsetof NRadEngine::CGVertexFormat::SVertexElement::instancerate");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CGVertexFormat::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(data);
    RAD_INSPECT(used);
    return 0;
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CGVertexFormat::SVertexElement::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(usage);
    RAD_INSPECT(offset);
    RAD_INSPECT(type);
    RAD_INSPECT(count);
    RAD_INSPECT(slot);
    RAD_INSPECT(size);
    RAD_INSPECT(stream);
    RAD_INSPECT(instancerate);
    return 0;
}
}

inline NRadEngine::CGVertexFormat::CGVertexFormat(unsigned int) : used(0) {}

namespace NRadEngine {
inline unsigned __int64 CGVertexFormat::BytesUsed(EType type_, unsigned __int64 count_) const {
    if (type_ == eU8 || type_ == eU8n)
        return count_;
    else if (type_ == eS16 || type_ == eS16n || type_ == eF16 || type_ == eU16 || type_ == eU16n)
        return count_ * 2;
    else if (type_ == eF32)
        return count_ * 4;
    else if (type_ == eCmp)
        return 4;
    else if (type_ == eSphN || type_ == eSphT)
        return 4;
    return 0;
}
}
