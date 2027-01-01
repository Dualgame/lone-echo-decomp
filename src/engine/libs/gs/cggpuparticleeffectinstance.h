#pragma once
#include "runtime/cquantizerresource.h"
#include "gs/cgtexture.h"
#include "gs/cgdynamicinstanceinstance.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/sggpupsysdata.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/csimplerandom.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CGGPUParticleEffectInstance; }
namespace NRadEngine { struct SGGPUPSystemData; }
namespace NRadEngine { class CGGPUPSystem; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { class CGMesh; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuantizerInstance; }
namespace NRadEngine { class CGDynamicInstanceInstance; }
namespace NRadEngine { class CGRenderUniformsContext; }
namespace NRadEngine { class CGGPUPSysAnimation; }
namespace NRadEngine { struct SGGPUPSysEmitData; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { class CGGPUPSystemRenderer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CGIrradianceVolumes; }
namespace NRadEngine { class CGReflectionProbes; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGGPUParticleEffectData; }
namespace NRadEngine {
class CGGPUPSystem {
public:
    enum EQuantizer : int { eForceX = 0, eForceY = 1, eForceZ = 2, eDrag = 3, eNoiseAmount = 4, eNoiseSpeed = 5, eColor = 6, eAlpha = 7, eNumPointSpriteQtzrs = 8, eSizeX = 8, eSizeY = 9, eScale = 10, eSpinDamp = 11, eTexScaleX = 12, eTexScaleY = 13, eTexOffsetX = 14, eTexOffsetY = 15, eTexRot = 16, eFlowMapScaleX = 17, eFlowMapScaleY = 18, eFlowMapOffsetX = 19, eFlowMapOffsetY = 20, eFlowMapRot = 21, eFlipbookPlayback = 22, eNormalIntensity = 23, eSpecIntensity = 24, eEmissiveIntensity = 25, eFlowMapIntensity = 26, eNumBSpriteQtzrs = 27, eMeshScale = 8, eMeshSpinDamp = 9, eMeshSeqPlayback = 10, eNumMeshQtzrs = 11, eRibbonWidth = 8, eNumRibbonQtzrs = 9, eMaxQuantizers = 27 };
    ::NRadEngine::CGGPUParticleEffectInstance * parent;
    const ::NRadEngine::SGGPUPSystemData * data;
    ::NRadEngine::CGGPUPSystem * supersys;
    const ::NRadEngine::CQuantizer * quantizers[27];
    const ::NRadEngine::CGTexture * emittertexture;
    const ::NRadEngine::CGTexture * diffusetexture;
    const ::NRadEngine::CGTexture * normaltexture;
    const ::NRadEngine::CGTexture * speculartexture;
    const ::NRadEngine::CGTexture * emissivetexture;
    const ::NRadEngine::CGTexture * flowmaptexture;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGMesh> meshes;
    unsigned __int64 constantsid;
    ::NRadEngine::CGGPUPSysAnimation anim;
    ::NRadEngine::SGGPUPSysEmitData idata;
    float animtime;
    int animloopcount;
    float bursttimer;
    int burstcount;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSimpleRandom ran;
    unsigned int maxparticles;
    unsigned int effectiveparticles;
    float activetimer;
    unsigned int active;
    ::NRadEngine::CFlagsT<unsigned short,1> meshtranspflags;
    ::NRadEngine::CFlagsT<unsigned short,1> meshshadowflags;
    ::NRadEngine::SPad<4> _pad0;
private:
    void CalcMaxParticles();
    void ComputeParticleEmissionCount(float, float, float);
    void UpdateAnimationCycle(float);
public:
    static const float kTimeUntilInactive;
    enum EParticleType : int { ePointSprites = 0, eBillboardSprites = 1, eMesh = 2, eRibbon = 3, eNumParticleTypes = 4 };
    CGGPUPSystem();
    void Update(float, const ::NRadEngine::CTransfQS &, unsigned int, const ::NRadEngine::C3Vector &, float, float);
    void Render();
    int Load(::NRadEngine::CGGPUParticleEffectInstance &, const ::NRadEngine::SGGPUPSystemData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, const ::NRadEngine::CSimpleTable<::NRadEngine::CGTexture> &, const ::NRadEngine::CSimpleTable<::NRadEngine::CGDynamicInstanceInstance> &, const ::NRadEngine::CGRenderUniformsContext *, unsigned int, ::NRadEngine::CGGPUPSystem *);
    int Unload();
    void Reset();
    void SetConstantsID(unsigned __int64);
    void SetVisible(unsigned int);
    void SetHideParticles(unsigned int);
    void SetWarmedUp(unsigned int);
    unsigned __int64 ConstantsID() const;
    unsigned int IsSuperSystem() const;
    unsigned int Visible() const;
    unsigned int HideParticles() const;
    const ::NRadEngine::CGGPUParticleEffectInstance & Parent() const;
    const ::NRadEngine::CGGPUPSystem * SuperSystem() const;
    ::NRadEngine::CGGPUPSystem * SuperSystem();
    const ::NRadEngine::SGGPUPSystemData & SystemData() const;
    const ::NRadEngine::CGGPUPSysAnimation & AnimData() const;
    const ::NRadEngine::SGGPUPSysEmitData & EmissionData() const;
    const ::NRadEngine::CQuantizer * GetQuantizer(::NRadEngine::CGGPUPSystem::EQuantizer) const;
    const ::NRadEngine::CGTexture * EmitterTexture() const;
    const ::NRadEngine::CGTexture * DiffuseTexture() const;
    const ::NRadEngine::CGTexture * NormalTexture() const;
    const ::NRadEngine::CGTexture * SpecularTexture() const;
    const ::NRadEngine::CGTexture * EmissiveTexture() const;
    const ::NRadEngine::CGTexture * FlowMapTexture() const;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CGMesh> & Meshes() const;
    ::NRadEngine::CGGPUPSystem::EParticleType ParticleType() const;
    unsigned int MaxParticles() const;
    unsigned int MaxEffectiveParticles() const;
    unsigned int HasActivity() const;
    unsigned int HasEmitted() const;
    unsigned int IsLocalSpace() const;
    unsigned int IsInstanceTransparent(unsigned __int64) const;
    unsigned int IsInstanceEnableShadow(unsigned __int64) const;
    unsigned __int64 IndexInEffect() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSystem) == 4808, "sizeof NRadEngine::CGGPUPSystem");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, parent) == 0, "offsetof NRadEngine::CGGPUPSystem::parent");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, data) == 8, "offsetof NRadEngine::CGGPUPSystem::data");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, supersys) == 16, "offsetof NRadEngine::CGGPUPSystem::supersys");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, quantizers) == 24, "offsetof NRadEngine::CGGPUPSystem::quantizers");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, emittertexture) == 240, "offsetof NRadEngine::CGGPUPSystem::emittertexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, diffusetexture) == 248, "offsetof NRadEngine::CGGPUPSystem::diffusetexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, normaltexture) == 256, "offsetof NRadEngine::CGGPUPSystem::normaltexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, speculartexture) == 264, "offsetof NRadEngine::CGGPUPSystem::speculartexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, emissivetexture) == 272, "offsetof NRadEngine::CGGPUPSystem::emissivetexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, flowmaptexture) == 280, "offsetof NRadEngine::CGGPUPSystem::flowmaptexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, meshes) == 288, "offsetof NRadEngine::CGGPUPSystem::meshes");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, constantsid) == 320, "offsetof NRadEngine::CGGPUPSystem::constantsid");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, anim) == 328, "offsetof NRadEngine::CGGPUPSystem::anim");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, idata) == 4552, "offsetof NRadEngine::CGGPUPSystem::idata");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, animtime) == 4760, "offsetof NRadEngine::CGGPUPSystem::animtime");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, animloopcount) == 4764, "offsetof NRadEngine::CGGPUPSystem::animloopcount");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, bursttimer) == 4768, "offsetof NRadEngine::CGGPUPSystem::bursttimer");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, burstcount) == 4772, "offsetof NRadEngine::CGGPUPSystem::burstcount");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, flags) == 4776, "offsetof NRadEngine::CGGPUPSystem::flags");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, ran) == 4780, "offsetof NRadEngine::CGGPUPSystem::ran");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, maxparticles) == 4784, "offsetof NRadEngine::CGGPUPSystem::maxparticles");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, effectiveparticles) == 4788, "offsetof NRadEngine::CGGPUPSystem::effectiveparticles");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, activetimer) == 4792, "offsetof NRadEngine::CGGPUPSystem::activetimer");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, active) == 4796, "offsetof NRadEngine::CGGPUPSystem::active");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, meshtranspflags) == 4800, "offsetof NRadEngine::CGGPUPSystem::meshtranspflags");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, meshshadowflags) == 4802, "offsetof NRadEngine::CGGPUPSystem::meshshadowflags");
