#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgfseffectsresource.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CSoundVolume; }
namespace NRadEngine { class CSoundPortal; }
namespace NRadEngine { class CLuaState; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { class CLevelLoadOptions; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CEngine; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { struct SBVHHit; }
namespace NRadEngine { class CBVHHitUserData; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { class CGFSEffectsResource; }
namespace NRadEngine {
struct SModelEntry {
    SModelEntry();
    ::NRadEngine::CModel * model;
    ::NRadEngine::CPhysicsNode * physics;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CTarget> * animtrees;
};
}
static_assert(sizeof(::NRadEngine::SModelEntry) == 24, "sizeof NRadEngine::SModelEntry");
static_assert(offsetof(::NRadEngine::SModelEntry, model) == 0, "offsetof NRadEngine::SModelEntry::model");
static_assert(offsetof(::NRadEngine::SModelEntry, physics) == 8, "offsetof NRadEngine::SModelEntry::physics");
static_assert(offsetof(::NRadEngine::SModelEntry, animtrees) == 16, "offsetof NRadEngine::SModelEntry::animtrees");
namespace NRadEngine {
class CLevelLoadOptions : public ::NRadEngine::CModelLoadOptions {
public:
    ::NRadEngine::CTransfQ transform;
    CLevelLoadOptions();
    unsigned int IgnoreRefSettings() const;
    const ::NRadEngine::CTransfQ & Transform() const;
    void SetIgnoreRefSettings(unsigned int);
    void SetTransform(const ::NRadEngine::CTransfQ &);
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadOptions) == 104, "sizeof NRadEngine::CLevelLoadOptions");
static_assert(offsetof(::NRadEngine::CLevelLoadOptions, transform) == 72, "offsetof NRadEngine::CLevelLoadOptions::transform");
namespace NRadEngine {
class CLevel : public ::NRadEngine::CPhysicsNode {
public:
    ::NRadEngine::CTable<::NRadEngine::CSoundVolume *> soundvolumes;
    ::NRadEngine::CTable<::NRadEngine::CSoundPortal *> soundportals;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGFSEffectsResource> fseffects;
    ::NRadEngine::CModel * model;
    ::NRadEngine::CLuaState * luastate;
    ::NRadEngine::CSymbol64 assetid;
    unsigned int modelloadstate;
    unsigned int active;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CLevel(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CLevel();
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    virtual int Load(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &);
    virtual int Load(::NRadEngine::CSymbol64, const ::NRadEngine::CLevelLoadOptions &);
    int LoadDynamicLevel(::NRadEngine::CSymbol64);
    int LoadHeartbeat(::NRadEngine::CSymbol64, const ::NRadEngine::CLevelLoadOptions &);
    virtual int Unload();
    void OnSimulationBefore(float);
    void OnSimulation(float);
    void OnSimulationAfter(float);
    virtual void Render(const ::NRadEngine::SRenderContext &);
    virtual void PushTransformToPhysics(const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    virtual void PullTransformFromPhysics(const ::NRadEngine::CTransfQ &);
    int SetGlobalEffects(const ::NRadEngine::CEngine &);
    void UnsetGlobalEffects();
    void SetLuaState(::NRadEngine::CLuaState *);
    const ::NRadEngine::CGMaterialFX * GetMaterialFX(const ::NRadEngine::SBVHHit &) const;
    const ::NRadEngine::CGMaterialFX * GetMaterialFX(const ::NRadEngine::CBVHHitUserData &) const;
    const ::NRadEngine::CGMaterialFX * GetMaterialFX(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CGMaterial * GetMaterial(const ::NRadEngine::SBVHHit &) const;
    const ::NRadEngine::CGMaterial * GetMaterial(const ::NRadEngine::CBVHHitUserData &) const;
    const ::NRadEngine::CModel * Model() const;
    ::NRadEngine::CModel * Model();
    const ::NRadEngine::CGScene * Scene() const;
    ::NRadEngine::CGScene * Scene();
    const ::NRadEngine::CShapeList * ShapeList() const;
    const ::NRadEngine::CGFSEffectsResource * FSEffects() const;
    ::NRadEngine::CSymbol64 AssetID() const;
    ::NRadEngine::CLuaState * LuaState() const;
    ::NRadEngine::CTable<::NRadEngine::CSoundVolume *> & SoundVolumes();
    ::NRadEngine::CTable<::NRadEngine::CSoundPortal *> & SoundPortals();
    virtual unsigned int Loaded() const;
    virtual unsigned int IsActive();
    virtual unsigned int IsPrimary();
    void SetActive(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CLevel) == 456, "sizeof NRadEngine::CLevel");
static_assert(offsetof(::NRadEngine::CLevel, soundvolumes) == 288, "offsetof NRadEngine::CLevel::soundvolumes");
static_assert(offsetof(::NRadEngine::CLevel, soundportals) == 344, "offsetof NRadEngine::CLevel::soundportals");
static_assert(offsetof(::NRadEngine::CLevel, fseffects) == 400, "offsetof NRadEngine::CLevel::fseffects");
static_assert(offsetof(::NRadEngine::CLevel, model) == 424, "offsetof NRadEngine::CLevel::model");
static_assert(offsetof(::NRadEngine::CLevel, luastate) == 432, "offsetof NRadEngine::CLevel::luastate");
static_assert(offsetof(::NRadEngine::CLevel, assetid) == 440, "offsetof NRadEngine::CLevel::assetid");
static_assert(offsetof(::NRadEngine::CLevel, modelloadstate) == 448, "offsetof NRadEngine::CLevel::modelloadstate");
static_assert(offsetof(::NRadEngine::CLevel, active) == 452, "offsetof NRadEngine::CLevel::active");

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kLevelError = RAD_SYM("Level: ");
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CLevel::Category_() { return ::NRadEngine::CPhysicsNode::Category_(); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CLevel::Identity_() { return RAD_SYM("CLevel"); }
}

namespace NRadEngine {
inline CModel *CLevel::Model() { return model; }
inline CGScene *CLevel::Scene() { return model ? &model->Scene() : 0; }
}

inline void NRadEngine::CLevel::SetActive(unsigned int active_) { active = active_; }

inline NRadEngine::CSymbol64 NRadEngine::CLevel::AssetID() const { return assetid; }

namespace NRadEngine { inline unsigned int CLevelLoadOptions::IgnoreRefSettings() const { return flags.True(256); } }

#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/cerrmsg.h"
namespace NRadEngine {
inline int CLevel::Load(CSymbol64, const CModelLoadOptions &) {
    return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\nodes/clevel.h", 0xe5, kLevelError, "Loading level node with the wrong options, use CLevelLoadOptions instead"));
}
}

#include "presence/ctarget.h"
namespace NRadEngine {
inline unsigned int CLevel::StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CPhysicsNode::StaticIsA(category, identity); }
inline unsigned int CLevel::IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
inline void CLevel::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline unsigned int CLevel::Loaded() const { return modelloadstate == 4; }
inline unsigned int CLevel::IsActive() { return active; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SModelEntry::SModelEntry() : model(nullptr), physics(nullptr), animtrees(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CGFSEffectsResource * NRadEngine::CLevel::FSEffects() const { return fseffects.Resource(); }
inline ::NRadEngine::CTable<::NRadEngine::CSoundPortal *> & NRadEngine::CLevel::SoundPortals() { return soundportals; }
inline ::NRadEngine::CTable<::NRadEngine::CSoundVolume *> & NRadEngine::CLevel::SoundVolumes() { return soundvolumes; }
inline void NRadEngine::CLevel::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPhysicsNode::Category_(); a1 = ::NRadEngine::CPhysicsNode::Identity_(); } else ::NRadEngine::CPhysicsNode::StaticParentInfo(a0, a1, a2 - 1); }
inline void NRadEngine::CLevelLoadOptions::SetTransform(const ::NRadEngine::CTransfQ &a0) { transform = a0; }
inline const ::NRadEngine::CTransfQ & NRadEngine::CLevelLoadOptions::Transform() const { return transform; }

inline const ::NRadEngine::CPresenceTaggedInit &NRadEngine::CLevel::DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }

namespace NRadEngine {
inline unsigned int CLevel::IsPrimary() { return 1; }
}
