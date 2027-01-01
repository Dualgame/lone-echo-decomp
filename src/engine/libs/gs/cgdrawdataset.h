#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGDrawData; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { struct SGIrradianceTextures; }
namespace NRadEngine { struct SSceneSetMask; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { struct SGDrawDataInit; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { class CGVertexBuffer; }
namespace NRadEngine { class CLinearAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine { struct SSceneSetMaskData; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine {
struct SGProbeResources {
public:
    ::NRadEngine::SGTexture cubemaps;
    const ::NRadEngine::CGBuffer *boundingboxes = nullptr;
};
}
static_assert(sizeof(::NRadEngine::SGProbeResources) == 16, "sizeof NRadEngine::SGProbeResources");
static_assert(offsetof(::NRadEngine::SGProbeResources, cubemaps) == 0, "offsetof NRadEngine::SGProbeResources::cubemaps");
static_assert(offsetof(::NRadEngine::SGProbeResources, boundingboxes) == 8, "offsetof NRadEngine::SGProbeResources::boundingboxes");
namespace NRadEngine {
class CGDrawDataSet {
public:
    struct SGDrawDataSettings {
    public:
        const ::NRadEngine::SGProbeResources *specprobes = nullptr;
        const ::NRadEngine::CGShaderSetInstance *depthonlyshader = nullptr;
        const ::NRadEngine::CGShaderSetInstance *ditherdepthonlyshader = nullptr;
        const ::NRadEngine::CGShaderSetInstance *prepassshader = nullptr;
        const ::NRadEngine::CGShaderSetInstance *ditherprepassshader = nullptr;
        unsigned char tessellateshadows = 0;
        unsigned char shadowonly = 0;
        unsigned char enableshadow = 0;
        unsigned char enablemorphing = 0;
        unsigned char usealternatefx = 0;
        unsigned char enabledbgtexturedraw = 1;
        unsigned char enabledebugdraws = 1;
        unsigned char enableditherprepass = 0;
        unsigned int lightmask = 1;
        int sortpriority = 0;
        float sortbias = 0.0f;
        float shadowfadedist = 3.402823466e+38f;
        const ::NRadEngine::SSceneSetMask *scenemask = nullptr;
        const ::NRadEngine::CGBuffer *transfcbuffer = nullptr;
        const ::NRadEngine::CGBuffer *irrcbuffer = nullptr;
        const ::NRadEngine::CGBuffer *reflcbuffer = nullptr;
        const ::NRadEngine::CGBuffer *probeboxcbuffer = nullptr;
        ::NRadEngine::EMeshOutlineMode outlinemode = (::NRadEngine::EMeshOutlineMode)0;
        unsigned int padding = 0;
    };
    ::NRadEngine::CGDrawData maindraw;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDrawData> passdraws;
    unsigned char depthonlyidx = 0xff;
    unsigned char prepassidx = 0xff;
    unsigned char ditherprepassidx = 0xff;
    unsigned char altfxidx = 0xff;
    unsigned short mainpool = 0xffff;
    unsigned char prepasspool = 0xff;
    unsigned char ditherfadepool = 0xff;
    unsigned short shadowpool = 0xffff;
    unsigned short cascadepool = 0xffff;
    ::NRadEngine::CFlagsT<unsigned short,1> flags;
    unsigned char shadowdrawmask = 0;
    char sortpriority = 0;
    float sortbias = 0.0f;
    float shadowfadedist = 3.402823466e+38f;
    ::NRadEngine::CGMaterial::EMaterialType materialtype = (::NRadEngine::CGMaterial::EMaterialType)1;
    unsigned char velocityidx = 0xff;
    unsigned char cascadeidx = 0xff;
    unsigned char outlineidx = 0xff;
    unsigned char outlinepool = 0xff;
    const ::NRadEngine::SGProbeResources *specprobes = nullptr;
    const ::NRadEngine::SGLightMapTextures *lightmaps = nullptr;
    const ::NRadEngine::SGIrradianceTextures *irradiance = nullptr;
    const ::NRadEngine::CGBuffer *irradiancecbuffer = nullptr;
    unsigned int irradiancecbidx = 0xffffffff;
    unsigned int probeboxcbidx = 0xffffffff;
    const ::NRadEngine::SSceneSetMask *scenemask = nullptr;
protected:
    unsigned int ShouldRenderShadow(float) const;
    void RenderCommon(::NRadEngine::CGRenderCollector &, unsigned short, unsigned short, int, unsigned int, unsigned int) const;
    ::NRadEngine::CGDrawData * GetPassDraw(unsigned int) const;
public:
    int Initialize(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &);
    int Shutdown(::NRadEngine::CAllocator &);
    void Render(::NRadEngine::CGRenderCollector &, unsigned short, unsigned short, unsigned int) const;
    void Render(::NRadEngine::CGRenderCollector &, unsigned short, unsigned short, const ::NRadEngine::C3Vector &, unsigned int) const;
    void RenderShadow(::NRadEngine::CGRenderCollector &, unsigned int, float, unsigned int) const;
    void RenderShadowCascade(::NRadEngine::CGRenderCollector &, unsigned short, unsigned int, float, unsigned __int64) const;
    void SetReflectionProbeMap(const ::NRadEngine::SGProbeResources *, unsigned int);
    void SetLightMap(const ::NRadEngine::SGLightMapTextures *, unsigned int);
    void SetIrradiance(const ::NRadEngine::SGIrradianceQuery &, unsigned int);
    void SetDirLightBuffer(const ::NRadEngine::SGBufferInput *);
    void SetInstanceCount(unsigned int, unsigned int);
    void SetInstanceCounts(const unsigned int *, const unsigned int *);
    void SetIndirectDrawArgs(const ::NRadEngine::SGIndirectArgs &, unsigned int, unsigned int);
    unsigned __int64 ComputeVBDescSize() const;
    void InitializeVBDesc(::NRadEngine::CGVertexBuffer &, ::NRadEngine::CLinearAllocator &);
    unsigned int OverrideInputBuffer(::NRadEngine::CSymbol64, ::NRadEngine::EShaderType, const ::NRadEngine::SGBufferInput *);
    void OverrideTexture(::NRadEngine::CSymbol64, ::NRadEngine::EShaderType, const ::NRadEngine::SGTexture *);
    unsigned int IsActive(const ::NRadEngine::CActiveSceneSets &) const;
    unsigned short ActiveViewports(const ::NRadEngine::CActiveSceneSets &) const;
    unsigned int InSceneSetMask(const ::NRadEngine::SSceneSetMaskData &) const;
    void ShowOutlineDraw(unsigned int);
    static int InitMainPassDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, ::NRadEngine::CGDrawData &, unsigned short &, unsigned int &, unsigned int &);
    static int InitDepthOnlyDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, unsigned int, unsigned int, ::NRadEngine::CGDrawData &);
    static int InitAltFXDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, ::NRadEngine::CGDrawData &);
    static int InitPrepassDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, unsigned int, ::NRadEngine::CGDrawData &, unsigned char &);
    static int InitVelocityDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, ::NRadEngine::CGDrawData &);
    static int InitOutlineDraw(const ::NRadEngine::SGDrawDataInit &, const ::NRadEngine::CGDrawDataSet::SGDrawDataSettings &, ::NRadEngine::CGDrawData &, unsigned char &);
    ::NRadEngine::CGDrawData & MainDraw();
    const ::NRadEngine::CGDrawData & MainDraw() const;
    ::NRadEngine::CGDrawData * DepthOnlyDraw();
    const ::NRadEngine::CGDrawData * DepthOnlyDraw() const;
    ::NRadEngine::CGDrawData * PrepassDraw();
    const ::NRadEngine::CGDrawData * PrepassDraw() const;
    ::NRadEngine::CGDrawData * DitherPrepassDraw();
    const ::NRadEngine::CGDrawData * DitherPrepassDraw() const;
    ::NRadEngine::CGDrawData * AltFXDraw();
    const ::NRadEngine::CGDrawData * AltFXDraw() const;
    ::NRadEngine::CGDrawData * VelocityDraw();
    const ::NRadEngine::CGDrawData * VelocityDraw() const;
    ::NRadEngine::CGDrawData * CascadeDraw();
    const ::NRadEngine::CGDrawData * CascadeDraw() const;
    ::NRadEngine::CGDrawData * OutlineDraw();
    const ::NRadEngine::CGDrawData * OutlineDraw() const;
    unsigned short ShadowRenderPool() const;
    unsigned short CascadeRenderPool() const;
    unsigned int IsAlphaTestShadowDraw() const;
    ::NRadEngine::CGMaterial::EMaterialType MaterialType() const;
    unsigned int EnableShadow() const;
    unsigned int ShadowDrawMask() const;
    const ::NRadEngine::SGLightMapTextures * LightMaps() const;
    const ::NRadEngine::SGIrradianceTextures * Irradiance() const;
    unsigned int NeedsSortKey() const;
};
}
static_assert(sizeof(::NRadEngine::CGDrawDataSet) == 760, "sizeof NRadEngine::CGDrawDataSet");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, maindraw) == 0, "offsetof NRadEngine::CGDrawDataSet::maindraw");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, passdraws) == 648, "offsetof NRadEngine::CGDrawDataSet::passdraws");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, depthonlyidx) == 680, "offsetof NRadEngine::CGDrawDataSet::depthonlyidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, prepassidx) == 681, "offsetof NRadEngine::CGDrawDataSet::prepassidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, ditherprepassidx) == 682, "offsetof NRadEngine::CGDrawDataSet::ditherprepassidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, altfxidx) == 683, "offsetof NRadEngine::CGDrawDataSet::altfxidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, mainpool) == 684, "offsetof NRadEngine::CGDrawDataSet::mainpool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, prepasspool) == 686, "offsetof NRadEngine::CGDrawDataSet::prepasspool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, ditherfadepool) == 687, "offsetof NRadEngine::CGDrawDataSet::ditherfadepool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, shadowpool) == 688, "offsetof NRadEngine::CGDrawDataSet::shadowpool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, cascadepool) == 690, "offsetof NRadEngine::CGDrawDataSet::cascadepool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, flags) == 692, "offsetof NRadEngine::CGDrawDataSet::flags");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, shadowdrawmask) == 694, "offsetof NRadEngine::CGDrawDataSet::shadowdrawmask");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, sortpriority) == 695, "offsetof NRadEngine::CGDrawDataSet::sortpriority");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, sortbias) == 696, "offsetof NRadEngine::CGDrawDataSet::sortbias");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, shadowfadedist) == 700, "offsetof NRadEngine::CGDrawDataSet::shadowfadedist");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, materialtype) == 704, "offsetof NRadEngine::CGDrawDataSet::materialtype");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, velocityidx) == 708, "offsetof NRadEngine::CGDrawDataSet::velocityidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, cascadeidx) == 709, "offsetof NRadEngine::CGDrawDataSet::cascadeidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, outlineidx) == 710, "offsetof NRadEngine::CGDrawDataSet::outlineidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, outlinepool) == 711, "offsetof NRadEngine::CGDrawDataSet::outlinepool");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, specprobes) == 712, "offsetof NRadEngine::CGDrawDataSet::specprobes");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, lightmaps) == 720, "offsetof NRadEngine::CGDrawDataSet::lightmaps");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, irradiance) == 728, "offsetof NRadEngine::CGDrawDataSet::irradiance");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, irradiancecbuffer) == 736, "offsetof NRadEngine::CGDrawDataSet::irradiancecbuffer");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, irradiancecbidx) == 744, "offsetof NRadEngine::CGDrawDataSet::irradiancecbidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, probeboxcbidx) == 748, "offsetof NRadEngine::CGDrawDataSet::probeboxcbidx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet, scenemask) == 752, "offsetof NRadEngine::CGDrawDataSet::scenemask");
static_assert(sizeof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings) == 112, "sizeof NRadEngine::CGDrawDataSet::SGDrawDataSettings");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, specprobes) == 0, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::specprobes");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, depthonlyshader) == 8, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::depthonlyshader");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, ditherdepthonlyshader) == 16, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::ditherdepthonlyshader");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, prepassshader) == 24, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::prepassshader");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, ditherprepassshader) == 32, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::ditherprepassshader");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, tessellateshadows) == 40, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::tessellateshadows");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, shadowonly) == 41, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::shadowonly");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, enableshadow) == 42, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::enableshadow");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, enablemorphing) == 43, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::enablemorphing");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, usealternatefx) == 44, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::usealternatefx");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, enabledbgtexturedraw) == 45, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::enabledbgtexturedraw");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, enabledebugdraws) == 46, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::enabledebugdraws");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, enableditherprepass) == 47, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::enableditherprepass");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, lightmask) == 48, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::lightmask");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, sortpriority) == 52, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::sortpriority");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, sortbias) == 56, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::sortbias");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, shadowfadedist) == 60, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::shadowfadedist");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, scenemask) == 64, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::scenemask");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, transfcbuffer) == 72, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::transfcbuffer");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, irrcbuffer) == 80, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::irrcbuffer");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, reflcbuffer) == 88, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::reflcbuffer");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, probeboxcbuffer) == 96, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::probeboxcbuffer");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, outlinemode) == 104, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::outlinemode");
static_assert(offsetof(::NRadEngine::CGDrawDataSet::SGDrawDataSettings, padding) == 108, "offsetof NRadEngine::CGDrawDataSet::SGDrawDataSettings::padding");

