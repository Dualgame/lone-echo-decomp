#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cgraph.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { namespace NRadGame { struct SCuttingRenderContext; }}
namespace NRadEngine { class CGPUParticleSystemNode; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CEdge; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CutterToolCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14FutureCuttableCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14CuttingRenderer; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SPhCustomConstraintEventRecord; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SPhSeparatedEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14FutureCuttableCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SPhQueryCollisionRequest; }
namespace NRadEngine { class CTaskScheduler; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { namespace NRadGame { struct SUpdateRenderingTaskData; }}
namespace NRadEngine { namespace NRadGame {
enum ER14FutureCuttableUVMode : unsigned int { eCuttableUVPreserve = 0, eCuttableUVScale = 1, eCuttableUVTile = 2, eCuttableNumUVModes = 3 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14CuttableGrid {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::C2Vector min;
    ::NRadEngine::C2iVector dims;
    ::NRadEngine::C2Vector idims;
    float cellsz;
    float icellsz;
    float halfcellsz;
    float thickness;
    float halfthickness;
    float volumepercell;
    float masspercell;
    float cellhp;
    ::NRadEngine::CSet<unsigned int,::NRadEngine::CTable> bordercells;
    ::NRadEngine::CTable<unsigned char> borderflags;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(min);
        RAD_INSPECT(dims);
        RAD_INSPECT(idims);
        RAD_INSPECT(cellsz);
        RAD_INSPECT(icellsz);
        RAD_INSPECT(halfcellsz);
        RAD_INSPECT(thickness);
        RAD_INSPECT(halfthickness);
        RAD_INSPECT(volumepercell);
        RAD_INSPECT(masspercell);
        RAD_INSPECT(cellhp);
        RAD_INSPECT(bordercells);
        RAD_INSPECT_TABLE(borderflags, "borderflags");
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CuttableGrid) == 168, "sizeof NRadEngine::NRadGame::SR14CuttableGrid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, min) == 0, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::min");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, dims) == 8, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::dims");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, idims) == 16, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::idims");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, cellsz) == 24, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::cellsz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, icellsz) == 28, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::icellsz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, halfcellsz) == 32, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::halfcellsz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, thickness) == 36, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::thickness");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, halfthickness) == 40, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::halfthickness");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, volumepercell) == 44, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::volumepercell");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, masspercell) == 48, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::masspercell");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, cellhp) == 52, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::cellhp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, bordercells) == 56, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::bordercells");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CuttableGrid, borderflags) == 112, "offsetof NRadEngine::NRadGame::SR14CuttableGrid::borderflags");
namespace NRadEngine { namespace NRadGame {
struct SR14FutureCuttableCD {
public:
    struct SBuilt;
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD) == 1, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    struct SConnectedBody;
    struct SCutEvent;
    struct SBodyMaterial;
    struct SBodyMaterial {
        static const unsigned __int64 kDataVersion;
        ::NRadEngine::CAssetName fx;
        float density;
        ::NRadEngine::SPad<4> pad_;
        SBodyMaterial();
    };
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial material;
    ::NRadEngine::CTransfQ initialxf;
    ::NRadEngine::COBB shape;
    ::NRadEngine::CAssetName shapemodel;
    ::NRadEngine::CQuaternion shapemodelbasis;
    unsigned int hasshapemodelbasis;
    float texeldensity;
    unsigned int gridgenerationmode;
    unsigned int cellspermeter;
    float cellsize;
    float cellhitpoints;
    unsigned int staticthreshold;
    unsigned int detectstaticregions;
    float staticdetectdistance;
    unsigned int staticregionmode;
    ::NRadEngine::CTable<::NRadEngine::COBB> staticregions;
    ::NRadEngine::CAssetName model;
    ::NRadEngine::CAssetName sparks;
    ::NRadEngine::CAssetName scorchdecal;
    unsigned int uvmode;
    ::NRadEngine::CRange urange;
    ::NRadEngine::CRange vrange;
    unsigned int cancut;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent> cutevents;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody> connectedbodies;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties) == 400, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, material) == 32, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::material");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, initialxf) == 48, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::initialxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, shape) == 80, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::shape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, shapemodel) == 120, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::shapemodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, shapemodelbasis) == 128, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::shapemodelbasis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, hasshapemodelbasis) == 144, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::hasshapemodelbasis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, texeldensity) == 148, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::texeldensity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, gridgenerationmode) == 152, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::gridgenerationmode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, cellspermeter) == 156, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::cellspermeter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, cellsize) == 160, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::cellsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, cellhitpoints) == 164, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::cellhitpoints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, staticthreshold) == 168, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::staticthreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, detectstaticregions) == 172, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::detectstaticregions");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, staticdetectdistance) == 176, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::staticdetectdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, staticregionmode) == 180, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::staticregionmode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, staticregions) == 184, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::staticregions");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, model) == 240, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, sparks) == 248, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::sparks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, scorchdecal) == 256, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::scorchdecal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, uvmode) == 264, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::uvmode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, urange) == 268, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::urange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, vrange) == 276, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::vrange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, cancut) == 284, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::cancut");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, cutevents) == 288, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::cutevents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties, connectedbodies) == 344, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::connectedbodies");
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial) == 16, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial, fx) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial::fx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial, density) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial::density");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SBodyMaterial::pad_");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent {
    static const unsigned __int64 kDataVersion;
    unsigned int percentage;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 event;
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &, const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &);
    unsigned int operator==(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
    unsigned int operator!=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
    unsigned int operator>(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
    unsigned int operator>=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
    unsigned int operator<(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
    unsigned int operator<=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent &) const;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent) == 16, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent, percentage) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent::percentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent, event) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SCutEvent::event");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody {
    struct SRegion;
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion> regions;
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &, const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &);
    unsigned int operator==(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
    unsigned int operator!=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
    unsigned int operator>(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
    unsigned int operator>=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
    unsigned int operator<(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
    unsigned int operator<=(const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody &) const;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody) == 80, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody, actor) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody, component) == 16, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody, regions) == 24, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::regions");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::COBB box;
    unsigned char dir;
    ::NRadEngine::SPad<7> pad_;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion) == 48, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion, box) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion::box");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion, dir) == 40, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion::dir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion, pad_) == 41, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::SConnectedBody::SRegion::pad_");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt : public ::NRadEngine::SncaComponentData::SBuilt {
    struct SConnectedBody;
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 phfx;
    ::NRadEngine::NRadGame::SR14CuttableGrid grid;
    ::NRadEngine::CTransfQ initialxf;
    ::NRadEngine::CSet<unsigned int,::NRadEngine::CTable> startingcells;
    unsigned int staticthreshold;
    float staticdetectdist;
    ::NRadEngine::CTable<::NRadEngine::CBox> staticregions;
    ::NRadEngine::CAssetName model;
    ::NRadEngine::CAssetName sparks;
    ::NRadEngine::CAssetName scorchdecal;
    float ustart;
    float umag;
    float vstart;
    float vmag;
    float texeldensity;
    union {
        struct {
            unsigned int cancut : 1;
            unsigned int uvmode : 2;
            unsigned int unused : 29;
        };
        unsigned int misc;
    };
    ::NRadEngine::CTable<float> cutpercents;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> cutevts;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody> connectedbodies;
    ::NRadEngine::CTable<unsigned int> bordercellconnections;
    unsigned int DetectStaticRegions() const;
    unsigned int StaticRegionExclusionMode() const;
    unsigned int StaticRegionInclusionMode() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SBuilt::Inspect(inspector));
        RAD_INSPECT(phfx);
        RAD_INSPECT(grid);
        RAD_INSPECT(initialxf);
        RAD_INSPECT(startingcells);
        RAD_INSPECT(staticthreshold);
        RAD_INSPECT(staticdetectdist);
        RAD_INSPECT(staticregions);
        RAD_INSPECT(model);
        RAD_INSPECT(sparks);
        RAD_INSPECT(scorchdecal);
        RAD_INSPECT(ustart);
        RAD_INSPECT(umag);
        RAD_INSPECT(vstart);
        RAD_INSPECT(vmag);
        RAD_INSPECT(texeldensity);
        RAD_INSPECT(misc);
        RAD_INSPECT(cutpercents);
        RAD_INSPECT(cutevts);
        RAD_INSPECT(connectedbodies);
        RAD_INSPECT(bordercellconnections);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt) == 632, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, phfx) == 32, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::phfx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, grid) == 40, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::grid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, initialxf) == 208, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::initialxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, startingcells) == 240, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::startingcells");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, staticthreshold) == 296, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::staticthreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, staticdetectdist) == 300, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::staticdetectdist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, staticregions) == 304, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::staticregions");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, model) == 360, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, sparks) == 368, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::sparks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, scorchdecal) == 376, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::scorchdecal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, ustart) == 384, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::ustart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, umag) == 388, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::umag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, vstart) == 392, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::vstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, vmag) == 396, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::vmag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, texeldensity) == 400, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::texeldensity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, misc) == 404, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::misc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, cutpercents) == 408, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::cutpercents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, cutevts) == 464, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::cutevts");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, connectedbodies) == 520, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::connectedbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt, bordercellconnections) == 576, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::bordercellconnections");
