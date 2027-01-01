#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/numerics/c2ivector.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SGOpaqueBase; }
struct ID3D11ComputeShader;
namespace NRadEngine { class CSerializer; }
struct ID3D11DomainShader;
struct ID3D11GeometryShader;
struct ID3D11HullShader;
struct ID3D11PixelShader;
struct ID3D11VertexShader;
struct ID3D11Buffer;
struct ID3D11RasterizerState;
struct ID3D11DepthStencilState;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;
namespace NRadEngine { template <class T0> struct SGOpaqueShader; }
namespace NRadEngine { enum EShaderType : int; }
struct ID3D11InputLayout;
struct ID3D11Texture2D;
namespace NRadEngine { struct SGTexture; }
struct ID3D11RenderTargetView;
struct ID3D11DepthStencilView;
namespace NRadEngine { struct SGDepthTarget; }
struct ID3D11UnorderedAccessView;
struct IDXGISwapChain;
struct ID3D11Query;
struct ID3D11DeviceContext;
namespace NRadEngine { class CGRenderTargetState; }
namespace NRadEngine { struct SGDisplay; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { enum EDescriptorType : unsigned int; }
typedef ::NRadEngine::SGOpaqueBase<::ID3D11ComputeShader> NRadEngine_SGOpaqueBase_ID3D11ComputeShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11ComputeShader> {
public:
    ::ID3D11ComputeShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11ComputeShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11ComputeShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11ComputeShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11ComputeShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11ComputeShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11ComputeShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11ComputeShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11DomainShader> NRadEngine_SGOpaqueBase_ID3D11DomainShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11DomainShader> {
public:
    ::ID3D11DomainShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11DomainShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11DomainShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11DomainShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11DomainShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11DomainShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11DomainShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11DomainShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11GeometryShader> NRadEngine_SGOpaqueBase_ID3D11GeometryShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11GeometryShader> {
public:
    ::ID3D11GeometryShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11GeometryShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11GeometryShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11GeometryShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11GeometryShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11GeometryShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11GeometryShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11GeometryShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11HullShader> NRadEngine_SGOpaqueBase_ID3D11HullShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11HullShader> {
public:
    ::ID3D11HullShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11HullShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11HullShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11HullShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11HullShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11HullShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11HullShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11HullShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11PixelShader> NRadEngine_SGOpaqueBase_ID3D11PixelShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11PixelShader> {
public:
    ::ID3D11PixelShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11PixelShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11PixelShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11PixelShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11PixelShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11PixelShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11PixelShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11PixelShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11VertexShader> NRadEngine_SGOpaqueBase_ID3D11VertexShader;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11VertexShader> {
public:
    ::ID3D11VertexShader * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11VertexShader *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11VertexShader> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11VertexShader> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11VertexShader) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11VertexShader");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11VertexShader, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11VertexShader::data");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> NRadEngine_SGOpaqueBase_ID3D11Buffer;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11Buffer> {
public:
    ::ID3D11Buffer * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11Buffer *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11Buffer) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11Buffer");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11Buffer, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11Buffer::data");
namespace NRadEngine {
struct SGBuffer : public ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGBuffer) == 8, "sizeof NRadEngine::SGBuffer");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11RasterizerState> NRadEngine_SGOpaqueBase_ID3D11RasterizerState;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11RasterizerState> {
public:
    ::ID3D11RasterizerState * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11RasterizerState *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11RasterizerState> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11RasterizerState> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11RasterizerState) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11RasterizerState");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11RasterizerState, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11RasterizerState::data");
namespace NRadEngine {
struct SGRasterizerState : public ::NRadEngine::SGOpaqueBase<::ID3D11RasterizerState> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGRasterizerState) == 8, "sizeof NRadEngine::SGRasterizerState");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilState> NRadEngine_SGOpaqueBase_ID3D11DepthStencilState;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11DepthStencilState> {
public:
    ::ID3D11DepthStencilState * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11DepthStencilState *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilState> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilState> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11DepthStencilState) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11DepthStencilState");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11DepthStencilState, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11DepthStencilState::data");
