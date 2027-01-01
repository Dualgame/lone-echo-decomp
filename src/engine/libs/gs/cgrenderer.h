#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrenderpool.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cguirenderer.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CFixedTable64; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CGSystemSurface; }
namespace NRadEngine { class CGRenderPass; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CGRenderPool; }
namespace NRadEngine { class CGRenderUniformsContext; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SGDisplay; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum ECaptureFormat : int; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CGUIRenderer; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { enum ERenderView : int; }
namespace NRadEngine { struct SGPerViewUniforms; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { enum EMeshOutlineMode : unsigned int; }
namespace NRadEngine { struct SGRenderStateDesc; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine {
enum ERenderView : int { eRenderViewLeft = 0, eRenderViewRight = 1, eRenderViewMono = 2, kNumRenderViews = 3 };
}
typedef ::NRadEngine::CFixedTable64<::NRadEngine::CGSComputeContext> NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext;
namespace NRadEngine {
template <> class CFixedTable64<::NRadEngine::CGSComputeContext> : public ::NRadEngine::CFixedTable<::NRadEngine::CGSComputeContext,64> {
public:
};
}
static_assert(sizeof(::NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext) == 520, "sizeof NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext");
typedef ::NRadEngine::CFixedTable64<::NRadEngine::CGSComputeContext *> NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext_t24ac8;
namespace NRadEngine {
template <> class CFixedTable64<::NRadEngine::CGSComputeContext *> : public ::NRadEngine::CFixedTable<::NRadEngine::CGSComputeContext *,64> {
public:
};
}
static_assert(sizeof(::NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext_t24ac8) == 520, "sizeof NRadEngine_CFixedTable64_NRadEngine_CGSComputeContext_t24ac8");
namespace NRadEngine {
template <> class CFixedTable64<::NRadEngine::CGS::EComputePipe> : public ::NRadEngine::CFixedTable<::NRadEngine::CGS::EComputePipe,64> {
public:
};
}
namespace NRadEngine {
class CGRenderer {
public:
    struct SViewportData {
    public:
        ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> viewuniforms;
        ::NRadEngine::C44Matrix view[3];
        ::NRadEngine::C44Matrix viewinv[3];
        ::NRadEngine::C44Matrix viewprev[3];
        ::NRadEngine::C44Matrix viewinvprev[3];
        ::NRadEngine::C44Matrix proj[3];
        ::NRadEngine::C44Matrix projinv[3];
        ::NRadEngine::C44Matrix projprev[3];
        ::NRadEngine::C44Matrix projinvprev[3];
        ::NRadEngine::C44Matrix viewproj[3];
        ::NRadEngine::C44Matrix viewprojinv[3];
        ::NRadEngine::C44Matrix viewprojprev[3];
        ::NRadEngine::C44Matrix viewprojinvprev[3];
        ::NRadEngine::C44Matrix unscaledviewproj[3];
        float nearclip = 0.1f;
        float farclip = 1000.0f;
        unsigned int cameracut = 0;
        ::NRadEngine::SPad<4> pad_;
    };
    struct SCaptureRequest;
    struct SCaptureRequest {
    public:
        ::NRadEngine::CStream * stream;
        ::NRadEngine::CSymbol64 passname;
        ::NRadEngine::CSymbol64 surface;
        unsigned __int64 viewport;
        ::NRadEngine::ECaptureFormat filetype;
        unsigned int captured;
        ::NRadEngine::CGSystemSurface * syssurface;
        SCaptureRequest();
    };
    ::NRadEngine::CGRenderer::SCaptureRequest capreqs[16];
    unsigned __int64 capreqcount;
    ::NRadEngine::CTable<::NRadEngine::CGRenderPass *> passes;
    ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> rendercollectors;
    ::NRadEngine::CGUIRenderer uirenderer;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGRenderPool> renderpools;
    ::NRadEngine::CTable<::NRadEngine::CGRenderUniformsContext *> rucontexts;
    ::NRadEngine::C4Vector bkcolor;
    ::NRadEngine::CTable<::NRadEngine::CBox> cascadeboxes;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGRenderer::SViewportData> viewports;
    ::NRadEngine::C4Vector clearcolor;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float lastgpuframetime;
    ::NRadEngine::SGTimer frametimer[2];
    unsigned __int64 currtimeridx;
    float currgputime;
    ::NRadEngine::SPad<4> gputimerpad;
    ::NRadEngine::CFixedTable64<::NRadEngine::CGSComputeContext> asynccomputecontexts;
    ::NRadEngine::CFixedTable64<::NRadEngine::CGSComputeContext *> submitasynccontexts;
    ::NRadEngine::CFixedTable64<::NRadEngine::CGS::EComputePipe> asynccomputepipes;
    ::NRadEngine::CGSComputeContext * mainthreadasyncctxt;
    ::NRadEngine::TTaskGroup sorttaskgroup;
protected:
    ::NRadEngine::CGRenderPool & RenderPool(::NRadEngine::CGRenderPool::ERenderPool, unsigned __int64) const;
    void SetupPerFrameConstants(unsigned __int64, unsigned __int64);
    void CheckIfSorted(::NRadEngine::CGRenderPool::ERenderPool) const;
    void UpdateAutoResolution(float);
public:
    CGRenderer()
        : capreqcount(0), bkcolor(0.0f), clearcolor(0.0f), flags(0), lastgpuframetime(0.0f), gputimerpad(0), mainthreadasyncctxt(nullptr) {
        passes.SetAllocator(CMemoryContext::System());
    }
    ~CGRenderer() { Shutdown(); }
    void Initialize(unsigned int);
    void Shutdown();
    void Reset();
    void Finished();
    void Clear();
    void AddRenderUniformsContext(::NRadEngine::CGRenderUniformsContext *);
    void RemoveAllRenderPoolContexts();
    void Begin(unsigned __int64, unsigned __int64);
    void End(::NRadEngine::SGDisplay *);
    void Render(const ::NRadEngine::SGDisplay *);
    int Capture(::NRadEngine::CStream &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::ECaptureFormat);
    ::NRadEngine::CGRenderPass * FindFirstRenderPass(::NRadEngine::CSymbol64);
    const ::NRadEngine::CTable<::NRadEngine::CBox> & CascadeBoxes() const;
    unsigned __int64 MaxViewports() const;
    const ::NRadEngine::CGRenderer::SViewportData & Viewport(unsigned __int64) const;
    ::NRadEngine::C4Vector ClearColor() const;
    const ::NRadEngine::CGUIRenderer & UI() const;
    ::NRadEngine::CGUIRenderer & UI();
    void AddRenderPass(::NRadEngine::CGRenderPass *, ::NRadEngine::CSymbol64);
    int InitializeRenderPasses();
    int ShutdownRenderPasses();
    void SetClearColor(::NRadEngine::C4Vector);
    int BeforeResize();
    int OnResize();
    unsigned int AddCascadeBox(const ::NRadEngine::CBox &);
    void CullCascadeBoxes(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CTable<::NRadEngine::CFlagsT<unsigned __int64,1> > &, ::NRadEngine::CGRenderPool::ERenderPool) const;
    unsigned __int64 CountDrawData(::NRadEngine::CGRenderPool::ERenderPool) const;
    unsigned __int64 CountDrawData(::NRadEngine::CGRenderPool::ERenderPool, unsigned __int64) const;
    void SetViewProj(unsigned __int64, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, float, float);
    void SetViewProj(unsigned __int64, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, float, float);
    void SetCameraCut(unsigned __int64, unsigned int);
    unsigned int CameraCut(unsigned __int64, unsigned int) const;
    unsigned int AnyCameraCut(unsigned int) const;
    unsigned int EnableVR() const;
    ::NRadEngine::CGRenderCollector * GetRenderCollector();
    const ::NRadEngine::C44Matrix & GetView(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewInv(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewInvPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetProj(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetProjInv(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetProjPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetProjInvPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewProj(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewProjInv(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewProjPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetViewProjInvPrev(unsigned __int64, ::NRadEngine::ERenderView) const;
    const ::NRadEngine::C44Matrix & GetUnscaledViewProj(unsigned __int64, ::NRadEngine::ERenderView) const;
    float GetNearClip(unsigned __int64) const;
    float GetFarClip(unsigned __int64) const;
    const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> & GetViewUniforms(unsigned __int64) const;
    ::NRadEngine::CReal4 ProjectPoint(unsigned __int64, const ::NRadEngine::CReal4 &, unsigned int);
    ::NRadEngine::C3Vector ProjectPoint(unsigned __int64, const ::NRadEngine::C3Vector &, unsigned int);
    ::NRadEngine::CReal4 ProjectPoint(unsigned __int64, const ::NRadEngine::CReal4 &, ::NRadEngine::C2iVector, unsigned int);
    ::NRadEngine::C3Vector ProjectPoint(unsigned __int64, const ::NRadEngine::C3Vector &, ::NRadEngine::C2iVector, unsigned int);
    ::NRadEngine::C3Vector ProjectPointNormalized(unsigned __int64, const ::NRadEngine::C3Vector &, ::NRadEngine::C2iVector, unsigned int);
    ::NRadEngine::C3Vector UnprojectPoint(unsigned __int64, const ::NRadEngine::C3Vector &);
    static ::NRadEngine::CGRenderPool::ERenderPool MainPassRenderPool(::NRadEngine::CGMaterial::EMaterialType);
    static ::NRadEngine::CGRenderPool::ERenderPool PrepassRenderPool(::NRadEngine::CGMaterial::EMaterialType, ::NRadEngine::EMeshOutlineMode, unsigned int);
    static ::NRadEngine::CGRenderPool::ERenderPool ShadowRenderPool(unsigned int, unsigned int);
    static ::NRadEngine::CGRenderPool::ERenderPool CascadeRenderPool(unsigned int, unsigned int);
    static ::NRadEngine::CGRenderPool::ERenderPool OutlineRenderPool(::NRadEngine::EMeshOutlineMode);
    static void SetRenderPoolState(::NRadEngine::CGRenderPool::ERenderPool, const ::NRadEngine::SGRenderStateDesc &);
    static const ::NRadEngine::SGRenderStateDesc & RenderPoolState(::NRadEngine::CGRenderPool::ERenderPool);
    float GPUFrameTime();
    template <class T0> void RenderCascadeDrawData(::NRadEngine::SGThreadContext &, ::NRadEngine::CGRenderPool::ERenderPool, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::CFlagsT<unsigned __int64,1> > &) const;
    template <class T0> void RenderCascadeInstances(::NRadEngine::SGThreadContext &, ::NRadEngine::CGRenderPool::ERenderPool, unsigned __int64, unsigned __int64, unsigned __int64) const;
    template <class T0> void RenderDrawData(::NRadEngine::SGThreadContext &, ::NRadEngine::CGRenderPool::ERenderPool, unsigned __int64) const;
    template <class T0> void RenderShadowDrawData(::NRadEngine::SGThreadContext &, ::NRadEngine::CGRenderPool::ERenderPool, unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderer) == 2968, "sizeof NRadEngine::CGRenderer");
static_assert(offsetof(::NRadEngine::CGRenderer, capreqs) == 0, "offsetof NRadEngine::CGRenderer::capreqs");
static_assert(offsetof(::NRadEngine::CGRenderer, capreqcount) == 768, "offsetof NRadEngine::CGRenderer::capreqcount");
static_assert(offsetof(::NRadEngine::CGRenderer, passes) == 776, "offsetof NRadEngine::CGRenderer::passes");
static_assert(offsetof(::NRadEngine::CGRenderer, rendercollectors) == 832, "offsetof NRadEngine::CGRenderer::rendercollectors");
static_assert(offsetof(::NRadEngine::CGRenderer, uirenderer) == 888, "offsetof NRadEngine::CGRenderer::uirenderer");
static_assert(offsetof(::NRadEngine::CGRenderer, renderpools) == 1368, "offsetof NRadEngine::CGRenderer::renderpools");
static_assert(offsetof(::NRadEngine::CGRenderer, rucontexts) == 1400, "offsetof NRadEngine::CGRenderer::rucontexts");
static_assert(offsetof(::NRadEngine::CGRenderer, bkcolor) == 1456, "offsetof NRadEngine::CGRenderer::bkcolor");
static_assert(offsetof(::NRadEngine::CGRenderer, cascadeboxes) == 1472, "offsetof NRadEngine::CGRenderer::cascadeboxes");
static_assert(offsetof(::NRadEngine::CGRenderer, viewports) == 1528, "offsetof NRadEngine::CGRenderer::viewports");
static_assert(offsetof(::NRadEngine::CGRenderer, clearcolor) == 1560, "offsetof NRadEngine::CGRenderer::clearcolor");
static_assert(offsetof(::NRadEngine::CGRenderer, flags) == 1576, "offsetof NRadEngine::CGRenderer::flags");
static_assert(offsetof(::NRadEngine::CGRenderer, lastgpuframetime) == 1580, "offsetof NRadEngine::CGRenderer::lastgpuframetime");
static_assert(offsetof(::NRadEngine::CGRenderer, frametimer) == 1584, "offsetof NRadEngine::CGRenderer::frametimer");
static_assert(offsetof(::NRadEngine::CGRenderer, currtimeridx) == 1632, "offsetof NRadEngine::CGRenderer::currtimeridx");
static_assert(offsetof(::NRadEngine::CGRenderer, currgputime) == 1640, "offsetof NRadEngine::CGRenderer::currgputime");
static_assert(offsetof(::NRadEngine::CGRenderer, gputimerpad) == 1644, "offsetof NRadEngine::CGRenderer::gputimerpad");
static_assert(offsetof(::NRadEngine::CGRenderer, asynccomputecontexts) == 1648, "offsetof NRadEngine::CGRenderer::asynccomputecontexts");
static_assert(offsetof(::NRadEngine::CGRenderer, submitasynccontexts) == 2168, "offsetof NRadEngine::CGRenderer::submitasynccontexts");
static_assert(offsetof(::NRadEngine::CGRenderer, asynccomputepipes) == 2688, "offsetof NRadEngine::CGRenderer::asynccomputepipes");
static_assert(offsetof(::NRadEngine::CGRenderer, mainthreadasyncctxt) == 2952, "offsetof NRadEngine::CGRenderer::mainthreadasyncctxt");
static_assert(offsetof(::NRadEngine::CGRenderer, sorttaskgroup) == 2960, "offsetof NRadEngine::CGRenderer::sorttaskgroup");
static_assert(sizeof(::NRadEngine::CGRenderer::SCaptureRequest) == 48, "sizeof NRadEngine::CGRenderer::SCaptureRequest");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, stream) == 0, "offsetof NRadEngine::CGRenderer::SCaptureRequest::stream");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, passname) == 8, "offsetof NRadEngine::CGRenderer::SCaptureRequest::passname");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, surface) == 16, "offsetof NRadEngine::CGRenderer::SCaptureRequest::surface");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, viewport) == 24, "offsetof NRadEngine::CGRenderer::SCaptureRequest::viewport");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, filetype) == 32, "offsetof NRadEngine::CGRenderer::SCaptureRequest::filetype");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, captured) == 36, "offsetof NRadEngine::CGRenderer::SCaptureRequest::captured");
static_assert(offsetof(::NRadEngine::CGRenderer::SCaptureRequest, syssurface) == 40, "offsetof NRadEngine::CGRenderer::SCaptureRequest::syssurface");
static_assert(sizeof(::NRadEngine::CGRenderer::SViewportData) == 4112, "sizeof NRadEngine::CGRenderer::SViewportData");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewuniforms) == 0, "offsetof NRadEngine::CGRenderer::SViewportData::viewuniforms");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, view) == 1600, "offsetof NRadEngine::CGRenderer::SViewportData::view");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewinv) == 1792, "offsetof NRadEngine::CGRenderer::SViewportData::viewinv");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewprev) == 1984, "offsetof NRadEngine::CGRenderer::SViewportData::viewprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewinvprev) == 2176, "offsetof NRadEngine::CGRenderer::SViewportData::viewinvprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, proj) == 2368, "offsetof NRadEngine::CGRenderer::SViewportData::proj");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, projinv) == 2560, "offsetof NRadEngine::CGRenderer::SViewportData::projinv");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, projprev) == 2752, "offsetof NRadEngine::CGRenderer::SViewportData::projprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, projinvprev) == 2944, "offsetof NRadEngine::CGRenderer::SViewportData::projinvprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewproj) == 3136, "offsetof NRadEngine::CGRenderer::SViewportData::viewproj");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewprojinv) == 3328, "offsetof NRadEngine::CGRenderer::SViewportData::viewprojinv");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewprojprev) == 3520, "offsetof NRadEngine::CGRenderer::SViewportData::viewprojprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, viewprojinvprev) == 3712, "offsetof NRadEngine::CGRenderer::SViewportData::viewprojinvprev");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, unscaledviewproj) == 3904, "offsetof NRadEngine::CGRenderer::SViewportData::unscaledviewproj");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, nearclip) == 4096, "offsetof NRadEngine::CGRenderer::SViewportData::nearclip");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, farclip) == 4100, "offsetof NRadEngine::CGRenderer::SViewportData::farclip");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, cameracut) == 4104, "offsetof NRadEngine::CGRenderer::SViewportData::cameracut");
static_assert(offsetof(::NRadEngine::CGRenderer::SViewportData, pad_) == 4108, "offsetof NRadEngine::CGRenderer::SViewportData::pad_");