struct NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection actor;
    ::NRadEngine::CSymbol64 component;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody) == 24, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody, actor) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody, component) == 16, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt::SConnectedBody::component");
namespace NRadEngine { namespace NRadGame {
struct SR14FutureCuttableCI {
public:
    struct SAttach;
    struct SPhEventData;
    struct SPhBodyData;
    struct SBodyData;
    struct SBoxData;
    unsigned short dataidx;
    ::NRadEngine::SPad<2> pad;
    union {
        struct {
            unsigned int cancut : 1;
            unsigned int uvmode : 2;
            unsigned int unused : 29;
        };
        unsigned int misc;
    };
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> connectedbodies;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach> attachments;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData> bodies;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData> phbodies;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData> phevents;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData> boxes;
    ::NRadEngine::CTable<unsigned int> boxindices;
    ::NRadEngine::CTable<unsigned int> removedboxes;
    ::NRadEngine::NRadGame::SR14CuttableGrid grid;
    float hp;
    float maxhp;
    float ustart;
    float umag;
    float vstart;
    float vmag;
    ::NRadEngine::CSymbol64 phfx;
    unsigned int staticthreshold;
    unsigned int nboxes;
    float inboxes;
    unsigned int cutevtidx;
    ::NRadEngine::CModel * model;
    ::NRadEngine::NRadGame::SCuttingRenderContext * rendercontext;
    ::NRadEngine::CGPUParticleSystemNode * sparks;
    unsigned int NCells() const;
    unsigned int IsBoxPartOfBody(unsigned int, unsigned int) const;
    unsigned int IsBoxPartOfBody(unsigned int, const ::NRadEngine::C2iVector &) const;
    float Area(unsigned int) const;
    unsigned int BigEnough(unsigned int) const;
    void Set(::NRadEngine::CBitMap &, unsigned int, unsigned int) const;
    void Set(::NRadEngine::CBitMap &, const ::NRadEngine::C2iVector &) const;
    void Clear(::NRadEngine::CBitMap &, unsigned int, unsigned int) const;
    void Clear(::NRadEngine::CBitMap &, const ::NRadEngine::C2iVector &) const;
    unsigned int True(const ::NRadEngine::CBitMap &, unsigned int, unsigned int) const;
    unsigned int True(const ::NRadEngine::CBitMap &, const ::NRadEngine::C2iVector &) const;
    unsigned int False(const ::NRadEngine::CBitMap &, unsigned int, unsigned int) const;
    unsigned int False(const ::NRadEngine::CBitMap &, const ::NRadEngine::C2iVector &) const;
    ::NRadEngine::C2Vector Local(unsigned int, unsigned int, float, float) const;
    ::NRadEngine::C2Vector Local(const ::NRadEngine::C2iVector &, float, float) const;
    ::NRadEngine::C2Vector Local(unsigned int, unsigned int) const;
    ::NRadEngine::C2Vector Local(const ::NRadEngine::C2iVector &) const;
    ::NRadEngine::C2Vector LevelToLocal(unsigned int, const ::NRadEngine::C3Vector &) const;
    ::NRadEngine::C2iVector BoxCoords(unsigned int, const ::NRadEngine::C3Vector &) const;
    ::NRadEngine::C2iVector BoxCoords(const ::NRadEngine::C2Vector &) const;
    unsigned int BoxIndex(const ::NRadEngine::C2iVector &) const;
    unsigned int LocalBoxIndex(unsigned int, unsigned int) const;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(dataidx);
        RAD_INSPECT(misc);
        RAD_INSPECT(connectedbodies);
        RAD_INSPECT(attachments);
        RAD_INSPECT(bodies);
        RAD_INSPECT(phbodies);
        RAD_INSPECT(phevents);
        RAD_INSPECT(boxes);
        RAD_INSPECT(boxindices);
        RAD_INSPECT(removedboxes);
        RAD_INSPECT(grid);
        RAD_INSPECT(hp);
        RAD_INSPECT(maxhp);
        RAD_INSPECT(ustart);
        RAD_INSPECT(vstart);
        RAD_INSPECT(phfx);
        RAD_INSPECT(staticthreshold);
        RAD_INSPECT(nboxes);
        RAD_INSPECT(inboxes);
        RAD_INSPECT(cutevtidx);
        RAD_RETURN_ON_ERROR(inspector.Inspect(model, RAD_SYM("model")));
        RAD_RETURN_ON_ERROR(inspector.Inspect(rendercontext, RAD_SYM("rendercontext")));
        RAD_RETURN_ON_ERROR(inspector.Inspect(sparks, RAD_SYM("sparks")));
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI) == 696, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, pad) == 2, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, misc) == 4, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::misc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, connectedbodies) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::connectedbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, attachments) == 64, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::attachments");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, bodies) == 120, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::bodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, phbodies) == 176, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::phbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, phevents) == 232, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::phevents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, boxes) == 288, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::boxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, boxindices) == 344, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::boxindices");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, removedboxes) == 400, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::removedboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, grid) == 456, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::grid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, hp) == 624, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::hp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, maxhp) == 628, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::maxhp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, ustart) == 632, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::ustart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, umag) == 636, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::umag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, vstart) == 640, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::vstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, vmag) == 644, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::vmag");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, phfx) == 648, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::phfx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, staticthreshold) == 656, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::staticthreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, nboxes) == 660, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::nboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, inboxes) == 664, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::inboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, cutevtidx) == 668, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::cutevtidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, model) == 672, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, rendercontext) == 680, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::rendercontext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI, sparks) == 688, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::sparks");
struct NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData {
public:
    ::NRadEngine::C2iVector coords;
    unsigned int bodyidx;
    float hp;
    unsigned int isstatic;
    ::NRadEngine::SPad<4> pad_;
    unsigned int connectedbodies[4];
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData) == 40, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, coords) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::coords");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, bodyidx) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::bodyidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, hp) == 12, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::hp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, isstatic) == 16, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::isstatic");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData, connectedbodies) == 24, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData::connectedbodies");
struct NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData {
public:
    ::NRadEngine::SPad<4> pad;
    unsigned short wantsstatic = 0;
    unsigned short isstatic = 0;
    unsigned int boxofs;
    unsigned int nboxes;
    unsigned int attachofs = 0xffffffff;
    unsigned int nattach = 0xffffffff;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData) == 24, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, pad) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, wantsstatic) == 4, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::wantsstatic");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, isstatic) == 6, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::isstatic");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, boxofs) == 8, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::boxofs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, nboxes) == 12, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::nboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, attachofs) == 16, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::attachofs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData, nattach) == 20, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SBodyData::nattach");