namespace NRadEngine {
struct SGDepthStencilState : public ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilState> {
public:
    unsigned int stencilref = 0;
    unsigned int _pad = 0;
};
}
static_assert(sizeof(::NRadEngine::SGDepthStencilState) == 16, "sizeof NRadEngine::SGDepthStencilState");
static_assert(offsetof(::NRadEngine::SGDepthStencilState, stencilref) == 8, "offsetof NRadEngine::SGDepthStencilState::stencilref");
static_assert(offsetof(::NRadEngine::SGDepthStencilState, _pad) == 12, "offsetof NRadEngine::SGDepthStencilState::_pad");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11BlendState> NRadEngine_SGOpaqueBase_ID3D11BlendState;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11BlendState> {
public:
    ::ID3D11BlendState * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11BlendState *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11BlendState> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11BlendState> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11BlendState) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11BlendState");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11BlendState, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11BlendState::data");
namespace NRadEngine {
struct SGBlendState : public ::NRadEngine::SGOpaqueBase<::ID3D11BlendState> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGBlendState) == 8, "sizeof NRadEngine::SGBlendState");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11SamplerState> NRadEngine_SGOpaqueBase_ID3D11SamplerState;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11SamplerState> {
public:
    ::ID3D11SamplerState * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11SamplerState *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11SamplerState> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11SamplerState> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11SamplerState) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11SamplerState");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11SamplerState, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11SamplerState::data");
namespace NRadEngine {
struct SGSamplerState : public ::NRadEngine::SGOpaqueBase<::ID3D11SamplerState> {
public:
    SGSamplerState();
    SGSamplerState(::ID3D11SamplerState *);
};
}
static_assert(sizeof(::NRadEngine::SGSamplerState) == 8, "sizeof NRadEngine::SGSamplerState");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11ShaderResourceView> NRadEngine_SGOpaqueBase_ID3D11ShaderResourceView;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11ShaderResourceView> {
public:
    ::ID3D11ShaderResourceView * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11ShaderResourceView *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11ShaderResourceView> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11ShaderResourceView> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11ShaderResourceView) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11ShaderResourceView");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11ShaderResourceView, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11ShaderResourceView::data");
