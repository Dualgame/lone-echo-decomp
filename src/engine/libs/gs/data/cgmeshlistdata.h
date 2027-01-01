#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CGMeshData; }
namespace NRadEngine { class CGRenderParams; }
namespace NRadEngine { class CGVertexBufferData; }
namespace NRadEngine { class CGIndexBufferData; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CGMeshData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int vbindex;
    unsigned int ibindex;
    unsigned int morphbufferidx;
    unsigned int mibidx;
    unsigned int morphcount;
    unsigned int renderparamidx;
    unsigned int numrenderparams;
    ::NRadEngine::CBox aabb;
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int probeidx;
    float shadowfadedist;
    float nearfadestart;
    float nearfadeend;
    float farfadestart;
    float farfadeend;
    unsigned int lightmask;
    unsigned int lightmapindex;
    unsigned int lmsliceindex;
    unsigned int numlobes;
    unsigned int dirlightmask;
    ::NRadEngine::EMeshOutlineMode outlinemode;
    CGMeshData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGMeshData) == 128, "sizeof NRadEngine::CGMeshData");
static_assert(offsetof(::NRadEngine::CGMeshData, name) == 0, "offsetof NRadEngine::CGMeshData::name");
static_assert(offsetof(::NRadEngine::CGMeshData, vbindex) == 8, "offsetof NRadEngine::CGMeshData::vbindex");
static_assert(offsetof(::NRadEngine::CGMeshData, ibindex) == 12, "offsetof NRadEngine::CGMeshData::ibindex");
static_assert(offsetof(::NRadEngine::CGMeshData, morphbufferidx) == 16, "offsetof NRadEngine::CGMeshData::morphbufferidx");
static_assert(offsetof(::NRadEngine::CGMeshData, mibidx) == 20, "offsetof NRadEngine::CGMeshData::mibidx");
static_assert(offsetof(::NRadEngine::CGMeshData, morphcount) == 24, "offsetof NRadEngine::CGMeshData::morphcount");
static_assert(offsetof(::NRadEngine::CGMeshData, renderparamidx) == 28, "offsetof NRadEngine::CGMeshData::renderparamidx");
static_assert(offsetof(::NRadEngine::CGMeshData, numrenderparams) == 32, "offsetof NRadEngine::CGMeshData::numrenderparams");
static_assert(offsetof(::NRadEngine::CGMeshData, aabb) == 36, "offsetof NRadEngine::CGMeshData::aabb");
static_assert(offsetof(::NRadEngine::CGMeshData, sphere) == 60, "offsetof NRadEngine::CGMeshData::sphere");
static_assert(offsetof(::NRadEngine::CGMeshData, flags) == 76, "offsetof NRadEngine::CGMeshData::flags");
static_assert(offsetof(::NRadEngine::CGMeshData, probeidx) == 80, "offsetof NRadEngine::CGMeshData::probeidx");
static_assert(offsetof(::NRadEngine::CGMeshData, shadowfadedist) == 84, "offsetof NRadEngine::CGMeshData::shadowfadedist");
static_assert(offsetof(::NRadEngine::CGMeshData, nearfadestart) == 88, "offsetof NRadEngine::CGMeshData::nearfadestart");
static_assert(offsetof(::NRadEngine::CGMeshData, nearfadeend) == 92, "offsetof NRadEngine::CGMeshData::nearfadeend");
static_assert(offsetof(::NRadEngine::CGMeshData, farfadestart) == 96, "offsetof NRadEngine::CGMeshData::farfadestart");
static_assert(offsetof(::NRadEngine::CGMeshData, farfadeend) == 100, "offsetof NRadEngine::CGMeshData::farfadeend");
static_assert(offsetof(::NRadEngine::CGMeshData, lightmask) == 104, "offsetof NRadEngine::CGMeshData::lightmask");
static_assert(offsetof(::NRadEngine::CGMeshData, lightmapindex) == 108, "offsetof NRadEngine::CGMeshData::lightmapindex");
static_assert(offsetof(::NRadEngine::CGMeshData, lmsliceindex) == 112, "offsetof NRadEngine::CGMeshData::lmsliceindex");
static_assert(offsetof(::NRadEngine::CGMeshData, numlobes) == 116, "offsetof NRadEngine::CGMeshData::numlobes");
static_assert(offsetof(::NRadEngine::CGMeshData, dirlightmask) == 120, "offsetof NRadEngine::CGMeshData::dirlightmask");
static_assert(offsetof(::NRadEngine::CGMeshData, outlinemode) == 124, "offsetof NRadEngine::CGMeshData::outlinemode");
namespace NRadEngine {
class CGVertexBufferData {
public:
    ::NRadEngine::CGVertexFormat format;
    unsigned int offset;
    unsigned int numvertices;
    CGVertexBufferData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGVertexBufferData) == 304, "sizeof NRadEngine::CGVertexBufferData");
