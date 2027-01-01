#include "gs/cgrawinterface_win7.h"
#include "gs/cgrawinterface.h"
#include "gs/gstypes_win7.h"
#include <windows.h>
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgstatecache_win7.h"
#include "gs/gstypes.h"
#include "profile/ctimer.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgrenderconfig.h"

namespace NRadEngine {
static unsigned int initcounts[8] = {0};
extern CGSContext gContext;
const char *DxLookupError(long);

int CGRawInterface::Initialize()
{
    RAD_RETURN_ON_ERROR(InitCommon());

    D3D11_SAMPLER_DESC desc;
    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.MipLODBias = 0.0f;
    desc.MaxAnisotropy = 1;
    desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    desc.BorderColor[0] = desc.BorderColor[1] = desc.BorderColor[2] = desc.BorderColor[3] = 0.0f;
    desc.MinLOD = 0.0f;
    desc.MaxLOD = D3D11_FLOAT32_MAX;

    ID3D11SamplerState *state = nullptr;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 92, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearclamp.data = state;

    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 96, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    pointclamp.data = state;

    desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 102, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    pointwrap.data = state;

    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 106, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearwrap.data = state;

    desc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 112, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearborder.data = state;

    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_POINT;
    desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 120, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    shadowcompare.data = state;
    return 0;
}
}

namespace NRadEngine {
int CGRawInterface::Shutdown()
{
    RAD_RETURN_ON_ERROR(ShutdownCommon());
    if (linearclamp.data) {
        linearclamp.data->Release();
        linearclamp.data = nullptr;
    }
    if (linearwrap.data) {
        linearwrap.data->Release();
        linearwrap.data = nullptr;
    }
    if (linearborder.data) {
        linearborder.data->Release();
        linearborder.data = nullptr;
    }
    if (pointclamp.data) {
        pointclamp.data->Release();
        pointclamp.data = nullptr;
    }
    if (pointwrap.data) {
        pointwrap.data->Release();
        pointwrap.data = nullptr;
    }
    if (shadowcompare.data) {
        shadowcompare.data->Release();
        shadowcompare.data = nullptr;
    }
    return 0;
}
}
namespace NRadEngine {
int CGRawInterface::InitializeResources() { return 0; }
}
namespace NRadEngine {
int CGRawInterface::ShutdownResources() { return 0; }
}
namespace NRadEngine {
void CGRawInterface::DeferredFreeAllocations(unsigned int) {}
}

namespace NRadEngine {
int CGRawInterface::CreateVertexShader(void *header, unsigned __int64 headersize, void *, unsigned __int64, const char *, unsigned int, SGVertexShader &shader)
{
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateVertexShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 199, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateVertexShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    shader.vsbytecode = header;
    shader.bytecodesize = (unsigned int)headersize;
    return 0;
}
}