namespace NRadEngine {
struct SGShaderInput : public ::NRadEngine::SGOpaqueBase<::ID3D11ShaderResourceView> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGShaderInput) == 8, "sizeof NRadEngine::SGShaderInput");
namespace NRadEngine {
struct SGTexture : public ::NRadEngine::SGShaderInput {
public:
};
}
static_assert(sizeof(::NRadEngine::SGTexture) == 8, "sizeof NRadEngine::SGTexture");
namespace NRadEngine {
struct SGBufferInput : public ::NRadEngine::SGShaderInput {
public:
};
}
static_assert(sizeof(::NRadEngine::SGBufferInput) == 8, "sizeof NRadEngine::SGBufferInput");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11VertexShader> NRadEngine_SGOpaqueShader_ID3D11VertexShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11VertexShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11VertexShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11VertexShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11VertexShader");
namespace NRadEngine {
struct SGVertexShader : public ::NRadEngine::SGOpaqueShader<::ID3D11VertexShader> {
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
    const void * vsbytecode;
    unsigned int bytecodesize;
    unsigned int bytecodehash;
    SGVertexShader();
};
}
static_assert(sizeof(::NRadEngine::SGVertexShader) == 24, "sizeof NRadEngine::SGVertexShader");
static_assert(offsetof(::NRadEngine::SGVertexShader, vsbytecode) == 8, "offsetof NRadEngine::SGVertexShader::vsbytecode");
static_assert(offsetof(::NRadEngine::SGVertexShader, bytecodesize) == 16, "offsetof NRadEngine::SGVertexShader::bytecodesize");
static_assert(offsetof(::NRadEngine::SGVertexShader, bytecodehash) == 20, "offsetof NRadEngine::SGVertexShader::bytecodehash");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11HullShader> NRadEngine_SGOpaqueShader_ID3D11HullShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11HullShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11HullShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11HullShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11HullShader");
namespace NRadEngine {
struct SGHullShader : public ::NRadEngine::SGOpaqueShader<::ID3D11HullShader> {
public:
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
};
}
static_assert(sizeof(::NRadEngine::SGHullShader) == 8, "sizeof NRadEngine::SGHullShader");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11DomainShader> NRadEngine_SGOpaqueShader_ID3D11DomainShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11DomainShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11DomainShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11DomainShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11DomainShader");
namespace NRadEngine {
struct SGDomainShader : public ::NRadEngine::SGOpaqueShader<::ID3D11DomainShader> {
public:
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
};
}
static_assert(sizeof(::NRadEngine::SGDomainShader) == 8, "sizeof NRadEngine::SGDomainShader");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11GeometryShader> NRadEngine_SGOpaqueShader_ID3D11GeometryShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11GeometryShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11GeometryShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11GeometryShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11GeometryShader");
namespace NRadEngine {
struct SGGeometryShader : public ::NRadEngine::SGOpaqueShader<::ID3D11GeometryShader> {
public:
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
};
}
static_assert(sizeof(::NRadEngine::SGGeometryShader) == 8, "sizeof NRadEngine::SGGeometryShader");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11PixelShader> NRadEngine_SGOpaqueShader_ID3D11PixelShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11PixelShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11PixelShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11PixelShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11PixelShader");
namespace NRadEngine {
struct SGPixelShader : public ::NRadEngine::SGOpaqueShader<::ID3D11PixelShader> {
public:
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
};
}
static_assert(sizeof(::NRadEngine::SGPixelShader) == 8, "sizeof NRadEngine::SGPixelShader");
typedef ::NRadEngine::SGOpaqueShader<::ID3D11ComputeShader> NRadEngine_SGOpaqueShader_ID3D11ComputeShader;
namespace NRadEngine {
template <> struct SGOpaqueShader<::ID3D11ComputeShader> : public ::NRadEngine::SGOpaqueBase<::ID3D11ComputeShader> {
public:
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueShader_ID3D11ComputeShader) == 8, "sizeof NRadEngine_SGOpaqueShader_ID3D11ComputeShader");
namespace NRadEngine {
struct SGComputeShader : public ::NRadEngine::SGOpaqueShader<::ID3D11ComputeShader> {
public:
    static const ::NRadEngine::EShaderType type;
    static const unsigned int srt;
};
}
static_assert(sizeof(::NRadEngine::SGComputeShader) == 8, "sizeof NRadEngine::SGComputeShader");
namespace NRadEngine {
struct SGStreamOutData {
public:
    ::ID3D11Buffer * sobuffers[4];
    unsigned int sobufferoffsets[4];
    unsigned int numsobuffers;
    unsigned int _pad;
    SGStreamOutData();
};
}
static_assert(sizeof(::NRadEngine::SGStreamOutData) == 56, "sizeof NRadEngine::SGStreamOutData");
static_assert(offsetof(::NRadEngine::SGStreamOutData, sobuffers) == 0, "offsetof NRadEngine::SGStreamOutData::sobuffers");
static_assert(offsetof(::NRadEngine::SGStreamOutData, sobufferoffsets) == 32, "offsetof NRadEngine::SGStreamOutData::sobufferoffsets");
static_assert(offsetof(::NRadEngine::SGStreamOutData, numsobuffers) == 48, "offsetof NRadEngine::SGStreamOutData::numsobuffers");
static_assert(offsetof(::NRadEngine::SGStreamOutData, _pad) == 52, "offsetof NRadEngine::SGStreamOutData::_pad");
namespace NRadEngine {
struct SGDrawData {
public:
    ::ID3D11InputLayout * inputlayout;
    ::ID3D11Buffer * vbuffers[4];
    ::ID3D11Buffer * ibuffer;
    unsigned int vtxstrides[4];
    unsigned int vtxoffsets[4];
    unsigned int vtxstart;
    unsigned int vtxcount;
    unsigned int ibfmt;
    unsigned int idxcount;
    unsigned int idxstart;
    unsigned int primtype;
    SGDrawData();
};
}
static_assert(sizeof(::NRadEngine::SGDrawData) == 104, "sizeof NRadEngine::SGDrawData");
static_assert(offsetof(::NRadEngine::SGDrawData, inputlayout) == 0, "offsetof NRadEngine::SGDrawData::inputlayout");
static_assert(offsetof(::NRadEngine::SGDrawData, vbuffers) == 8, "offsetof NRadEngine::SGDrawData::vbuffers");
static_assert(offsetof(::NRadEngine::SGDrawData, ibuffer) == 40, "offsetof NRadEngine::SGDrawData::ibuffer");
static_assert(offsetof(::NRadEngine::SGDrawData, vtxstrides) == 48, "offsetof NRadEngine::SGDrawData::vtxstrides");
static_assert(offsetof(::NRadEngine::SGDrawData, vtxoffsets) == 64, "offsetof NRadEngine::SGDrawData::vtxoffsets");
static_assert(offsetof(::NRadEngine::SGDrawData, vtxstart) == 80, "offsetof NRadEngine::SGDrawData::vtxstart");
static_assert(offsetof(::NRadEngine::SGDrawData, vtxcount) == 84, "offsetof NRadEngine::SGDrawData::vtxcount");
static_assert(offsetof(::NRadEngine::SGDrawData, ibfmt) == 88, "offsetof NRadEngine::SGDrawData::ibfmt");
static_assert(offsetof(::NRadEngine::SGDrawData, idxcount) == 92, "offsetof NRadEngine::SGDrawData::idxcount");
static_assert(offsetof(::NRadEngine::SGDrawData, idxstart) == 96, "offsetof NRadEngine::SGDrawData::idxstart");
static_assert(offsetof(::NRadEngine::SGDrawData, primtype) == 100, "offsetof NRadEngine::SGDrawData::primtype");
namespace NRadEngine {
struct SGVertexBuffer : public ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGVertexBuffer) == 8, "sizeof NRadEngine::SGVertexBuffer");
namespace NRadEngine {
struct SGIndexBuffer : public ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGIndexBuffer) == 8, "sizeof NRadEngine::SGIndexBuffer");
typedef ::NRadEngine::SGOpaqueBase<void> NRadEngine_SGOpaqueBase_void;
namespace NRadEngine {
template <> struct SGOpaqueBase<void> {
public:
    void *data;
    SGOpaqueBase();
    SGOpaqueBase(void *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<void> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<void> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_void) == 8, "sizeof NRadEngine_SGOpaqueBase_void");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_void, data) == 0, "offsetof NRadEngine_SGOpaqueBase_void::data");
