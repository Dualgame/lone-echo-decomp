#pragma once
#include "numerics/csphere.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cunimotion.h"
#include "engine/libs/physics/cphatmosphere.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/resource/cassetcontext.h"
#include "engine/libs/resource/cassetid.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhScript; }
namespace NRadEngine { struct SPhScriptAsset; }
#include "engine/libs/containers/ccallback.h"
namespace NRadEngine { struct SPhScriptEventRecord; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CAssetID; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhAtmosphere; }
namespace NRadEngine { class CRange; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
struct SPhScriptAsset {
public:
    ::NRadEngine::CAssetID asset;
    void *opaque;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> * bodies;
    float life;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void SendSpawnAsset(::NRadEngine::CPhScript &);
    void SendKillAsset(::NRadEngine::CPhScript &);
    void SendActivateAsset(::NRadEngine::CPhScript &);
    void SendDeactivateAsset(::NRadEngine::CPhScript &);
};
}
static_assert(sizeof(::NRadEngine::SPhScriptAsset) == 40, "sizeof NRadEngine::SPhScriptAsset");
static_assert(offsetof(::NRadEngine::SPhScriptAsset, asset) == 0, "offsetof NRadEngine::SPhScriptAsset::asset");
static_assert(offsetof(::NRadEngine::SPhScriptAsset, opaque) == 16, "offsetof NRadEngine::SPhScriptAsset::opaque");
static_assert(offsetof(::NRadEngine::SPhScriptAsset, bodies) == 24, "offsetof NRadEngine::SPhScriptAsset::bodies");
static_assert(offsetof(::NRadEngine::SPhScriptAsset, life) == 32, "offsetof NRadEngine::SPhScriptAsset::life");
static_assert(offsetof(::NRadEngine::SPhScriptAsset, flags) == 36, "offsetof NRadEngine::SPhScriptAsset::flags");
namespace NRadEngine {
struct SPhScriptEventRecord {
    ::NRadEngine::SPhScriptAsset * asset;
    enum EMode : int { eCreate = 0, eDestroy = 1, eActivate = 2, eDeactivate = 3 };
    ::NRadEngine::SPhScriptEventRecord::EMode mode;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SPhScriptEventRecord) == 16, "sizeof NRadEngine::SPhScriptEventRecord");
