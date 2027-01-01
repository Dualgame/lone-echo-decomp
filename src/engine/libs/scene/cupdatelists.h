#pragma once
#include "essentials/padding.h"
#include <stddef.h>
namespace NRadEngine {
struct _es_EUpdateType { enum EUpdateType : int { eAudioShape = 0, eSoundEmitter = 1, eSoundListener = 2, eSoundListenerLocator = 3, eDynamicMesh = 4, eGPUParticleSystem = 5, eLight = 6, eModel = 7, eParticleSystem = 8, eLevel = 9, eNone = 10 }; };
typedef _es_EUpdateType::EUpdateType EUpdateType;
}
namespace NRadEngine {
struct SUpdateIdx {
    SUpdateIdx();
    SUpdateIdx(::NRadEngine::EUpdateType, unsigned __int64);
    SUpdateIdx(const ::NRadEngine::SUpdateIdx &);
    unsigned int operator==(const ::NRadEngine::SUpdateIdx &) const;
    unsigned int operator!=(const ::NRadEngine::SUpdateIdx &) const;
    ::NRadEngine::EUpdateType type;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 idx;
};
}
static_assert(sizeof(::NRadEngine::SUpdateIdx) == 16, "sizeof NRadEngine::SUpdateIdx");
static_assert(offsetof(::NRadEngine::SUpdateIdx, type) == 0, "offsetof NRadEngine::SUpdateIdx::type");
static_assert(offsetof(::NRadEngine::SUpdateIdx, pad) == 4, "offsetof NRadEngine::SUpdateIdx::pad");
static_assert(offsetof(::NRadEngine::SUpdateIdx, idx) == 8, "offsetof NRadEngine::SUpdateIdx::idx");