namespace NRadEngine {
struct SGVBBinding : public ::NRadEngine::SGOpaqueBase<void> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGVBBinding) == 8, "sizeof NRadEngine::SGVBBinding");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11Texture2D> NRadEngine_SGOpaqueBase_ID3D11Texture2D;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11Texture2D> {
public:
    ::ID3D11Texture2D * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11Texture2D *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11Texture2D> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11Texture2D> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11Texture2D) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11Texture2D");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11Texture2D, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11Texture2D::data");
namespace NRadEngine {
struct SGTextureBuffer : public ::NRadEngine::SGOpaqueBase<::ID3D11Texture2D> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGTextureBuffer) == 8, "sizeof NRadEngine::SGTextureBuffer");
namespace NRadEngine {
struct SGTextureData {
public:
    ::NRadEngine::SGTexture texture;
    SGTextureData();
    SGTextureData(::ID3D11ShaderResourceView *);
    const ::NRadEngine::SGTexture & Texture() const;
    unsigned int IsNull() const;
};
}
static_assert(sizeof(::NRadEngine::SGTextureData) == 8, "sizeof NRadEngine::SGTextureData");
static_assert(offsetof(::NRadEngine::SGTextureData, texture) == 0, "offsetof NRadEngine::SGTextureData::texture");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11RenderTargetView> NRadEngine_SGOpaqueBase_ID3D11RenderTargetView;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11RenderTargetView> {
public:
    ::ID3D11RenderTargetView * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11RenderTargetView *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11RenderTargetView> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11RenderTargetView> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11RenderTargetView) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11RenderTargetView");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11RenderTargetView, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11RenderTargetView::data");