struct NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData {
public:
    ::NRadEngine::CPhId body;
    ::NRadEngine::CTransfQ xf;
    ::NRadEngine::CTransfQ ixf;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData) == 68, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData, body) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData::body");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData, xf) == 4, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData::xf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData, ixf) == 36, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData::ixf");
struct NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData {
public:
    unsigned __int64 collfailcb = 0xffffffffffffffff;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData) == 8, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData, collfailcb) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SPhEventData::collfailcb");
struct NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach {
public:
    ::NRadEngine::CPhTarget body;
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &, const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &, const ::NRadEngine::CPhTarget &);
    unsigned int operator==(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator==(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator!=(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator!=(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator>(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator>(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator>=(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator>=(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator<(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator<(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator<=(const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach &) const;
    unsigned int operator<=(const ::NRadEngine::CPhTarget &) const;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach) == 24, "sizeof NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach, body) == 0, "offsetof NRadEngine::NRadGame::SR14FutureCuttableCI::SAttach::body");
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SPendingCut {
    public:
        ::NRadEngine::SCompactPoolHandle hcomp;
        unsigned int boxidx;
    };
    struct SDamageRecord {
    public:
        ::NRadEngine::SCompactPoolHandle hcomp;
        unsigned int bodyidx;
        float dmg;
        ::NRadEngine::C3Vector poc;
    };
    struct CAttachGraph;
    struct SAttach {
    public:
        ::NRadEngine::CPhTarget body;
        ::NRadEngine::C3Vector comoff;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> poffsets;
    };
    struct SAttachFrame {
    public:
        unsigned int nattach;
        ::NRadEngine::SPad<4> pad_;
        float priority;
        ::NRadEngine::C3Vector com;
        ::NRadEngine::CQuaternion ori;
        ::NRadEngine::CGeoMath::SEigenBasis eigen;
    };
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CutterToolCS> hcutter;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14FutureCuttableCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CStack<::NRadEngine::C2iVector,::NRadEngine::CTable> floodfillstack;
    ::NRadEngine::CBitMap occupied;
    ::NRadEngine::CBitMap connected;
    ::NRadEngine::CTable<unsigned int> oldboxindices;
    ::NRadEngine::CTable<unsigned int> splitboxindices[3];
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame> attachframes;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach> attachments;
    struct CAttachGraph {
    public:
        struct SVertex;
        unsigned __int64 dirty;
        ::NRadEngine::CPhZone * & zone;
        ::NRadEngine::CGraphT<::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex,::NRadEngine::CEdge> graph;
        ::NRadEngine::CMap<::NRadEngine::CPhTarget,unsigned int> ids;
        CAttachGraph(::NRadEngine::CPhZone * &);
        const ::NRadEngine::CGraphT<::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex,::NRadEngine::CEdge> & Graph() const;
        const ::NRadEngine::CMap<::NRadEngine::CPhTarget,unsigned int> & IDs() const;
        void Prealloc(::NRadEngine::CAllocator &, unsigned int, unsigned int);
        void RemoveAll();
        void Add(const ::NRadEngine::CPhTarget &);
        void Remove(const ::NRadEngine::CPhTarget &);
        void Link(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
        void Unlink(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
        void Replace(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    };
    ::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph attachgraph;
    ::NRadEngine::NRadGame::CR14CuttingRenderer * cuttingrenderer;
    ::NRadEngine::CLockFreeQueue<::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord> damagerecords;
    ::NRadEngine::CSimpleQueue<::NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut> cutindices;
    unsigned __int64 shapematchhandle;
    ::NRadEngine::SCompactPoolHandle todisable;
    ::NRadEngine::SPad<4> pad_;
protected:
    void SetStaticMode(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetDynamicMode(::NRadEngine::SCompactPoolHandle, unsigned int);
    void UpdateBody(::NRadEngine::SCompactPoolHandle, unsigned int);
    void RemoveBody(::NRadEngine::SCompactPoolHandle, unsigned int);
    void FloodFill(const ::NRadEngine::NRadGame::SR14FutureCuttableCI &, const ::NRadEngine::C2iVector &);
    void FloodFill(const ::NRadEngine::NRadGame::SR14FutureCuttableCI &, const ::NRadEngine::CTable<unsigned int> &);
    void FloodFill(const ::NRadEngine::NRadGame::SR14FutureCuttableCI &, unsigned int);
    void CheckBodyForSplitting(::NRadEngine::SCompactPoolHandle, unsigned int);
    void RemoveBoxFromBody(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    unsigned int RemoveBox(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DetectStaticBox(const ::NRadEngine::NRadGame::SR14FutureCuttableCI &, const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt &, const ::NRadEngine::CTransfQ &, ::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData &) const;
    unsigned int ShapeMatchConstraint(const ::NRadEngine::SPhCustomConstraintEventRecord &);
    int InitFutureCuttableCI(::NRadEngine::NRadGame::SR14FutureCuttableCI &, const ::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledAfterComponents();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void UpdateBodies();
    unsigned int WantsToBeStatic(const ::NRadEngine::CPhBody &) const;
    void SetBodyMode(const ::NRadEngine::CPhBody &, unsigned int);
    void UpdateAttachments();
    unsigned int PhCollisionFailureCb(const ::NRadEngine::SPhSeparatedEventRecord &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FutureCuttableCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14FutureCuttableCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14FutureCuttableCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FutureCuttableCS::MT *> &);
    ::NRadEngine::NRadGame::CR14FutureCuttableCS * GetST();
    const ::NRadEngine::NRadGame::CR14FutureCuttableCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FutureCuttableCS *> &);
    ::NRadEngine::NRadGame::CR14FutureCuttableCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14FutureCuttableCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14FutureCuttableCD::SBuilt> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FutureCuttableCD, 1 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FutureCuttableCD, 1 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FutureCuttableCD, 1 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FutureCuttableCD, 1>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SCompactPoolHandle AnyComponent(::NRadEngine::SActor) const;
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(handle));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentBuiltDataT<SR14FutureCuttableCD>(*(CTableXT<SR14FutureCuttableCD::SBuilt> *)dest, destactor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorBuiltDataT<SR14FutureCuttableCD>(*(CTableXT<SR14FutureCuttableCD::SBuilt> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FutureCuttableCD::SBuilt> *a0) { datatable = a0; }
    CR14FutureCuttableCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14FutureCuttableCS();
    virtual int Initialize();
    int InitializePhysics();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    unsigned int CanCut(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RemainingBoxes(::NRadEngine::SCompactPoolHandle) const;
    float Progress(::NRadEngine::SCompactPoolHandle) const;
    unsigned int BodiesAreAttached(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &) const;
    unsigned int BodiesAreAttached(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &) const;
    unsigned int BodyIsAttached(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CPhTarget &) const;
    unsigned int BodyIsAttached(const ::NRadEngine::CPhTarget &) const;
    unsigned int UpdateRenderingTaskCount() const;
    ::NRadEngine::CSymbol64 ComponentName(::NRadEngine::SCompactPoolHandle) const;
    const char * ComponentDisplayName(::NRadEngine::SCompactPoolHandle) const;
    void SetCanCut(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetCanCut(SCompactPoolHandle component, unsigned int cancut) {
        CDeferredMethodQueue::SFunctor2<void, CR14FutureCuttableCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14FutureCuttableCS::SetCanCut, component, cancut);
    }
    static unsigned int GlobalQueryCuttableBody(::NRadEngine::SPhQueryCollisionRequest &, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14FutureCuttableCS> &, unsigned int &);
    void ApplyDamage(::NRadEngine::SCompactPoolHandle, unsigned int, float, ::NRadEngine::C3Vector);
    void Update();
    void UpdateGlobal();
    void UpdateAfterPhysics();
    void UpdateRenderingBegin(::NRadEngine::CTaskScheduler &, ::NRadEngine::TTaskGroup *, ::NRadEngine::CTable<::NRadEngine::NRadGame::SUpdateRenderingTaskData> &);
    void UpdateRenderingEnd();
    void UpdateRenderingGlobal();
    static unsigned int PhysicsBodyToCuttableBody(const ::NRadEngine::CPhBody &, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14FutureCuttableCS> &, unsigned int &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS) == 1776, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, zone) == 168, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::zone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, hplayer) == 176, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, hcutter) == 224, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::hcutter");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, datatable) == 272, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, floodfillstack) == 392, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::floodfillstack");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, occupied) == 448, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::occupied");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, connected) == 488, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::connected");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, oldboxindices) == 528, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::oldboxindices");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, splitboxindices) == 584, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::splitboxindices");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, attachframes) == 752, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::attachframes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, attachments) == 808, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::attachments");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, attachgraph) == 864, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::attachgraph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, cuttingrenderer) == 1368, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::cuttingrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, damagerecords) == 1376, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::damagerecords");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, cutindices) == 1720, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::cutindices");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, shapematchhandle) == 1760, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::shapematchhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, todisable) == 1768, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::todisable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS, pad_) == 1772, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph) == 504, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph, dirty) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::dirty");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph, graph) == 16, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::graph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph, ids) == 440, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::ids");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame) == 168, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, nattach) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::nattach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, priority) == 8, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::priority");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, com) == 12, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::com");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, ori) == 24, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::ori");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame, eigen) == 40, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttachFrame::eigen");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach) == 96, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach, body) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach::body");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach, comoff) == 24, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach::comoff");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach, pad_) == 36, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach, poffsets) == 40, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SAttach::poffsets");
