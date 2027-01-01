#include "game/r14/r14components/cr14radiationcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/error/cerrmsg.h"
#include <float.h>
#include "game/r14/r14utils/cr14damagetypes.h"

namespace NRadEngine {
static const CSymbol64 kCR14RadiationCSError = RAD_SYM("CR14RadiationCS Error: ");
}

namespace NRadEngine { namespace NRadGame {
static void LoadQuantizer(CSymbol64 name, CQuantizer &output)
{
    if (name == kEmptySymbol)
        return;
    CQuantizerInstance qinst;
    OutputError(qinst.LoadAndInit(name, 0), NWriteLog::eError);
    if (qinst.IsReady())
        output = qinst.Quantizer();
    OutputError(qinst.UnloadAndShutdown(), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationCS::SFlatFunc::InitFromData(SFlatFunc &func, const SR14RadiationCD::SPropertyFlatFuncD &data)
{
    func.data = &data;
    LoadQuantizer(data.powerquantizername, func.powerquantizer);
    return 0;
}

int CR14RadiationCS::SFlatCap::InitFromData(SFlatCap &cap, const SR14RadiationCD::SPropertyFlatCapD &data)
{
    cap.data = &data;
    LoadQuantizer(data.flatdata.powerquantizername, cap.powerquantizer);
    return 0;
}

int CR14RadiationCS::SSphereFunc::InitFromData(SSphereFunc &func, const SR14RadiationCD::SPropertySphereFuncD &data)
{
    func.data = &data;
    LoadQuantizer(data.radiuspowerquantizername, func.radiuspowerquantizer);
    LoadQuantizer(data.centerpowerquantizername, func.centerpowerquantizer);
    LoadQuantizer(data.surfacepowerquantizername, func.surfacepowerquantizer);
    return 0;
}

int CR14RadiationCS::SSphereCap::InitFromData(SSphereCap &cap, const SR14RadiationCD::SPropertySphereCapD &data)
{
    cap.data = &data;
    LoadQuantizer(data.spheredata.radiuspowerquantizername, cap.radiuspowerquantizer);
    LoadQuantizer(data.spheredata.centerpowerquantizername, cap.centerpowerquantizer);
    LoadQuantizer(data.spheredata.surfacepowerquantizername, cap.surfacepowerquantizer);
    return 0;
}

int CR14RadiationCS::SLineFunc::InitFromData(SLineFunc &func, const SR14RadiationCD::SPropertyLineFuncD &data)
{
    func.data = &data;
    LoadQuantizer(data.lengthpowerquantizername, func.lengthpowerquantizer);
    LoadQuantizer(data.p1powerquantizername, func.p1powerquantizer);
    LoadQuantizer(data.p2powerquantizername, func.p2powerquantizer);
    return 0;
}

int CR14RadiationCS::SLineCap::InitFromData(SLineCap &cap, const SR14RadiationCD::SPropertyLineCapD &data)
{
    cap.data = &data;
    LoadQuantizer(data.linedata.lengthpowerquantizername, cap.lengthpowerquantizer);
    LoadQuantizer(data.linedata.p1powerquantizername, cap.p1powerquantizer);
    LoadQuantizer(data.linedata.p2powerquantizername, cap.p2powerquantizer);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static CCylinder CylinderHack(const COBB &box)
{
    C3Vector center = box.Center();
    C3Vector halfboxyaxis = C3Vector(0.0f, box.HalfDims().y, 0.0f) * box.Orientation();
    CCylinder cylinder;
    cylinder.base = center - halfboxyaxis;
    cylinder.axis = 2.0f * halfboxyaxis;
    cylinder.radius = CMath::Min(box.HalfDims().x, box.HalfDims().z);
    return cylinder;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationCS::SCylinderFunc::InitFromData(SCylinderFunc &func, const SR14RadiationCD::SPropertyCylinderFuncD &data)
{
    func.data = &data;
    func.cylinder = CylinderHack(data.boundingbox);
    LoadQuantizer(data.radiuspowerquantizername, func.radiuspowerquantizer);
    LoadQuantizer(data.centerpowerquantizername, func.centerpowerquantizer);
    LoadQuantizer(data.surfacepowerquantizername, func.surfacepowerquantizer);
    return 0;
}

int CR14RadiationCS::SCylinderCap::InitFromData(SCylinderCap &cap, const SR14RadiationCD::SPropertyCylinderCapD &data)
{
    cap.data = &data;
    cap.cylinder = CylinderHack(data.cylinderdata.boundingbox);
    LoadQuantizer(data.cylinderdata.radiuspowerquantizername, cap.radiuspowerquantizer);
    LoadQuantizer(data.cylinderdata.centerpowerquantizername, cap.centerpowerquantizer);
    LoadQuantizer(data.cylinderdata.surfacepowerquantizername, cap.surfacepowerquantizer);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14RadiationCS::PowerQuantizerInterp(float t, float val1, float val2, const CQuantizer &quant1, const CQuantizer &quant2, const CComponentHandle<CR14PowerCS> &powertarget) const
{
    const unsigned int quant1ready = quant1.IsReady();
    const unsigned int quant2ready = quant2.IsReady();
    if ((quant1ready || quant2ready) && powertarget.Valid()) {
        float power = powertarget.ComponentSystem<CR14PowerCS>()->Power(powertarget.Component(), 1);
        if (quant1ready)
            val1 *= quant1[power];
        if (quant2ready)
            val2 *= quant2[power];
    }
    return CMath::Lerp(t, val1, val2);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::Eval(const SFlatFunc &func, const SRadiationRegion &region, const C3Vector &pos, float &gyps) const
{
    const unsigned int quantready = func.powerquantizer.IsReady();
    gyps = func.data->gyps;
    if (quantready && region.powertarget.Valid()) {
        float power = region.powertarget.ComponentSystem<CR14PowerCS>()->Power(region.powertarget.Component(), 1);
        gyps *= func.powerquantizer[power];
    }
    gyps *= region.scalingfactor;
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::EvalCap(const SFlatCap &cap, const SRadiationRegion &region, const C3Vector &pos, float &outcap) const
{
    if (cap.data->captype == 0) {
        outcap = cap.data->flatdata.gyps;
        return 1;
    } else if (cap.data->captype == 1) {
        const unsigned int quantready = cap.powerquantizer.IsReady();
        if (quantready && region.powertarget.Valid()) {
            float power = region.powertarget.ComponentSystem<CR14PowerCS>()->Power(region.powertarget.Component(), 1);
            outcap = cap.powerquantizer[power];
            return 1;
        }
    }
    outcap *= region.scalingfactor;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static float RelPosInSphere(const C3Vector &pos, const CSphere &sphere, float centeroffset, float surfaceoffset)
{
    float distfromcenter = (pos - sphere.c).Mag();
    float relweight;
    if (distfromcenter < centeroffset) {
        relweight = 0.0f;
    } else if (distfromcenter > sphere.r) {
        return FLT_MAX;
    } else if (distfromcenter > sphere.r - surfaceoffset) {
        relweight = 1.0f;
    } else {
        float distwithinfalloffrange = distfromcenter - centeroffset;
        float falloffrange = sphere.r - centeroffset - surfaceoffset;
        relweight = distwithinfalloffrange / falloffrange;
    }
    return relweight;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::Eval(const SSphereFunc &func, const SRadiationRegion &region, const C3Vector &pos, float &gyps) const
{
    CSphere sphere = func.data->sphere;
    if (region.MovesWithActor())
        sphere.c = transformcs->ComputeLocalToLevelTransfQ(region.transformhandle).T();
    float relweight = RelPosInSphere(pos, sphere, func.data->centeroffset, func.data->surfaceoffset);
    if (relweight <= 1.0f && relweight >= 0.0f) {
        gyps = PowerQuantizerInterp(relweight, func.data->centergyps, func.data->surfacegyps, func.centerpowerquantizer, func.surfacepowerquantizer, region.powertarget);
        return 1;
    }
    gyps *= region.scalingfactor;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::EvalCap(const SSphereCap &cap, const SRadiationRegion &region, const C3Vector &pos, float &outcap) const
{
    const SR14RadiationCD::SPropertySphereFuncD &spheredata = cap.data->spheredata;
    CSphere sphere = cap.data->spheredata.sphere;
    if (region.MovesWithActor())
        sphere.c = transformcs->ComputeLocalToLevelTransfQ(region.transformhandle).T();
    float relweight = RelPosInSphere(pos, sphere, spheredata.centeroffset, spheredata.surfaceoffset);
    if (relweight <= 1.0f && relweight >= 0.0f) {
        if (cap.data->captype == 0) {
            outcap = CMath::Lerp(relweight, spheredata.centergyps, spheredata.surfacegyps);
            return 1;
        } else if (cap.data->captype == 1) {
            outcap = PowerQuantizerInterp(relweight, 1.0f, 1.0f, cap.centerpowerquantizer, cap.surfacepowerquantizer, region.powertarget);
            return 1;
        }
    }
    outcap *= region.scalingfactor;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static float RelPosOnLine(const C3Vector &pos, const C3Vector &p1, const C3Vector &p2, float p1offset, float p2offset)
{
    C3Vector relpos = pos - p1;
    C3Vector line = p2 - p1;
    float linelength = line.Mag();
    float distalongline = relpos.Dot(line) / linelength;
    float relweight;
    if (distalongline < 0.0f) {
        return -FLT_MAX;
    } else if (distalongline < p1offset) {
        relweight = 1.0f;
    } else if (distalongline > linelength) {
        return FLT_MAX;
    } else if (distalongline > linelength - p2offset) {
        relweight = 0.0f;
    } else {
        float distwithinfalloffrange = distalongline - p1offset;
        float falloffrange = linelength - p1offset - p2offset;
        relweight = distwithinfalloffrange / falloffrange;
    }
    return relweight;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::Eval(const SLineFunc &func, const SRadiationRegion &region, const C3Vector &pos, float &gyps) const
{
    float relweight = RelPosOnLine(pos, func.data->p1, func.data->p2, func.data->p1offset, func.data->p2offset);
    if (relweight >= 0.0f && relweight <= 1.0f)
        gyps = PowerQuantizerInterp(relweight, func.data->p1gyps, func.data->p2gyps, func.p1powerquantizer, func.p2powerquantizer, region.powertarget);
    else if (relweight < 0.0f)
        gyps = PowerQuantizerInterp(0.0f, func.data->p1gyps, func.data->p2gyps, func.p1powerquantizer, func.p2powerquantizer, region.powertarget);
    else if (relweight > 1.0f)
        gyps = PowerQuantizerInterp(1.0f, func.data->p1gyps, func.data->p2gyps, func.p1powerquantizer, func.p2powerquantizer, region.powertarget);
    gyps *= region.scalingfactor;
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::EvalCap(const SLineCap &cap, const SRadiationRegion &region, const C3Vector &pos, float &outcap) const
{
    const SR14RadiationCD::SPropertyLineFuncD &linedata = cap.data->linedata;
    float relweight = RelPosOnLine(pos, linedata.p1, linedata.p2, linedata.p1offset, linedata.p2offset);
    if (relweight <= 1.0f && relweight >= 0.0f) {
        if (cap.data->captype == 0) {
            outcap = CMath::Lerp(relweight, linedata.p1gyps, linedata.p2gyps);
            return 1;
        } else if (cap.data->captype == 1) {
            outcap = PowerQuantizerInterp(relweight, 1.0f, 1.0f, cap.p1powerquantizer, cap.p2powerquantizer, region.powertarget);
            return 1;
        }
    } else if (relweight < 0.0f) {
        outcap = linedata.p1gyps;
        return 1;
    } else if (relweight > 1.0f) {
        outcap = linedata.p2gyps;
        return 1;
    }
    outcap *= region.scalingfactor;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static float RelPosInCylinder(const C3Vector &pos, const CCylinder &cylinder, float centeroffset, float surfaceoffset)
{
    C3Vector relpos = pos - cylinder.base;
    const C3Vector &axis = cylinder.axis;
    float axislengthsq = axis.SquaredMag();
    float axispct = relpos.Dot(axis) / axislengthsq;
    float relweight;
    if (axispct < 0.0f) {
        return FLT_MAX;
    } else if (axispct > 1.0f) {
        return FLT_MAX;
    } else {
        C3Vector axispos = cylinder.base + axispct * axis;
        float distfromaxis = (pos - axispos).Mag();
        if (distfromaxis < centeroffset) {
            relweight = 1.0f;
        } else if (distfromaxis > cylinder.radius) {
            return FLT_MAX;
        } else if (distfromaxis > cylinder.radius - surfaceoffset) {
            relweight = 0.0f;
        } else {
            float distwithinfalloffrange = distfromaxis - centeroffset;
            float falloffrange = cylinder.radius - centeroffset - surfaceoffset;
            relweight = distwithinfalloffrange / falloffrange;
        }
    }
    return relweight;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::Eval(const SCylinderFunc &func, const SRadiationRegion &region, const C3Vector &pos, float &gyps) const
{
    float relweight = RelPosInCylinder(pos, func.cylinder, func.data->centeroffset, func.data->surfaceoffset);
    if (relweight >= 0.0f && relweight <= 1.0f)
        gyps = PowerQuantizerInterp(relweight, func.data->centergyps, func.data->surfacegyps, func.centerpowerquantizer, func.surfacepowerquantizer, region.powertarget);
    gyps *= region.scalingfactor;
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationCS::EvalCap(const SCylinderCap &cap, const SRadiationRegion &region, const C3Vector &pos, float &outcap) const
{
    const SR14RadiationCD::SPropertyCylinderFuncD &cylinderdata = cap.data->cylinderdata;
    float relweight = RelPosInCylinder(pos, cap.cylinder, cylinderdata.centeroffset, cylinderdata.surfaceoffset);
    if (relweight <= 1.0f && relweight >= 0.0f) {
        if (cap.data->captype == 0) {
            outcap = CMath::Lerp(relweight, cylinderdata.centergyps, cylinderdata.surfacegyps);
            return 1;
        } else if (cap.data->captype == 1) {
            outcap = PowerQuantizerInterp(relweight, 1.0f, 1.0f, cap.centerpowerquantizer, cap.surfacepowerquantizer, region.powertarget);
            return 1;
        }
    }
    outcap *= region.scalingfactor;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int RegionActive(const CR14RadiationCS::SRadiationRegion &region)
{
    const unsigned int active = region.Active();
    if (!active)
        return 0;
    const unsigned int powered = !region.powertarget.Valid() || region.powertarget.ComponentSystem<CR14PowerCS>()->IsActive(region.powertarget.Component());
    if (!powered)
        return 0;
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationCS::ComputePointToRegionMap(const C3Vector &pos, CSimpleTable<unsigned int> &regionaffectspoint) const
{
    for (unsigned __int64 idx = 0; idx < regionaffectspoint.Used(); ++idx)
        regionaffectspoint[idx] = 0;

    for (unsigned __int64 idx = 0, used = regionspheres.Used(); idx < used; ++idx) {
        const SCompactPoolHandle regionhandle = regionspheres[idx].region;
        if (regions.IsValidHandle(regionhandle)) {
            const SRadiationRegion &region = regions.entries[regionhandle.index];
            CSphere sphere = regionspheres[idx].sphere;
            if (region.MovesWithActor())
                sphere.c = transformcs->ComputeLocalToLevelTransfQ(region.transformhandle).T();
            const unsigned int affectspoint = RegionActive(region) && sphere.Intersects(pos);
            unsigned int &regionaffects = regionaffectspoint[regionhandle.index];
            regionaffects = regionaffects || affectspoint;
        }
    }

    for (unsigned __int64 idx = 0, used = regionboxes.Used(); idx < used; ++idx) {
        const COBB &box = regionboxes[idx].box;
        const SCompactPoolHandle regionhandle = regionboxes[idx].region;
        if (regions.IsValidHandle(regionhandle)) {
            const SRadiationRegion &region = regions.entries[regionhandle.index];
            unsigned int &regionaffects = regionaffectspoint[regionhandle.index];
            regionaffects = regionaffects || (RegionActive(region) && box.Intersects(pos));
        }
    }

    for (unsigned __int64 idx = 0, used = regioncylinders.Used(); idx < used; ++idx) {
        const CCylinder &cylinder = regioncylinders[idx].cylinder;
        const SCompactPoolHandle regionhandle = regioncylinders[idx].region;
        if (regions.IsValidHandle(regionhandle)) {
            const SRadiationRegion &region = regions.entries[regionhandle.index];
            const unsigned int intersects = cylinder.Intersects(pos);
            unsigned int &regionaffects = regionaffectspoint[regionhandle.index];
            regionaffects = regionaffects || (RegionActive(region) && intersects);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14RadiationCS::GlobalMaxRegionCount(const CncaGameSpace::MT *gs)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<const MT *> radcomps(mparms);
    gs->GlobalFindComponentSystemMT<CR14RadiationCS>(&radcomps);
    unsigned __int64 maxregioncount = 0;
    for (unsigned __int64 i = 0, used = radcomps.Used(); i < used; ++i)
        maxregioncount = CMath::Max(maxregioncount, radcomps[i]->RegionCount());
    return maxregioncount;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14RadiationCS::RegionCount() const
{
    return datatable->Used();
}

template <class T> static void StackAllocateBufferIfNull(T *&buffer, T &allocated, CStackAllocator &salloc, unsigned __int64 count)
{
    if (!buffer) {
        allocated.AllocTemp(salloc, count);
        buffer = &allocated;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14RadiationCS::GlobalGyPsAtPoint(const CncaGameSpace::MT *gs, C3Vector pos, CSimpleTable<unsigned int> *regionaffectspointbuffer, CSimpleKeyTable<float, CSimpleTable, SActor> *peractorgypsbuffer,
                                         CSimpleKeyTable<float, CSimpleTable, SActor> *peractorgypscapbuffer, CSimpleKeyTable<float, CSimpleTable, SActor> *peractorgypsmultbuffer)
{
    CStackAllocator &salloc = *CThreadData<CStackAllocator, 0>::Instance();
    const unsigned __int64 regioncount = GlobalMaxRegionCount(gs);
    if (regioncount == 0)
        return 0.0f;

    CSimpleTable<unsigned int> allocatedraf;
    StackAllocateBufferIfNull(regionaffectspointbuffer, allocatedraf, salloc, regioncount);
    CSimpleKeyTable<float, CSimpleTable, SActor> allocatedpag, allocatedpagc, allocatedpagm;
    StackAllocateBufferIfNull(peractorgypsbuffer, allocatedpag, salloc, regioncount);
    StackAllocateBufferIfNull(peractorgypscapbuffer, allocatedpagc, salloc, regioncount);
    StackAllocateBufferIfNull(peractorgypsmultbuffer, allocatedpagm, salloc, regioncount);

    float gyps = 0.0f;
    SCap globalcap;
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<const MT *> radcss(mparms);
    gs->GlobalFindComponentSystemMT<CR14RadiationCS>(&radcss);
    for (unsigned __int64 radcsidx = 0, used = radcss.Used(); radcsidx < used; ++radcsidx) {
        const MT *radcs = radcss[radcsidx];
        SGyPsAtPointResult res = radcs->GyPsAtPoint(pos, *regionaffectspointbuffer, *peractorgypsbuffer, *peractorgypscapbuffer, *peractorgypsmultbuffer);
        gyps += res.gyps;
        globalcap.absolutecap = CMath::Min(globalcap.absolutecap, res.globalcap.absolutecap);
        globalcap.multiplicationfactor = CMath::Min(globalcap.multiplicationfactor, res.globalcap.multiplicationfactor);
    }
    gyps = CMath::Min(gyps, globalcap.absolutecap);
    gyps *= globalcap.multiplicationfactor;
    gyps = CMath::Max(0.0f, gyps);
    return gyps;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14RadiationCS::SGyPsAtPointResult CR14RadiationCS::GyPsAtPoint(C3Vector pos, CSimpleTable<unsigned int> &regionaffectspointbuffer, CSimpleKeyTable<float, CSimpleTable, SActor> &peractorgypsbuffer,
                                                                 CSimpleKeyTable<float, CSimpleTable, SActor> &peractorgypscapbuffer, CSimpleKeyTable<float, CSimpleTable, SActor> &peractorgypsmultbuffer) const
{
    regionaffectspointbuffer.SetUsed(RegionCount());
    peractorgypsbuffer.RemoveAll();
    peractorgypscapbuffer.RemoveAll();
    peractorgypsmultbuffer.RemoveAll();

    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    pos = pos * worldtolevel;
    ComputePointToRegionMap(pos, regionaffectspointbuffer);

    EvalPerActor(peractorgypsbuffer, regionaffectspointbuffer, flats, pos);
    EvalPerActor(peractorgypsbuffer, regionaffectspointbuffer, spheres, pos);
    EvalPerActor(peractorgypsbuffer, regionaffectspointbuffer, lines, pos);
    EvalPerActor(peractorgypsbuffer, regionaffectspointbuffer, cylinders, pos);

    EvalCapsPerActor(peractorgypscapbuffer, peractorgypsmultbuffer, regionaffectspointbuffer, flatcaps, pos);
    EvalCapsPerActor(peractorgypscapbuffer, peractorgypsmultbuffer, regionaffectspointbuffer, spherecaps, pos);
    EvalCapsPerActor(peractorgypscapbuffer, peractorgypsmultbuffer, regionaffectspointbuffer, linecaps, pos);
    EvalCapsPerActor(peractorgypscapbuffer, peractorgypsmultbuffer, regionaffectspointbuffer, cylindercaps, pos);

    SCap globalcap;
    globalcap.absolutecap = FLT_MAX;
    globalcap.multiplicationfactor = 1.0f;
    globalcap = EvalCapsGlobal(globalflatcaps, regionaffectspointbuffer, pos, globalcap);
    globalcap = EvalCapsGlobal(globalspherecaps, regionaffectspointbuffer, pos, globalcap);
    globalcap = EvalCapsGlobal(globallinecaps, regionaffectspointbuffer, pos, globalcap);
    globalcap = EvalCapsGlobal(globalcylindercaps, regionaffectspointbuffer, pos, globalcap);

    float gyps = 0.0f;
    for (unsigned __int64 i = 0, used = peractorgypsbuffer.Used(); i < used; ++i) {
        float actorgyps = peractorgypsbuffer[i].Value();
        unsigned __int64 capidx;
        if (peractorgypscapbuffer.FindKey(peractorgypsbuffer.GetKeyID(i), capidx))
            actorgyps = CMath::Min(actorgyps, peractorgypscapbuffer[capidx].Value());
        if (peractorgypsmultbuffer.FindKey(peractorgypsbuffer.GetKeyID(i), capidx))
            actorgyps *= peractorgypsmultbuffer[capidx].Value();
        gyps += actorgyps;
    }
    gyps = CMath::Min(globalcap.absolutecap, gyps);
    gyps *= globalcap.multiplicationfactor;

    SGyPsAtPointResult result;
    result.gyps = gyps;
    result.globalcap = globalcap;
    return result;
}
}}

namespace NRadEngine {
namespace NRadGame {
CR14RadiationCS::CR14RadiationCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), transformcs(nullptr), falloffdisabledcount(0)
{
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14RadiationCS::~CR14RadiationCS()
{
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());

    transformcs = gamespace->FindComponentSystemMT<CTransformCS>();
    const unsigned __int64 datacount = datatable ? datatable->Used() : 0;

    unsigned __int64 numflatfuncs, numspherefuncs, numlinearfuncs, numcylinderfuncs;
    unsigned __int64 numcapflatfuncs, numcapspherefuncs, numcaplinearfuncs, numcapcylinderfuncs;
    unsigned __int64 numglobalcapflatfuncs, numglobalcapspherefuncs, numglobalcaplinearfuncs, numglobalcapcylinderfuncs;
    unsigned __int64 numsphereregions, numboxregions, numcylinderregions;
    numflatfuncs = numspherefuncs = numlinearfuncs = numcylinderfuncs = 0;
    numcapflatfuncs = numcapspherefuncs = numcaplinearfuncs = numcapcylinderfuncs = 0;
    numglobalcapflatfuncs = numglobalcapspherefuncs = numglobalcaplinearfuncs = 0;
    numglobalcapcylinderfuncs = 0;
    numsphereregions = numboxregions = numcylinderregions = 0;
    if (datatable) {
        for (unsigned __int64 i = 0; i < datatable->Used(); ++i) {
            const SR14RadiationCD::SProperties &data = (*datatable)[i];
            numflatfuncs += data.flatfuncs.Used();
            numspherefuncs += data.spherefuncs.Used();
            numlinearfuncs += data.linefuncs.Used();
            numcylinderfuncs += data.cylinderfuncs.Used();

            for (unsigned __int64 j = 0; j < data.flatcaps.Used(); ++j) {
                if (data.flatcaps[j].global)
                    ++numglobalcapflatfuncs;
                else
                    ++numcapflatfuncs;
            }
            for (unsigned __int64 j = 0; j < data.spherecaps.Used(); ++j) {
                if (data.spherecaps[j].global)
                    ++numglobalcapspherefuncs;
                else
                    ++numcapspherefuncs;
            }
            for (unsigned __int64 j = 0; j < data.linecaps.Used(); ++j) {
                if (data.linecaps[j].global)
                    ++numglobalcaplinearfuncs;
                else
                    ++numcaplinearfuncs;
            }
            for (unsigned __int64 j = 0; j < data.cylindercaps.Used(); ++j) {
                if (data.cylindercaps[j].global)
                    ++numglobalcapcylinderfuncs;
                else
                    ++numcapcylinderfuncs;
            }

            numsphereregions += data.regionspheres.Used();
            numboxregions += data.regionboxes.Used();
            numcylinderregions += data.regioncylinders.Used();
        }
    }

    regions.Initialize(datacount, *mspace);
    regionspheres.Setup(CMemParmsT<unsigned __int64>(numsphereregions, 0, CMemoryContext::CurrentPtr()));
    regionboxes.Setup(CMemParmsT<unsigned __int64>(numboxregions, 0, CMemoryContext::CurrentPtr()));
    regioncylinders.Setup(CMemParmsT<unsigned __int64>(numcylinderregions, 0, CMemoryContext::CurrentPtr()));
    flats.Initialize(numflatfuncs, *mspace);
    spheres.Initialize(numspherefuncs, *mspace);
    lines.Initialize(numlinearfuncs, *mspace);
    cylinders.Initialize(numcylinderfuncs, *mspace);
    flatcaps.Initialize(numcapflatfuncs, *mspace);
    spherecaps.Initialize(numcapspherefuncs, *mspace);
    linecaps.Initialize(numcaplinearfuncs, *mspace);
    cylindercaps.Initialize(numcapcylinderfuncs, *mspace);
    globalflatcaps.Initialize(numglobalcapflatfuncs, *mspace);
    globalspherecaps.Initialize(numglobalcapspherefuncs, *mspace);
    globallinecaps.Initialize(numglobalcaplinearfuncs, *mspace);
    globalcylindercaps.Initialize(numglobalcapcylinderfuncs, *mspace);

    if (datatable) {
        for (unsigned __int64 i = 0; i < datatable->Used(); ++i) {
            const SR14RadiationCD::SProperties &data = (*datatable)[i];
            const SComponentID compid(data.lookup.actorid, data.lookup.name);
            const SCompactPoolHandle regionhandle = regions.Create(compid);
            SRadiationRegion &region = regions.Get(regionhandle);
            region.SetMovesWithActor(data.MovesWithActor());
            const unsigned int active = data.DefaultActive() && !data.DisableOnInit() && !gamespace->ActorDisabled(compid.actor);
            region.SetDefaultActive(active);
            region.SetActive(active);
            region.scalingfactor = 1.0f;

            for (unsigned __int64 j = 0, sused = data.regionspheres.Used(); j < sused; ++j) {
                regionspheres.Grow();
                SRegionSphere &radregion = regionspheres.GetLast();
                radregion.sphere = data.regionspheres[j].sphere;
                radregion.region = regionhandle;
            }
            for (unsigned __int64 j = 0, bused = data.regionboxes.Used(); j < bused; ++j) {
                regionboxes.Grow();
                SRegionBox &radregion = regionboxes.GetLast();
                radregion.box = data.regionboxes[j].box;
                radregion.region = regionhandle;
            }
            for (unsigned __int64 j = 0, cused = data.regioncylinders.Used(); j < cused; ++j) {
                regioncylinders.Grow();
                SRegionCylinder &radregion = regioncylinders.GetLast();
                radregion.cylinder = CylinderHack(data.regioncylinders[j].boundingbox);
                radregion.region = regionhandle;
            }

            region.powertarget.Find(gamespace, data.targetactor.NodeID(), data.targetcomponent);
            if (region.powertarget.Valid() && region.Active())
                region.powertarget.ComponentSystem<CR14PowerCS>()->DeferredEnableContinuousDrain(region.powertarget.Component(), 1);

            RAD_RETURN_ON_ERROR(InitializeFuncs(regionhandle, flats, data.flatfuncs));
            RAD_RETURN_ON_ERROR(InitializeFuncs(regionhandle, spheres, data.spherefuncs));
            RAD_RETURN_ON_ERROR(InitializeFuncs(regionhandle, lines, data.linefuncs));
            RAD_RETURN_ON_ERROR(InitializeFuncs(regionhandle, cylinders, data.cylinderfuncs));

            RAD_RETURN_ON_ERROR(InitializeCaps(regionhandle, flatcaps, globalflatcaps, data.flatcaps));
            RAD_RETURN_ON_ERROR(InitializeCaps(regionhandle, spherecaps, globalspherecaps, data.spherecaps));
            RAD_RETURN_ON_ERROR(InitializeCaps(regionhandle, linecaps, globallinecaps, data.linecaps));
            RAD_RETURN_ON_ERROR(InitializeCaps(regionhandle, cylindercaps, globalcylindercaps, data.cylindercaps));

            const unsigned int onlyspheres = data.linefuncs.Used() == 0 && data.cylinderfuncs.Used() == 0 && data.linecaps.Used() == 0 && data.cylindercaps.Used() == 0 &&
                                             data.regionboxes.Used() == 0 && data.regioncylinders.Used() == 0;
            if (transformcs)
                region.transformhandle = transformcs->Component(compid.actor, kEmptySymbol);
            if (data.MovesWithActor()) {
                if (!onlyspheres)
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14radiationcs.cpp", 0x3a1, kCR14RadiationCSError, "Non-sphere radiation cannot shape to move with actor. We only support spheres for dynamic moving radiation");
                if (!transformcs || !transformcs->IsComponentValid(region.transformhandle))
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14radiationcs.cpp", 0x3a6, kCR14RadiationCSError, "Dynamic moving radiation actors must have a transform component on them. Offending actor: %s", gamespace->ActorDisplayName(data.lookup.actorid));
            }
        }
    }
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
int CR14RadiationCS::Shutdown() { return CComponentSystem::Shutdown(); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationCS::SaveLoadInternal(CGameSaveStream &s)
{
    unsigned __int64 numregions = regions.numitems;
    const unsigned __int64 numpresent = regions.numitems;
    s.Copy(numregions);
    for (unsigned __int64 i = 0; i < numregions && i < numpresent; ++i) {
        SRadiationRegion &region = regions.entries[i];
        s.Copy(region.flags);
        s.Copy(region.scalingfactor);
    }
    for (unsigned __int64 i = numpresent; i < numregions; ++i) {
        s.Skip(sizeof(unsigned int));
        s.Skip(sizeof(float));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationCS::EnableRadiation(SRadiationRegion &region, unsigned int enable) {
    region.SetActive(enable);
    CComponentHandle<CR14PowerCS> &hpower = region.powertarget;
    if (hpower.Valid()) {
        const SCompactPoolHandle hcomp = hpower.Component();
        hpower.ComponentSystem<CR14PowerCS>()->DeferredEnableContinuousDrain(hcomp, enable);
    }
}
}}
