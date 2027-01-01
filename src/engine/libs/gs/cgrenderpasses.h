#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdepthstencilstate.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgfullscreeneffect.h"
#include "engine/libs/gs/cggpulabel.h"
#include "engine/libs/gs/cgrasterizerstate.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/cgrendertargetstate.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/compute/cggaussianblurcs.h"
#include "engine/libs/gs/compute/cgdof.h"
#include "engine/libs/gs/compute/cglensflares.h"
#include "engine/libs/gs/compute/cgresolve.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CGGPUPSystemRenderer; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { struct SGUIRenderData; }
namespace NRadEngine { class CGLensFlares; }
namespace NRadEngine {
class CGRenderComputeBlendShape : public ::NRadEngine::CGRenderPass {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderComputeBlendShape(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderComputeBlendShape();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGRenderComputeBlendShape) == 1192, "sizeof NRadEngine::CGRenderComputeBlendShape");
namespace NRadEngine {
class CGRenderPassPrepass : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> multiresmaskvs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> multiresmaskps;
    ::NRadEngine::CGRenderTargetState uitexrtstate;
    ::NRadEngine::CGBuffer multiresmaskcb;
    unsigned int multiresmaskds;
    unsigned int nobgmultiresmaskds;
    unsigned int outlineds[4];
    ::NRadEngine::CGFullScreenEffect fillnonmsaadepth;
    ::NRadEngine::CGRenderTargetState fillnonmsaadepthrtstate;
    const ::NRadEngine::CGDepthBuffer * nonmsaadepth;
    const ::NRadEngine::CGDepthBuffer * solidtransparentdepth;
    ::NRadEngine::CGRenderTargetState solidtransparentzrtstate;
protected:
    void RenderMultiResMask(::NRadEngine::SGThreadContext &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassPrepass(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassPrepass();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassPrepass) == 4280, "sizeof NRadEngine::CGRenderPassPrepass");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, multiresmaskvs) == 1192, "offsetof NRadEngine::CGRenderPassPrepass::multiresmaskvs");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, multiresmaskps) == 1240, "offsetof NRadEngine::CGRenderPassPrepass::multiresmaskps");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, uitexrtstate) == 1272, "offsetof NRadEngine::CGRenderPassPrepass::uitexrtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, multiresmaskcb) == 1904, "offsetof NRadEngine::CGRenderPassPrepass::multiresmaskcb");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, multiresmaskds) == 1952, "offsetof NRadEngine::CGRenderPassPrepass::multiresmaskds");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, nobgmultiresmaskds) == 1956, "offsetof NRadEngine::CGRenderPassPrepass::nobgmultiresmaskds");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, outlineds) == 1960, "offsetof NRadEngine::CGRenderPassPrepass::outlineds");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, fillnonmsaadepth) == 1976, "offsetof NRadEngine::CGRenderPassPrepass::fillnonmsaadepth");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, fillnonmsaadepthrtstate) == 3000, "offsetof NRadEngine::CGRenderPassPrepass::fillnonmsaadepthrtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, nonmsaadepth) == 3632, "offsetof NRadEngine::CGRenderPassPrepass::nonmsaadepth");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, solidtransparentdepth) == 3640, "offsetof NRadEngine::CGRenderPassPrepass::solidtransparentdepth");
static_assert(offsetof(::NRadEngine::CGRenderPassPrepass, solidtransparentzrtstate) == 3648, "offsetof NRadEngine::CGRenderPassPrepass::solidtransparentzrtstate");
namespace NRadEngine {
class CGRenderPassAltFX : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGDepthStencilState dsstate;
    unsigned int isaltfxcleared;
    ::NRadEngine::SPad<4> padding;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassAltFX(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassAltFX();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassAltFX) == 1272, "sizeof NRadEngine::CGRenderPassAltFX");