namespace NRadEngine {
struct SGRenderTarget : public ::NRadEngine::SGOpaqueBase<::ID3D11RenderTargetView> {
public:
    SGRenderTarget();
    SGRenderTarget(::ID3D11RenderTargetView *);
    unsigned int IsNull() const;
};
}
static_assert(sizeof(::NRadEngine::SGRenderTarget) == 8, "sizeof NRadEngine::SGRenderTarget");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilView> NRadEngine_SGOpaqueBase_ID3D11DepthStencilView;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11DepthStencilView> {
public:
    ::ID3D11DepthStencilView * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11DepthStencilView *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilView> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilView> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11DepthStencilView) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11DepthStencilView");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11DepthStencilView, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11DepthStencilView::data");
namespace NRadEngine {
struct SGDepthTarget : public ::NRadEngine::SGOpaqueBase<::ID3D11DepthStencilView> {
public:
    SGDepthTarget();
    SGDepthTarget(::ID3D11DepthStencilView *);
};
}
static_assert(sizeof(::NRadEngine::SGDepthTarget) == 8, "sizeof NRadEngine::SGDepthTarget");
namespace NRadEngine {
struct SGDepthTargetData : public ::NRadEngine::SGDepthTarget {
public:
    SGDepthTargetData();
    SGDepthTargetData(::ID3D11DepthStencilView *);
    ::NRadEngine::SGDepthTarget & DepthTarget();
    const ::NRadEngine::SGDepthTarget & DepthTarget() const;
};
}
static_assert(sizeof(::NRadEngine::SGDepthTargetData) == 8, "sizeof NRadEngine::SGDepthTargetData");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11UnorderedAccessView> NRadEngine_SGOpaqueBase_ID3D11UnorderedAccessView;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11UnorderedAccessView> {
public:
    ::ID3D11UnorderedAccessView * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11UnorderedAccessView *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11UnorderedAccessView> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11UnorderedAccessView> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11UnorderedAccessView) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11UnorderedAccessView");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11UnorderedAccessView, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11UnorderedAccessView::data");
namespace NRadEngine {
struct SGTextureOutput : public ::NRadEngine::SGOpaqueBase<::ID3D11UnorderedAccessView> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGTextureOutput) == 8, "sizeof NRadEngine::SGTextureOutput");
namespace NRadEngine {
struct SGBufferOutput : public ::NRadEngine::SGOpaqueBase<::ID3D11UnorderedAccessView> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGBufferOutput) == 8, "sizeof NRadEngine::SGBufferOutput");
namespace NRadEngine {
struct SGReadbackTexture2D : public ::NRadEngine::SGOpaqueBase<::ID3D11Texture2D> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGReadbackTexture2D) == 8, "sizeof NRadEngine::SGReadbackTexture2D");
namespace NRadEngine {
struct SGReadbackBuffer : public ::NRadEngine::SGOpaqueBase<::ID3D11Buffer> {
public:
};
}
static_assert(sizeof(::NRadEngine::SGReadbackBuffer) == 8, "sizeof NRadEngine::SGReadbackBuffer");
typedef ::NRadEngine::SGOpaqueBase<::IDXGISwapChain> NRadEngine_SGOpaqueBase_IDXGISwapChain;
namespace NRadEngine {
template <> struct SGOpaqueBase<::IDXGISwapChain> {
public:
    ::IDXGISwapChain * data;
    SGOpaqueBase();
    SGOpaqueBase(::IDXGISwapChain *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::IDXGISwapChain> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::IDXGISwapChain> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_IDXGISwapChain) == 8, "sizeof NRadEngine_SGOpaqueBase_IDXGISwapChain");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_IDXGISwapChain, data) == 0, "offsetof NRadEngine_SGOpaqueBase_IDXGISwapChain::data");
