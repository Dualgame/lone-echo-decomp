#pragma once
#include "engine/libs/numerics/cnurbscurve.h"

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/runtime/data/ssplinedata.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SSplineData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CNurbsCurve; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14SyncGrabCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14SyncGrabCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14SyncGrabCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
    struct SSyncGrabDefinition;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD) == 1, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD");
struct NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::COBB syncvolume;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> refpoints;
    ::NRadEngine::SSplineData spline;
    unsigned int grabtype;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CTransfQ refori;
    ::NRadEngine::CTransfQ invrefori;
    ::NRadEngine::CTransfQ lhrefori;
    ::NRadEngine::CTransfQ lhinvrefori;
    ::NRadEngine::CSymbol64 leftgripanim;
    ::NRadEngine::CSymbol64 rightgripanim;
    ::NRadEngine::CSymbol64 propanim;
    SSyncGrabDefinition() {
        name = leftgripanim = rightgripanim = kEmptySymbol;
        flags = 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(name);
        RAD_INSPECT(syncvolume);
        RAD_INSPECT_TABLE(refpoints, "refpoints");
        RAD_INSPECT(spline);
        RAD_INSPECT(grabtype);
        RAD_INSPECT(flags);
        RAD_INSPECT_FLAG(flags, 0x1u, "AllowInvertedGrab");
        RAD_INSPECT(refori);
        RAD_INSPECT(invrefori);
        RAD_INSPECT(lhrefori);
        RAD_INSPECT(lhinvrefori);
        RAD_INSPECT(leftgripanim);
        RAD_INSPECT(rightgripanim);
        RAD_INSPECT(propanim);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition) == 496, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, name) == 0, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, syncvolume) == 8, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::syncvolume");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, refpoints) == 48, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::refpoints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, spline) == 104, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::spline");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, grabtype) == 336, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::grabtype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, flags) == 340, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, refori) == 344, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::refori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, invrefori) == 376, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::invrefori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, lhrefori) == 408, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::lhrefori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, lhinvrefori) == 440, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::lhinvrefori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, leftgripanim) == 472, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::leftgripanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, rightgripanim) == 480, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::rightgripanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition, propanim) == 488, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition::propanim");
struct NRadEngine::NRadGame::SR14SyncGrabCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SSplineData> splines;
    SInitData() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD::SInitData) == 56, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SInitData, splines) == 0, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SInitData::splines");
struct NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName gripanimset;
    ::NRadEngine::CAssetName propanimset;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> names;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CTransfQ> > refpointtables;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> reforis;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> invreforis;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> lhreforis;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> lhinvreforis;
    ::NRadEngine::CTableXT<::NRadEngine::COBB> syncvolumes;
    ::NRadEngine::CTable<unsigned int> grabtypes;
    ::NRadEngine::CTable<::NRadEngine::CFlagsT<unsigned int,1> > flags;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> closestrefs;
    ::NRadEngine::CTable<float> radii;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> lefthandgripanims;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> righthandgripanims;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> propanims;
    unsigned __int64 blendtime;
    float synctime;
    float socketsynctime;
    float desynctime;
    unsigned int synchandtoobj;
    SRuntimeData() {
        gripanimset = CAssetName(kEmptySymbol);
        blendtime = 0;
        synctime = 0.0f;
        socketsynctime = 0.0f;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(gripanimset);
        RAD_INSPECT(propanimset);
        RAD_INSPECT_TABLE(names, "names");
        RAD_INSPECT_TABLE(refpointtables, "refpointtables");
        RAD_INSPECT_TABLE(reforis, "reforis");
        RAD_INSPECT_TABLE(invreforis, "invreforis");
        RAD_INSPECT_TABLE(lhreforis, "lhreforis");
        RAD_INSPECT_TABLE(lhinvreforis, "lhinvreforis");
        RAD_INSPECT_TABLE(syncvolumes, "syncvolumes");
        RAD_INSPECT_TABLE(grabtypes, "grabtypes");
        RAD_INSPECT_TABLE(flags, "flags");
        RAD_INSPECT_TABLE(closestrefs, "closestrefs");
        RAD_INSPECT_TABLE(radii, "radii");
        RAD_INSPECT_TABLE(lefthandgripanims, "lefthandgripanims");
        RAD_INSPECT_TABLE(righthandgripanims, "righthandgripanims");
        RAD_INSPECT_TABLE(propanims, "propanims");
        RAD_INSPECT(blendtime);
        RAD_INSPECT(synctime);
        RAD_INSPECT(socketsynctime);
        RAD_INSPECT(desynctime);
        RAD_INSPECT(synchandtoobj);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData) == 824, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, gripanimset) == 0, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::gripanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, propanimset) == 8, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::propanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, names) == 16, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::names");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, refpointtables) == 72, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::refpointtables");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, reforis) == 128, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::reforis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, invreforis) == 184, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::invreforis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, lhreforis) == 240, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::lhreforis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, lhinvreforis) == 296, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::lhinvreforis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, syncvolumes) == 352, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::syncvolumes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, grabtypes) == 408, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::grabtypes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, flags) == 464, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, closestrefs) == 520, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::closestrefs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, radii) == 576, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::radii");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, lefthandgripanims) == 632, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::lefthandgripanims");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, righthandgripanims) == 688, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::righthandgripanims");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, propanims) == 744, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::propanims");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, blendtime) == 800, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::blendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, synctime) == 808, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::synctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, socketsynctime) == 812, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::socketsynctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, desynctime) == 816, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::desynctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData, synchandtoobj) == 820, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData::synchandtoobj");