static_assert(offsetof(::NRadEngine::CGRenderPassAltFX, dsstate) == 1192, "offsetof NRadEngine::CGRenderPassAltFX::dsstate");
static_assert(offsetof(::NRadEngine::CGRenderPassAltFX, isaltfxcleared) == 1264, "offsetof NRadEngine::CGRenderPassAltFX::isaltfxcleared");
static_assert(offsetof(::NRadEngine::CGRenderPassAltFX, padding) == 1268, "offsetof NRadEngine::CGRenderPassAltFX::padding");
namespace NRadEngine {
class CGRenderPassDecals : public ::NRadEngine::CGRenderPass {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassDecals(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassDecals();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassDecals) == 1192, "sizeof NRadEngine::CGRenderPassDecals");
namespace NRadEngine {
class CGRenderPassShadows : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGDepthStencilState shadowdsstate;
    ::NRadEngine::CGSComputeContext * cctxt;
    ::NRadEngine::CGGPULabel depthrendered[1];
    unsigned int depthsyncindices[1];
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CGRenderTargetState shadowrtstate[1];
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> shadowpassuniforms;
protected:
    void RenderShadowLights(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &);
    void RenderShadows(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned int, const ::NRadEngine::CGLightInstance &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassShadows(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassShadows();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassShadows) == 2168, "sizeof NRadEngine::CGRenderPassShadows");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, shadowdsstate) == 1192, "offsetof NRadEngine::CGRenderPassShadows::shadowdsstate");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, cctxt) == 1264, "offsetof NRadEngine::CGRenderPassShadows::cctxt");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, depthrendered) == 1272, "offsetof NRadEngine::CGRenderPassShadows::depthrendered");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, depthsyncindices) == 1288, "offsetof NRadEngine::CGRenderPassShadows::depthsyncindices");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, padding) == 1292, "offsetof NRadEngine::CGRenderPassShadows::padding");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, shadowrtstate) == 1296, "offsetof NRadEngine::CGRenderPassShadows::shadowrtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassShadows, shadowpassuniforms) == 1928, "offsetof NRadEngine::CGRenderPassShadows::shadowpassuniforms");
