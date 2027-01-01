#include "engine/libs/io/cserializer.h"
#include "engine/libs/io/cnullserializer.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/runtime/data/ssplinedata.h"
#include "engine/libs/runtime/data/cshapelist.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/simulation/sbvhtreedata.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "essentials/cstream.h"
#include "containers/ctable.h"
#include "numerics/c3vector.h"
#include "essentials/csymbol64.h"
#include "archive/data/carchivedata.h"
#include "animation/data/skeletontypes.h"
#include "gs/cgsceneresource.h"
#include "gs/cgvolumetrics.h"
#include "gs/data/decaltypes.h"
#include "gs/cglight.h"
#include "gs/cgvolumetriclight.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CGSceneData::kMaterialSchemesGroup = RAD_SYM("MaterialSchemes");
const CSymbol64 CGSceneData::kDefaultMaterialScheme = RAD_SYM("DefaultScheme");
}

namespace NRadEngine {
}

#include "simulation/cbvhtree.h"
#include "error/errormacros.h"
#include "numerics/cbox.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/io/serializers.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/runtime/data/cpoigamedata.h"
#include "engine/libs/runtime/data/cshapelist.h"
#include "engine/libs/gs/data/cgtexturestreamingdata.h"
namespace NRadEngine {
int SGInstanceData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, asset, RAD_SYM("asset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cachedjointidx, RAD_SYM("cachedjointidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, visidx, RAD_SYM("visidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bbox, RAD_SYM("bbox")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scenemask, RAD_SYM("scenemask")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, qualitylevels, RAD_SYM("qualitylevels")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, padding, "padding", __FILE__, __LINE__));
    return 0;
}

int SGActorData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, assetid, RAD_SYM("assetid")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, type, RAD_SYM("type")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, visboxidx, RAD_SYM("visboxidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, texpreloaddist, RAD_SYM("texpreloaddist")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, padding, "padding", __FILE__, __LINE__));
    return 0;
}

int SGStaticSoundData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, soundname, RAD_SYM("soundname")));
    return 0;
}

int SSoundSwitchData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, switchname, RAD_SYM("switchname")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, switchvalue, RAD_SYM("switchvalue")));
    return 0;
}

int SSoundShapeData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, position, RAD_SYM("position")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scale, RAD_SYM("scale")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, orientation, RAD_SYM("orientation")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shapetype, RAD_SYM("shapetype")));
    return 0;
}

int SAmbientInfo::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, sound, RAD_SYM("sound")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, quadambientvolume, RAD_SYM("quadambientvolume")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, overrideswitches, RAD_SYM("overrideswitches")));
    return 0;
}

int SReverbBusInfo::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bus, RAD_SYM("bus")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, controlvalue, RAD_SYM("controlvalue")));
    return 0;
}

int SGSoundVolumeConnectionData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, connectedvolume, RAD_SYM("connectedvolume")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, connectingportalgroup, RAD_SYM("connectingportalgroup")));
    return 0;
}

int SGSoundVolumeData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, reverb, RAD_SYM("reverb")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, priority, RAD_SYM("priority")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, portalprogression, RAD_SYM("portalprogression")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, ambient, RAD_SYM("ambient")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, switches, RAD_SYM("switches")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volumes, RAD_SYM("volumes")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, connectiondata, RAD_SYM("connectiondata")));
    return 0;
}

int SGSoundPortalData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, obb, RAD_SYM("obb")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume1percentage, RAD_SYM("volume1percentage")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume2percentage, RAD_SYM("volume2percentage")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume1index, RAD_SYM("volume1index")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume1name, RAD_SYM("volume1name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume1ambienttransition, RAD_SYM("volume1ambienttransition")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume13dtransition, RAD_SYM("volume13dtransition")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume2index, RAD_SYM("volume2index")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume2name, RAD_SYM("volume2name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume2ambienttransition, RAD_SYM("volume2ambienttransition")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, volume23dtransition, RAD_SYM("volume23dtransition")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, parentindex, RAD_SYM("parentindex")));
    return 0;
}

