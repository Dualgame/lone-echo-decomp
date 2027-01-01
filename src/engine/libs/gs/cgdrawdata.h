#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgindexbuffer.h"
#include "engine/libs/gs/cgvertexbuffer.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CGBoneCache; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine { enum EUpdateFrequency : int; }
namespace NRadEngine { struct SGDrawDataInit; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGShaderInput; }
namespace NRadEngine { struct SGSamplerState; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { class CGVertexBuffer; }
namespace NRadEngine { struct SGGeometryShader; }
namespace NRadEngine { class CGHullState; }
namespace NRadEngine { class CGDomainState; }
namespace NRadEngine { class CGGeometryState; }
namespace NRadEngine { class CGIndexBuffer; }
namespace NRadEngine { enum EPrimType : int; }
namespace NRadEngine { struct SGRenderStateDesc; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLinearAllocator; }
namespace NRadEngine {
struct SGDrawDataInit {
public:
    ::NRadEngine::CGVertexBuffer vb;
    ::NRadEngine::CGIndexBuffer ib;
    ::NRadEngine::CGVertexBuffer streamoutvb;
    const ::NRadEngine::CGMaterial * material;
    const ::NRadEngine::CGShaderSetInstance * shaderset;
    const ::NRadEngine::CGBoneCache * bonecache;
    ::NRadEngine::EPrimType primtype;
    unsigned int permutation;
    unsigned char instanced;
    unsigned char streamout;
    unsigned char indexed;
    unsigned char applyblendstate;
    unsigned char initvbdesc;
    unsigned char stereoinstancing;
    unsigned char dynamicinstancing;
    unsigned char prepassdraw;
    ::NRadEngine::CAllocator * gpuallocator;
    ::NRadEngine::CAllocator * cpuallocator;
    ::NRadEngine::SGRenderStateDesc renderstate;
    SGDrawDataInit()
        : vb(1), ib(), streamoutvb(1), material(nullptr), shaderset(nullptr), bonecache(nullptr), primtype(eTriangles), permutation(0), instanced(0), streamout(0), indexed(1), applyblendstate(0),
          initvbdesc(1), stereoinstancing(0), dynamicinstancing(0), prepassdraw(0), gpuallocator(&CMemoryContext::Gpu()), cpuallocator(CMemoryContext::CurrentPtr()) {}
    void AddPermutation(unsigned int);
    void RemovePermutation(unsigned int);
    void SetPermutation(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SGDrawDataInit) == 848, "sizeof NRadEngine::SGDrawDataInit");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, vb) == 0, "offsetof NRadEngine::SGDrawDataInit::vb");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, ib) == 376, "offsetof NRadEngine::SGDrawDataInit::ib");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, streamoutvb) == 400, "offsetof NRadEngine::SGDrawDataInit::streamoutvb");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, material) == 776, "offsetof NRadEngine::SGDrawDataInit::material");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, shaderset) == 784, "offsetof NRadEngine::SGDrawDataInit::shaderset");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, bonecache) == 792, "offsetof NRadEngine::SGDrawDataInit::bonecache");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, primtype) == 800, "offsetof NRadEngine::SGDrawDataInit::primtype");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, permutation) == 804, "offsetof NRadEngine::SGDrawDataInit::permutation");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, instanced) == 808, "offsetof NRadEngine::SGDrawDataInit::instanced");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, streamout) == 809, "offsetof NRadEngine::SGDrawDataInit::streamout");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, indexed) == 810, "offsetof NRadEngine::SGDrawDataInit::indexed");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, applyblendstate) == 811, "offsetof NRadEngine::SGDrawDataInit::applyblendstate");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, initvbdesc) == 812, "offsetof NRadEngine::SGDrawDataInit::initvbdesc");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, stereoinstancing) == 813, "offsetof NRadEngine::SGDrawDataInit::stereoinstancing");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, dynamicinstancing) == 814, "offsetof NRadEngine::SGDrawDataInit::dynamicinstancing");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, prepassdraw) == 815, "offsetof NRadEngine::SGDrawDataInit::prepassdraw");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, gpuallocator) == 816, "offsetof NRadEngine::SGDrawDataInit::gpuallocator");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, cpuallocator) == 824, "offsetof NRadEngine::SGDrawDataInit::cpuallocator");