struct NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex : public ::NRadEngine::CVertex {
public:
    ::NRadEngine::CPhTarget body;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex) == 40, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex, body) == 16, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex::body");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord) == 24, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord, hcomp) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord, bodyidx) == 4, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord::bodyidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord, dmg) == 8, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord::dmg");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord, poc) == 12, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SDamageRecord::poc");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut) == 8, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut, hcomp) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut, boxidx) == 4, "offsetof NRadEngine::NRadGame::CR14FutureCuttableCS::SPendingCut::boxidx");
struct NRadEngine::NRadGame::CR14FutureCuttableCS::MT : public ::NRadEngine::NRadGame::CR14FutureCuttableCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCS::MT) == 1776, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14FutureCuttableCD::SBuilt::SConnectedBody::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline __int64 SR14FutureCuttableCI::SAttach::Compare(const SAttach &a, const SAttach &b) { return CPhTarget::Compare(a.body, b.body); }
inline __int64 SR14FutureCuttableCI::SAttach::Compare(const SAttach &a, const CPhTarget &b) { return CPhTarget::Compare(a.body, b); }
inline unsigned int SR14FutureCuttableCI::SAttach::operator>(const SAttach &rhs) const { return Compare(*this, rhs) > 0; }
inline unsigned int SR14FutureCuttableCI::SAttach::operator>(const CPhTarget &rhs) const { return Compare(*this, rhs) > 0; }
inline unsigned int operator>(const CPhTarget &lhs, const SR14FutureCuttableCI::SAttach &rhs) { return SR14FutureCuttableCI::SAttach::Compare(rhs, lhs) < 0; }
}}