struct NRadEngine::NRadGame::SR14SyncGrabCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName gripanimset;
    ::NRadEngine::CAssetName propanimset;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SyncGrabCD::SSyncGrabDefinition> definitions;
    unsigned __int64 blendtime;
    float synctime;
    float socketsynctime;
    float desynctime;
    unsigned int synchandtoobj;
    SProperties() {
        gripanimset = CAssetName(kEmptySymbol);
        blendtime = 0;
        synctime = 0.0f;
        socketsynctime = 0.0f;
        desynctime = 0.0f;
        synchandtoobj = 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(gripanimset);
        RAD_INSPECT(propanimset);
        RAD_INSPECT_TABLE(definitions, "definitions");
        RAD_INSPECT(blendtime);
        RAD_INSPECT(synctime);
        RAD_INSPECT(socketsynctime);
        RAD_INSPECT(desynctime);
        RAD_INSPECT(synchandtoobj);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties) == 128, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, gripanimset) == 32, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::gripanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, propanimset) == 40, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::propanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, definitions) == 48, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::definitions");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, blendtime) == 104, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::blendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, synctime) == 112, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::synctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, socketsynctime) == 116, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::socketsynctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, desynctime) == 120, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::desynctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties, synchandtoobj) == 124, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::synchandtoobj");