namespace NRadEngine {
inline CGDrawData *CGDrawDataSet::GetPassDraw(unsigned int idx) const { return idx < passdraws.Used() ? &passdraws[idx] : NULL; }
inline const CGDrawData *CGDrawDataSet::DepthOnlyDraw() const { return GetPassDraw(depthonlyidx); }
inline const CGDrawData *CGDrawDataSet::PrepassDraw() const { return GetPassDraw(prepassidx); }
inline const CGDrawData *CGDrawDataSet::DitherPrepassDraw() const { return GetPassDraw(ditherprepassidx); }
inline const CGDrawData *CGDrawDataSet::AltFXDraw() const { return GetPassDraw(altfxidx); }
inline const CGDrawData *CGDrawDataSet::VelocityDraw() const { return GetPassDraw(velocityidx); }
inline const CGDrawData *CGDrawDataSet::OutlineDraw() const { return GetPassDraw(outlineidx); }
inline unsigned short CGDrawDataSet::ShadowRenderPool() const { return shadowpool; }
inline unsigned short CGDrawDataSet::CascadeRenderPool() const { return cascadepool; }
inline unsigned int CGDrawDataSet::EnableShadow() const { return flags.True(0x40); }
inline unsigned int CGDrawDataSet::ShadowDrawMask() const { return shadowdrawmask; }
}

inline void NRadEngine::CGDrawDataSet::ShowOutlineDraw(unsigned int show) { flags.SetTo(0x1000, flags.True(0x800) && show); }

namespace NRadEngine {
inline CGMaterial::EMaterialType CGDrawDataSet::MaterialType() const { return materialtype; }
}

#include "gs/cgscenesetsdata.h"
namespace NRadEngine {
inline unsigned int CGDrawDataSet::NeedsSortKey() const { return CGMaterial::IsTransparentMaterialType(MaterialType()); }
inline unsigned int CGDrawDataSet::IsActive(const CActiveSceneSets &activesets) const { return scenemask ? activesets.IsActive(*scenemask) : 1; }
inline unsigned short CGDrawDataSet::ActiveViewports(const CActiveSceneSets &activesets) const
{
    return scenemask ? (unsigned short)activesets.GetActiveViewportMask(*scenemask) : 0xffff;
}
}