static_assert(offsetof(::NRadEngine::SPhScriptEventRecord, asset) == 0, "offsetof NRadEngine::SPhScriptEventRecord::asset");
static_assert(offsetof(::NRadEngine::SPhScriptEventRecord, mode) == 8, "offsetof NRadEngine::SPhScriptEventRecord::mode");
static_assert(offsetof(::NRadEngine::SPhScriptEventRecord, pad_) == 12, "offsetof NRadEngine::SPhScriptEventRecord::pad_");
typedef ::NRadEngine::CCallback<::NRadEngine::SPhScriptEventRecord const &,void> NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void;
static_assert(sizeof(::NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void) == 16, "sizeof NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void, self) == 0, "offsetof NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void::self");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void, fn) == 8, "offsetof NRadEngine_CCallback_NRadEngine_SPhScriptEventRecord_const_void::fn");
namespace NRadEngine {
class CPhScript : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 nodeid;
    ::NRadEngine::CTransfQS trs;
    ::NRadEngine::CBox bounds;
    unsigned short rbounds;
    ::NRadEngine::SPad<6> pad0_;
    ::NRadEngine::CTable<::NRadEngine::CSphere> gespheres;
    ::NRadEngine::CTable<::NRadEngine::COBB> geboxes;
    ::NRadEngine::CPhTarget atmevt;
    ::NRadEngine::CPhAtmosphere atmos;
    float priority;
    ::NRadEngine::CPhTarget shaevt;
    float shactv;
    ::NRadEngine::C3Vector shrng;
    ::NRadEngine::CRange shstr;
    float shagitate;
    ::NRadEngine::SPad<4> pad1_;
    ::NRadEngine::CPhTarget spnevt;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spspheres;
    ::NRadEngine::CTable<::NRadEngine::COBB> spboxes;
    ::NRadEngine::CTable<::NRadEngine::CAssetID> spassets;
    float sprate;
    unsigned int spmaxalive;
    ::NRadEngine::CRange splife;
    ::NRadEngine::CRange spvelx;
    ::NRadEngine::CRange spvely;
    ::NRadEngine::CRange spvelz;
    ::NRadEngine::CRange spangx;
    ::NRadEngine::CRange spangy;
    ::NRadEngine::CRange spangz;
    struct {
    public:
        unsigned int atmosenabled : 1;
        unsigned int spawnerenabled : 1;
        unsigned int spawnhidden : 1;
        unsigned int killhidden : 1;
        unsigned int killifasleep : 1;
        unsigned int sequential : 1;
        unsigned int randomori : 1;
        unsigned int hasgoalframe : 1;
        unsigned int unused : 24;
    } opts;
    float tospawn;
    ::NRadEngine::CTable<::NRadEngine::SPhScriptAsset> spawnpool;
    ::NRadEngine::CTable<unsigned __int64> spawnactv;
    ::NRadEngine::CTable<unsigned __int64> spawnfree;
    ::NRadEngine::CAssetContext context;
    ::NRadEngine::CCallback<::NRadEngine::SPhScriptEventRecord const &,void> spawnercb;
    ::NRadEngine::CUniMotion shkrx;
    ::NRadEngine::CUniMotion shkry;
    ::NRadEngine::CUniMotion shkrz;
    ::NRadEngine::CUniMotion shkrs;
    ::NRadEngine::CTransfQ shkframe;
    ::NRadEngine::CTransfQ shkframegoal;
    ::NRadEngine::C34Matrix shkframedelta;
    ::NRadEngine::C3Vector shofs;
    ::NRadEngine::SPad<4> pad2_;
protected:
    void RemoveBoundsRecord();
    void RemoveVolumes() {
        bounds.b = C3Vector(HUGE_VALF);
        bounds.t = C3Vector(-HUGE_VALF);
        gespheres.Reset();
        geboxes.Reset();
        spspheres.Reset();
        spboxes.Reset();
    }
    unsigned int BodyInterferes(const ::NRadEngine::CPhBody &);
    unsigned int PointInterferes(const ::NRadEngine::C3Vector &);
    void Translate_(const ::NRadEngine::C3Vector &);
    void AdvanceShaker();
    void AdvanceSimulation();
    void AgeAssets();
    unsigned int EligibleToDie(const ::NRadEngine::SPhScriptAsset &) const;
    void KillEligibleAssets();
    ::NRadEngine::C3Vector SpawnLocation(::NRadEngine::COBB);
    ::NRadEngine::C3Vector SpawnLocation(::NRadEngine::CSphere);
    ::NRadEngine::C3Vector SpawnLocation();
    ::NRadEngine::C3Vector SpawnVelocity();
    ::NRadEngine::C3Vector SpawnAngular();
    ::NRadEngine::C3Vector AssetCOM(::NRadEngine::SPhScriptAsset &);
    void SetAssetCOM(::NRadEngine::SPhScriptAsset &, const ::NRadEngine::C3Vector &);
    unsigned int TestAssetVisible(::NRadEngine::SPhScriptAsset &);
    void SetAssetRandomOri(::NRadEngine::CPhBody &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &);
    void SetAssetRandomOri(::NRadEngine::SPhScriptAsset &, const ::NRadEngine::C3Vector &);
    void SetAssetVelocity(::NRadEngine::SPhScriptAsset &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void SpawnAsset();
    void SpawnNewAssets();
public:
    unsigned int CanSetAtmosphere() const;
    unsigned int CanShake() const;
    unsigned int CanSpawn() const;
    static ::NRadEngine::CSymbol64 Type_();
    friend class CPhZone;
    friend struct SPhBodyScriptQuery;
    CPhScript(CSymbol64 type = type_)
        : CPhItem(type),
          rbounds(0xffff),
          gespheres(CMemParmsT<unsigned __int64>(0, 8)),
          geboxes(CMemParmsT<unsigned __int64>(0, 8)),
          priority(0.0f),
          shactv(0.0f),
          shrng(0.6f),
          shstr(1.0f),
          shagitate(1.0f),
          spspheres(CMemParmsT<unsigned __int64>(0, 8)),
          spboxes(CMemParmsT<unsigned __int64>(0, 8)),
          spassets(CMemParmsT<unsigned __int64>(0, 4)),
          sprate(1.0f),
          spmaxalive(1),
          splife(1.0f, 1.0f),
          tospawn(0.0f),
          shkrx(0.0f, CRange(), CRange(), CRange(), CRange(), CRange(), CUniMotion::eNone, 0),
          shkry(0.0f, CRange(), CRange(), CRange(), CRange(), CRange(), CUniMotion::eNone, 0),
          shkrz(0.0f, CRange(), CRange(), CRange(), CRange(), CRange(), CUniMotion::eNone, 0),
          shkrs(0.0f, CRange(), CRange(), CRange(), CRange(), CRange(), CUniMotion::eNone, 0),
          shofs(0.0f) {
        bounds.b = C3Vector(HUGE_VALF);
        bounds.t = C3Vector(-HUGE_VALF);
        opts.spawnerenabled = 0;
        opts.atmosenabled = 0;
        opts.killifasleep = 1;
        opts.killhidden = 1;
        opts.spawnhidden = 1;
        opts.sequential = 0;
        opts.randomori = 0;
        opts.hasgoalframe = 0;
        BeginShakerSimulation();
    }
    void Destruct_() {
        RAD_ASSERT(spawnpool.Used() == 0);
        spassets.Reset();
        spawnpool.Reset();
        spawnactv.Reset();
        spawnfree.Reset();
        RemoveBoundsRecord();
        RemoveVolumes();
        CPhItem::Destruct_();
    }
    ::NRadEngine::CSymbol64 NodeId() const;
    void SetNodeId(::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 Name() const;
    void SetName(::NRadEngine::CSymbol64);
    const ::NRadEngine::C3Vector & Position() const;
    const ::NRadEngine::CQuaternion & Orientation() const;
    void SetPosition(const ::NRadEngine::C3Vector &, unsigned int);
    void SetOrientation(const ::NRadEngine::CQuaternion &, unsigned int);
    const ::NRadEngine::CTransfQS & Transf() const;
    ::NRadEngine::CBox Bounds() const;
    void UpdateBounds();
    const ::NRadEngine::CTable<::NRadEngine::CSphere> & Spheres() const;
    const ::NRadEngine::CTable<::NRadEngine::COBB> & Boxes() const;
    void AddSphere(const CSphere &sphere, unsigned int updatebounds) {
        gespheres.Grow(sphere);
        bounds = CBox::Union(bounds, CBox(sphere.c - sphere.r, sphere.c + sphere.r));
        if (updatebounds)
            UpdateBounds();
    }
    void AddBox(const ::NRadEngine::COBB &, unsigned int);
    const ::NRadEngine::CPhTarget & AtmosphereEvent() const;
    void SetAtmosphereEvent(const ::NRadEngine::CPhTarget &);
    unsigned int AtmosphereEnabled() const;
    void SetAtmosphereEnabled(unsigned int);
    const ::NRadEngine::CPhAtmosphere & Atmosphere() const;
    ::NRadEngine::CPhAtmosphere & Atmosphere();
    float AtmospherePriority() const;
    void SetAtmospherePriority(float);
    const ::NRadEngine::CPhTarget & ShakerEvent() const;
    void SetShakerEvent(const ::NRadEngine::CPhTarget &);
    float ShakerEffect() const;
    void SetShakerEffect(float);
    const ::NRadEngine::C3Vector & ShakerRange() const;
    void SetShakerRange(const ::NRadEngine::C3Vector &);
    const ::NRadEngine::CRange & ShakerStrength() const;
    ::NRadEngine::CRange & ShakerStrength();
    float ShakerAgitation() const;
    void ShakerSetAgitation(float);
    unsigned int HasFrameGoal() const;
    const ::NRadEngine::CTransfQ & ShakerFrame() const;
    const ::NRadEngine::CTransfQ & ShakerFrameGoal() const;
    const ::NRadEngine::C34Matrix & ShakerFrameDelta() const;
    void SetShakerFrame(const ::NRadEngine::CTransfQ &);
    void SetShakerFrameGoal(const ::NRadEngine::CTransfQ &);
    void BeginShakerSimulation();
    ::NRadEngine::C3Vector ShakerDelta() const;
    void SetSpawnerCallback(const ::NRadEngine::CCallback<::NRadEngine::SPhScriptEventRecord const &,void> &);
    const ::NRadEngine::CPhTarget & SpawnEvent() const;
    void SetSpawnEvent(const ::NRadEngine::CPhTarget &);
    unsigned int SpawnEnabled() const;
    unsigned int SpawnHidden() const;
    unsigned int KillHidden() const;
    unsigned int KillOnlyIfAsleep() const;
    void SetSpawnEnabled(unsigned int);
    void SetSpawnHidden(unsigned int);
    void SetKillHidden(unsigned int);
    void SetKillOnlyIfAsleep(unsigned int);
    unsigned int SpawnSequentialAssets() const;
    void SetSpawnSequentialAssets(unsigned int);
    unsigned int SpawnRandomOrient() const;
    void SetSpawnRandomOrient(unsigned int);
    const ::NRadEngine::CTable<::NRadEngine::CAssetID> & SpawnAssets() const;
    float SpawnRate() const;
    unsigned int SpawnMaxAlive() const;
    void SetSpawnRate(float);
    void SetSpawnMaxAlive(unsigned int);
    const ::NRadEngine::CRange & SpawnLife() const;
    ::NRadEngine::CRange & SpawnLife();
    const ::NRadEngine::CRange & SpawnVelocityX() const;
    ::NRadEngine::CRange & SpawnVelocityX();
    const ::NRadEngine::CRange & SpawnVelocityY() const;
    ::NRadEngine::CRange & SpawnVelocityY();
    const ::NRadEngine::CRange & SpawnVelocityZ() const;
    ::NRadEngine::CRange & SpawnVelocityZ();
    const ::NRadEngine::CRange & SpawnAngularX() const;
    ::NRadEngine::CRange & SpawnAngularX();
    const ::NRadEngine::CRange & SpawnAngularY() const;
    ::NRadEngine::CRange & SpawnAngularY();
    const ::NRadEngine::CRange & SpawnAngularZ() const;
    ::NRadEngine::CRange & SpawnAngularZ();
    unsigned __int64 AliveAssets() const;
    unsigned __int64 ExpiredAssets() const;
    const ::NRadEngine::CTable<::NRadEngine::CSphere> & SpawnSpheres() const;
    const ::NRadEngine::CTable<::NRadEngine::COBB> & SpawnBoxes() const;
    void AddSpawnSphere(const CSphere &sphere, unsigned int updatebounds) {
        spspheres.Grow(sphere);
        bounds = CBox::Union(bounds, CBox(sphere.c - sphere.r, sphere.c + sphere.r));
        if (updatebounds)
            UpdateBounds();
    }
    void AddSpawnBox(const ::NRadEngine::COBB &, unsigned int);
    void AddSpawnableAsset(::NRadEngine::CAssetID);
    void KillAllAssets();
    void CreateAllAssets();
    ::NRadEngine::C3Vector Centroid() const;
    unsigned __int64 MemoryUsage() const;
    template <class TABLE> friend struct SPhTranslateTask;
};
}
static_assert(sizeof(::NRadEngine::CPhScript) == 2040, "sizeof NRadEngine::CPhScript");
static_assert(offsetof(::NRadEngine::CPhScript, name) == 56, "offsetof NRadEngine::CPhScript::name");
static_assert(offsetof(::NRadEngine::CPhScript, nodeid) == 64, "offsetof NRadEngine::CPhScript::nodeid");
static_assert(offsetof(::NRadEngine::CPhScript, trs) == 72, "offsetof NRadEngine::CPhScript::trs");
static_assert(offsetof(::NRadEngine::CPhScript, bounds) == 120, "offsetof NRadEngine::CPhScript::bounds");
static_assert(offsetof(::NRadEngine::CPhScript, rbounds) == 144, "offsetof NRadEngine::CPhScript::rbounds");
static_assert(offsetof(::NRadEngine::CPhScript, pad0_) == 146, "offsetof NRadEngine::CPhScript::pad0_");
static_assert(offsetof(::NRadEngine::CPhScript, gespheres) == 152, "offsetof NRadEngine::CPhScript::gespheres");
static_assert(offsetof(::NRadEngine::CPhScript, geboxes) == 208, "offsetof NRadEngine::CPhScript::geboxes");
static_assert(offsetof(::NRadEngine::CPhScript, atmevt) == 264, "offsetof NRadEngine::CPhScript::atmevt");
static_assert(offsetof(::NRadEngine::CPhScript, atmos) == 288, "offsetof NRadEngine::CPhScript::atmos");
static_assert(offsetof(::NRadEngine::CPhScript, priority) == 804, "offsetof NRadEngine::CPhScript::priority");
static_assert(offsetof(::NRadEngine::CPhScript, shaevt) == 808, "offsetof NRadEngine::CPhScript::shaevt");
static_assert(offsetof(::NRadEngine::CPhScript, shactv) == 832, "offsetof NRadEngine::CPhScript::shactv");
static_assert(offsetof(::NRadEngine::CPhScript, shrng) == 836, "offsetof NRadEngine::CPhScript::shrng");
static_assert(offsetof(::NRadEngine::CPhScript, shstr) == 848, "offsetof NRadEngine::CPhScript::shstr");
static_assert(offsetof(::NRadEngine::CPhScript, shagitate) == 856, "offsetof NRadEngine::CPhScript::shagitate");
static_assert(offsetof(::NRadEngine::CPhScript, pad1_) == 860, "offsetof NRadEngine::CPhScript::pad1_");
static_assert(offsetof(::NRadEngine::CPhScript, spnevt) == 864, "offsetof NRadEngine::CPhScript::spnevt");
static_assert(offsetof(::NRadEngine::CPhScript, spspheres) == 888, "offsetof NRadEngine::CPhScript::spspheres");
static_assert(offsetof(::NRadEngine::CPhScript, spboxes) == 944, "offsetof NRadEngine::CPhScript::spboxes");
static_assert(offsetof(::NRadEngine::CPhScript, spassets) == 1000, "offsetof NRadEngine::CPhScript::spassets");
static_assert(offsetof(::NRadEngine::CPhScript, sprate) == 1056, "offsetof NRadEngine::CPhScript::sprate");
static_assert(offsetof(::NRadEngine::CPhScript, spmaxalive) == 1060, "offsetof NRadEngine::CPhScript::spmaxalive");
static_assert(offsetof(::NRadEngine::CPhScript, splife) == 1064, "offsetof NRadEngine::CPhScript::splife");
static_assert(offsetof(::NRadEngine::CPhScript, spvelx) == 1072, "offsetof NRadEngine::CPhScript::spvelx");
static_assert(offsetof(::NRadEngine::CPhScript, spvely) == 1080, "offsetof NRadEngine::CPhScript::spvely");
static_assert(offsetof(::NRadEngine::CPhScript, spvelz) == 1088, "offsetof NRadEngine::CPhScript::spvelz");
static_assert(offsetof(::NRadEngine::CPhScript, spangx) == 1096, "offsetof NRadEngine::CPhScript::spangx");
static_assert(offsetof(::NRadEngine::CPhScript, spangy) == 1104, "offsetof NRadEngine::CPhScript::spangy");
static_assert(offsetof(::NRadEngine::CPhScript, spangz) == 1112, "offsetof NRadEngine::CPhScript::spangz");
static_assert(offsetof(::NRadEngine::CPhScript, opts) == 1120, "offsetof NRadEngine::CPhScript::opts");
static_assert(offsetof(::NRadEngine::CPhScript, tospawn) == 1124, "offsetof NRadEngine::CPhScript::tospawn");
static_assert(offsetof(::NRadEngine::CPhScript, spawnpool) == 1128, "offsetof NRadEngine::CPhScript::spawnpool");
static_assert(offsetof(::NRadEngine::CPhScript, spawnactv) == 1184, "offsetof NRadEngine::CPhScript::spawnactv");
static_assert(offsetof(::NRadEngine::CPhScript, spawnfree) == 1240, "offsetof NRadEngine::CPhScript::spawnfree");
static_assert(offsetof(::NRadEngine::CPhScript, context) == 1296, "offsetof NRadEngine::CPhScript::context");
static_assert(offsetof(::NRadEngine::CPhScript, spawnercb) == 1320, "offsetof NRadEngine::CPhScript::spawnercb");
static_assert(offsetof(::NRadEngine::CPhScript, shkrx) == 1336, "offsetof NRadEngine::CPhScript::shkrx");
static_assert(offsetof(::NRadEngine::CPhScript, shkry) == 1480, "offsetof NRadEngine::CPhScript::shkry");
static_assert(offsetof(::NRadEngine::CPhScript, shkrz) == 1624, "offsetof NRadEngine::CPhScript::shkrz");
static_assert(offsetof(::NRadEngine::CPhScript, shkrs) == 1768, "offsetof NRadEngine::CPhScript::shkrs");
static_assert(offsetof(::NRadEngine::CPhScript, shkframe) == 1912, "offsetof NRadEngine::CPhScript::shkframe");
static_assert(offsetof(::NRadEngine::CPhScript, shkframegoal) == 1944, "offsetof NRadEngine::CPhScript::shkframegoal");
static_assert(offsetof(::NRadEngine::CPhScript, shkframedelta) == 1976, "offsetof NRadEngine::CPhScript::shkframedelta");
static_assert(offsetof(::NRadEngine::CPhScript, shofs) == 2024, "offsetof NRadEngine::CPhScript::shofs");
static_assert(offsetof(::NRadEngine::CPhScript, pad2_) == 2036, "offsetof NRadEngine::CPhScript::pad2_");
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/numerics/cobb.h"
namespace NRadEngine {
inline void CPhScript::AddBox(const COBB &box, unsigned int updatebounds) {
    geboxes.Grow(box);
    box.ComputeAABB(&bounds);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhScript::AddSpawnBox(const COBB &box, unsigned int updatebounds) {
    spboxes.Grow(box);
    box.ComputeAABB(&bounds);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhScript::SetAtmosphereEnabled(unsigned int on) { opts.atmosenabled = on; }
inline void CPhScript::SetSpawnEnabled(unsigned int on) { opts.spawnerenabled = on; }
inline void CPhScript::SetSpawnHidden(unsigned int on) { opts.spawnhidden = on; }
inline void CPhScript::SetKillHidden(unsigned int on) { opts.killhidden = on; }
inline void CPhScript::SetKillOnlyIfAsleep(unsigned int on) { opts.killifasleep = on; }
inline void CPhScript::SetSpawnRandomOrient(unsigned int on) { opts.randomori = on; }
inline void CPhScript::SetSpawnSequentialAssets(unsigned int on) { opts.sequential = on; }
inline void CPhScript::SetShakerEffect(float k) { RAD_ASSERT(k >= .0f); shactv = k; }
inline void CPhScript::SetShakerRange(const C3Vector & v) { shrng = v; }
inline CRange &CPhScript::ShakerStrength() { return shstr; }
inline void CPhScript::ShakerSetAgitation(float v) { shagitate = v; }
inline void CPhScript::SetPosition(const C3Vector &pos, unsigned int updatebounds) {
    trs.SetT(pos);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhScript::SetOrientation(const CQuaternion &ori, unsigned int updatebounds) {
    trs.SetQ(ori);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhScript::SetShakerEvent(const CPhTarget &event) { shaevt = event; }
inline void CPhScript::SetSpawnEvent(const CPhTarget &event) { spnevt = event; }
inline void CPhScript::SetSpawnRate(float v) { sprate = v; }
inline void CPhScript::SetSpawnMaxAlive(unsigned int v) { spmaxalive = v; }
inline CRange &CPhScript::SpawnLife() { return splife; }
inline CRange &CPhScript::SpawnVelocityX() { return spvelx; }
inline CRange &CPhScript::SpawnVelocityY() { return spvely; }
inline CRange &CPhScript::SpawnVelocityZ() { return spvelz; }
inline CRange &CPhScript::SpawnAngularX() { return spangx; }
inline CRange &CPhScript::SpawnAngularY() { return spangy; }
inline CRange &CPhScript::SpawnAngularZ() { return spangz; }
}

namespace NRadEngine { inline CSymbol64 CPhScript::Type_() { return type_; } }

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CPhScript::AtmosphereEnabled() const { return opts.atmosenabled; }
inline unsigned int CPhScript::CanSetAtmosphere() const { return AtmosphereEnabled() && (gespheres.Used() > 0 || geboxes.Used() > 0); }
}
namespace NRadEngine {
inline unsigned int CPhScript::HasFrameGoal() const { return opts.hasgoalframe; }
inline const CTransfQ &CPhScript::ShakerFrame() const { return shkframe; }
}
namespace NRadEngine {
inline C3Vector CPhScript::ShakerDelta() const { return shofs; }
inline const C34Matrix & CPhScript::ShakerFrameDelta() const { return shkframedelta; }
}

namespace NRadEngine {
inline unsigned int CPhScript::SpawnEnabled() const { return opts.spawnerenabled; }
inline unsigned int CPhScript::SpawnHidden() const { return opts.spawnhidden; }
inline unsigned int CPhScript::SpawnRandomOrient() const { return opts.randomori; }
inline unsigned int CPhScript::SpawnSequentialAssets() const { return opts.sequential; }
inline unsigned int CPhScript::CanSpawn() const { return SpawnEnabled() && spassets.Used() > 0 && (spspheres.Used() > 0 || spboxes.Used() > 0); }
}

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
}

#include <math.h>
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CPhScript::AddSpawnableAsset(::NRadEngine::CAssetID a0) { spassets.Grow(a0); }
inline unsigned __int64 NRadEngine::CPhScript::AliveAssets() const { return spawnactv.Used(); }
inline ::NRadEngine::CPhAtmosphere & NRadEngine::CPhScript::Atmosphere() { return atmos; }
inline float NRadEngine::CPhScript::AtmospherePriority() const { return priority; }
inline const ::NRadEngine::C3Vector & NRadEngine::CPhScript::Position() const { return trs.T(); }
inline void NRadEngine::CPhScript::SetAtmosphereEvent(const ::NRadEngine::CPhTarget &a0) { atmevt = a0; }
inline void NRadEngine::CPhScript::SetAtmospherePriority(float a0) { priority = a0; }
inline void NRadEngine::CPhScript::SetName(::NRadEngine::CSymbol64 a0) { name = a0; }
inline void NRadEngine::CPhScript::SetNodeId(::NRadEngine::CSymbol64 a0) { nodeid = a0; }