namespace NRadEngine {
class CGRenderPassCascadeShadows : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CTable<::NRadEngine::CFlagsT<unsigned __int64,1> > > cullingstrings;
    ::NRadEngine::CGDepthStencilState cascadedsstate;
    ::NRadEngine::CGSComputeContext * cctxt;
    ::NRadEngine::CGRenderTargetState cascadertstate[1];
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> shadowpassuniforms;
protected:
    void RenderCascadeLights(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderCascadeShadows(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, const ::NRadEngine::CGLightInstance &, unsigned __int64, unsigned __int64);
    void CullCascadeBoxes(const ::NRadEngine::CGRenderer &, unsigned __int64, unsigned __int64, unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassCascadeShadows(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassCascadeShadows();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassCascadeShadows) == 2176, "sizeof NRadEngine::CGRenderPassCascadeShadows");
static_assert(offsetof(::NRadEngine::CGRenderPassCascadeShadows, cullingstrings) == 1192, "offsetof NRadEngine::CGRenderPassCascadeShadows::cullingstrings");
static_assert(offsetof(::NRadEngine::CGRenderPassCascadeShadows, cascadedsstate) == 1224, "offsetof NRadEngine::CGRenderPassCascadeShadows::cascadedsstate");
static_assert(offsetof(::NRadEngine::CGRenderPassCascadeShadows, cctxt) == 1296, "offsetof NRadEngine::CGRenderPassCascadeShadows::cctxt");
static_assert(offsetof(::NRadEngine::CGRenderPassCascadeShadows, cascadertstate) == 1304, "offsetof NRadEngine::CGRenderPassCascadeShadows::cascadertstate");
static_assert(offsetof(::NRadEngine::CGRenderPassCascadeShadows, shadowpassuniforms) == 1936, "offsetof NRadEngine::CGRenderPassCascadeShadows::shadowpassuniforms");
namespace NRadEngine {
class CGRenderPassLowresTransparents : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGFullScreenEffect depthdownscale[2];
    ::NRadEngine::CGGPUPSystemRenderer * psysrenderer;
protected:
    void DownscaleDepth(::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassLowresTransparents(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassLowresTransparents();
    virtual int Initialize();
    virtual int Shutdown();
    void SetParticleRenderer(::NRadEngine::CGGPUPSystemRenderer *);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassLowresTransparents) == 3248, "sizeof NRadEngine::CGRenderPassLowresTransparents");
static_assert(offsetof(::NRadEngine::CGRenderPassLowresTransparents, depthdownscale) == 1192, "offsetof NRadEngine::CGRenderPassLowresTransparents::depthdownscale");
static_assert(offsetof(::NRadEngine::CGRenderPassLowresTransparents, psysrenderer) == 3240, "offsetof NRadEngine::CGRenderPassLowresTransparents::psysrenderer");
namespace NRadEngine {
class CGRenderPassMain : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGRenderTargetState skydomertstate;
    ::NRadEngine::CGRenderTargetState velocityrtstate;
    unsigned int depthtestds;
    unsigned int depthequalds;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassMain(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassMain();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
    unsigned int DepthTestState() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassMain) == 2464, "sizeof NRadEngine::CGRenderPassMain");
static_assert(offsetof(::NRadEngine::CGRenderPassMain, skydomertstate) == 1192, "offsetof NRadEngine::CGRenderPassMain::skydomertstate");
static_assert(offsetof(::NRadEngine::CGRenderPassMain, velocityrtstate) == 1824, "offsetof NRadEngine::CGRenderPassMain::velocityrtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassMain, depthtestds) == 2456, "offsetof NRadEngine::CGRenderPassMain::depthtestds");
static_assert(offsetof(::NRadEngine::CGRenderPassMain, depthequalds) == 2460, "offsetof NRadEngine::CGRenderPassMain::depthequalds");
namespace NRadEngine {
class CGRenderPassTransparents : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGRenderTexture * resolvemap;
    ::NRadEngine::CGRenderTexture * refractionmap;
    ::NRadEngine::CGRenderTargetState refractionrtstate;
    ::NRadEngine::CGRenderTargetState uirtstate;
    ::NRadEngine::CGFullScreenEffect composite;
    ::NRadEngine::CGResolve resolve;
    unsigned int depthtestds;
    unsigned int nodepthtestds;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassTransparents(const ::NRadEngine::CPresenceInit &);
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassTransparents) == 4120, "sizeof NRadEngine::CGRenderPassTransparents");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, resolvemap) == 1192, "offsetof NRadEngine::CGRenderPassTransparents::resolvemap");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, refractionmap) == 1200, "offsetof NRadEngine::CGRenderPassTransparents::refractionmap");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, refractionrtstate) == 1208, "offsetof NRadEngine::CGRenderPassTransparents::refractionrtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, uirtstate) == 1840, "offsetof NRadEngine::CGRenderPassTransparents::uirtstate");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, composite) == 2472, "offsetof NRadEngine::CGRenderPassTransparents::composite");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, resolve) == 3496, "offsetof NRadEngine::CGRenderPassTransparents::resolve");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, depthtestds) == 4112, "offsetof NRadEngine::CGRenderPassTransparents::depthtestds");
static_assert(offsetof(::NRadEngine::CGRenderPassTransparents, nodepthtestds) == 4116, "offsetof NRadEngine::CGRenderPassTransparents::nodepthtestds");
namespace NRadEngine {
class CGRenderPassViewport : public ::NRadEngine::CGRenderPass {
public:
    const ::NRadEngine::CGRenderTarget * displaytarget;
    const ::NRadEngine::CGRenderTexture * vptarget;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vpcompositevs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> vpcompositeps[2][2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> clearvrps;
    ::NRadEngine::CGBuffer displaycb;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassViewport(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassViewport();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassViewport) == 1464, "sizeof NRadEngine::CGRenderPassViewport");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, displaytarget) == 1192, "offsetof NRadEngine::CGRenderPassViewport::displaytarget");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, vptarget) == 1200, "offsetof NRadEngine::CGRenderPassViewport::vptarget");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, vpcompositevs) == 1208, "offsetof NRadEngine::CGRenderPassViewport::vpcompositevs");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, vpcompositeps) == 1256, "offsetof NRadEngine::CGRenderPassViewport::vpcompositeps");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, clearvrps) == 1384, "offsetof NRadEngine::CGRenderPassViewport::clearvrps");