struct NRadEngine::NRadGame::SR14SyncGrabCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SyncGrabCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SyncGrabCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SRuntimeData rd;
        SInitData id;
        for (unsigned __int64 i = 0; i < entry.definitions.Used(); ++i) {
            SSyncGrabDefinition &def = entry.definitions[i];
            float radius = 0.0f;
            C3Vector closest;
            if (def.grabtype == 1 || def.grabtype == 2 || def.grabtype == 3) {
                if (def.spline.controlpoints.Used() == 0)
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14syncgrabcs.h", 0x136, RAD_SYM("RAD:DATA ERROR"), "Cannot have R14SyncGrab component with a 'Cylinder', 'Circle', or 'Edge' grab definition and no curve");
                CNurbsCurve temp;
                def.spline.SetupNurbsCurve(temp);
                RAD_RETURN_ON_ERROR(temp.Validate());
                temp.CalcSamples(def.spline.samples);
                temp.CalcDerivatives(def.spline.derivatives);
                temp.Closest(closest, def.refori.T(), 0.0f, 0.001f);
                radius = (closest - def.refori.T()).Mag();
            }
            rd.closestrefs.Grow(closest);
            rd.radii.Grow(radius);
            id.splines.Grow(def.spline);
        }
        initdatatable.Grow(id);
        rd.gripanimset = entry.gripanimset;
        rd.propanimset = entry.propanimset;
        rd.blendtime = entry.blendtime * 33333;
        rd.synctime = entry.synctime;
        rd.socketsynctime = entry.socketsynctime;
        rd.desynctime = entry.desynctime;
        rd.synchandtoobj = entry.synchandtoobj;
        if (CMath::FuzzyCmpLT(rd.synctime, 0.0f, 4.76837158e-07f))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14syncgrabcs.h", 0x156, RAD_SYM("RAD:DATA ERROR"), "R14SyncGrab has a negative sync time!");
        for (unsigned __int64 i = 0; i < entry.definitions.Used(); ++i) {
            SSyncGrabDefinition &def = entry.definitions[i];
            rd.lefthandgripanims.Grow(def.leftgripanim);
            rd.righthandgripanims.Grow(def.rightgripanim);
            rd.propanims.Grow(def.propanim);
            rd.grabtypes.Grow(def.grabtype);
            rd.names.Grow(def.name);
            if (def.grabtype == 0 && def.refpoints.Used() == 0)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14syncgrabcs.h", 0x162, RAD_SYM("RAD:DATA ERROR"), "Cannot have R14SyncGrab component with a'RefPoint' grab definition and no ref points");
            rd.refpointtables.Grow(def.refpoints);
            rd.reforis.Grow(def.refori);
            rd.invreforis.Grow(def.invrefori);
            rd.lhreforis.Grow(def.lhrefori);
            rd.lhinvreforis.Grow(def.lhinvrefori);
            rd.syncvolumes.Grow(def.syncvolume);
            rd.flags.Grow(def.flags);
        }
        runtimedatatable.Grow(rd);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(initdatatable, "initdatatable");
        RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14SyncGrabCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14SyncGrabCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14SyncGrabCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CSymbol64 activegrab;
    ::NRadEngine::CTableXT<::NRadEngine::CNurbsCurve> curves;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle anim;
    ::NRadEngine::SCompactPoolHandle socketplug;
    ::NRadEngine::CTransfQ inittrans;
    ::NRadEngine::CTransfQ tgttrans;
    float synctime;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    void Transfer(SR14SyncGrabCI &from) {
        dataidx = from.dataidx;
        transform = from.transform;
        touchinteract = from.touchinteract;
        anim = from.anim;
        socketplug = from.socketplug;
        inittrans = from.inittrans;
        tgttrans = from.tgttrans;
        synctime = from.synctime;
        flags = from.flags;
        graboffset = from.graboffset;
        curves.Transfer(from.curves);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SyncGrabCI) == 224, "sizeof NRadEngine::NRadGame::SR14SyncGrabCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, activegrab) == 8, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::activegrab");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, curves) == 16, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::curves");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, transform) == 72, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, touchinteract) == 76, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, anim) == 80, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, socketplug) == 84, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::socketplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, inittrans) == 88, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::inittrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, tgttrans) == 120, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::tgttrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, synctime) == 152, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::synctime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, flags) == 156, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SyncGrabCI, graboffset) == 160, "offsetof NRadEngine::NRadGame::SR14SyncGrabCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14SyncGrabCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14SyncGrabCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SyncGrabCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> body;
protected:
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitSyncGrabCI(::NRadEngine::NRadGame::SR14SyncGrabCI &, const ::NRadEngine::NRadGame::SR14SyncGrabCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SyncGrabCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SyncGrabCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SyncGrabCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SyncGrabCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SyncGrabCS * GetST();
    const ::NRadEngine::NRadGame::CR14SyncGrabCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SyncGrabCS *> &);
    ::NRadEngine::NRadGame::CR14SyncGrabCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SyncGrabCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14SyncGrabCS, SR14SyncGrabCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SyncGrabCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SyncGrabCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SyncGrabCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SyncGrabCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14SyncGrabCD>(*(SncaComponentData::SCombinedData<SR14SyncGrabCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14SyncGrabCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SR14SyncGrabCD>(*(SncaComponentData::SCombinedData<SR14SyncGrabCD> *)dest, actor); }
    void SetData(const ::NRadEngine::NRadGame::SR14SyncGrabCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties> *a0) { properties = a0; }
    CR14SyncGrabCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SyncGrabCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    ::NRadEngine::CSymbol64 ActiveGrab(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SyncGrabCS) == 344, "sizeof NRadEngine::NRadGame::CR14SyncGrabCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncGrabCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14SyncGrabCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncGrabCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14SyncGrabCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncGrabCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14SyncGrabCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SyncGrabCS, body) == 296, "offsetof NRadEngine::NRadGame::CR14SyncGrabCS::body");
struct NRadEngine::NRadGame::CR14SyncGrabCS::MT : public ::NRadEngine::NRadGame::CR14SyncGrabCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SyncGrabCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14SyncGrabCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {

namespace NRadGame {

inline CR14SyncGrabCS::CR14SyncGrabCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr), components(), body() {}

}
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SyncGrabCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT_TABLE(splines, "splines");
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14SyncGrabCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/cerrordb.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/runtime/data/ssplinedata.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14SyncGrabCS::ActiveGrab(SCompactPoolHandle hcomp) const { return components.Get(hcomp).activegrab; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14bodycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::ComponentType() { return RAD_SYM("R14SyncGrab"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14SyncGrabCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14SyncGrabCS::~CR14SyncGrabCS() {}
}}