namespace NRadEngine {
struct SGDisplay : public ::NRadEngine::SGOpaqueBase<::IDXGISwapChain> {
public:
    ::ID3D11Texture2D *backbuffer = nullptr;
    ::ID3D11Texture2D *dummytex = nullptr;
    ::NRadEngine::C2iVector savedpos;
    unsigned int savedws = 0;
    ::NRadEngine::EWindowMode curmode = (::NRadEngine::EWindowMode)0;
};
}
static_assert(sizeof(::NRadEngine::SGDisplay) == 40, "sizeof NRadEngine::SGDisplay");
static_assert(offsetof(::NRadEngine::SGDisplay, backbuffer) == 8, "offsetof NRadEngine::SGDisplay::backbuffer");
static_assert(offsetof(::NRadEngine::SGDisplay, dummytex) == 16, "offsetof NRadEngine::SGDisplay::dummytex");
static_assert(offsetof(::NRadEngine::SGDisplay, savedpos) == 24, "offsetof NRadEngine::SGDisplay::savedpos");
static_assert(offsetof(::NRadEngine::SGDisplay, savedws) == 32, "offsetof NRadEngine::SGDisplay::savedws");
static_assert(offsetof(::NRadEngine::SGDisplay, curmode) == 36, "offsetof NRadEngine::SGDisplay::curmode");
namespace NRadEngine {
struct SGIndirectArgs : public ::NRadEngine::SGBuffer {
public:
};
}
static_assert(sizeof(::NRadEngine::SGIndirectArgs) == 8, "sizeof NRadEngine::SGIndirectArgs");
namespace NRadEngine {
struct SGTimer {
public:
    ::ID3D11Query *disjointquery = nullptr;
    ::ID3D11Query *timestampstart = nullptr;
    ::ID3D11Query *timestampend = nullptr;
    unsigned int IsNull() const;
};
}
static_assert(sizeof(::NRadEngine::SGTimer) == 24, "sizeof NRadEngine::SGTimer");
static_assert(offsetof(::NRadEngine::SGTimer, disjointquery) == 0, "offsetof NRadEngine::SGTimer::disjointquery");
static_assert(offsetof(::NRadEngine::SGTimer, timestampstart) == 8, "offsetof NRadEngine::SGTimer::timestampstart");
static_assert(offsetof(::NRadEngine::SGTimer, timestampend) == 16, "offsetof NRadEngine::SGTimer::timestampend");
typedef ::NRadEngine::SGOpaqueBase<::ID3D11DeviceContext> NRadEngine_SGOpaqueBase_ID3D11DeviceContext;
namespace NRadEngine {
template <> struct SGOpaqueBase<::ID3D11DeviceContext> {
public:
    ::ID3D11DeviceContext * data;
    SGOpaqueBase();
    SGOpaqueBase(::ID3D11DeviceContext *);
    unsigned int IsNull() const;
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::SGOpaqueBase<::ID3D11DeviceContext> &);
    unsigned int operator!=(const ::NRadEngine::SGOpaqueBase<::ID3D11DeviceContext> &);
};
}
static_assert(sizeof(::NRadEngine_SGOpaqueBase_ID3D11DeviceContext) == 8, "sizeof NRadEngine_SGOpaqueBase_ID3D11DeviceContext");
static_assert(offsetof(::NRadEngine_SGOpaqueBase_ID3D11DeviceContext, data) == 0, "offsetof NRadEngine_SGOpaqueBase_ID3D11DeviceContext::data");
namespace NRadEngine {
struct SGThreadContext : public ::NRadEngine::SGOpaqueBase<::ID3D11DeviceContext> {
public:
    ::NRadEngine::CGRenderTargetState * currentrtstate = nullptr;
    unsigned int blendstatelocked = 0;
    ::NRadEngine::SPad<4> _pad0 = 0;
    ::ID3D11Buffer * vscbuffers[9] = {};
    ::ID3D11Buffer * pscbuffers[9] = {};
    void Initialize(unsigned int, unsigned int, const char *);
    void Shutdown();
    void PrepareForRendering(const ::NRadEngine::SGDisplay *, unsigned int, unsigned int);
    void InvalidateCachedState();
    void EndFrame();
    unsigned int IsMainThread() const;
};
}
static_assert(sizeof(::NRadEngine::SGThreadContext) == 168, "sizeof NRadEngine::SGThreadContext");
static_assert(offsetof(::NRadEngine::SGThreadContext, currentrtstate) == 8, "offsetof NRadEngine::SGThreadContext::currentrtstate");
static_assert(offsetof(::NRadEngine::SGThreadContext, blendstatelocked) == 16, "offsetof NRadEngine::SGThreadContext::blendstatelocked");
static_assert(offsetof(::NRadEngine::SGThreadContext, _pad0) == 20, "offsetof NRadEngine::SGThreadContext::_pad0");
static_assert(offsetof(::NRadEngine::SGThreadContext, vscbuffers) == 24, "offsetof NRadEngine::SGThreadContext::vscbuffers");
static_assert(offsetof(::NRadEngine::SGThreadContext, pscbuffers) == 96, "offsetof NRadEngine::SGThreadContext::pscbuffers");
namespace NRadEngine {
class CGSComputeContext : public ::NRadEngine::SGOpaqueBase<::ID3D11DeviceContext> {
public:
};
}
static_assert(sizeof(::NRadEngine::CGSComputeContext) == 8, "sizeof NRadEngine::CGSComputeContext");
namespace NRadEngine {
struct SGGPUFence {
public:
    unsigned int initialized = 0;
    void Initialize(::NRadEngine::CAllocator &, unsigned __int64, const char *);
    void Shutdown();
    unsigned int IsInitialized() const;
};
}
static_assert(sizeof(::NRadEngine::SGGPUFence) == 4, "sizeof NRadEngine::SGGPUFence");
static_assert(offsetof(::NRadEngine::SGGPUFence, initialized) == 0, "offsetof NRadEngine::SGGPUFence::initialized");
namespace NRadEngine {
struct SGDescriptorHeap {
public:
    unsigned __int64 cpustart;
    unsigned __int64 gpustart;
    unsigned int descriptorsize;
    unsigned int numdescriptors;
    unsigned int shadervisible;
    ::NRadEngine::EDescriptorType descriptortype;
    void Init(::NRadEngine::CAllocator &, ::NRadEngine::EDescriptorType, unsigned int, unsigned int, const char *);
    void Shutdown();
    unsigned int Initialized() const;
};
}
static_assert(sizeof(::NRadEngine::SGDescriptorHeap) == 32, "sizeof NRadEngine::SGDescriptorHeap");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, cpustart) == 0, "offsetof NRadEngine::SGDescriptorHeap::cpustart");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, gpustart) == 8, "offsetof NRadEngine::SGDescriptorHeap::gpustart");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, descriptorsize) == 16, "offsetof NRadEngine::SGDescriptorHeap::descriptorsize");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, numdescriptors) == 20, "offsetof NRadEngine::SGDescriptorHeap::numdescriptors");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, shadervisible) == 24, "offsetof NRadEngine::SGDescriptorHeap::shadervisible");
static_assert(offsetof(::NRadEngine::SGDescriptorHeap, descriptortype) == 28, "offsetof NRadEngine::SGDescriptorHeap::descriptortype");
namespace NRadEngine {
inline SGRenderTarget::SGRenderTarget() { data = 0; }
inline SGRenderTarget::SGRenderTarget(::ID3D11RenderTargetView *view) { data = view; }
}
namespace NRadEngine {
inline SGDepthTarget::SGDepthTarget() { data = 0; }
}