int SGSoundPortalGroupData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, portals, RAD_SYM("portals")));
    return 0;
}

int SGAOVolumeData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, position, RAD_SYM("position")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, radius, RAD_SYM("radius")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, endpos, RAD_SYM("endpos")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, maskgroup, RAD_SYM("maskgroup")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, falloff, RAD_SYM("falloff")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, diffuseocclusion, RAD_SYM("diffuseocclusion")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, specocclusion, RAD_SYM("specocclusion")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cachedjointidx, RAD_SYM("cachedjointidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, proximityend, RAD_SYM("proximityend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, proximitystart, RAD_SYM("proximitystart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, distantstart, RAD_SYM("distantstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, distantend, RAD_SYM("distantend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scenemask, RAD_SYM("scenemask")));
    return 0;
}

int SGBVHUserData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, context, RAD_SYM("context")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, id, RAD_SYM("id")));
    return 0;
}

int CGSceneData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvhtreedata, RAD_SYM("bvhtreedata")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lights, RAD_SYM("lights")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, vlights, RAD_SYM("vlights")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, avolumes, RAD_SYM("avolumes")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirlightdirections, RAD_SYM("dirlightdirections")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, dirlightindices, RAD_SYM("dirlightindices")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, ivdata, RAD_SYM("ivdata")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, psystems, RAD_SYM("psystems")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, gpupsystems, RAD_SYM("gpupsystems")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bonecount, RAD_SYM("bonecount")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, boundingboxidx, RAD_SYM("boundingboxidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, actors, RAD_SYM("actors")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, materialfx, RAD_SYM("materialfx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shapelist, RAD_SYM("shapelist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shapelists, RAD_SYM("shapelists")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, nodegraph, RAD_SYM("nodegraph")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, staticsoundlist, RAD_SYM("staticsoundlist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, soundvolumelist, RAD_SYM("soundvolumelist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, soundportallist, RAD_SYM("soundportallist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, soundportalgrouplist, RAD_SYM("soundportalgrouplist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, materials, RAD_SYM("materials")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadersets, RAD_SYM("shadersets")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightinglevel, RAD_SYM("lightinglevel")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, padding, "padding", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, boundingbox, RAD_SYM("boundingbox")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, sets, RAD_SYM("sets")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, aovolumes, RAD_SYM("aovolumes")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cachedjoints, RAD_SYM("cachedjoints")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, jointoffsets, RAD_SYM("jointoffsets")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvhuserdata16, RAD_SYM("bvhuserdata16")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvhuserdata8, RAD_SYM("bvhuserdata8")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, damagedecals, RAD_SYM("damagedecals")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, blooddecals, RAD_SYM("blooddecals")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scorchdecals, RAD_SYM("scorchdecals")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, decaltextureids, RAD_SYM("decaltextureids")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, boxtree, RAD_SYM("boxtree")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, instanceboxtree, RAD_SYM("instanceboxtree")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, debugdata, RAD_SYM("debugdata")));
    return 0;
}
}

namespace NRadEngine {
int CGSceneData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(bvhtreedata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, lights, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, vlights, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, avolumes, 0));
    RAD_RETURN_ON_ERROR(dirlightdirections.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(dirlightindices.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(ivdata.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, psystems, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, gpupsystems, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, bonecount, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, boundingboxidx, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, actors, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, materialfx, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, shapelist, 0));
    RAD_RETURN_ON_ERROR(shapelists.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(nodegraph.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, staticsoundlist, 0));
    RAD_RETURN_ON_ERROR(soundvolumelist.AttachElementsToStream(stream));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(stream, soundportallist, 0));
    RAD_RETURN_ON_ERROR(soundportalgrouplist.AttachElementsToStream(stream));
    RAD_RETURN_ON_ERROR(materials.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(shadersets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, lightinglevel, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, flags, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, padding, 0));
    RAD_RETURN_ON_ERROR(ReadFromStream(stream, boundingbox, 0));
    RAD_RETURN_ON_ERROR(sets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(aovolumes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(cachedjoints.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(jointoffsets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(bvhuserdata16.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(bvhuserdata8.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(damagedecals.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(blooddecals.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(scorchdecals.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(decaltextureids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(boxtree.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(instanceboxtree.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(debugdata.AttachToStream(stream));
    return 0;
}
}

namespace NRadEngine {
void CGSceneData::Reset()
{
    lights.Reset();
    vlights.Reset();
    avolumes.Reset();
    dirlightdirections.Reset();
    dirlightindices.Reset();
    psystems.Reset();
    gpupsystems.Reset();
    bonecount = 0;
    boundingboxidx = 0xffffffff;
    actors.Reset();
    materialfx.Reset();
    bvhtreedata.Reset();
    if (shapelist.IsValid())
        shapelist.Detach();
    shapelist.Resize(0, 1);
    if (poidata.IsValid())
        poidata.Detach();
    poidata.Resize(0, 1);
    staticsoundlist.Reset();
    soundvolumelist.Reset();
    soundportallist.Reset();
    soundportalgrouplist.Reset();
    materials.Reset();
    shadersets.Reset();
    flags = CFlagsT<unsigned int, 1>(0);
    lightinglevel = kEmptySymbol;
    sets.Reset();
    aovolumes.Reset();
    cachedjoints.Reset();
    jointoffsets.Reset();
    bvhuserdata16.Reset();
    bvhuserdata8.Reset();
    damagedecals.Reset();
    blooddecals.Reset();
    scorchdecals.Reset();
    decaltextureids.Reset();
    CBoxTree *instancetree = &instanceboxtree;
    instancetree->Reset();
    CBoxTree *tree = &boxtree;
    tree->Reset();
}
}

namespace NRadEngine {
const CShapeList &CGSceneData::ShapeList() const {
    CShapeListRoot *root = (CShapeListRoot *)shapelist.Get();
    RAD_ASSERT(root != nullptr);
    return root->ShapeList();
}

const CPOIGameDataList &CGSceneData::POIData() const {
    RAD_ASSERT(POIDataValid());
    CPOIGameDatatRoot *root = (CPOIGameDatatRoot *)poidata.Get();
    RAD_ASSERT(root != nullptr);
    return root->POIGameDataList();
}
}
namespace NRadEngine {
unsigned int CGSceneData::FindContextID(const CBVHHitUserData &userdata, SGBVHUserData::EContext context) const
{
    if (userdata.Valid()) {
        for (unsigned int i = 0; i < 3; ++i) {
            if (userdata.ID16(i) != 0xfffe) {
                unsigned __int64 itab = userdata.ID16(i);
                if (bvhuserdata16[itab].context == context)
                    return bvhuserdata16[itab].id;
            }
        }
        for (unsigned int i = 0; i < 2; ++i) {
            if (userdata.ID8(i) != 0xfe) {
                unsigned __int64 itab = userdata.ID8(i);
                if (bvhuserdata8[itab].context == context)
                    return bvhuserdata8[itab].id;
            }
        }
    }
    return 0xffffffff;
}
}

namespace NRadEngine {
int SGSceneDebugData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(lightids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(vlightids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(particleids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(gpuparticleids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(instanceaabbs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(decalaabbs.AttachToStream(stream));
    return 0;
}
}

namespace NRadEngine {
CGSceneResource::CGSceneResource(const CPresenceInit &init) : CResource(init)
{
}
}

namespace NRadEngine {
CGSceneResource::~CGSceneResource() { Reset(); }
}

namespace NRadEngine {
void CGSceneResource::Reset() { data.Reset(); }
}

namespace NRadEngine {
int CGSceneResource::Load(SResourceLoadContext &context) { RAD_RETURN_ON_ERROR(data.AttachToStream(context.data[0])); return 0; }
}

namespace NRadEngine {
}

namespace NRadEngine {
int SGSceneDebugData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightids, RAD_SYM("lightids")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, vlightids, RAD_SYM("vlightids")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, particleids, RAD_SYM("particleids")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, gpuparticleids, RAD_SYM("gpuparticleids")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, instanceaabbs, RAD_SYM("instanceaabbs")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, decalaabbs, RAD_SYM("decalaabbs")));
    return 0;
}
}