static_assert(offsetof(::NRadEngine::CGGPUPSystem, _pad0) == 4804, "offsetof NRadEngine::CGGPUPSystem::_pad0");
namespace NRadEngine {
class CGGPUParticleEffectInstance : public ::NRadEngine::CResourceInstance {
public:
    unsigned __int64 id;
    ::NRadEngine::CTransfQS transform;
    ::NRadEngine::CTransfQS prevtransform;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystem> psystems;
    ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> qtzinstances;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGTexture> texinstances;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDynamicInstanceInstance> instdata;
    ::NRadEngine::CGRenderUniformsContext * ructxt;
    const ::NRadEngine::SGProbeResources * reflprobes;
    unsigned __int64 reflprobeidx;
    ::NRadEngine::CGGPUPSystemRenderer * renderer;
    unsigned int visidx;
    unsigned short sceneinst;
    unsigned short teleported;
    float speed;
    float time;
    float emissionratescale;
    float particlelifescale;
    ::NRadEngine::C4Vector colorscale;
    ::NRadEngine::C4Vector spawncolor;
    ::NRadEngine::C3Vector emitterscale;
    ::NRadEngine::C3Vector particlescale;
    ::NRadEngine::C3Vector forcescale;
    float localforcescale;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int vpmask;
    unsigned int qualitylevels;
    unsigned int padding;
    CGGPUParticleEffectInstance()
        : CResourceInstance()
        , id(-1)
        , transform(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f))
        , prevtransform(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f))
        , psystems()
        , qtzinstances()
        , texinstances()
        , instdata()
        , ructxt(0)
        , reflprobes(0)
        , reflprobeidx((unsigned __int64)-1)
        , renderer(0)
        , visidx(0xffffffff)
        , sceneinst(0)
        , teleported(0)
        , speed(1.0f)
        , time(0.0f)
        , emissionratescale(1.0f)
        , particlelifescale(1.0f)
        , colorscale(1.0f)
        , spawncolor(1.0f)
        , emitterscale(1.0f)
        , particlescale(1.0f)
        , forcescale(1.0f)
        , localforcescale(1.0f)
        , flags(3)
        , vpmask(0xffffffff)
        , qualitylevels(7)
        , padding(0)
    {}
    virtual ~CGGPUParticleEffectInstance() {}
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void TeleportTo(const ::NRadEngine::CTransfQS &);
    void Reset(unsigned int);
    void Render();
    void Update(float, const ::NRadEngine::CTransfQS &);
    void PostUpdate();
    ::NRadEngine::CGGPUPSystem * FindSystemByName(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGGPUPSystem * FindSystemByName(::NRadEngine::CSymbol64) const;
    void SetVisibilityIndex(unsigned int);
    void SetSceneInstance(unsigned int);
    void SetTeleported(unsigned int);
    void SetVisible(unsigned int);
    void HideRendering(unsigned int);
    void KillParticles();
    void SetSpeed(float);
    void SetEmissionRateScale(float);
    void SetParticleLifeScale(float);
    void SetColorScale(const ::NRadEngine::C4Vector &);
    void SetSpawnColor(const ::NRadEngine::C4Vector &);
    void SetEmitterScale(const ::NRadEngine::C3Vector &);
    void SetParticleScale(const ::NRadEngine::C3Vector &);
    void SetForceScale(const ::NRadEngine::C3Vector &);
    void SetLocalForceScale(float);
    void SetSceneSetEnabled(unsigned int);
    void SetVisibilityEnabled(unsigned int);
    void SetViewportMask(unsigned int);
    void SetId(unsigned __int64);
    void SetQualityLevels(unsigned int);
    void QueryIrradiance();
    void QueryIrradiance(const ::NRadEngine::CGIrradianceVolumes &);
    unsigned int NeedsReflectionProbes() const;
    void ApplyReflectionProbes();
    void ApplyReflectionProbes(const ::NRadEngine::CGReflectionProbes &);
    void AddRenderUniformsContext(::NRadEngine::CGRenderer &) const;
    unsigned __int64 Id() const;
    ::NRadEngine::CSymbol64 AssetID() const;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystem> & Systems() const;
    const ::NRadEngine::CTransfQS & Transform() const;
    const ::NRadEngine::CTransfQS & PrevTransform() const;
    unsigned int VisibilityIndex() const;
    unsigned int SceneInstance() const;
    unsigned int Teleported() const;
    float EffectTime() const;
    float Speed() const;
    float EmissionRateScale() const;
    float ParticleLifeScale() const;
    const ::NRadEngine::C4Vector & ColorScale() const;
    const ::NRadEngine::C4Vector & SpawnColor() const;
    const ::NRadEngine::C3Vector & EmitterScale() const;
    const ::NRadEngine::C3Vector & ParticleScale() const;
    const ::NRadEngine::C3Vector & ForceScale() const;
    float LocalForceScale() const;
    unsigned int SceneSetEnabled() const;
    unsigned int VisibilityEnabled() const;
    unsigned int QualityEnabled() const;
    unsigned int Enabled() const;
    unsigned int ViewportMask() const;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CGDynamicInstanceInstance> & InstanceData() const;
    const ::NRadEngine::SGProbeResources * GetReflectionProbes(unsigned __int64 &) const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> & ShapeOffsetBuffers() const;
    const ::NRadEngine::CGGPUParticleEffectData & EffectData() const;
    unsigned int HasActivity() const;
    unsigned int HasEmitted() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUParticleEffectInstance) == 400, "sizeof NRadEngine::CGGPUParticleEffectInstance");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, id) == 24, "offsetof NRadEngine::CGGPUParticleEffectInstance::id");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, transform) == 32, "offsetof NRadEngine::CGGPUParticleEffectInstance::transform");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, prevtransform) == 80, "offsetof NRadEngine::CGGPUParticleEffectInstance::prevtransform");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, psystems) == 128, "offsetof NRadEngine::CGGPUParticleEffectInstance::psystems");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, qtzinstances) == 160, "offsetof NRadEngine::CGGPUParticleEffectInstance::qtzinstances");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, texinstances) == 192, "offsetof NRadEngine::CGGPUParticleEffectInstance::texinstances");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, instdata) == 224, "offsetof NRadEngine::CGGPUParticleEffectInstance::instdata");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, ructxt) == 256, "offsetof NRadEngine::CGGPUParticleEffectInstance::ructxt");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, reflprobes) == 264, "offsetof NRadEngine::CGGPUParticleEffectInstance::reflprobes");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, reflprobeidx) == 272, "offsetof NRadEngine::CGGPUParticleEffectInstance::reflprobeidx");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, renderer) == 280, "offsetof NRadEngine::CGGPUParticleEffectInstance::renderer");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, visidx) == 288, "offsetof NRadEngine::CGGPUParticleEffectInstance::visidx");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, sceneinst) == 292, "offsetof NRadEngine::CGGPUParticleEffectInstance::sceneinst");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, teleported) == 294, "offsetof NRadEngine::CGGPUParticleEffectInstance::teleported");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, speed) == 296, "offsetof NRadEngine::CGGPUParticleEffectInstance::speed");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, time) == 300, "offsetof NRadEngine::CGGPUParticleEffectInstance::time");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, emissionratescale) == 304, "offsetof NRadEngine::CGGPUParticleEffectInstance::emissionratescale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, particlelifescale) == 308, "offsetof NRadEngine::CGGPUParticleEffectInstance::particlelifescale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, colorscale) == 312, "offsetof NRadEngine::CGGPUParticleEffectInstance::colorscale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, spawncolor) == 328, "offsetof NRadEngine::CGGPUParticleEffectInstance::spawncolor");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, emitterscale) == 344, "offsetof NRadEngine::CGGPUParticleEffectInstance::emitterscale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, particlescale) == 356, "offsetof NRadEngine::CGGPUParticleEffectInstance::particlescale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, forcescale) == 368, "offsetof NRadEngine::CGGPUParticleEffectInstance::forcescale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, localforcescale) == 380, "offsetof NRadEngine::CGGPUParticleEffectInstance::localforcescale");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, flags) == 384, "offsetof NRadEngine::CGGPUParticleEffectInstance::flags");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, vpmask) == 388, "offsetof NRadEngine::CGGPUParticleEffectInstance::vpmask");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, qualitylevels) == 392, "offsetof NRadEngine::CGGPUParticleEffectInstance::qualitylevels");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectInstance, padding) == 396, "offsetof NRadEngine::CGGPUParticleEffectInstance::padding");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetTeleported(unsigned int t) { teleported = (unsigned short)t; }
}
namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetEmissionRateScale(float v) { emissionratescale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetColorScale(const C4Vector & v) { colorscale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetEmitterScale(const C3Vector & v) { emitterscale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetForceScale(const C3Vector & v) { forcescale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetParticleLifeScale(float v) { particlelifescale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetParticleScale(const C3Vector & v) { particlescale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetLocalForceScale(float v) { localforcescale = v; }
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetViewportMask(unsigned int m) { vpmask = m; }
}
namespace NRadEngine {
inline void CGGPUParticleEffectInstance::SetSpawnColor(const C4Vector &c) { spawncolor = c; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned __int64 CGGPUPSystem::ConstantsID() const { return constantsid; }
inline const SGGPUPSystemData &CGGPUPSystem::SystemData() const { return *data; }
inline unsigned int CGGPUPSystem::MaxEffectiveParticles() const { return effectiveparticles; }
inline unsigned int CGGPUPSystem::IsInstanceTransparent(unsigned __int64 i) const {
    RAD_ASSERT(data != nullptr);
    RAD_ASSERT(i < data->mesh.nummeshes);
    const unsigned short mask = (unsigned short)(1 << i);
    return meshtranspflags.True(mask);
}
inline const SGGPUPSysEmitData &CGGPUPSystem::EmissionData() const { return idata; }
inline const CQuantizer *CGGPUPSystem::GetQuantizer(EQuantizer quantizer) const { RAD_ASSERT(qtzid < eMaxQuantizers); return quantizers[quantizer]; }
inline CGGPUPSystem::EParticleType CGGPUPSystem::ParticleType() const {
    if (data->rendermode == SGGPUPSystemData::eBillboardSprites)
        return eBillboardSprites;
    else if (data->rendermode == SGGPUPSystemData::eInstancedMesh)
        return eMesh;
    else if (data->rendermode == SGGPUPSystemData::eRibbon)
        return eRibbon;
    return ePointSprites;
}
}

namespace NRadEngine {
inline void CGGPUParticleEffectInstance::TeleportTo(const CTransfQS &t) { prevtransform = t; transform = prevtransform; SetTeleported(1); }
inline void CGGPUParticleEffectInstance::SetVisibilityIndex(unsigned int idx) { visidx = idx; }
inline void CGGPUParticleEffectInstance::SetSceneInstance(unsigned int on) { sceneinst = (unsigned short)on; }
inline void CGGPUParticleEffectInstance::SetQualityLevels(unsigned int levels) { qualitylevels = levels & 7; }
}

namespace NRadEngine {
inline unsigned int CGGPUPSystem::IsLocalSpace() const {
    RAD_ASSERT(data != nullptr);
    switch (ParticleType()) {
    case eBillboardSprites:
    case eMesh:
    case eRibbon:
        return data->flags.True(0x20);
    default:
        break;
    }
    return 0;
}
inline const CTransfQS &CGGPUParticleEffectInstance::Transform() const { return transform; }
inline const CTransfQS &CGGPUParticleEffectInstance::PrevTransform() const { return prevtransform; }
inline unsigned int CGGPUParticleEffectInstance::ViewportMask() const { return vpmask; }
inline CSymbol64 CGGPUParticleEffectInstance::AssetID() const { RAD_ASSERT(resource != nullptr); return resource->GetID().second; }
inline unsigned int CGGPUParticleEffectInstance::SceneInstance() const { return sceneinst; }
inline const SGProbeResources *CGGPUParticleEffectInstance::GetReflectionProbes(unsigned __int64 &idx) const {
    idx = reflprobeidx;
    return reflprobes;
}
inline const CSimpleTable<CGDynamicInstanceInstance> &CGGPUParticleEffectInstance::InstanceData() const { return instdata; }
}

#include "engine/libs/gs/cgpuparticleeffectresource.h"
namespace NRadEngine {
inline const CSimpleTable<CGGPUPSystem> &CGGPUParticleEffectInstance::Systems() const { return psystems; }
inline unsigned __int64 CGGPUPSystem::IndexInEffect() const { RAD_ASSERT(parent != nullptr); return this - parent->Systems().GetEntry(0); }
inline const CTableXT<CGBuffer> &CGGPUParticleEffectInstance::ShapeOffsetBuffers() const { RAD_ASSERT(resource != nullptr); const CGPUParticleEffectResource *const res = static_cast<const CGPUParticleEffectResource *>(resource); return res->ShapeOffsetBuffers(); }
inline const CGGPUParticleEffectData &CGGPUParticleEffectInstance::EffectData() const { const CGPUParticleEffectResource &resourcedata = *static_cast<const CGPUParticleEffectResource *>(resource); return resourcedata.Data(); }
}

namespace NRadEngine {
inline unsigned int CGGPUPSystem::HasActivity() const { return active; }
inline unsigned int CGGPUParticleEffectInstance::HasActivity() const {
    for (unsigned __int64 i = 0; i < psystems.Used(); ++i)
        if (psystems[i].HasActivity())
            return 1;
    return 0;
}
}

namespace NRadEngine {
inline unsigned int CGGPUParticleEffectInstance::Enabled() const { return (flags.Flags() & 3) == 3; }
inline float CGGPUParticleEffectInstance::EmissionRateScale() const { return emissionratescale; }
inline const C3Vector &CGGPUParticleEffectInstance::EmitterScale() const { return emitterscale; }
inline unsigned int CGGPUPSystem::HasEmitted() const { return activetimer != 3.402823466e+38f; }
}

inline float NRadEngine::CGGPUParticleEffectInstance::EffectTime() const { return time; }

namespace NRadEngine {
inline float CGGPUParticleEffectInstance::Speed() const { return speed; }
inline float CGGPUParticleEffectInstance::ParticleLifeScale() const { return particlelifescale; }
inline const C4Vector &CGGPUParticleEffectInstance::ColorScale() const { return colorscale; }
inline const C4Vector &CGGPUParticleEffectInstance::SpawnColor() const { return spawncolor; }
inline const C3Vector &CGGPUParticleEffectInstance::ParticleScale() const { return particlescale; }
inline const C3Vector &CGGPUParticleEffectInstance::ForceScale() const { return forcescale; }
inline float CGGPUParticleEffectInstance::LocalForceScale() const { return localforcescale; }
}

inline unsigned int NRadEngine::CGGPUParticleEffectInstance::SceneSetEnabled() const { return flags.True(1); }
inline void NRadEngine::CGGPUParticleEffectInstance::SetSceneSetEnabled(unsigned int on) { flags.SetTo(1, on); SetVisible(Enabled()); }

inline void NRadEngine::CGGPUParticleEffectInstance::SetId(unsigned __int64 a0) { id = a0; }

namespace NRadEngine { inline void CGGPUParticleEffectInstance::SetSpeed(float s) { speed = CMath::Max(0.0f, s); } }

namespace NRadEngine {
inline CGGPUPSystem::CGGPUPSystem()
    : parent(nullptr), data(nullptr), supersys(nullptr), emittertexture(nullptr), diffusetexture(nullptr), normaltexture(nullptr), speculartexture(nullptr),
      emissivetexture(nullptr), flowmaptexture(nullptr), constantsid((unsigned __int64)-1), animtime(0.0f), animloopcount(0), bursttimer(0.0f), burstcount(0),
      ran(0), maxparticles(0), effectiveparticles(0), activetimer(0.0f), active(0), _pad0(0)
{
    flags.SetTo(2, 1);
    for (unsigned __int64 i = 0; i < eMaxQuantizers; ++i)
        quantizers[i] = nullptr;
}
}

#include "gs/cgmesh.h"
namespace NRadEngine {
}

inline const ::NRadEngine::CGGPUPSysAnimation & NRadEngine::CGGPUPSystem::AnimData() const { return anim; }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::DiffuseTexture() const { return diffusetexture; }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::EmissiveTexture() const { return emissivetexture; }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::EmitterTexture() const { return emittertexture; }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::FlowMapTexture() const { return flowmaptexture; }
inline unsigned int NRadEngine::CGGPUPSystem::HideParticles() const { return flags.True(1024); }
inline unsigned int NRadEngine::CGGPUPSystem::MaxParticles() const { return maxparticles; }
inline const ::NRadEngine::CSimpleTable<::NRadEngine::CGMesh> & NRadEngine::CGGPUPSystem::Meshes() const { return meshes; }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::NormalTexture() const { return normaltexture; }
inline const ::NRadEngine::CGGPUParticleEffectInstance & NRadEngine::CGGPUPSystem::Parent() const { return *parent; }
inline void NRadEngine::CGGPUPSystem::SetConstantsID(unsigned __int64 a0) { constantsid = a0; }
inline void NRadEngine::CGGPUPSystem::SetHideParticles(unsigned int a0) { flags.SetTo(1024, a0); }
inline void NRadEngine::CGGPUPSystem::SetVisible(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::CGGPUPSystem::SetWarmedUp(unsigned int a0) { flags.SetTo(8192, a0); }
inline const ::NRadEngine::CGTexture * NRadEngine::CGGPUPSystem::SpecularTexture() const { return speculartexture; }
inline ::NRadEngine::CGGPUPSystem * NRadEngine::CGGPUPSystem::SuperSystem() { return supersys; }
inline const ::NRadEngine::CGGPUPSystem * NRadEngine::CGGPUPSystem::SuperSystem() const { return supersys; }
inline unsigned int NRadEngine::CGGPUPSystem::Visible() const { return flags.True(2); }