namespace NRadEngine {
unsigned int GetInstanceVisIndexShadow(unsigned __int64);

template <class T0>
void CGRenderer::RenderShadowDrawData(SGThreadContext& context, CGRenderPool::ERenderPool bucketidx, unsigned int shadowmapidx) const
{
    CFixedStringT<64> marker("RenderShadowDrawData - ");
    marker.Append(CGRenderPool::RenderPoolName(bucketidx));
    CGS::PushMarker(context, marker.Ascii());

    const CGRenderPool& rpool = RenderPool(bucketidx, 0);
    const CTable<unsigned int>& order = *rpool.renderorder;
    const unsigned int visindex = GetInstanceVisIndexShadow(shadowmapidx);
    const unsigned __int64 count = rpool.pooldata.Count();

    for (unsigned __int64 i = 0; i < count; ++i) {
        if ((rpool.primkeys[i].u & 0xffff) == shadowmapidx) {
            const T0* drawdata = static_cast<const T0*>(rpool.pooldata[order[i]]);
            drawdata->Render(context, 0, visindex);
        }
    }

    CGS::PopMarker(context);
}
}

inline unsigned int NRadEngine::CGRenderer::EnableVR() const { return flags.True(1); }
inline ::NRadEngine::CGUIRenderer & NRadEngine::CGRenderer::UI() { return uirenderer; }
inline const ::NRadEngine::CGUIRenderer & NRadEngine::CGRenderer::UI() const { return uirenderer; }
inline const ::NRadEngine::CTable<::NRadEngine::CBox> & NRadEngine::CGRenderer::CascadeBoxes() const { return cascadeboxes; }
inline unsigned int NRadEngine::CGRenderer::AnyCameraCut(unsigned int mask) const {
    for (unsigned __int64 i = 0; i < viewports.Used(); ++i) {
        if (viewports[i].cameracut & mask)
            return 1;
    }
    return 0;
}
inline unsigned int NRadEngine::CGRenderer::CameraCut(unsigned __int64 viewportidx, unsigned int mask) const { return viewports[viewportidx].cameracut & mask; }
inline unsigned __int64 NRadEngine::CGRenderer::MaxViewports() const { return viewports.Used(); }

