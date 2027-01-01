#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/gs/cgdrawdata.h"
#include <d3d11.h>
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/cmath.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgvertexbuffer.h"
#include "gs/data/cgvertexformat.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/gs/cgindexbuffer.h"
#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/gs/cgstatecache_win7.h"
#include "engine/libs/gs/cgtables_win7.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgrawinterface.h"

namespace NRadEngine {
static ID3D11Buffer *vtxstreams[4];
static unsigned int vtxoffsets[4];
}

namespace NRadEngine {
void SetVertexBuffers(SGThreadContext &context, ID3D11Buffer *const *const vbs, const unsigned int *const offsets, const unsigned int *const strides)
{
    int minslot = 4;
    int maxslot = -1;
    for (int i = 0; i < 4; ++i) {
        if (vbs[i] != vtxstreams[i] || offsets[i] != vtxoffsets[i]) {
            minslot = CMath::Min(minslot, i);
            maxslot = CMath::Max(maxslot, i);
        }
    }
    if (maxslot > -1) {
        const unsigned int start = minslot;
        const unsigned int count = maxslot - minslot + 1;
        context.data->IASetVertexBuffers(start, count, vbs + start, strides + start, offsets + start);
        for (unsigned __int64 i = 0; i < count; ++i) {
            vtxstreams[i + start] = vbs[i + start];
            vtxoffsets[i + start] = offsets[i + start];
        }
    }
}
}
namespace NRadEngine {
void SetVertexBuffers(SGThreadContext &, ID3D11Buffer *const *, const unsigned int *, const unsigned int *);
}

namespace NRadEngine {
void ClearVertexBuffers(SGThreadContext &context) {
    ID3D11Buffer *vbs[4] = {nullptr};
    unsigned int offsets[4] = {0};
    unsigned int strides[4] = {0};
    SetVertexBuffers(context, vbs, offsets, strides);
}
}

namespace NRadEngine {
static ID3D11InputLayout *currinputlayout;
static ID3D11Buffer *currib;
static unsigned int currprimtopology;

void SetInputLayout(SGThreadContext &context, ID3D11InputLayout *layout)
{
    if (currinputlayout != layout) {
        context.data->IASetInputLayout(layout);
        currinputlayout = layout;
    }
}

void SetIndices(SGThreadContext &context, ID3D11Buffer *ib, unsigned int format)
{
    if (currib != ib) {
        context.data->IASetIndexBuffer(ib, (DXGI_FORMAT)format, 0);
        currib = ib;
    }
}

void SetPrimitiveTopology(SGThreadContext &context, unsigned int topology)
{
    if (currprimtopology != topology) {
        context.data->IASetPrimitiveTopology((D3D11_PRIMITIVE_TOPOLOGY)topology);
        currprimtopology = topology;
    }
}
}

namespace NRadEngine {
void SetStreamOutBuffers(SGThreadContext &context, ID3D11Buffer *const *const buffers, const unsigned int *const offsets, unsigned int count)
{
    context.data->SOSetTargets(count, buffers, offsets);
}
}

namespace NRadEngine {
void CGVertexState::ClearVertexInputs(SGThreadContext& context) {
    for(unsigned i=0;i<57;++i) cachedinputs[i].data=nullptr;
    for(unsigned i=0;i<16;++i) cachedsamplerstates[i].data=nullptr;
    context.data->VSSetShaderResources(0,57,(ID3D11ShaderResourceView**)cachedinputs);
    context.data->VSSetSamplers(0,16,(ID3D11SamplerState**)cachedinputs);
}
}