namespace NRadEngine {
int CGRawInterface::CreateHullShader(void *header, unsigned __int64 headersize, void *, unsigned __int64, const char *, unsigned int, SGHullShader &shader)
{
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateHullShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 213, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateHullShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
}

namespace NRadEngine {
int CGRawInterface::CreateDomainShader(void *header, unsigned __int64 headersize, void *, unsigned __int64, const char *, unsigned int, SGDomainShader &shader)
{
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateDomainShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 224, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateDomainShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
}

namespace NRadEngine {
int CGRawInterface::CreateGeometryShader(void *header, unsigned __int64 headersize, void *, unsigned __int64, const char *, unsigned int, SGGeometryShader &shader)
{
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateGeometryShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 235, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateGeometryShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
}

namespace NRadEngine {
extern "C" int agsDriverExtensionsDX11_BeginUAVOverlap(::AGSContext *);
extern "C" int __cdecl NvAPI_D3D11_BeginUAVOverlap(IUnknown *);
extern "C" int __cdecl NvAPI_D3D11_EndUAVOverlap(IUnknown *);
int CGRawInterface::CreatePixelShader(void *header, unsigned __int64 headersize, void *bytecode, unsigned __int64 bytecodesize, const char *filename, unsigned int apitype, const CTable<unsigned int> &psusagetbl,
    SGPixelShader &shader) {
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreatePixelShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 246, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreatePixelShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
}
namespace NRadEngine {
int CGRawInterface::CreateComputeShader(void *header, unsigned __int64 headersize, void *, unsigned __int64, const char *, unsigned int, SGComputeShader &shader)
{
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateComputeShader(header, headersize, nullptr, &shader.data);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 257, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateComputeShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
}
namespace NRadEngine {
void CGRawInterface::DestroyComputeShader(SGComputeShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyVertexShader(SGVertexShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyHullShader(SGHullShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyDomainShader(SGDomainShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyGeometryShader(SGGeometryShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyPixelShader(SGPixelShader &shader)
{
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
void CGRawInterface::DestroyInputBuffer(SGBufferInput &buffer)
{
    if (buffer.data) { buffer.data->Release(); buffer.data = nullptr; }
}
}

namespace NRadEngine {
SGSamplerState CGRawInterface::GetSampler(const SSamplerData &data) {
    SGSamplerState sampler;
    unsigned __int64 hash = 0;
    sampler.data = CGlobal<CGStateCache>::Instance()->GetSamplerState(data, &hash);
    return sampler;
}
}

namespace NRadEngine {

void CGRawInterface::CreateBlendState(const SGBlendStateDesc &desc, SGBlendState &state)
{
    D3D11_BLEND_DESC blenddesc;
    blenddesc.AlphaToCoverageEnable = desc.alphatocoverage;
    blenddesc.IndependentBlendEnable = desc.seperateblend;
    for (unsigned __int64 i = 0; i < 8; ++i) {
        D3D11_RENDER_TARGET_BLEND_DESC &rt = blenddesc.RenderTarget[i];
        SGRTBlendStateDesc rtblend = desc.rtblends[i];
        rt.BlendEnable = rtblend.enable;
        rt.SrcBlend = (D3D11_BLEND)kBlendFunc[rtblend.colorsrcop];
        rt.DestBlend = (D3D11_BLEND)kBlendFunc[rtblend.colordestop];
        rt.BlendOp = (D3D11_BLEND_OP)kBlendEq[rtblend.coloreq];
        rt.SrcBlendAlpha = (D3D11_BLEND)kBlendFunc[rtblend.alphasrcop];
        rt.DestBlendAlpha = (D3D11_BLEND)kBlendFunc[rtblend.alphadestop];
        rt.BlendOpAlpha = (D3D11_BLEND_OP)kBlendEq[rtblend.alphaeq];
        rt.RenderTargetWriteMask = (UINT8)rtblend.colorwritemask;
    }
    gContext.device->CreateBlendState(&blenddesc, &state.data);
}
}
namespace NRadEngine {
void CGRawInterface::DestroyBlendState(SGBlendState &state)
{
    if (state.data) { state.data->Release(); state.data = nullptr; }
}
}

namespace NRadEngine {
void SetInputLayout(SGThreadContext &, ::ID3D11InputLayout *);
void SetIndices(SGThreadContext &, ::ID3D11Buffer *, unsigned);
void ClearVertexBuffers(SGThreadContext &);
void SetPrimitiveTopology(SGThreadContext &, unsigned);
void CGRawInterface::UnbindIAResources(SGThreadContext &ctx) {
    SetInputLayout(ctx, nullptr);
    SetIndices(ctx, nullptr, 0x39);
    ClearVertexBuffers(ctx);
    SetPrimitiveTopology(ctx, 0);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindRenderTargets(SGThreadContext &context, unsigned int count)
{
    ID3D11RenderTargetView *views[8] = {};
    context.data->OMSetRenderTargets(count, views, nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetRenderTarget(SGThreadContext &context, const SGRenderTarget &target)
{
    ID3D11RenderTargetView *views[1] = { target.data };
    context.data->OMSetRenderTargets(1, views, nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetRenderTargets(SGThreadContext &context, const SGRenderTarget &target0, const SGRenderTarget &target1)
{
    ID3D11RenderTargetView *views[2] = { target0.data, target1.data };
    context.data->OMSetRenderTargets(2, views, nullptr);
}
void CGRawInterface::SetRenderTargets(SGThreadContext &context, const SGRenderTarget *targets, unsigned int count, const SGDepthTarget &depth)
{
    ID3D11RenderTargetView *views[8] = {};
    for (unsigned int i = 0; i < count; ++i) views[i] = targets[i].data;
    context.data->OMSetRenderTargets(count, views, depth.data);
}
void CGRawInterface::SetAppendConsumeOffset(::NRadEngine::CGSComputeContext &, ::NRadEngine::EAppendConsumeOffset) {}
void CGRawInterface::UnbindCSOutputs(SGThreadContext &context, unsigned int count)
{
    ID3D11UnorderedAccessView *views[8] = {};
    context.data->CSSetUnorderedAccessViews(0, count, views, nullptr);
}
void CGRawInterface::UnbindCSOutputs(CGSComputeContext &context, unsigned int count)
{
    ID3D11UnorderedAccessView *views[8] = {};
    context.data->CSSetUnorderedAccessViews(0, count, views, nullptr);
}
void CGRawInterface::UnbindCSInputs(SGThreadContext &context, unsigned int num)
{
    CGRawInterfaceWin::UnbindCSInputs(context.data, num);
}
void CGRawInterface::UnbindCSInputs(CGSComputeContext &context, unsigned int num)
{
    CGRawInterfaceWin::UnbindCSInputs(context.data, num);
}
void CGRawInterface::SetCSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->CSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->CSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetCSOutputTextures(SGThreadContext &context, const SGTextureOutput &a0, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[1] = { a0.data };
    context.data->CSSetUnorderedAccessViews(startslot, 1, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(SGThreadContext &context, const SGTextureOutput &a0, const SGTextureOutput &a1, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(CGSComputeContext &context, const SGTextureOutput &a0, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[1] = { a0.data };
    context.data->CSSetUnorderedAccessViews(startslot, 1, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(CGSComputeContext &context, SGTextureOutput *uavs, unsigned int count, unsigned int startslot)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &buffer, unsigned int slot, unsigned int clearcounts) {
    ID3D11UnorderedAccessView *uav = buffer.data;
    context.data->CSSetUnorderedAccessViews(slot, 1, &uav, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetUnorderedAccessViews(startslot, 3, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, SGBufferOutput *uavs, unsigned int count, unsigned int startslot, unsigned int clearcounts)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), clearcounts ? initcounts : nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &buffer, unsigned int slot, unsigned int resetcounter) {
    ID3D11UnorderedAccessView *uav = buffer.data;
    const unsigned int *counts = resetcounter ? initcounts : 0;
    context.data->CSSetUnorderedAccessViews(slot, 1, &uav, counts);
}
}
namespace NRadEngine {
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetUnorderedAccessViews(startslot, 3, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, const SGBufferOutput &a3, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[4] = { a0.data, a1.data, a2.data, a3.data };
    context.data->CSSetUnorderedAccessViews(startslot, 4, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, const SGBufferOutput &a3, const SGBufferOutput &a4, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->CSSetUnorderedAccessViews(startslot, 5, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, SGBufferOutput *uavs, unsigned int count, unsigned int startslot, unsigned int clearcounts)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSSamplers(SGThreadContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->CSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetCSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetSamplers(startslot, 3, samplers);
}
void CGRawInterface::SetCSSamplers(CGSComputeContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->CSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetCSSamplers(CGSComputeContext &context, const SGSamplerState &a0, const SGSamplerState &a1, unsigned int startslot)
{
    ID3D11SamplerState *samplers[2] = { a0.data, a1.data };
    context.data->CSSetSamplers(startslot, 2, samplers);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->VSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->VSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
    context.data->VSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->VSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->VSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->VSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->VSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetVSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->VSSetSamplers(startslot, 3, samplers);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindVSInputs(SGThreadContext &context, unsigned int count, unsigned int, unsigned int) {
    ID3D11ShaderResourceView *views[116] = {};
    context.data->VSSetShaderResources(0, count, views);
}
}
namespace NRadEngine {
void CGRawInterface::SetHSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->HSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::UnbindHSInputs(SGThreadContext &context, unsigned int count)
{
    ID3D11ShaderResourceView *views[116] = {};
    context.data->HSSetShaderResources(0, count, views);
}
void CGRawInterface::SetDSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->DSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetDSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->DSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetDSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot, unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->DSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetDSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot, unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->DSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetDSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->DSSetSamplers(startslot, 3, samplers);
}
void CGRawInterface::UnbindDSInputs(SGThreadContext &context, unsigned int count, unsigned int )
{
    ID3D11ShaderResourceView *views[116] = {};
    context.data->DSSetShaderResources(0, count, views);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->PSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->PSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
    context.data->PSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->PSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, SGTexture *srvs, unsigned int count, unsigned int startslot)
{
    context.data->PSSetShaderResources(startslot, count, reinterpret_cast<ID3D11ShaderResourceView **>(srvs));
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
    context.data->PSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
    context.data->PSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->PSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetPSSamplers(SGThreadContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->PSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetPSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->PSSetSamplers(startslot, 3, samplers);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindPSInputs(SGThreadContext &context, unsigned int count) {
    ID3D11ShaderResourceView *views[116] = {};
    context.data->PSSetShaderResources(0, count, views);
}
}
namespace NRadEngine {
void CGRawInterface::SetComputeShader(SGThreadContext &context, const SGComputeShader &shader)
{
    context.data->CSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetComputeShader(CGSComputeContext &context, const SGComputeShader &shader)
{
    context.data->CSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetVertexShader(SGThreadContext &context, const SGVertexShader &shader)
{
    context.data->VSSetShader(shader.data, nullptr, 0);
}
}

namespace NRadEngine {
void CGRawInterface::SetTessellationShaders(SGThreadContext &context, const SGVertexShader &vs, const SGHullShader &hs, const SGDomainShader &ds, unsigned int) {
    context.data->VSSetShader(vs.data, nullptr, 0);
    context.data->HSSetShader(hs.data, nullptr, 0);
    context.data->DSSetShader(ds.data, nullptr, 0);
}
}
namespace NRadEngine {
void CGRawInterface::SetGeometryShader(SGThreadContext &context, const SGGeometryShader &shader)
{
    context.data->GSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetPixelShader(SGThreadContext &context, const SGPixelShader &shader)
{
    context.data->PSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::UnbindVertexShader(SGThreadContext &context, unsigned int )
{
    context.data->VSSetShader(nullptr, nullptr, 0);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindTessellationShaders(SGThreadContext &context) {
    context.data->VSSetShader(nullptr, nullptr, 0);
    context.data->HSSetShader(nullptr, nullptr, 0);
    context.data->DSSetShader(nullptr, nullptr, 0);
}
}
namespace NRadEngine {
void CGRawInterface::UnbindGeometryShader(SGThreadContext &context)
{
    context.data->GSSetShader(nullptr, nullptr, 0);
}
void CGRawInterface::UnbindPixelShader(SGThreadContext &context)
{
    context.data->PSSetShader(nullptr, nullptr, 0);
}
void CGRawInterface::Dispatch(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int z)
{
    context.data->Dispatch(x, y, z);
}
void CGRawInterface::Dispatch(CGSComputeContext &context, unsigned int x, unsigned int y, unsigned int z)
{
    context.data->Dispatch(x, y, z);
}
void CGRawInterface::DispatchIndirect(SGThreadContext &context, const SGIndirectArgs &args, unsigned int offset)
{
    context.data->DispatchIndirect(args.data, offset);
}
void CGRawInterface::DispatchIndirect(CGSComputeContext &context, const SGIndirectArgs &args, unsigned int offset)
{
    context.data->DispatchIndirect(args.data, offset);
}
void CGRawInterface::SetBlendState(SGThreadContext &context, SGBlendState &state, const C4Vector &factor)
{
    if (!context.blendstatelocked) {
        const float blendfactor[4] = { factor.x, factor.y, factor.z, factor.w };
        context.data->OMSetBlendState(state.data, blendfactor, 0xffffffff);
    }
}
}

namespace NRadEngine {
void CGRawInterface::SetViewport(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int width, unsigned int height, float zmin, float zmax) {
    D3D11_VIEWPORT viewport = { (float)x, (float)y, (float)width, (float)height, zmin, zmax };
    context.data->RSSetViewports(1, &viewport);
    D3D11_RECT rect = { (LONG)x, (LONG)y, (LONG)(x + width), (LONG)(y + height) };
    context.data->RSSetScissorRects(1, &rect);
}
}
namespace NRadEngine {
void CGRawInterface::SetScissor(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
{
    D3D11_RECT rect = { (LONG)x, (LONG)y, (LONG)(x + width), (LONG)(y + height) };
    context.data->RSSetScissorRects(1, &rect);
}
void CGRawInterface::SetPrimitiveType(SGThreadContext &context, EPrimType type)
{
    SetPrimitiveTopology(context, kPrimType[type]);
}
}

namespace NRadEngine {
void CGRawInterface::SetActiveShaderStages(::NRadEngine::SGThreadContext &, unsigned int, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::ClearRenderTarget(SGThreadContext &context, const SGRenderTarget &target, const C4Vector &color)
{
    const float clearcolor[4] = { color.x, color.y, color.z, color.w };
    context.data->ClearRenderTargetView(target.data, clearcolor);
}
}

namespace NRadEngine {
void CGRawInterface::GenerateMips(SGThreadContext &context, const SGTextureData &texture) { context.data->GenerateMips(texture.texture.data); }
}

namespace NRadEngine {
void CGRawInterface::CopyToReadbackTexture(SGThreadContext &context, SGReadbackTexture2D &dst, const SGRenderTarget &src)
{
    ID3D11Resource *resource = nullptr;
    src.data->GetResource(&resource);
    context.data->CopyResource(dst.data, resource);
    resource->Release();
}
}

namespace NRadEngine {
void CGRawInterface::CopyToReadbackBuffer(CGSComputeContext &context, SGReadbackBuffer &dst, const SGBuffer &src)
{
    context.data->CopyResource(dst.data, src.data);
}
}
namespace NRadEngine {
void CGRawInterface::CopyAppendBufferCount(SGThreadContext &context, const SGBuffer &dst, const SGBufferOutput &src, unsigned int offset, unsigned int, EShaderType)
{
    context.data->CopyStructureCount(dst.data, offset, src.data);
}
}
namespace NRadEngine {
void CGRawInterface::CopyAppendBufferCount(CGSComputeContext &context, const SGIndirectArgs &dst, const SGBufferOutput &src, unsigned int offset, unsigned int )
{
    context.data->CopyStructureCount(dst.data, offset, src.data);
}
}
namespace NRadEngine {
void CGRawInterface::StoreAppendBufferCount(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::CopyRenderTarget(SGThreadContext &context, const SGRenderTarget &dst, const SGRenderTarget &src, unsigned int) {
    ID3D11Resource *srcres = nullptr;
    src.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
}
namespace NRadEngine {
void CGRawInterface::CopyDepthTarget(SGThreadContext &context, const SGDepthTarget &dst, const SGDepthTarget &src, unsigned int) {
    ID3D11Resource *srcres = nullptr;
    src.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
}

namespace NRadEngine {
void CGRawInterface::CopyTexture(SGThreadContext &context, const SGTextureData &dst, const SGTextureData &src, unsigned int) {
    ID3D11Resource *srcres = nullptr;
    src.texture.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.texture.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
}

namespace NRadEngine {
void CGRawInterface::CopyTextureSubresource(CGSComputeContext &context, const SGTextureBuffer &src, const SGTextureData &dst, unsigned __int64 srcslice, unsigned __int64 srcmip, unsigned __int64 dstslice, unsigned __int64 dstmip) {
    ID3D11Resource *dstres = nullptr;
    dst.texture.data->GetResource(&dstres);
    D3D11_TEXTURE2D_DESC srcdesc;
    src.data->GetDesc(&srcdesc);
    D3D11_TEXTURE2D_DESC dstdesc;
    static_cast<ID3D11Texture2D *>(dstres)->GetDesc(&dstdesc);
    context.data->CopySubresourceRegion(dstres, D3D11CalcSubresource((unsigned int)dstmip, (unsigned int)dstslice, dstdesc.MipLevels), 0, 0, 0, src.data,
                                        D3D11CalcSubresource((unsigned int)srcmip, (unsigned int)srcslice, srcdesc.MipLevels), nullptr);
    dstres->Release();
}
}

namespace NRadEngine {
void CGRawInterface::ResolveRenderTarget(SGThreadContext &context, const SGRenderTarget &dst, const SGRenderTarget &src, ETextureFormat format, unsigned int, unsigned int) {
    ID3D11RenderTargetView *srcview = src.data;
    ID3D11Resource *dstres = nullptr;
    ID3D11Resource *srcres = nullptr;
    dst.data->GetResource(&dstres);
    srcview->GetResource(&srcres);
    context.data->ResolveSubresource(srcres, 0, dstres, 0, (DXGI_FORMAT)kTextureFmt[format]);
    if (dstres) {
        dstres->Release();
        dstres = nullptr;
    }
    if (srcres)
        srcres->Release();
}
}
namespace NRadEngine {
void CGRawInterface::ClearBufferOutput(SGThreadContext &context, const SGBufferOutput &output, unsigned int value)
{
    const unsigned int values[4] = { value, value, value, value };
    context.data->ClearUnorderedAccessViewUint(output.data, values);
}
}
namespace NRadEngine {
void CGRawInterface::ClearBufferOutput(CGSComputeContext &context, const SGBufferOutput &output, unsigned int value)
{
    const unsigned int values[4] = { value, value, value, value };
    context.data->ClearUnorderedAccessViewUint(output.data, values);
}
}

namespace NRadEngine {
void CGRawInterface::GetTextureInfo(const SGTextureData &texture, unsigned int &width, unsigned int &height, EEQAASamples &samples)
{
    ID3D11Texture2D *resource = nullptr;
    texture.texture.data->GetResource(reinterpret_cast<ID3D11Resource **>(&resource));
    D3D11_TEXTURE2D_DESC desc;
    resource->GetDesc(&desc);
    width = desc.Width;
    height = desc.Height;
    samples = (EEQAASamples)0;
    if (desc.SampleDesc.Count == 16) samples = (EEQAASamples)4;
    else if (desc.SampleDesc.Count == 8) samples = (EEQAASamples)3;
    else if (desc.SampleDesc.Count == 4) samples = (EEQAASamples)2;
    else if (desc.SampleDesc.Count == 2) samples = (EEQAASamples)1;
    if (resource) resource->Release();
}
}

namespace NRadEngine {
void CGRawInterface::GetRenderTargetInfo(const SGRenderTarget &target, unsigned int &width, unsigned int &height)
{
    if (target.data) {
        ID3D11Texture2D *resource = nullptr;
        target.data->GetResource(reinterpret_cast<ID3D11Resource **>(&resource));
        D3D11_TEXTURE2D_DESC desc;
        resource->GetDesc(&desc);
        width = desc.Width;
        height = desc.Height;
        if (resource) resource->Release();
    }
}
}

namespace NRadEngine {
void CGRawInterface::Draw(SGThreadContext &context, unsigned int vertexcount)
{
    context.data->Draw(vertexcount, 0);
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexed(SGThreadContext &context, unsigned int indexcount, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned __int64 startindex)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
    context.data->DrawIndexed(indexcount, (unsigned int)startindex, 0);
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexedInstanced(SGThreadContext &context, unsigned int indexcount, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned int instancecount, unsigned int startindex)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
    context.data->DrawIndexedInstanced(indexcount, instancecount, startindex, 0, 0);
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndirect(SGThreadContext &context, const SGIndirectArgs &args, unsigned int offset)
{
    context.data->DrawInstancedIndirect(args.data, offset);
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexedIndirect(SGThreadContext &context, const SGIndirectArgs &args, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned __int64 startindex, unsigned int offset)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
    context.data->DrawIndexedInstancedIndirect(args.data, offset);
}
}
namespace NRadEngine {
void CGRawInterface::FlushGPUCaches(::NRadEngine::SGThreadContext &, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncBetweenComputeAndCompute(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncBetweenComputeAndCompute(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &) {}
}
namespace NRadEngine {
void CGRawInterface::BeginIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &) {}
}
namespace NRadEngine {
void CGRawInterface::EndIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginRenderTargets(SGThreadContext &, const SGRenderTarget *, unsigned int) {}
}

namespace NRadEngine {
void CGRawInterface::EndRenderTargets(SGThreadContext &, const SGRenderTarget *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncOnReadbackTexture(const ::NRadEngine::SGReadbackTexture2D &) {}
}
namespace NRadEngine {
void CGRawInterface::DisableAutoSync(SGThreadContext &context) {
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_BeginUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
}
namespace NRadEngine {
void CGRawInterface::DisableAutoSync(CGSComputeContext &context)
{
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_BeginUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
}
namespace NRadEngine {
void CGRawInterface::EnableAutoSync(SGThreadContext &context) {
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_EndUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
}
namespace NRadEngine {
void CGRawInterface::EnableAutoSync(CGSComputeContext &context)
{
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_EndUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
}
namespace NRadEngine {
void CGRawInterface::BeginComputeContext(::NRadEngine::CGSComputeContext &) {}
}
namespace NRadEngine {
void CGRawInterface::SubmitComputeContext(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGS::EComputePipe) {}
}

namespace NRadEngine {
void CGRawInterface::InitTimer(SGTimer &timer)
{
    D3D11_QUERY_DESC desc = { D3D11_QUERY_TIMESTAMP_DISJOINT, 0 };
    gContext.device->CreateQuery(&desc, &timer.disjointquery);
    desc.Query = D3D11_QUERY_TIMESTAMP;
    gContext.device->CreateQuery(&desc, &timer.timestampstart);
    gContext.device->CreateQuery(&desc, &timer.timestampend);
}
}

namespace NRadEngine {
void CGRawInterface::ShutdownTimer(SGTimer &timer)
{
    if (timer.disjointquery) {
        timer.disjointquery->Release();
        timer.disjointquery = nullptr;
        if (timer.timestampstart) { timer.timestampstart->Release(); timer.timestampstart = nullptr; }
        if (timer.timestampend) { timer.timestampend->Release(); timer.timestampend = nullptr; }
    }
}
}

namespace NRadEngine {
void CGRawInterface::BeginTimer(SGThreadContext &context, SGTimer &timer)
{
    context.data->Begin(timer.disjointquery);
    context.data->End(timer.timestampstart);
}
}

namespace NRadEngine {
void CGRawInterface::EndTimer(SGThreadContext &context, SGTimer &timer)
{
    context.data->End(timer.timestampend);
    context.data->End(timer.disjointquery);
}
}

namespace NRadEngine {
float CGRawInterface::GetElapsedTime(SGThreadContext &context, SGTimer &timer)
{
    CTimer watchdog;
    watchdog.RememberMilliSeconds();

    HRESULT res;
    unsigned __int64 starttime = 0;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.timestampstart, &starttime, sizeof(starttime), 0);
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    unsigned __int64 endtime = 0;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.timestampend, &endtime, sizeof(endtime), 0);
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    D3D11_QUERY_DATA_TIMESTAMP_DISJOINT disjointdata;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.disjointquery, &disjointdata, sizeof(disjointdata), 0);
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    if (!disjointdata.Disjoint) {
        const unsigned __int64 delta = endtime - starttime;
        const float frequency = (float)disjointdata.Frequency;
        return (float)delta / frequency * 1000.0f;
    }
    return 0.0f;
}
}
namespace NRadEngine {
void CGRawInterface::DeferredGpuFree(CAllocator &allocator, const void *mem)
{
    if (mem)
        allocator.FreeAligned(mem);
}
}

namespace NRadEngine {
void CGRawInterface::SignalFence(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::SignalFence(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::WaitFenceGPU(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::WaitFenceGPU(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
}

namespace NRadEngine {
void CGRawInterface::WaitFenceCPU(const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
}
namespace NRadEngine {
void CGRawInterface::AliasBarrier(::NRadEngine::SGThreadContext &) {}
}
namespace NRadEngine {
const SGBufferInput &CGRawInterface::NullBufferInput() { static SGBufferInput nullinput; return nullinput; }
}

namespace NRadEngine {
const SGTexture &CGRawInterface::NullTexture() { static SGTexture nullinput; return nullinput; }
}

namespace NRadEngine {
void CGRawInterfaceWin::UnbindCSInputs(ID3D11DeviceContext *context, unsigned int num)
{
    ID3D11ShaderResourceView *srvs[116] = {};
    context->CSSetShaderResources(0, num, srvs);
}
}