namespace NRadEngine {
inline SGDepthTargetData::SGDepthTargetData() { data = 0; }
}

namespace NRadEngine {
inline void SGThreadContext::InvalidateCachedState() {
    for (unsigned __int64 i = 0; i < 9; ++i) {
        vscbuffers[i] = 0;
        pscbuffers[i] = 0;
    }
}
}

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11Buffer>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11ShaderResourceView>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11UnorderedAccessView>::SGOpaqueBase() : data(0) {}
}

namespace NRadEngine {
inline unsigned int SGOpaqueBase<::ID3D11UnorderedAccessView>::IsNull() const { return data == 0; }
inline const SGTexture &SGTextureData::Texture() const { return texture; }
inline SGTextureData::SGTextureData() {}
}

namespace NRadEngine {
inline SGDepthTargetData::SGDepthTargetData(::ID3D11DepthStencilView *p) { data = p; }
inline SGTextureData::SGTextureData(::ID3D11ShaderResourceView *p) { texture.data = p; }
}

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11RenderTargetView>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11Texture2D>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11BlendState>::SGOpaqueBase() : data(0) {}
inline unsigned int SGOpaqueBase<::ID3D11ShaderResourceView>::IsNull() const { return data == 0; }
inline unsigned int SGTextureData::IsNull() const { return texture.IsNull(); }
}