static_assert(offsetof(::NRadEngine::SGDrawDataInit, renderstate) == 832, "offsetof NRadEngine::SGDrawDataInit::renderstate");
namespace NRadEngine {
class CGDrawDataBase {
public:
    struct SIndirect;
    struct SInstancedVis;
    struct SInstancedVis {
    public:
        const unsigned int * instcounts;
        const unsigned int * dithercounts;
    };
    struct SIndirect {
    public:
        const ::NRadEngine::SGIndirectArgs * indirectargs;
        unsigned int indargsoffs;
        unsigned int indvisstride;
    };
protected:
    static ::NRadEngine::SGVertexShader cachedvs;
    static ::NRadEngine::SGPixelShader cachedps;
public:
    ::NRadEngine::CGBuffer constantbuffers[4];
    const ::NRadEngine::CGBuffer * globalconstantbuffers[5];
    const ::NRadEngine::CGShaderSetInstance * shaderset;
    union {
        unsigned int numinstances;
        ::NRadEngine::CGDrawDataBase::SInstancedVis instvis;
        ::NRadEngine::CGDrawDataBase::SIndirect indirect;
    };
    unsigned char insttype;
    ::NRadEngine::CFlagsT<unsigned char,1> flags;
    unsigned char numgcbuffers;
    unsigned char numcbuffers;
    unsigned char bindflags[4];
    unsigned char bindglobalflags[5];
    unsigned char padding[7];
    unsigned int permutation;
protected:
    unsigned __int64 AddConstantBuffer(::NRadEngine::EUpdateFrequency, unsigned __int64, unsigned int, void *, unsigned int, ::NRadEngine::CAllocator &);
    unsigned int CalcInstanceCount(unsigned int, unsigned int) const;
public:
    enum EInstanceType : int { eDefault = 0, eInstancedVis = 1, eIndirect = 2 };
    CGDrawDataBase();
    int Initialize(const ::NRadEngine::SGDrawDataInit &);
    int Shutdown();
    unsigned __int64 NumConstantBuffers() const;
    unsigned __int64 NumGlobalConstantBuffers() const;
    void AddGlobalConstantBuffer(const ::NRadEngine::CGBuffer *, unsigned int);
    void OverrideGlobalConstantBuffer(unsigned int, const ::NRadEngine::CGBuffer *);
    void Render(::NRadEngine::SGThreadContext &) const;
    static void ResetCachedState();
    const ::NRadEngine::CGShaderSetInstance * ShaderSet() const;
    ::NRadEngine::CGDrawDataBase::EInstanceType InstanceType() const;
    unsigned int InstanceCount() const;
    const unsigned int * InstanceCounts() const;
    const unsigned int * DitherFadeInstanceCounts() const;
    const ::NRadEngine::SGIndirectArgs & IndirectDrawArgs() const;
    unsigned int IndirectArgsOffset() const;
    unsigned int IndirectArgsVisStride() const;
    unsigned int Permutation() const;
    unsigned int Initialized() const;
    void SetInstanceCount(unsigned int);
    void SetInstanceCounts(const unsigned int *, const unsigned int *);
    void SetIndirectDrawArgs(const ::NRadEngine::SGIndirectArgs &, unsigned int, unsigned int);
    template <class T0> unsigned __int64 AddConstantBuffer(::NRadEngine::CAllocator &, unsigned int, void *, unsigned int);
    template <class T0> void SetConstants(const T0 &, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGDrawDataBase) == 280, "sizeof NRadEngine::CGDrawDataBase");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, constantbuffers) == 0, "offsetof NRadEngine::CGDrawDataBase::constantbuffers");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, globalconstantbuffers) == 192, "offsetof NRadEngine::CGDrawDataBase::globalconstantbuffers");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, shaderset) == 232, "offsetof NRadEngine::CGDrawDataBase::shaderset");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, numinstances) == 240, "offsetof NRadEngine::CGDrawDataBase::numinstances");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, instvis) == 240, "offsetof NRadEngine::CGDrawDataBase::instvis");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, indirect) == 240, "offsetof NRadEngine::CGDrawDataBase::indirect");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, insttype) == 256, "offsetof NRadEngine::CGDrawDataBase::insttype");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, flags) == 257, "offsetof NRadEngine::CGDrawDataBase::flags");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, numgcbuffers) == 258, "offsetof NRadEngine::CGDrawDataBase::numgcbuffers");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, numcbuffers) == 259, "offsetof NRadEngine::CGDrawDataBase::numcbuffers");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, bindflags) == 260, "offsetof NRadEngine::CGDrawDataBase::bindflags");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, bindglobalflags) == 264, "offsetof NRadEngine::CGDrawDataBase::bindglobalflags");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, padding) == 269, "offsetof NRadEngine::CGDrawDataBase::padding");