static_assert(offsetof(::NRadEngine::CGRenderPassViewport, displaycb) == 1416, "offsetof NRadEngine::CGRenderPassViewport::displaycb");
namespace NRadEngine {
class CGRenderPass2D : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::C2iVector displaysize;
    const ::NRadEngine::CGRenderTarget * displaytarget;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPass2D(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPass2D();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPass2D) == 1208, "sizeof NRadEngine::CGRenderPass2D");
static_assert(offsetof(::NRadEngine::CGRenderPass2D, displaysize) == 1192, "offsetof NRadEngine::CGRenderPass2D::displaysize");
static_assert(offsetof(::NRadEngine::CGRenderPass2D, displaytarget) == 1200, "offsetof NRadEngine::CGRenderPass2D::displaytarget");
namespace NRadEngine {
struct SGIMGUIConstants {
public:
    unsigned int voffset;
    float screenwidth;
    float screenheight;
    float padding_;
    ::NRadEngine::C44Matrix world;
    ::NRadEngine::C44Matrix viewproj[2];
};
}
static_assert(sizeof(::NRadEngine::SGIMGUIConstants) == 208, "sizeof NRadEngine::SGIMGUIConstants");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, voffset) == 0, "offsetof NRadEngine::SGIMGUIConstants::voffset");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, screenwidth) == 4, "offsetof NRadEngine::SGIMGUIConstants::screenwidth");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, screenheight) == 8, "offsetof NRadEngine::SGIMGUIConstants::screenheight");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, padding_) == 12, "offsetof NRadEngine::SGIMGUIConstants::padding_");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, world) == 16, "offsetof NRadEngine::SGIMGUIConstants::world");
static_assert(offsetof(::NRadEngine::SGIMGUIConstants, viewproj) == 80, "offsetof NRadEngine::SGIMGUIConstants::viewproj");
namespace NRadEngine {
struct SGUIRenderData {
public:
    unsigned __int64 maxverts;
    unsigned __int64 maxindices;
    ::NRadEngine::SGIMGUIConstants constants;
    ::NRadEngine::CGBuffer cbuffer;
    ::NRadEngine::CGBuffer vbuffer;
    ::NRadEngine::CGBuffer ibuffer;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vshader;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pshader;
};
}
static_assert(sizeof(::NRadEngine::SGUIRenderData) == 448, "sizeof NRadEngine::SGUIRenderData");
static_assert(offsetof(::NRadEngine::SGUIRenderData, maxverts) == 0, "offsetof NRadEngine::SGUIRenderData::maxverts");
static_assert(offsetof(::NRadEngine::SGUIRenderData, maxindices) == 8, "offsetof NRadEngine::SGUIRenderData::maxindices");
static_assert(offsetof(::NRadEngine::SGUIRenderData, constants) == 16, "offsetof NRadEngine::SGUIRenderData::constants");
static_assert(offsetof(::NRadEngine::SGUIRenderData, cbuffer) == 224, "offsetof NRadEngine::SGUIRenderData::cbuffer");
static_assert(offsetof(::NRadEngine::SGUIRenderData, vbuffer) == 272, "offsetof NRadEngine::SGUIRenderData::vbuffer");
static_assert(offsetof(::NRadEngine::SGUIRenderData, ibuffer) == 320, "offsetof NRadEngine::SGUIRenderData::ibuffer");
static_assert(offsetof(::NRadEngine::SGUIRenderData, vshader) == 368, "offsetof NRadEngine::SGUIRenderData::vshader");
static_assert(offsetof(::NRadEngine::SGUIRenderData, pshader) == 416, "offsetof NRadEngine::SGUIRenderData::pshader");
namespace NRadEngine {
class CGRenderPassDebug2D : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::SGUIRenderData uidata[2];
    ::NRadEngine::C2iVector displaysize;
    const ::NRadEngine::CGRenderTarget * displaytarget;
protected:
    int InitializeDataUI(::NRadEngine::SGUIRenderData &, unsigned __int64, unsigned __int64);
    int ShutdownDataUI(::NRadEngine::SGUIRenderData &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassDebug2D(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassDebug2D();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassDebug2D) == 2104, "sizeof NRadEngine::CGRenderPassDebug2D");
static_assert(offsetof(::NRadEngine::CGRenderPassDebug2D, uidata) == 1192, "offsetof NRadEngine::CGRenderPassDebug2D::uidata");
static_assert(offsetof(::NRadEngine::CGRenderPassDebug2D, displaysize) == 2088, "offsetof NRadEngine::CGRenderPassDebug2D::displaysize");
static_assert(offsetof(::NRadEngine::CGRenderPassDebug2D, displaytarget) == 2096, "offsetof NRadEngine::CGRenderPassDebug2D::displaytarget");
namespace NRadEngine {
class CGRenderPassOutlines : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGFullScreenEffect edgedetect;
    unsigned int depthfailds[4];
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassOutlines(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassOutlines();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void End(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
    static void AddDummyRenderPoolStates();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassOutlines) == 2232, "sizeof NRadEngine::CGRenderPassOutlines");
static_assert(offsetof(::NRadEngine::CGRenderPassOutlines, edgedetect) == 1192, "offsetof NRadEngine::CGRenderPassOutlines::edgedetect");
static_assert(offsetof(::NRadEngine::CGRenderPassOutlines, depthfailds) == 2216, "offsetof NRadEngine::CGRenderPassOutlines::depthfailds");
namespace NRadEngine {
class CGRenderPassFullscreenEffects : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGFullScreenEffect tonemapping;
    ::NRadEngine::CGFullScreenEffect tonemapping_fxaa;
    ::NRadEngine::CGFullScreenEffect bloom;
    ::NRadEngine::CGFullScreenEffect bloomdownscale0;
    ::NRadEngine::CGFullScreenEffect bloomdownscale1;
    ::NRadEngine::CGFullScreenEffect bloomblurh;
    ::NRadEngine::CGFullScreenEffect bloomblurv;
    ::NRadEngine::CGFullScreenEffect bloomupscale0;
    ::NRadEngine::CGFullScreenEffect bloomupscale1;
    ::NRadEngine::CGFullScreenEffect velocitytiles_2;
    ::NRadEngine::CGFullScreenEffect velocitytiles_4;
    ::NRadEngine::CGFullScreenEffect velocitytiles_8;
    ::NRadEngine::CGFullScreenEffect velocitytiles_16;
    ::NRadEngine::CGFullScreenEffect velocitytiles_32;
    ::NRadEngine::CGFullScreenEffect velocityneighbormax;
    ::NRadEngine::CGFullScreenEffect motionblur;
    ::NRadEngine::CGFullScreenEffect motionblurdisabled;
    ::NRadEngine::CGFullScreenEffect fxaa;
    ::NRadEngine::CGGaussianBlurCS bloomblurcs;
    ::NRadEngine::CGDof dof;
    ::NRadEngine::CGFullScreenEffect dofdisabled;
    ::NRadEngine::CGFullScreenEffect flarethreshold;
    ::NRadEngine::CGFullScreenEffect flaredownscale;
    ::NRadEngine::CGFullScreenEffect flareupscale;
    ::NRadEngine::CGLensFlares lensflares;
    ::NRadEngine::CGRenderTexture * flarert;
    ::NRadEngine::CGDepthStencilState dsstate;
    ::NRadEngine::CGRasterizerState cullnone;
    ::NRadEngine::CGRenderTexture * mainpasstexture;
    ::NRadEngine::CGRenderTexture * dofoutput;
protected:
    void RenderBloom(::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    void RenderLowQualityBloom(::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderDOF(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderMotionBlur(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderToneMapping(::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderLensFlares(::NRadEngine::SGThreadContext &, unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CGRenderPassFullscreenEffects(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPassFullscreenEffects();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    virtual int OnResize();
    ::NRadEngine::CGLensFlares & LensFlares();
};
}
static_assert(sizeof(::NRadEngine::CGRenderPassFullscreenEffects) == 28384, "sizeof NRadEngine::CGRenderPassFullscreenEffects");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, tonemapping) == 1192, "offsetof NRadEngine::CGRenderPassFullscreenEffects::tonemapping");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, tonemapping_fxaa) == 2216, "offsetof NRadEngine::CGRenderPassFullscreenEffects::tonemapping_fxaa");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloom) == 3240, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloom");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomdownscale0) == 4264, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomdownscale0");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomdownscale1) == 5288, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomdownscale1");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomblurh) == 6312, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomblurh");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomblurv) == 7336, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomblurv");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomupscale0) == 8360, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomupscale0");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomupscale1) == 9384, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomupscale1");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocitytiles_2) == 10408, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocitytiles_2");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocitytiles_4) == 11432, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocitytiles_4");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocitytiles_8) == 12456, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocitytiles_8");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocitytiles_16) == 13480, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocitytiles_16");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocitytiles_32) == 14504, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocitytiles_32");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, velocityneighbormax) == 15528, "offsetof NRadEngine::CGRenderPassFullscreenEffects::velocityneighbormax");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, motionblur) == 16552, "offsetof NRadEngine::CGRenderPassFullscreenEffects::motionblur");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, motionblurdisabled) == 17576, "offsetof NRadEngine::CGRenderPassFullscreenEffects::motionblurdisabled");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, fxaa) == 18600, "offsetof NRadEngine::CGRenderPassFullscreenEffects::fxaa");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, bloomblurcs) == 19624, "offsetof NRadEngine::CGRenderPassFullscreenEffects::bloomblurcs");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, dof) == 20032, "offsetof NRadEngine::CGRenderPassFullscreenEffects::dof");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, dofdisabled) == 22920, "offsetof NRadEngine::CGRenderPassFullscreenEffects::dofdisabled");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, flarethreshold) == 23944, "offsetof NRadEngine::CGRenderPassFullscreenEffects::flarethreshold");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, flaredownscale) == 24968, "offsetof NRadEngine::CGRenderPassFullscreenEffects::flaredownscale");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, flareupscale) == 25992, "offsetof NRadEngine::CGRenderPassFullscreenEffects::flareupscale");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, lensflares) == 27016, "offsetof NRadEngine::CGRenderPassFullscreenEffects::lensflares");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, flarert) == 28120, "offsetof NRadEngine::CGRenderPassFullscreenEffects::flarert");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, dsstate) == 28128, "offsetof NRadEngine::CGRenderPassFullscreenEffects::dsstate");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, cullnone) == 28200, "offsetof NRadEngine::CGRenderPassFullscreenEffects::cullnone");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, mainpasstexture) == 28368, "offsetof NRadEngine::CGRenderPassFullscreenEffects::mainpasstexture");
static_assert(offsetof(::NRadEngine::CGRenderPassFullscreenEffects, dofoutput) == 28376, "offsetof NRadEngine::CGRenderPassFullscreenEffects::dofoutput");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGRenderPassMain::Identity_() { return RAD_SYM("CGRenderPassMain"); }
}