static_assert(offsetof(::NRadEngine::CGVertexBufferData, format) == 0, "offsetof NRadEngine::CGVertexBufferData::format");
static_assert(offsetof(::NRadEngine::CGVertexBufferData, offset) == 296, "offsetof NRadEngine::CGVertexBufferData::offset");
static_assert(offsetof(::NRadEngine::CGVertexBufferData, numvertices) == 300, "offsetof NRadEngine::CGVertexBufferData::numvertices");
namespace NRadEngine {
class CGIndexBufferData {
public:
    unsigned int offset;
    unsigned int numindices;
    unsigned int indexsize;
    unsigned int _pad;
    CGIndexBufferData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGIndexBufferData) == 16, "sizeof NRadEngine::CGIndexBufferData");
static_assert(offsetof(::NRadEngine::CGIndexBufferData, offset) == 0, "offsetof NRadEngine::CGIndexBufferData::offset");
static_assert(offsetof(::NRadEngine::CGIndexBufferData, numindices) == 4, "offsetof NRadEngine::CGIndexBufferData::numindices");
static_assert(offsetof(::NRadEngine::CGIndexBufferData, indexsize) == 8, "offsetof NRadEngine::CGIndexBufferData::indexsize");
static_assert(offsetof(::NRadEngine::CGIndexBufferData, _pad) == 12, "offsetof NRadEngine::CGIndexBufferData::_pad");
namespace NRadEngine {
class CGMeshListData {
public:
    ::NRadEngine::CTable<::NRadEngine::CGMeshData> meshes;
    ::NRadEngine::CTable<::NRadEngine::CGRenderParams> renderparams;
    ::NRadEngine::CTable<::NRadEngine::CGVertexBufferData> vertexbuffers;
    ::NRadEngine::CTable<::NRadEngine::CGVertexBufferData> morphbuffers;
    ::NRadEngine::CTable<::NRadEngine::CGIndexBufferData> morphindexbuffers;
    ::NRadEngine::CTable<::NRadEngine::CGIndexBufferData> indexbuffers;
    ::NRadEngine::CTable<unsigned int> lodchildindices;
    ::NRadEngine::CTable<unsigned int> cbufferidx;
    unsigned int numcbuffers;
    unsigned int cbufferoffset;
    unsigned __int64 gpudatasize;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(CStream &stream)
    {
        RAD_RETURN_ON_ERROR(meshes.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(renderparams.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(vertexbuffers.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(morphbuffers.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(morphindexbuffers.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(indexbuffers.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(lodchildindices.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(cbufferidx.AttachToStream(stream));
        RAD_RETURN_ON_ERROR(stream.Read(1, &numcbuffers));
        RAD_RETURN_ON_ERROR(stream.Read(1, &cbufferoffset));
        return stream.Read(1, &gpudatasize);
    }
    void Reset()
    {
        meshes.Reset();
        renderparams.Reset();
        vertexbuffers.Reset();
        morphbuffers.Reset();
        morphindexbuffers.Reset();
        indexbuffers.Reset();
        cbufferidx.Reset();
        gpudatasize = 0;
        numcbuffers = 0;
        cbufferoffset = 0;
    }
    CGMeshListData() : numcbuffers(0), cbufferoffset(0), gpudatasize(0) {}
};
}
static_assert(sizeof(::NRadEngine::CGMeshListData) == 464, "sizeof NRadEngine::CGMeshListData");
static_assert(offsetof(::NRadEngine::CGMeshListData, meshes) == 0, "offsetof NRadEngine::CGMeshListData::meshes");
static_assert(offsetof(::NRadEngine::CGMeshListData, renderparams) == 56, "offsetof NRadEngine::CGMeshListData::renderparams");
static_assert(offsetof(::NRadEngine::CGMeshListData, vertexbuffers) == 112, "offsetof NRadEngine::CGMeshListData::vertexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListData, morphbuffers) == 168, "offsetof NRadEngine::CGMeshListData::morphbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListData, morphindexbuffers) == 224, "offsetof NRadEngine::CGMeshListData::morphindexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListData, indexbuffers) == 280, "offsetof NRadEngine::CGMeshListData::indexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListData, lodchildindices) == 336, "offsetof NRadEngine::CGMeshListData::lodchildindices");
static_assert(offsetof(::NRadEngine::CGMeshListData, cbufferidx) == 392, "offsetof NRadEngine::CGMeshListData::cbufferidx");
static_assert(offsetof(::NRadEngine::CGMeshListData, numcbuffers) == 448, "offsetof NRadEngine::CGMeshListData::numcbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListData, cbufferoffset) == 452, "offsetof NRadEngine::CGMeshListData::cbufferoffset");
static_assert(offsetof(::NRadEngine::CGMeshListData, gpudatasize) == 456, "offsetof NRadEngine::CGMeshListData::gpudatasize");

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgrenderparams.h"