static_assert(offsetof(::NRadEngine::CGDrawDataBase, permutation) == 276, "offsetof NRadEngine::CGDrawDataBase::permutation");
static_assert(sizeof(::NRadEngine::CGDrawDataBase::SIndirect) == 16, "sizeof NRadEngine::CGDrawDataBase::SIndirect");
static_assert(offsetof(::NRadEngine::CGDrawDataBase::SIndirect, indirectargs) == 0, "offsetof NRadEngine::CGDrawDataBase::SIndirect::indirectargs");
static_assert(offsetof(::NRadEngine::CGDrawDataBase::SIndirect, indargsoffs) == 8, "offsetof NRadEngine::CGDrawDataBase::SIndirect::indargsoffs");
static_assert(offsetof(::NRadEngine::CGDrawDataBase::SIndirect, indvisstride) == 12, "offsetof NRadEngine::CGDrawDataBase::SIndirect::indvisstride");
static_assert(sizeof(::NRadEngine::CGDrawDataBase::SInstancedVis) == 16, "sizeof NRadEngine::CGDrawDataBase::SInstancedVis");
static_assert(offsetof(::NRadEngine::CGDrawDataBase::SInstancedVis, instcounts) == 0, "offsetof NRadEngine::CGDrawDataBase::SInstancedVis::instcounts");
static_assert(offsetof(::NRadEngine::CGDrawDataBase::SInstancedVis, dithercounts) == 8, "offsetof NRadEngine::CGDrawDataBase::SInstancedVis::dithercounts");
namespace NRadEngine {
class CGDrawState {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::SGShaderInput const *> shaderinputs;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGSamplerState> samplerstates;
    CGDrawState();
    ~CGDrawState();
    void OverrideTexture(const ::NRadEngine::SGTexture *, unsigned __int64);
    void OverrideBuffer(const ::NRadEngine::SGBufferInput *, unsigned __int64);
    void Shutdown();
    int ExtractInputs(const ::NRadEngine::CGShaderSetInstance &, ::NRadEngine::EShaderType, ::NRadEngine::CAllocator *);
    const ::NRadEngine::CSimpleTable<::NRadEngine::SGShaderInput const *> & ShaderInputs() const;
};
}
static_assert(sizeof(::NRadEngine::CGDrawState) == 64, "sizeof NRadEngine::CGDrawState");
static_assert(offsetof(::NRadEngine::CGDrawState, shaderinputs) == 0, "offsetof NRadEngine::CGDrawState::shaderinputs");
static_assert(offsetof(::NRadEngine::CGDrawState, samplerstates) == 32, "offsetof NRadEngine::CGDrawState::samplerstates");
namespace NRadEngine {
class CGVertexState : public ::NRadEngine::CGDrawState {
protected:
    static ::NRadEngine::SGShaderInput cachedinputs[57];
    static ::NRadEngine::SGSamplerState cachedsamplerstates[16];
public:
    ::NRadEngine::SGVertexShader vshader;
    unsigned int skinningenabled;
    unsigned int _pad;
    CGVertexState();
    int Initialize(const ::NRadEngine::CGShaderSetInstance &, const ::NRadEngine::CGBoneCache *, ::NRadEngine::CAllocator *);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    static void ResetCachedState();
    static void ClearVertexInputs(::NRadEngine::SGThreadContext &);
    static void SetSamplers(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGSamplerState *);
    static void SetShaderInputs(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGShaderInput *);
    const ::NRadEngine::SGVertexShader & VertexShader() const;
};
}
static_assert(sizeof(::NRadEngine::CGVertexState) == 96, "sizeof NRadEngine::CGVertexState");
static_assert(offsetof(::NRadEngine::CGVertexState, vshader) == 64, "offsetof NRadEngine::CGVertexState::vshader");
static_assert(offsetof(::NRadEngine::CGVertexState, skinningenabled) == 88, "offsetof NRadEngine::CGVertexState::skinningenabled");
static_assert(offsetof(::NRadEngine::CGVertexState, _pad) == 92, "offsetof NRadEngine::CGVertexState::_pad");
namespace NRadEngine {
class CGHullState : public ::NRadEngine::CGDrawState {
protected:
    static ::NRadEngine::SGShaderInput cachedinputs[57];
    static ::NRadEngine::SGSamplerState cachedsamplerstates[16];
public:
    ::NRadEngine::SGHullShader hshader;
    CGHullState();
    int Initialize(const ::NRadEngine::CGShaderSetInstance &, ::NRadEngine::CAllocator *);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    unsigned int HasHullShader() const;
    static void ResetCachedState();
    static void SetSamplers(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGSamplerState *);
    static void SetShaderInputs(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGShaderInput *);
    const ::NRadEngine::SGHullShader & HullShader() const;
};
}
static_assert(sizeof(::NRadEngine::CGHullState) == 72, "sizeof NRadEngine::CGHullState");
static_assert(offsetof(::NRadEngine::CGHullState, hshader) == 64, "offsetof NRadEngine::CGHullState::hshader");
namespace NRadEngine {
class CGDomainState : public ::NRadEngine::CGDrawState {
protected:
    static ::NRadEngine::SGShaderInput cachedinputs[57];
    static ::NRadEngine::SGSamplerState cachedsamplerstates[16];
public:
    ::NRadEngine::SGDomainShader dshader;
    CGDomainState();
    int Initialize(const ::NRadEngine::CGShaderSetInstance &, ::NRadEngine::CAllocator *);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    unsigned int HasDomainShader() const;
    static void ResetCachedState();
    static void SetSamplers(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGSamplerState *);
    static void SetShaderInputs(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGShaderInput *);
    const ::NRadEngine::SGDomainShader & DomainShader() const;
};
}
static_assert(sizeof(::NRadEngine::CGDomainState) == 72, "sizeof NRadEngine::CGDomainState");
static_assert(offsetof(::NRadEngine::CGDomainState, dshader) == 64, "offsetof NRadEngine::CGDomainState::dshader");
namespace NRadEngine {
class CGGeometryState : public ::NRadEngine::CGDrawState {
protected:
    static ::NRadEngine::SGShaderInput cachedinputs[57];
    static ::NRadEngine::SGSamplerState cachedsamplerstates[16];
public:
    ::NRadEngine::SGGeometryShader gshader;
    ::NRadEngine::SGStreamOutData sodata;
    unsigned int streamout;
    unsigned int _pad;
protected:
    void InitStreamOutData(const ::NRadEngine::SGVertexShader &, const ::NRadEngine::CGVertexBuffer &);
    void ApplyStreamOutData() const;
    void ShutdownStreamOutData();
public:
    CGGeometryState();
    int Initialize(const ::NRadEngine::CGShaderSetInstance &, unsigned int, const ::NRadEngine::SGVertexShader &, const ::NRadEngine::CGVertexBuffer &, ::NRadEngine::CAllocator *);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    unsigned int HasGeometryShader() const;
    static void ResetCachedState();
    static void SetSamplers(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGSamplerState *);
    static void SetShaderInputs(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGShaderInput *);
    const ::NRadEngine::SGGeometryShader & GeometryShader() const;
};
}
static_assert(sizeof(::NRadEngine::CGGeometryState) == 136, "sizeof NRadEngine::CGGeometryState");
static_assert(offsetof(::NRadEngine::CGGeometryState, gshader) == 64, "offsetof NRadEngine::CGGeometryState::gshader");
static_assert(offsetof(::NRadEngine::CGGeometryState, sodata) == 72, "offsetof NRadEngine::CGGeometryState::sodata");
static_assert(offsetof(::NRadEngine::CGGeometryState, streamout) == 128, "offsetof NRadEngine::CGGeometryState::streamout");
static_assert(offsetof(::NRadEngine::CGGeometryState, _pad) == 132, "offsetof NRadEngine::CGGeometryState::_pad");
namespace NRadEngine {
class CGPixelState : public ::NRadEngine::CGDrawState {
protected:
    static ::NRadEngine::SGShaderInput cachedinputs[57];
    static ::NRadEngine::SGSamplerState cachedsamplerstates[16];
public:
    ::NRadEngine::SGPixelShader pshader;
    unsigned int blendmode;
    ::NRadEngine::SPad<4> padding;
protected:
    void SetPixelShaderInputs(::NRadEngine::SGThreadContext &) const;
public:
    CGPixelState();
    ~CGPixelState();
    int Initialize(const ::NRadEngine::CGShaderSetInstance &, const ::NRadEngine::CGMaterial &, unsigned int, ::NRadEngine::CAllocator *);
    void InitEmptyPixelShaderState();
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    static void ClearPixelShaderInputs(::NRadEngine::SGThreadContext &);
    static void ResetCachedState();
    static void SetSamplers(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGSamplerState *);
    static void SetShaderInputs(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64, const ::NRadEngine::SGShaderInput *);
    const ::NRadEngine::SGPixelShader & PixelShader() const;
    unsigned int BlendMode() const;
};
}
static_assert(sizeof(::NRadEngine::CGPixelState) == 80, "sizeof NRadEngine::CGPixelState");
static_assert(offsetof(::NRadEngine::CGPixelState, pshader) == 64, "offsetof NRadEngine::CGPixelState::pshader");
static_assert(offsetof(::NRadEngine::CGPixelState, blendmode) == 72, "offsetof NRadEngine::CGPixelState::blendmode");
static_assert(offsetof(::NRadEngine::CGPixelState, padding) == 76, "offsetof NRadEngine::CGPixelState::padding");
namespace NRadEngine {
class CGDrawData : public ::NRadEngine::CGDrawDataBase {
public:
    ::NRadEngine::CGVertexState vstate;
    ::NRadEngine::CGPixelState pstate;
    ::NRadEngine::CGHullState * hstate;
    ::NRadEngine::CGDomainState * dstate;
    ::NRadEngine::CGGeometryState * gstate;
    ::NRadEngine::CGBuffer matpropbuffer;
    const void * matpropdata;
    unsigned __int64 matpropsize;
    ::NRadEngine::SGDrawData drawdata;
protected:
    int ExtractPrimData(const ::NRadEngine::CGVertexBuffer &, const ::NRadEngine::CGIndexBuffer &, ::NRadEngine::EPrimType, const ::NRadEngine::SGRenderStateDesc &, unsigned int, unsigned int, ::NRadEngine::CAllocator *);
    void ShutdownPS(::NRadEngine::CAllocator &);
    void GetMaterialProperties(const ::NRadEngine::CGMaterial &);
    void RenderPS(::NRadEngine::SGThreadContext &, unsigned int, unsigned int) const;
public:
    CGDrawData();
    int Initialize(const ::NRadEngine::SGDrawDataInit &);
    int Shutdown(::NRadEngine::CAllocator &);
    void OverrideTexture(const ::NRadEngine::SGTexture *, unsigned __int64, ::NRadEngine::EShaderType);
    unsigned int OverrideTexture(const ::NRadEngine::SGTexture *, ::NRadEngine::CSymbol64, ::NRadEngine::EShaderType);
    void OverrideBuffer(const ::NRadEngine::SGBufferInput *, unsigned __int64, ::NRadEngine::EShaderType);
    unsigned int OverrideBuffer(const ::NRadEngine::SGBufferInput *, ::NRadEngine::CSymbol64, ::NRadEngine::EShaderType);
    unsigned __int64 FindOverrideSlot(::NRadEngine::CSymbol64, ::NRadEngine::EShaderType);
    void Render(::NRadEngine::SGThreadContext &, unsigned int, unsigned int) const;
    unsigned __int64 VBDescSize() const;
    void InitializeVBDesc(::NRadEngine::CGVertexBuffer &, ::NRadEngine::CLinearAllocator &);
    unsigned int BlendMode() const;
    unsigned __int64 NumIndices() const;
};
}
static_assert(sizeof(::NRadEngine::CGDrawData) == 648, "sizeof NRadEngine::CGDrawData");
static_assert(offsetof(::NRadEngine::CGDrawData, vstate) == 280, "offsetof NRadEngine::CGDrawData::vstate");
static_assert(offsetof(::NRadEngine::CGDrawData, pstate) == 376, "offsetof NRadEngine::CGDrawData::pstate");
static_assert(offsetof(::NRadEngine::CGDrawData, hstate) == 456, "offsetof NRadEngine::CGDrawData::hstate");
static_assert(offsetof(::NRadEngine::CGDrawData, dstate) == 464, "offsetof NRadEngine::CGDrawData::dstate");
static_assert(offsetof(::NRadEngine::CGDrawData, gstate) == 472, "offsetof NRadEngine::CGDrawData::gstate");
static_assert(offsetof(::NRadEngine::CGDrawData, matpropbuffer) == 480, "offsetof NRadEngine::CGDrawData::matpropbuffer");
static_assert(offsetof(::NRadEngine::CGDrawData, matpropdata) == 528, "offsetof NRadEngine::CGDrawData::matpropdata");
static_assert(offsetof(::NRadEngine::CGDrawData, matpropsize) == 536, "offsetof NRadEngine::CGDrawData::matpropsize");
static_assert(offsetof(::NRadEngine::CGDrawData, drawdata) == 544, "offsetof NRadEngine::CGDrawData::drawdata");
namespace NRadEngine {
class CGDynamicDrawData : public ::NRadEngine::CGDrawData {
public:
    ::NRadEngine::SGRenderStateDesc renderstate;
    int Initialize(const ::NRadEngine::SGDrawDataInit &);
    void UpdateDrawParams(const ::NRadEngine::CGVertexBuffer &, const ::NRadEngine::CGIndexBuffer &, ::NRadEngine::EPrimType);
};
}
static_assert(sizeof(::NRadEngine::CGDynamicDrawData) == 664, "sizeof NRadEngine::CGDynamicDrawData");
static_assert(offsetof(::NRadEngine::CGDynamicDrawData, renderstate) == 648, "offsetof NRadEngine::CGDynamicDrawData::renderstate");
namespace NRadEngine {
inline unsigned int CGDrawDataBase::Initialized() const {
    return flags.True(1);
}
}

