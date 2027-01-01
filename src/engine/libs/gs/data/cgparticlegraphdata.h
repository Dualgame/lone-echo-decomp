#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CGParticleGraphData {
public:
    static const unsigned __int64 kDataVersion;
    enum ETextureType : int { eTexture2D = 0, eTexture2DArray = 1, eTexture3D = 2 };
    class CSortHelper {
    public:
    };
    struct SGraphData {
    public:
        ::NRadEngine::CSymbol64 name;
        unsigned int headeroffs;
        unsigned int headersize;
        unsigned int bytecodeoffs;
        unsigned int bytecodesize;
        int Serialize(::NRadEngine::CSerializer &);
    };
    struct STexData {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CGParticleGraphData::ETextureType type;
        unsigned int id;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CTable<::NRadEngine::CGParticleGraphData::SGraphData> graphs;
    ::NRadEngine::CTable<::NRadEngine::CGParticleGraphData::STexData> textures;
    ::NRadEngine::CTable<unsigned char> texslots;
    ::NRadEngine::CMemBlock headers;
    char *gpudata;
    unsigned __int64 gpusize;
    unsigned int attached;
    ::NRadEngine::SPad<4> _pad0;
private:
    void AppendGPUData(const ::NRadEngine::CMemBlock &);
public:
    CGParticleGraphData()
        : graphs(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), textures(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
          texslots(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), gpudata(nullptr), gpusize(0), attached(0)
    {
    }
    ~CGParticleGraphData()
    {
        Reset();
    }
    void Reset();
    int AttachToStream(CStream &stream, CStream &gpustream)
    {
        RAD_RETURN_ON_ERROR(graphs.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(textures.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(texslots.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(headers.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(stream.Read(1, &gpusize));
        RAD_RETURN_ON_ERROR(gpustream.Attach(gpudata, gpusize));
        attached = 1;
        return 0;
    }
    int Serialize(::NRadEngine::CSerializer &);
    void AddTexture(const ::NRadEngine::CGParticleGraphData::STexData &);
    void AddGraph(::NRadEngine::CSymbol64, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CMemBlock &);
    void Finalize();
    void SetTextureSlot(unsigned __int64, unsigned __int64, unsigned char);
    unsigned __int64 NumGraphs() const;
    unsigned __int64 FindGraphIndex(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumTextures() const;
    unsigned __int64 FindTextureIndexByName(::NRadEngine::CSymbol64) const;
    unsigned __int64 FindTextureIndexByID(unsigned int) const;
    const ::NRadEngine::CTable<::NRadEngine::CGParticleGraphData::STexData> & TextureData(unsigned __int64) const;
    unsigned char TextureSlot(unsigned __int64, unsigned __int64) const;
    const void * ShaderHeaderData(unsigned __int64) const;
    unsigned __int64 ShaderHeaderSize(unsigned __int64) const;
    const void * ShaderCodeData(unsigned __int64) const;
    unsigned __int64 ShaderCodeSize(unsigned __int64) const;
    const void * GPUData() const;
    unsigned __int64 GPUDataSize() const;
    void AttachToGPUData(::NRadEngine::CMemBlock &);
};
}
static_assert(sizeof(::NRadEngine::CGParticleGraphData) == 216, "sizeof NRadEngine::CGParticleGraphData");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, graphs) == 0, "offsetof NRadEngine::CGParticleGraphData::graphs");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, textures) == 56, "offsetof NRadEngine::CGParticleGraphData::textures");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, texslots) == 112, "offsetof NRadEngine::CGParticleGraphData::texslots");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, headers) == 168, "offsetof NRadEngine::CGParticleGraphData::headers");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, gpudata) == 192, "offsetof NRadEngine::CGParticleGraphData::gpudata");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, gpusize) == 200, "offsetof NRadEngine::CGParticleGraphData::gpusize");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, attached) == 208, "offsetof NRadEngine::CGParticleGraphData::attached");
static_assert(offsetof(::NRadEngine::CGParticleGraphData, _pad0) == 212, "offsetof NRadEngine::CGParticleGraphData::_pad0");
static_assert(sizeof(::NRadEngine::CGParticleGraphData::STexData) == 16, "sizeof NRadEngine::CGParticleGraphData::STexData");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::STexData, name) == 0, "offsetof NRadEngine::CGParticleGraphData::STexData::name");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::STexData, type) == 8, "offsetof NRadEngine::CGParticleGraphData::STexData::type");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::STexData, id) == 12, "offsetof NRadEngine::CGParticleGraphData::STexData::id");
static_assert(sizeof(::NRadEngine::CGParticleGraphData::SGraphData) == 24, "sizeof NRadEngine::CGParticleGraphData::SGraphData");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::SGraphData, name) == 0, "offsetof NRadEngine::CGParticleGraphData::SGraphData::name");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::SGraphData, headeroffs) == 8, "offsetof NRadEngine::CGParticleGraphData::SGraphData::headeroffs");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::SGraphData, headersize) == 12, "offsetof NRadEngine::CGParticleGraphData::SGraphData::headersize");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::SGraphData, bytecodeoffs) == 16, "offsetof NRadEngine::CGParticleGraphData::SGraphData::bytecodeoffs");
static_assert(offsetof(::NRadEngine::CGParticleGraphData::SGraphData, bytecodesize) == 20, "offsetof NRadEngine::CGParticleGraphData::SGraphData::bytecodesize");
static_assert(sizeof(::NRadEngine::CGParticleGraphData::CSortHelper) == 1, "sizeof NRadEngine::CGParticleGraphData::CSortHelper");

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
inline void CGParticleGraphData::Reset()
{
    if (attached) {
        graphs.Detach();
        textures.Detach();
        texslots.Detach();
        headers.Detach();
    } else {
        graphs.Reset();
        textures.Reset();
        texslots.Reset();
        headers.Resize(0, 0);
        CMemoryContext::Current().Free(gpudata);
    }
    gpudata = nullptr;
    gpusize = 0;
    attached = 0;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}