namespace NRadEngine {
void CGVertexState::SetSamplers(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGSamplerState *samplers)
{
    context.data->VSSetSamplers((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11SamplerState *const *>(samplers));
}
}

namespace NRadEngine {
void CGVertexState::SetShaderInputs(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGShaderInput *inputs)
{
    context.data->VSSetShaderResources((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11ShaderResourceView *const *>(inputs));
}
}

namespace NRadEngine {
void CGHullState::SetSamplers(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGSamplerState *samplers)
{
    context.data->HSSetSamplers((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11SamplerState *const *>(samplers));
}
}

namespace NRadEngine {
void CGHullState::SetShaderInputs(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGShaderInput *inputs)
{
    context.data->HSSetShaderResources((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11ShaderResourceView *const *>(inputs));
}
}

namespace NRadEngine {
void CGDomainState::SetSamplers(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGSamplerState *samplers)
{
    context.data->DSSetSamplers((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11SamplerState *const *>(samplers));
}
}

namespace NRadEngine {
void CGDomainState::SetShaderInputs(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGShaderInput *inputs)
{
    context.data->DSSetShaderResources((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11ShaderResourceView *const *>(inputs));
}
}

namespace NRadEngine {
extern CGSContext gContext;
void CGGeometryState::InitStreamOutData(const SGVertexShader &vshader, const CGVertexBuffer &streamoutvb)
{
    const CGVertexFormat &format = streamoutvb.Format();
    const unsigned int numelements = (unsigned int)format.CountUsed();
    D3D11_SO_DECLARATION_ENTRY soentries[36];
    for (unsigned __int64 i = 0; i < numelements; ++i) {
        CGVertexFormat::SVertexElement elem;
        format.GetElement(i, elem);
        RAD_ASSERT_LOG(elem.type == CGVertexFormat::eF32);
        soentries[i].Stream = elem.stream;
        soentries[i].SemanticName = CGVertexFormat::kUsageSemantics[elem.usage];
        soentries[i].SemanticIndex = elem.slot;
        soentries[i].StartComponent = 0;
        soentries[i].ComponentCount = elem.count;
        soentries[i].OutputSlot = elem.stream;
    }

    unsigned int strides[4];
    for (unsigned __int64 i = 0; i < 4; ++i)
        strides[i] = (unsigned int)format.VertexSize(i);
    sodata.numsobuffers = (unsigned int)format.CountStreams();

    gContext.device->CreateGeometryShaderWithStreamOutput(vshader.vsbytecode, vshader.bytecodesize, soentries, numelements, strides, sodata.numsobuffers,
                                                          D3D11_SO_NO_RASTERIZED_STREAM, nullptr, &gshader.data);

    for (unsigned __int64 i = 0; i < sodata.numsobuffers; ++i) {
        sodata.sobuffers[i] = streamoutvb.RawBuffer(i).data;
        sodata.sobufferoffsets[i] = (unsigned int)streamoutvb.Offset(i);
    }
}
}

namespace NRadEngine {
void CGGeometryState::ApplyStreamOutData() const
{
    SetStreamOutBuffers(CGS::MainThreadContext(), sodata.sobuffers, sodata.sobufferoffsets, sodata.numsobuffers);
}
}

namespace NRadEngine {
void CGGeometryState::ShutdownStreamOutData() { CGRawInterface::DestroyGeometryShader(gshader); }
}

namespace NRadEngine {
void CGGeometryState::SetSamplers(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGSamplerState *samplers)
{
    context.data->GSSetSamplers((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11SamplerState *const *>(samplers));
}
}

namespace NRadEngine {
void CGGeometryState::SetShaderInputs(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGShaderInput *inputs)
{
    context.data->GSSetShaderResources((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11ShaderResourceView *const *>(inputs));
}
}

namespace NRadEngine {
void CGPixelState::ClearPixelShaderInputs(SGThreadContext& context) {
    for(unsigned i=0;i<57;++i) cachedinputs[i].data=nullptr;
    for(unsigned i=0;i<16;++i) cachedsamplerstates[i].data=nullptr;
    context.data->PSSetShaderResources(0,57,(ID3D11ShaderResourceView**)cachedinputs);
    context.data->PSSetSamplers(0,16,(ID3D11SamplerState**)cachedinputs);
}
}

namespace NRadEngine {
void CGPixelState::SetSamplers(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGSamplerState *samplers)
{
    context.data->PSSetSamplers((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11SamplerState *const *>(samplers));
}
}

namespace NRadEngine {
void CGPixelState::SetShaderInputs(SGThreadContext &context, unsigned __int64 startslot, unsigned __int64 count, const SGShaderInput *inputs)
{
    context.data->PSSetShaderResources((unsigned int)startslot, (unsigned int)count, reinterpret_cast<ID3D11ShaderResourceView *const *>(inputs));
}
}
namespace NRadEngine {
int CGDrawData::ExtractPrimData(const CGVertexBuffer &vb, const CGIndexBuffer &ib, EPrimType ptype, const SGRenderStateDesc &rstate, unsigned int createvbtable, unsigned int dynamicvbtable, CAllocator *gpuallocator)
{
    const CGVertexFormat &format = vb.Format();
    for (unsigned __int64 i = 0; i < 4; ++i) {
        drawdata.vbuffers[i] = vb.RawBuffer(i).data;
        drawdata.vtxoffsets[i] = (unsigned int)vb.Offset(i);
        drawdata.vtxstrides[i] = (unsigned int)format.VertexSize(i);
        RAD_ASSERT_LOG(drawdata.vtxstrides[i] != 0);
    }
    drawdata.vtxstart = (unsigned int)vb.StartVertex();
    drawdata.vtxcount = (unsigned int)vb.Count(0);
    if (flags.True(2)) {
        drawdata.ibuffer = ib.RawBuffer()->Internal().data;
        drawdata.ibfmt = ib.ElemSize() == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT;
        drawdata.idxcount = (unsigned int)ib.Count();
        RAD_ASSERT_LOG(drawdata.idxcount != 0);
        drawdata.idxstart = (unsigned int)ib.StartIndex();
    }
    CGlobal<CGStateCache> statecache(nullptr);
    const SGVertexShader &vs = vstate.VertexShader();
    const void *bytecode = vs.vsbytecode;
    const unsigned int bytecodesize = vs.bytecodesize;
    const CSymbol64 assetid = shaderset->PermutationID();
    const unsigned int vsperm = shaderset->ShaderSet().Permutation();
    if (format.CountUsed() > 0) {
        drawdata.inputlayout = statecache->GetInputLayout(format, bytecode, bytecodesize, assetid, vsperm, vs.bytecodehash);
        if (!drawdata.inputlayout)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdata_win7.cpp", 0x160, RAD_SYM("RAD:CODE ERROR"), "Failed to create input layout!");
    } else {
        drawdata.inputlayout = 0;
    }
    if (hstate)
        drawdata.primtype = kTessPrimType[ptype];
    else
        drawdata.primtype = (D3D11_PRIMITIVE_TOPOLOGY)kPrimType[ptype];
    return 0;
}
}
void NRadEngine::CGDrawData::ShutdownPS(::NRadEngine::CAllocator &) {}
namespace NRadEngine {

void CGDrawData::RenderPS(SGThreadContext &context, unsigned int viewportidx, unsigned int instvisidx) const
{
    ID3D11DeviceContext *immcontext = context.data;
    SetInputLayout(context, drawdata.inputlayout);
    SetVertexBuffers(context, drawdata.vbuffers, drawdata.vtxoffsets, drawdata.vtxstrides);
    SetIndices(context, drawdata.ibuffer, drawdata.ibfmt);
    SetPrimitiveTopology(context, drawdata.primtype);

    if (insttype == eIndirect) {
        RAD_ASSERT_LOG(indirect.indirectargs != nullptr);
        const unsigned int argsoffs = indirect.indargsoffs + instvisidx * indirect.indvisstride;
        if (flags.True(2))
            immcontext->DrawIndexedInstancedIndirect(indirect.indirectargs->data, argsoffs);
        else
            immcontext->DrawInstancedIndirect(indirect.indirectargs->data, argsoffs);
        return;
    }

    const unsigned int numinsts = CalcInstanceCount(viewportidx, instvisidx);
    if (numinsts == 0)
        return;
    if (flags.True(2))
        immcontext->DrawIndexedInstanced(drawdata.idxcount, numinsts, drawdata.idxstart, drawdata.vtxstart, 0);
    else
        immcontext->DrawInstanced(drawdata.vtxcount, numinsts, drawdata.vtxstart, 0);
}
}