namespace NRadEngine {

inline SUpdateIdx::SUpdateIdx() : type(_es_EUpdateType::eNone), idx(0xffffffff) {}
inline SUpdateIdx::SUpdateIdx(EUpdateType t, unsigned __int64 i) : type(t), idx(i) {}
inline SUpdateIdx::SUpdateIdx(const SUpdateIdx &o) : type(o.type), idx(o.idx) {}

}
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/multicore/cdependencyscheduler.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CAudioShape; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { class CSoundListener; }
namespace NRadEngine { class CSoundListenerLocator; }
namespace NRadEngine { class CDynamicMeshNode; }
namespace NRadEngine { class CGPUParticleSystemNode; }
namespace NRadEngine { class CLight; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CParticleSystemNode; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CAnimationFeature; }
namespace NRadEngine { class CPhysicsFeature; }
namespace NRadEngine { class CSkinningFeature; }
namespace NRadEngine { class CAttachmentFeature; }
namespace NRadEngine { struct SDependencyTask; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { class CScene; }
namespace NRadEngine { class CCameraMan; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CSoundStructure; }
namespace NRadEngine { class CCameraNode; }
namespace NRadEngine {
struct SCullContext {
public:
    ::NRadEngine::CGRenderer * renderer;
    ::NRadEngine::CFrustumCuller culler;
    ::NRadEngine::C44Matrix viewproj;
    ::NRadEngine::C3Vector campos;
    ::NRadEngine::C3Vector camnearplanepos;
    unsigned __int64 viewportidx;
};
}
static_assert(sizeof(::NRadEngine::SCullContext) == 480, "sizeof NRadEngine::SCullContext");
static_assert(offsetof(::NRadEngine::SCullContext, renderer) == 0, "offsetof NRadEngine::SCullContext::renderer");
static_assert(offsetof(::NRadEngine::SCullContext, culler) == 16, "offsetof NRadEngine::SCullContext::culler");
static_assert(offsetof(::NRadEngine::SCullContext, viewproj) == 384, "offsetof NRadEngine::SCullContext::viewproj");
static_assert(offsetof(::NRadEngine::SCullContext, campos) == 448, "offsetof NRadEngine::SCullContext::campos");
static_assert(offsetof(::NRadEngine::SCullContext, camnearplanepos) == 460, "offsetof NRadEngine::SCullContext::camnearplanepos");
static_assert(offsetof(::NRadEngine::SCullContext, viewportidx) == 472, "offsetof NRadEngine::SCullContext::viewportidx");
namespace NRadEngine {
class CUpdateLists {
public:
    static unsigned int enablemtproc;
    ::NRadEngine::CSpinLockPtr audioshapeslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CAudioShape *,unsigned __int64> audioshapes;
    ::NRadEngine::CSpinLockPtr soundemitterslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CSoundEmitter *,unsigned __int64> soundemitters;
    ::NRadEngine::CSpinLockPtr soundlistenerslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CSoundListener *,unsigned __int64> soundlisteners;
    ::NRadEngine::CSpinLockPtr soundlistenerlocatorslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CSoundListenerLocator *,unsigned __int64> soundlistenerlocators;
    ::NRadEngine::CSpinLockPtr dynamicmesheslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> dynamicmeshes;
    ::NRadEngine::CSpinLockPtr gpupsystemslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> gpupsystems;
    ::NRadEngine::CSpinLockPtr lightslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CLight *,unsigned __int64> lights;
    ::NRadEngine::CSpinLockPtr modelslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CModel *,unsigned __int64> models;
    ::NRadEngine::CSpinLockPtr psystemslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CParticleSystemNode *,unsigned __int64> psystems;
    ::NRadEngine::CSpinLockPtr levelslock;
    ::NRadEngine::CSimplePool<::NRadEngine::CLevel *,unsigned __int64> levels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> actorsandlevels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> renderedactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> renderedlevels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> visibleactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> visibleactorbounds;
    ::NRadEngine::CSimpleTable<::NRadEngine::CAnimationFeature *> animationfeatures;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhysicsFeature *> physicsfeatures;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSkinningFeature *> skinningfeatures;
    ::NRadEngine::CSimpleTable<::NRadEngine::CAttachmentFeature *> attachmentfeatures;
    ::NRadEngine::CDependencyScheduler depscheduler;
    ::NRadEngine::CTable<::NRadEngine::SDependencyTask> dtasks;
    unsigned int collectedmodels;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::TTaskGroup * taskgrp;
    ::NRadEngine::TTaskGroup * taskgrp2;
    ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> perthreadcollectors;
    ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> cullcontexts;
    void AddLevelsToCache();
    void CollectModels();
    void RenderObjects(const ::NRadEngine::SRenderContext &);
    static void SetEnableMTProcessing(unsigned int);
    static unsigned int EnableMTProcessing();
    void Initialize();
    void Shutdown();
    void SignalReset();
    void OnSimulationBefore(float);
    void OnSimulation(float);
    void OnSimulationAfter(float);
    void AddCullingContext(const ::NRadEngine::SCullContext &);
    void Render(::NRadEngine::CGRenderer &);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CScene *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CCameraMan *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CNode3D *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CAudioShape *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CSoundEmitter *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CSoundListener *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CSoundListenerLocator *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CSoundStructure *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CCameraNode *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CDynamicMeshNode *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CGPUParticleSystemNode *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CLight *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CModel *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CParticleSystemNode *);
    ::NRadEngine::SUpdateIdx AddNode(::NRadEngine::CLevel *);
    void RemoveNode(::NRadEngine::SUpdateIdx);
};
}
static_assert(sizeof(::NRadEngine::CUpdateLists) == 2488, "sizeof NRadEngine::CUpdateLists");
static_assert(offsetof(::NRadEngine::CUpdateLists, audioshapeslock) == 0, "offsetof NRadEngine::CUpdateLists::audioshapeslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, audioshapes) == 16, "offsetof NRadEngine::CUpdateLists::audioshapes");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundemitterslock) == 136, "offsetof NRadEngine::CUpdateLists::soundemitterslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundemitters) == 152, "offsetof NRadEngine::CUpdateLists::soundemitters");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundlistenerslock) == 272, "offsetof NRadEngine::CUpdateLists::soundlistenerslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundlisteners) == 288, "offsetof NRadEngine::CUpdateLists::soundlisteners");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundlistenerlocatorslock) == 408, "offsetof NRadEngine::CUpdateLists::soundlistenerlocatorslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, soundlistenerlocators) == 424, "offsetof NRadEngine::CUpdateLists::soundlistenerlocators");
static_assert(offsetof(::NRadEngine::CUpdateLists, dynamicmesheslock) == 544, "offsetof NRadEngine::CUpdateLists::dynamicmesheslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, dynamicmeshes) == 560, "offsetof NRadEngine::CUpdateLists::dynamicmeshes");
static_assert(offsetof(::NRadEngine::CUpdateLists, gpupsystemslock) == 680, "offsetof NRadEngine::CUpdateLists::gpupsystemslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, gpupsystems) == 696, "offsetof NRadEngine::CUpdateLists::gpupsystems");
static_assert(offsetof(::NRadEngine::CUpdateLists, lightslock) == 816, "offsetof NRadEngine::CUpdateLists::lightslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, lights) == 832, "offsetof NRadEngine::CUpdateLists::lights");
static_assert(offsetof(::NRadEngine::CUpdateLists, modelslock) == 952, "offsetof NRadEngine::CUpdateLists::modelslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, models) == 968, "offsetof NRadEngine::CUpdateLists::models");
static_assert(offsetof(::NRadEngine::CUpdateLists, psystemslock) == 1088, "offsetof NRadEngine::CUpdateLists::psystemslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, psystems) == 1104, "offsetof NRadEngine::CUpdateLists::psystems");
static_assert(offsetof(::NRadEngine::CUpdateLists, levelslock) == 1224, "offsetof NRadEngine::CUpdateLists::levelslock");
static_assert(offsetof(::NRadEngine::CUpdateLists, levels) == 1240, "offsetof NRadEngine::CUpdateLists::levels");
static_assert(offsetof(::NRadEngine::CUpdateLists, actorsandlevels) == 1360, "offsetof NRadEngine::CUpdateLists::actorsandlevels");
static_assert(offsetof(::NRadEngine::CUpdateLists, renderedactors) == 1392, "offsetof NRadEngine::CUpdateLists::renderedactors");
static_assert(offsetof(::NRadEngine::CUpdateLists, renderedlevels) == 1424, "offsetof NRadEngine::CUpdateLists::renderedlevels");
static_assert(offsetof(::NRadEngine::CUpdateLists, visibleactors) == 1456, "offsetof NRadEngine::CUpdateLists::visibleactors");
static_assert(offsetof(::NRadEngine::CUpdateLists, visibleactorbounds) == 1488, "offsetof NRadEngine::CUpdateLists::visibleactorbounds");
static_assert(offsetof(::NRadEngine::CUpdateLists, animationfeatures) == 1520, "offsetof NRadEngine::CUpdateLists::animationfeatures");
static_assert(offsetof(::NRadEngine::CUpdateLists, physicsfeatures) == 1552, "offsetof NRadEngine::CUpdateLists::physicsfeatures");
static_assert(offsetof(::NRadEngine::CUpdateLists, skinningfeatures) == 1584, "offsetof NRadEngine::CUpdateLists::skinningfeatures");
static_assert(offsetof(::NRadEngine::CUpdateLists, attachmentfeatures) == 1616, "offsetof NRadEngine::CUpdateLists::attachmentfeatures");
static_assert(offsetof(::NRadEngine::CUpdateLists, depscheduler) == 1648, "offsetof NRadEngine::CUpdateLists::depscheduler");
static_assert(offsetof(::NRadEngine::CUpdateLists, dtasks) == 2320, "offsetof NRadEngine::CUpdateLists::dtasks");
static_assert(offsetof(::NRadEngine::CUpdateLists, collectedmodels) == 2376, "offsetof NRadEngine::CUpdateLists::collectedmodels");
static_assert(offsetof(::NRadEngine::CUpdateLists, pad) == 2380, "offsetof NRadEngine::CUpdateLists::pad");
static_assert(offsetof(::NRadEngine::CUpdateLists, taskgrp) == 2384, "offsetof NRadEngine::CUpdateLists::taskgrp");
static_assert(offsetof(::NRadEngine::CUpdateLists, taskgrp2) == 2392, "offsetof NRadEngine::CUpdateLists::taskgrp2");
static_assert(offsetof(::NRadEngine::CUpdateLists, perthreadcollectors) == 2400, "offsetof NRadEngine::CUpdateLists::perthreadcollectors");
static_assert(offsetof(::NRadEngine::CUpdateLists, cullcontexts) == 2456, "offsetof NRadEngine::CUpdateLists::cullcontexts");

namespace NRadEngine {
inline void CUpdateLists::AddCullingContext(const SCullContext &context) { cullcontexts.Grow(context); }
}

namespace NRadEngine {
inline SUpdateIdx CUpdateLists::AddNode(CSoundEmitter *node)
{
    CSpinLocker l_(soundemitterslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eSoundEmitter, soundemitters.Grow(node));
}
}

namespace NRadEngine {
inline SUpdateIdx CUpdateLists::AddNode(CSoundListener *node)
{
    CSpinLocker l_(soundlistenerslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eSoundListener, soundlisteners.Grow(node));
}
}

namespace NRadEngine {
inline SUpdateIdx CUpdateLists::AddNode(CAudioShape *node)
{
    CSpinLocker l_(audioshapeslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eAudioShape, audioshapes.Grow(node));
}
inline SUpdateIdx CUpdateLists::AddNode(CSoundListenerLocator *node)
{
    CSpinLocker l_(soundlistenerlocatorslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eSoundListenerLocator, soundlistenerlocators.Grow(node));
}
inline SUpdateIdx CUpdateLists::AddNode(CGPUParticleSystemNode *node)
{
    CSpinLocker l_(gpupsystemslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eGPUParticleSystem, gpupsystems.Grow(node));
}
inline SUpdateIdx CUpdateLists::AddNode(CLight *node)
{
    CSpinLocker l_(lightslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eLight, lights.Grow(node));
}
inline SUpdateIdx CUpdateLists::AddNode(CModel *node)
{
    CSpinLocker l_(modelslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eModel, models.Grow(node));
}
inline SUpdateIdx CUpdateLists::AddNode(CLevel *node)
{
    CSpinLocker l_(levelslock, 0, 1);
    return SUpdateIdx(_es_EUpdateType::eLevel, levels.Grow(node));
}
}

namespace NRadEngine {
inline unsigned int SUpdateIdx::operator==(const SUpdateIdx &rhs) const { return type == rhs.type && idx == rhs.idx; }
}