inline const NRadEngine::CGRenderer::SViewportData &NRadEngine::CGRenderer::Viewport(unsigned __int64 vidx) const { return viewports[vidx]; }

namespace NRadEngine {
inline C4Vector CGRenderer::ClearColor() const { return clearcolor; }
}

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrenderpool.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/numerics/cbox.h"
namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64);
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);
inline CGRenderer::SCaptureRequest::SCaptureRequest() : passname((__int64)-1), surface((__int64)-1), filetype((ECaptureFormat)1), captured(0), syssurface(nullptr) {}
template <class T0>
void CGRenderer::RenderDrawData(SGThreadContext &context, CGRenderPool::ERenderPool bucketidx, unsigned __int64 viewportidx) const {
    CFixedStringT<64> marker("RenderDrawData - ");
    marker.Append(CGRenderPool::RenderPoolName(bucketidx));
    CGS::PushMarker(context, marker.Ascii());
    CheckIfSorted(bucketidx);
    const CGRenderPool &rpool = RenderPool(bucketidx, viewportidx);
    const CTable<unsigned int> &order = rpool.RenderOrder();
    const CTable<const CGDrawData *> &pooldata = rpool.RenderPoolData();
    const unsigned int instvisidx = GetInstanceVisIndexMain(viewportidx);
    const unsigned __int64 count = rpool.RenderCount();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int idx = order[i];
        const T0 *drawdata = static_cast<const T0 *>(pooldata[idx]);
        drawdata->Render(context, (unsigned int)viewportidx, instvisidx);
    }
    CGS::PopMarker(context);
}
template <class T0>
void CGRenderer::RenderCascadeDrawData(SGThreadContext &context, CGRenderPool::ERenderPool bucketidx, unsigned __int64 viewportidx, const CTable<CFlagsT<unsigned __int64, 1> > &cullingstr) const {
    CFixedStringT<64> marker("RenderCascadeDrawData - ");
    marker.Append(CGRenderPool::RenderPoolName(bucketidx));
    CGS::PushMarker(context, marker.Ascii());
    const CGRenderPool &rpool = RenderPool(bucketidx, viewportidx);
    const CTable<unsigned int> &order = rpool.RenderOrder();
    const CTable<const CGDrawData *> &pooldata = rpool.RenderPoolData();
    const CTable<realuint32> &sortkeys = rpool.RenderSortKeys();
    const unsigned __int64 count = rpool.RenderCount();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int sphereidx = sortkeys[i].u;
        if (sphereidx == (unsigned int)-1 || cullingstr[sphereidx / 64].True_(sphereidx % 64)) {
            const unsigned int idx = order[i];
            const T0 *drawdata = static_cast<const T0 *>(pooldata[idx]);
            drawdata->Render(context, 0, (unsigned int)-1);
        }
    }
    CGS::PopMarker(context);
}
template <class T0>
void CGRenderer::RenderCascadeInstances(SGThreadContext &context, CGRenderPool::ERenderPool bucketidx, unsigned __int64 viewportidx, unsigned __int64 shadowmapidx, unsigned __int64 cascadeidx) const {
    CFixedStringT<64> marker("RenderCascadeInstances - ");
    marker.Append(CGRenderPool::RenderPoolName(bucketidx));
    CGS::PushMarker(context, marker.Ascii());
    const CGRenderPool &rpool = RenderPool(bucketidx, viewportidx);
    const CTable<unsigned int> &order = rpool.RenderOrder();
    const CTable<const CGDrawData *> &pooldata = rpool.RenderPoolData();
    RAD_ASSERT(cascadeidx < kNumShadowMapCascades);
    RAD_ASSERT(shadowmapidx < kMaxCascadeLights);
    const unsigned int instvisidx = GetInstanceVisIndexCascade(viewportidx, shadowmapidx, cascadeidx);
    const unsigned __int64 count = rpool.RenderCount();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned int idx = order[i];
        const T0 *drawdata = static_cast<const T0 *>(pooldata[idx]);
        drawdata->Render(context, (unsigned int)viewportidx, instvisidx);
    }
    CGS::PopMarker(context);
}
}