inline const ::NRadEngine::SGVertexShader & NRadEngine::CGVertexState::VertexShader() const { return vshader; }
inline const ::NRadEngine::SGHullShader & NRadEngine::CGHullState::HullShader() const { return hshader; }
inline const ::NRadEngine::SGDomainShader & NRadEngine::CGDomainState::DomainShader() const { return dshader; }
inline const ::NRadEngine::SGGeometryShader & NRadEngine::CGGeometryState::GeometryShader() const { return gshader; }

namespace NRadEngine {
template <class T0> unsigned __int64 CGDrawDataBase::AddConstantBuffer(CAllocator &allocator, unsigned int dynamic, void *data, unsigned int bindflags_)
{
    return AddConstantBuffer(T0::frequency, sizeof(T0), dynamic, data, bindflags_, allocator);
}
template <class T0> void CGDrawDataBase::SetConstants(const T0 &data, unsigned __int64 idx)
{
    RAD_ASSERT(idx < numcbuffers);
    constantbuffers[idx].MapAndSetData(&data, sizeof(T0));
}
inline void SGDrawDataInit::AddPermutation(unsigned int a0) { permutation |= a0; }
inline void SGDrawDataInit::RemovePermutation(unsigned int a0) { permutation &= ~a0; }
}

inline unsigned __int64 NRadEngine::CGDrawDataBase::NumGlobalConstantBuffers() const { return numgcbuffers; }

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/gstypes.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline void CGDrawDataBase::SetInstanceCounts(const unsigned int *instcounts, const unsigned int *dithercounts)
{
    insttype = 1;
    instvis.instcounts = instcounts;
    instvis.dithercounts = dithercounts;
}
inline void CGDrawDataBase::SetIndirectDrawArgs(const SGIndirectArgs &args, unsigned int offset, unsigned int visstride)
{
    insttype = 2;
    indirect.indirectargs = &args;
    indirect.indargsoffs = offset;
    indirect.indvisstride = visstride;
}
}

inline void NRadEngine::CGDrawDataBase::SetInstanceCount(unsigned int count) {
    insttype = 0;
    numinstances = count;
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGDomainState::CGDomainState() {}
inline NRadEngine::CGGeometryState::CGGeometryState() : streamout(0), _pad(0) {}
inline NRadEngine::CGHullState::CGHullState() {}
inline NRadEngine::CGPixelState::CGPixelState() : blendmode(0xffffffff) {}
inline NRadEngine::CGVertexState::CGVertexState() : skinningenabled(0), _pad(0) {}

inline void NRadEngine::CGDrawData::InitializeVBDesc(::NRadEngine::CGVertexBuffer &, ::NRadEngine::CLinearAllocator &) {}
inline unsigned __int64 NRadEngine::CGDrawData::VBDescSize() const { return 0; }
inline void NRadEngine::CGDrawState::Shutdown() {}
inline unsigned int NRadEngine::CGPixelState::BlendMode() const { return blendmode; }
inline const ::NRadEngine::SGPixelShader & NRadEngine::CGPixelState::PixelShader() const { return pshader; }
inline void NRadEngine::SGDrawDataInit::SetPermutation(unsigned int a0) { permutation = a0; }
