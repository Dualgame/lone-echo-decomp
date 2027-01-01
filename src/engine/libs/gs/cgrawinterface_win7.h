#pragma once

struct ID3D11Device;
struct ID3D11ComputeShader;
struct ID3D11VertexShader;
struct ID3D11GeometryShader;
struct ID3D11DomainShader;
struct ID3D11HullShader;
struct ID3D11PixelShader;
struct ID3D11DeviceContext;
struct ID3D11Buffer;
namespace NRadEngine { struct SGTexture; }
struct ID3D11UnorderedAccessView;
namespace NRadEngine { struct SGSamplerState; }
struct ID3D11ShaderResourceView;
namespace NRadEngine {
class CGRawInterfaceWin {
public:
    static int LoadComputeShader(::ID3D11Device *, const char *, ::ID3D11ComputeShader * &);
    static int LoadVertexShader(::ID3D11Device *, const char *, ::ID3D11VertexShader * &);
    static int LoadGeometryShader(::ID3D11Device *, const char *, ::ID3D11GeometryShader * &);
    static int LoadDomainShader(::ID3D11Device *, const char *, ::ID3D11DomainShader * &);
    static int LoadHullShader(::ID3D11Device *, const char *, ::ID3D11HullShader * &);
    static int LoadPixelShader(::ID3D11Device *, const char *, ::ID3D11PixelShader * &);
    static void UnbindRenderTargets(::ID3D11DeviceContext *, unsigned int);
    static void UnbindCSInputs(::ID3D11DeviceContext *, unsigned int);
    static void UnbindCSOutputs(::ID3D11DeviceContext *, unsigned int);
    static void SetCSConstantBuffer(::ID3D11DeviceContext *, ::ID3D11Buffer *, unsigned __int64);
    static void SetCSInputs(::ID3D11DeviceContext *, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &);
    static void SetCSOutputs(::ID3D11DeviceContext *, ::ID3D11UnorderedAccessView *, ::ID3D11UnorderedAccessView *, ::ID3D11UnorderedAccessView *, ::ID3D11UnorderedAccessView *, unsigned int);
    static void SetCSSamplers(::ID3D11DeviceContext *, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &);
    static int CreateConstantBuffer(::ID3D11Buffer * &, unsigned __int64);
    static int CreateDebugReadBackBuffer(::ID3D11Buffer * &, unsigned __int64);
    static int CreateRawBuffer(unsigned int, unsigned int, ::ID3D11Buffer * &, ::ID3D11ShaderResourceView * &, ::ID3D11UnorderedAccessView * &);
    static int CreateRawBuffer(unsigned int, ::ID3D11ShaderResourceView * &, ::ID3D11UnorderedAccessView * &);
    static int CreateRawBuffer(unsigned int, ::ID3D11UnorderedAccessView * &);
    static void DestroyRawBuffer(::ID3D11UnorderedAccessView * &);
    static void DestroyRawBuffer(::ID3D11ShaderResourceView * &);
    static void BeginUAVOverlap(::ID3D11DeviceContext *);
    static void EndUAVOverlap(::ID3D11DeviceContext *);
};
}
static_assert(sizeof(::NRadEngine::CGRawInterfaceWin) == 1, "sizeof NRadEngine::CGRawInterfaceWin");