#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/essentials/safecast.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
extern const float kCuttableAreaThreshold;
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14FutureCuttableCI::NCells() const { return uint32_(boxes.Used()); }
inline unsigned int SR14FutureCuttableCI::IsBoxPartOfBody(unsigned int bodyidx, unsigned int boxidx) const { RAD_ASSERT(boxidx < uint32_(boxes.Used()));
    return boxes[boxidx].bodyidx == bodyidx;
}
inline unsigned int SR14FutureCuttableCI::IsBoxPartOfBody(unsigned int bodyidx, const C2iVector &coords) const {
    return IsBoxPartOfBody(bodyidx, coords.y * grid.dims.x + coords.x);
}
inline float SR14FutureCuttableCI::Area(unsigned int nboxes_) const { return nboxes_ * grid.cellsz * grid.cellsz; }
inline unsigned int SR14FutureCuttableCI::BigEnough(unsigned int nboxes_) const { return nboxes_ > 0 && Area(nboxes_) >= kCuttableAreaThreshold; }
inline void SR14FutureCuttableCI::Set(CBitMap &bits, unsigned int x, unsigned int y) const { bits.Set(y * grid.dims.x + x); }
inline void SR14FutureCuttableCI::Set(CBitMap &bits, const C2iVector &coords) const { Set(bits, coords.x, coords.y); }
inline void SR14FutureCuttableCI::Clear(CBitMap &bits, unsigned int x, unsigned int y) const { bits.Clear(y * grid.dims.x + x); }
inline void SR14FutureCuttableCI::Clear(CBitMap &bits, const C2iVector &coords) const { Clear(bits, coords.x, coords.y); }
inline unsigned int SR14FutureCuttableCI::True(const CBitMap &bits, unsigned int x, unsigned int y) const { return bits.True(y * grid.dims.x + x); }
inline unsigned int SR14FutureCuttableCI::True(const CBitMap &bits, const C2iVector &coords) const { return True(bits, coords.x, coords.y); }
inline unsigned int SR14FutureCuttableCI::False(const CBitMap &bits, unsigned int x, unsigned int y) const { return bits.False(y * grid.dims.x + x); }
inline unsigned int SR14FutureCuttableCI::False(const CBitMap &bits, const C2iVector &coords) const { return False(bits, coords.x, coords.y); }
inline C2Vector SR14FutureCuttableCI::Local(unsigned int x, unsigned int y, float xoff, float yoff) const {
    RAD_ASSERT_LOG(x < (unsigned int)grid.dims.x);
    RAD_ASSERT_LOG(y < (unsigned int)grid.dims.y);
    RAD_ASSERT_LOG(xoff >= 0.0f);
    RAD_ASSERT_LOG(xoff <= 1.0f);
    RAD_ASSERT_LOG(yoff >= 0.0f);
    RAD_ASSERT_LOG(yoff <= 1.0f);
    return grid.min + C2Vector(x + xoff, y + yoff) * grid.cellsz;
}
inline C2Vector SR14FutureCuttableCI::Local(const C2iVector &coords, float xoff, float yoff) const { return Local(coords.x, coords.y, xoff, yoff); }
inline C2Vector SR14FutureCuttableCI::Local(unsigned int x, unsigned int y) const { return Local(x, y, 0.5f, 0.5f); }
inline C2Vector SR14FutureCuttableCI::Local(const C2iVector &coords) const { return Local(coords.x, coords.y, 0.5f, 0.5f); }
inline C2Vector SR14FutureCuttableCI::LevelToLocal(unsigned int bodyidx, const C3Vector &level) const { return level * phbodies[bodyidx].ixf; }
inline C2iVector SR14FutureCuttableCI::BoxCoords(unsigned int bodyidx, const C3Vector &level) const { return BoxCoords(LevelToLocal(bodyidx, level)); }
inline C2iVector SR14FutureCuttableCI::BoxCoords(const C2Vector &local) const {
    return C2iVector((unsigned int)((local.x - grid.min.x) * grid.icellsz), (unsigned int)((local.y - grid.min.y) * grid.icellsz));
}
inline unsigned int SR14FutureCuttableCI::BoxIndex(const C2iVector &coords) const { return coords.y * grid.dims.x + coords.x; }
inline unsigned int SR14FutureCuttableCD::SBuilt::DetectStaticRegions() const { return flags.True(2); }
inline unsigned int SR14FutureCuttableCD::SBuilt::StaticRegionExclusionMode() const { return flags.True(4); }
inline unsigned int SR14FutureCuttableCD::SBuilt::StaticRegionInclusionMode() const { return flags.False(4); }
inline unsigned int CR14FutureCuttableCS::CanCut(SCompactPoolHandle hcomp) const { return components.Get(hcomp).cancut; }
inline unsigned int CR14FutureCuttableCS::RemainingBoxes(SCompactPoolHandle hcomp) const { return uint32_(components.Get(hcomp).boxindices.Used()); }
inline float CR14FutureCuttableCS::Progress(SCompactPoolHandle hcomp) const {
    const SR14FutureCuttableCI &ci = components.Get(hcomp);
    return 1.0f - ci.hp / ci.maxhp;
}
inline unsigned int CR14FutureCuttableCS::RemoveBox(SCompactPoolHandle hcomp, unsigned int boxidx) {
    const SR14FutureCuttableCI &ci = components.Get(hcomp);
    const unsigned int bodyidx = ci.boxes[boxidx].bodyidx;
    if (bodyidx != 0xffffffff) {
        RemoveBoxFromBody(hcomp, bodyidx, boxidx);
        return 1;
    }
    return 0;
}
inline unsigned int CR14FutureCuttableCS::GlobalGetST(CTable<CR14FutureCuttableCS *> &systems) { return GlobalGetSTInternal<CR14FutureCuttableCS>(systems); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14FutureCuttableCS::ComponentName(SCompactPoolHandle h) const { return (*datatable)[components.Get(h).dataidx].lookup.name; }
inline const char *CR14FutureCuttableCS::ComponentDisplayName(SCompactPoolHandle h) const { return ComponentName(h).String(); }
}}
#include "game/r14/r14utils/cr14cuttingrenderer.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14FutureCuttableCS::UpdateRenderingEnd() {
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14FutureCuttableCI &ci = components.entries[i];
        CGBuffer &buffer = ci.rendercontext->instancebuffer;
        buffer.Unmap();
    }
}
}}

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14FutureCuttableCS::CAttachGraph::CAttachGraph(CPhZone *&zone_) : dirty(1), zone(zone_), graph(), ids() {}
inline CR14FutureCuttableCS::CR14FutureCuttableCS(const CComponentSystemInit &init)
    : CComponentSystem(init), zone(nullptr), hplayer(), hcutter(), components(), floodfillstack(), occupied(), connected(), oldboxindices(), attachframes(), attachments(),
      attachgraph(zone), cuttingrenderer(nullptr), damagerecords(), cutindices(), shapematchhandle((unsigned __int64)-1), todisable(), pad_(0) {}
inline CR14FutureCuttableCS::~CR14FutureCuttableCS() {}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CGraphT<::NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::SVertex,::NRadEngine::CEdge> & NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::Graph() const { return graph; }
inline const ::NRadEngine::CMap<::NRadEngine::CPhTarget,unsigned int> & NRadEngine::NRadGame::CR14FutureCuttableCS::CAttachGraph::IDs() const { return ids; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::ComponentType() { return RAD_SYM("R14FutureCuttable"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14FutureCuttableCD::SProperties::ComponentType(); }

namespace NRadEngine {
inline void NRadGame::CR14FutureCuttableCS::SetCanCut(SCompactPoolHandle component, unsigned int cancut)
{
    components.Get(component).cancut = cancut;
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