namespace NRadEngine {
inline void SGGPUFence::Initialize(CAllocator &, unsigned __int64, const char *) { initialized = 1; }
inline void SGGPUFence::Shutdown() { initialized = 0; }
}

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11DeviceContext>::SGOpaqueBase() : data(nullptr) {}
}

namespace NRadEngine {
inline unsigned int SGOpaqueBase<::ID3D11Texture2D>::IsNull() const { return data == 0; }
inline unsigned int SGRenderTarget::IsNull() const { return data == 0; }
}

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11PixelShader>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11VertexShader>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11HullShader>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11DomainShader>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11GeometryShader>::SGOpaqueBase() : data(0) {}
inline unsigned int SGOpaqueBase<::ID3D11PixelShader>::IsNull() const { return data == 0; }
inline unsigned int SGOpaqueBase<::ID3D11PixelShader>::operator!=(const SGOpaqueBase<::ID3D11PixelShader> &rhs) { return data != rhs.data; }
inline unsigned int SGOpaqueBase<::ID3D11RenderTargetView>::operator!=(const SGOpaqueBase<::ID3D11RenderTargetView> &rhs) { return data != rhs.data; }
inline unsigned int SGOpaqueBase<::ID3D11VertexShader>::operator!=(const SGOpaqueBase<::ID3D11VertexShader> &rhs) { return data != rhs.data; }
inline unsigned int SGOpaqueBase<::ID3D11ShaderResourceView>::operator!=(const SGOpaqueBase<::ID3D11ShaderResourceView> &rhs) { return data != rhs.data; }
}

namespace NRadEngine {
inline SGOpaqueBase<::IDXGISwapChain>::SGOpaqueBase() : data(0) {}
inline SGOpaqueBase<::ID3D11DepthStencilView>::SGOpaqueBase() : data(0) {}
}

inline const ::NRadEngine::SGDepthTarget &NRadEngine::SGDepthTargetData::DepthTarget() const { return *this; }

namespace NRadEngine { inline unsigned int SGOpaqueBase<::IDXGISwapChain>::IsNull() const { return data == nullptr; } }

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11RasterizerState>::SGOpaqueBase() : data(0) {}
}

namespace NRadEngine {
inline SGOpaqueBase<::ID3D11SamplerState>::SGOpaqueBase() : data(0) {}
inline SGSamplerState::SGSamplerState() { data = 0; }
}

inline void NRadEngine::SGThreadContext::Shutdown() {}