namespace NRadEngine {
inline void CGRenderPassLowresTransparents::SetParticleRenderer(CGGPUPSystemRenderer *r) { psysrenderer = r; }
}

inline unsigned int NRadEngine::CGRenderPassMain::DepthTestState() const { return depthtestds; }

namespace NRadEngine {
inline void CGRenderComputeBlendShape::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderComputeBlendShape::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderComputeBlendShape::Identity_() { return RAD_SYM("CGRenderComputeBlendShape"); }
inline unsigned int NRadEngine::CGRenderComputeBlendShape::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderComputeBlendShape::Category_() && a1 == ::NRadEngine::CGRenderComputeBlendShape::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderComputeBlendShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPass2D::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPass2D::Identity_() { return RAD_SYM("CGRenderPass2D"); }
inline unsigned int NRadEngine::CGRenderPass2D::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPass2D::Category_() && a1 == ::NRadEngine::CGRenderPass2D::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPass2D::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassAltFX::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassAltFX::Identity_() { return RAD_SYM("CGRenderPassAltFX"); }
inline unsigned int NRadEngine::CGRenderPassAltFX::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassAltFX::Category_() && a1 == ::NRadEngine::CGRenderPassAltFX::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassAltFX::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassCascadeShadows::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassCascadeShadows::Identity_() { return RAD_SYM("CGRenderPassCascadeShadows"); }
inline unsigned int NRadEngine::CGRenderPassCascadeShadows::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassCascadeShadows::Category_() && a1 == ::NRadEngine::CGRenderPassCascadeShadows::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassCascadeShadows::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassDebug2D::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassDebug2D::Identity_() { return RAD_SYM("CGRenderPassDebug2D"); }
inline unsigned int NRadEngine::CGRenderPassDebug2D::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassDebug2D::Category_() && a1 == ::NRadEngine::CGRenderPassDebug2D::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassDebug2D::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassDecals::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassDecals::Identity_() { return RAD_SYM("CGRenderPassDecals"); }
inline unsigned int NRadEngine::CGRenderPassDecals::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassDecals::Category_() && a1 == ::NRadEngine::CGRenderPassDecals::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassDecals::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassFullscreenEffects::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassFullscreenEffects::Identity_() { return RAD_SYM("CGRenderPassFullscreenEffects"); }
inline unsigned int NRadEngine::CGRenderPassFullscreenEffects::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassFullscreenEffects::Category_() && a1 == ::NRadEngine::CGRenderPassFullscreenEffects::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassFullscreenEffects::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassLowresTransparents::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassLowresTransparents::Identity_() { return RAD_SYM("CGRenderPassLowresTransparents"); }
inline unsigned int NRadEngine::CGRenderPassLowresTransparents::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassLowresTransparents::Category_() && a1 == ::NRadEngine::CGRenderPassLowresTransparents::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassLowresTransparents::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassMain::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline unsigned int NRadEngine::CGRenderPassMain::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassMain::Category_() && a1 == ::NRadEngine::CGRenderPassMain::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassMain::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassOutlines::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassOutlines::Identity_() { return RAD_SYM("CGRenderPassOutlines"); }
inline unsigned int NRadEngine::CGRenderPassOutlines::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassOutlines::Category_() && a1 == ::NRadEngine::CGRenderPassOutlines::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassOutlines::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassPrepass::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassPrepass::Identity_() { return RAD_SYM("CGRenderPassPrepass"); }
inline unsigned int NRadEngine::CGRenderPassPrepass::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassPrepass::Category_() && a1 == ::NRadEngine::CGRenderPassPrepass::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassPrepass::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassShadows::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassShadows::Identity_() { return RAD_SYM("CGRenderPassShadows"); }
inline unsigned int NRadEngine::CGRenderPassShadows::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassShadows::Category_() && a1 == ::NRadEngine::CGRenderPassShadows::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassShadows::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassTransparents::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassTransparents::Identity_() { return RAD_SYM("CGRenderPassTransparents"); }
inline unsigned int NRadEngine::CGRenderPassTransparents::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassTransparents::Category_() && a1 == ::NRadEngine::CGRenderPassTransparents::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassTransparents::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassViewport::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPassViewport::Identity_() { return RAD_SYM("CGRenderPassViewport"); }
inline unsigned int NRadEngine::CGRenderPassViewport::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPassViewport::Category_() && a1 == ::NRadEngine::CGRenderPassViewport::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPassViewport::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
