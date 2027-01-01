#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "gs/cglight.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/simulation/sbvhtreedata.h"
#include "engine/libs/game/data/snodegraph.h"
#include "engine/libs/gs/cfrustumcullboxtree.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { struct SReverbBusInfo; }
namespace NRadEngine { struct SAmbientInfo; }
namespace NRadEngine { struct SSoundSwitchData; }
namespace NRadEngine { struct SSoundShapeData; }
namespace NRadEngine { struct SGSoundVolumeConnectionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SGLightParams; }
namespace NRadEngine { struct SGVolumetricLightParams; }
namespace NRadEngine { struct SGAtmosphericVolumeParams; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGInstanceData; }
namespace NRadEngine { struct SGActorData; }
namespace NRadEngine { struct SGStaticSoundData; }
namespace NRadEngine { struct SGSoundVolumeData; }
namespace NRadEngine { struct SGSoundPortalData; }
namespace NRadEngine { struct SGSoundPortalGroupData; }
namespace NRadEngine { struct SGPOIData; }
namespace NRadEngine { struct SGAOVolumeData; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SGBVHUserData; }
namespace NRadEngine { struct SGDamageDecal; }
namespace NRadEngine { struct SGBloodDecal; }
namespace NRadEngine { struct SGScorchDecal; }
namespace NRadEngine { class CGIrradianceVolumesData; }
namespace NRadEngine { struct SBVHTreeData; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CPOIGameDataList; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CGSceneSetsData; }
namespace NRadEngine { class CBVHHitUserData; }
namespace NRadEngine { struct SGSceneDebugData; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGSceneData; }
namespace NRadEngine {
struct SGAOVolumeData {
public:
    ::NRadEngine::C3Vector position;
    float radius;
    ::NRadEngine::C3Vector endpos;
    unsigned int maskgroup;
    float falloff;
    float diffuseocclusion;
    float specocclusion;
    unsigned int cachedjointidx;
    float proximityend;
    float proximitystart;
    float distantstart;
    float distantend;
    ::NRadEngine::SSceneSetMask scenemask;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGAOVolumeData) == 104, "sizeof NRadEngine::SGAOVolumeData");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, position) == 0, "offsetof NRadEngine::SGAOVolumeData::position");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, radius) == 12, "offsetof NRadEngine::SGAOVolumeData::radius");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, endpos) == 16, "offsetof NRadEngine::SGAOVolumeData::endpos");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, maskgroup) == 28, "offsetof NRadEngine::SGAOVolumeData::maskgroup");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, falloff) == 32, "offsetof NRadEngine::SGAOVolumeData::falloff");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, diffuseocclusion) == 36, "offsetof NRadEngine::SGAOVolumeData::diffuseocclusion");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, specocclusion) == 40, "offsetof NRadEngine::SGAOVolumeData::specocclusion");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, cachedjointidx) == 44, "offsetof NRadEngine::SGAOVolumeData::cachedjointidx");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, proximityend) == 48, "offsetof NRadEngine::SGAOVolumeData::proximityend");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, proximitystart) == 52, "offsetof NRadEngine::SGAOVolumeData::proximitystart");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, distantstart) == 56, "offsetof NRadEngine::SGAOVolumeData::distantstart");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, distantend) == 60, "offsetof NRadEngine::SGAOVolumeData::distantend");
static_assert(offsetof(::NRadEngine::SGAOVolumeData, scenemask) == 64, "offsetof NRadEngine::SGAOVolumeData::scenemask");
namespace NRadEngine {
struct SGInstanceData {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::CSymbol64 asset;
    unsigned int cachedjointidx;
    unsigned int visidx;
    ::NRadEngine::COBB bbox;
    ::NRadEngine::SSceneSetMask scenemask;
    unsigned int qualitylevels;
    unsigned int padding;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGInstanceData) == 168, "sizeof NRadEngine::SGInstanceData");
static_assert(offsetof(::NRadEngine::SGInstanceData, transform) == 0, "offsetof NRadEngine::SGInstanceData::transform");
static_assert(offsetof(::NRadEngine::SGInstanceData, asset) == 64, "offsetof NRadEngine::SGInstanceData::asset");
static_assert(offsetof(::NRadEngine::SGInstanceData, cachedjointidx) == 72, "offsetof NRadEngine::SGInstanceData::cachedjointidx");
static_assert(offsetof(::NRadEngine::SGInstanceData, visidx) == 76, "offsetof NRadEngine::SGInstanceData::visidx");
static_assert(offsetof(::NRadEngine::SGInstanceData, bbox) == 80, "offsetof NRadEngine::SGInstanceData::bbox");
static_assert(offsetof(::NRadEngine::SGInstanceData, scenemask) == 120, "offsetof NRadEngine::SGInstanceData::scenemask");
static_assert(offsetof(::NRadEngine::SGInstanceData, qualitylevels) == 160, "offsetof NRadEngine::SGInstanceData::qualitylevels");
static_assert(offsetof(::NRadEngine::SGInstanceData, padding) == 164, "offsetof NRadEngine::SGInstanceData::padding");
namespace NRadEngine {
struct SGActorData {
public:
    ::NRadEngine::CSymbol64 assetid;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CTransfQ transform;
    unsigned int visboxidx;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float texpreloaddist;
    ::NRadEngine::SPad<4> padding;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGActorData) == 72, "sizeof NRadEngine::SGActorData");
static_assert(offsetof(::NRadEngine::SGActorData, assetid) == 0, "offsetof NRadEngine::SGActorData::assetid");
static_assert(offsetof(::NRadEngine::SGActorData, name) == 8, "offsetof NRadEngine::SGActorData::name");
static_assert(offsetof(::NRadEngine::SGActorData, type) == 16, "offsetof NRadEngine::SGActorData::type");
static_assert(offsetof(::NRadEngine::SGActorData, transform) == 24, "offsetof NRadEngine::SGActorData::transform");
static_assert(offsetof(::NRadEngine::SGActorData, visboxidx) == 56, "offsetof NRadEngine::SGActorData::visboxidx");
static_assert(offsetof(::NRadEngine::SGActorData, flags) == 60, "offsetof NRadEngine::SGActorData::flags");
static_assert(offsetof(::NRadEngine::SGActorData, texpreloaddist) == 64, "offsetof NRadEngine::SGActorData::texpreloaddist");
static_assert(offsetof(::NRadEngine::SGActorData, padding) == 68, "offsetof NRadEngine::SGActorData::padding");
namespace NRadEngine {
struct SGStaticSoundData {
public:
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::CSoundSymbol soundname;
    ::NRadEngine::SPad<4> pad;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGStaticSoundData) == 40, "sizeof NRadEngine::SGStaticSoundData");
static_assert(offsetof(::NRadEngine::SGStaticSoundData, transform) == 0, "offsetof NRadEngine::SGStaticSoundData::transform");
static_assert(offsetof(::NRadEngine::SGStaticSoundData, soundname) == 32, "offsetof NRadEngine::SGStaticSoundData::soundname");
static_assert(offsetof(::NRadEngine::SGStaticSoundData, pad) == 36, "offsetof NRadEngine::SGStaticSoundData::pad");
namespace NRadEngine {
struct SSoundSwitchData {
public:
    ::NRadEngine::CSoundSymbol switchname;
    ::NRadEngine::CSoundSymbol switchvalue;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSoundSwitchData) == 8, "sizeof NRadEngine::SSoundSwitchData");
static_assert(offsetof(::NRadEngine::SSoundSwitchData, switchname) == 0, "offsetof NRadEngine::SSoundSwitchData::switchname");
static_assert(offsetof(::NRadEngine::SSoundSwitchData, switchvalue) == 4, "offsetof NRadEngine::SSoundSwitchData::switchvalue");
namespace NRadEngine {
struct SSoundShapeData {
public:
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector scale;
    ::NRadEngine::CQuaternion orientation;
    unsigned __int64 shapetype = 0;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSoundShapeData) == 48, "sizeof NRadEngine::SSoundShapeData");
static_assert(offsetof(::NRadEngine::SSoundShapeData, position) == 0, "offsetof NRadEngine::SSoundShapeData::position");
static_assert(offsetof(::NRadEngine::SSoundShapeData, scale) == 12, "offsetof NRadEngine::SSoundShapeData::scale");
static_assert(offsetof(::NRadEngine::SSoundShapeData, orientation) == 24, "offsetof NRadEngine::SSoundShapeData::orientation");
static_assert(offsetof(::NRadEngine::SSoundShapeData, shapetype) == 40, "offsetof NRadEngine::SSoundShapeData::shapetype");
namespace NRadEngine {
struct SAmbientInfo {
public:
    ::NRadEngine::CSoundSymbol sound;
    float quadambientvolume = 0.0f;
    ::NRadEngine::CTable<::NRadEngine::CSoundSymbol> overrideswitches;
    int AttachToStream(::NRadEngine::CStream &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SAmbientInfo) == 64, "sizeof NRadEngine::SAmbientInfo");
static_assert(offsetof(::NRadEngine::SAmbientInfo, sound) == 0, "offsetof NRadEngine::SAmbientInfo::sound");
static_assert(offsetof(::NRadEngine::SAmbientInfo, quadambientvolume) == 4, "offsetof NRadEngine::SAmbientInfo::quadambientvolume");
static_assert(offsetof(::NRadEngine::SAmbientInfo, overrideswitches) == 8, "offsetof NRadEngine::SAmbientInfo::overrideswitches");
namespace NRadEngine {
struct SReverbBusInfo {
public:
    ::NRadEngine::CSoundSymbol bus;
    float controlvalue;
    int AttachToStream(::NRadEngine::CStream &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SReverbBusInfo) == 8, "sizeof NRadEngine::SReverbBusInfo");
static_assert(offsetof(::NRadEngine::SReverbBusInfo, bus) == 0, "offsetof NRadEngine::SReverbBusInfo::bus");
static_assert(offsetof(::NRadEngine::SReverbBusInfo, controlvalue) == 4, "offsetof NRadEngine::SReverbBusInfo::controlvalue");
namespace NRadEngine {
struct SGSoundVolumeConnectionData {
public:
    unsigned __int64 connectedvolume;
    unsigned __int64 connectingportalgroup;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGSoundVolumeConnectionData) == 16, "sizeof NRadEngine::SGSoundVolumeConnectionData");
static_assert(offsetof(::NRadEngine::SGSoundVolumeConnectionData, connectedvolume) == 0, "offsetof NRadEngine::SGSoundVolumeConnectionData::connectedvolume");
static_assert(offsetof(::NRadEngine::SGSoundVolumeConnectionData, connectingportalgroup) == 8, "offsetof NRadEngine::SGSoundVolumeConnectionData::connectingportalgroup");
namespace NRadEngine {
struct SGSoundVolumeData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTable<::NRadEngine::SReverbBusInfo> reverb;
    int priority = 0;
    float portalprogression = 0.0f;
    ::NRadEngine::CTableXT<::NRadEngine::SAmbientInfo> ambient;
    ::NRadEngine::CTable<::NRadEngine::SSoundSwitchData> switches;
    ::NRadEngine::CTable<::NRadEngine::SSoundShapeData> volumes;
    ::NRadEngine::CTable<::NRadEngine::SGSoundVolumeConnectionData> connectiondata;
    int AttachToStream(::NRadEngine::CStream &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGSoundVolumeData) == 296, "sizeof NRadEngine::SGSoundVolumeData");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, name) == 0, "offsetof NRadEngine::SGSoundVolumeData::name");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, reverb) == 8, "offsetof NRadEngine::SGSoundVolumeData::reverb");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, priority) == 64, "offsetof NRadEngine::SGSoundVolumeData::priority");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, portalprogression) == 68, "offsetof NRadEngine::SGSoundVolumeData::portalprogression");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, ambient) == 72, "offsetof NRadEngine::SGSoundVolumeData::ambient");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, switches) == 128, "offsetof NRadEngine::SGSoundVolumeData::switches");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, volumes) == 184, "offsetof NRadEngine::SGSoundVolumeData::volumes");
static_assert(offsetof(::NRadEngine::SGSoundVolumeData, connectiondata) == 240, "offsetof NRadEngine::SGSoundVolumeData::connectiondata");
namespace NRadEngine {
struct SGSoundPortalData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::COBB obb;
    float volume1percentage;
    float volume2percentage;
    unsigned __int64 volume1index;
    ::NRadEngine::CSymbol64 volume1name;
    ::NRadEngine::CSymbol64 volume1ambienttransition;
    ::NRadEngine::CSymbol64 volume13dtransition;
    unsigned __int64 volume2index;
    ::NRadEngine::CSymbol64 volume2name;
    ::NRadEngine::CSymbol64 volume2ambienttransition;
    ::NRadEngine::CSymbol64 volume23dtransition;
    unsigned __int64 parentindex;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGSoundPortalData) == 128, "sizeof NRadEngine::SGSoundPortalData");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, name) == 0, "offsetof NRadEngine::SGSoundPortalData::name");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, obb) == 8, "offsetof NRadEngine::SGSoundPortalData::obb");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume1percentage) == 48, "offsetof NRadEngine::SGSoundPortalData::volume1percentage");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume2percentage) == 52, "offsetof NRadEngine::SGSoundPortalData::volume2percentage");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume1index) == 56, "offsetof NRadEngine::SGSoundPortalData::volume1index");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume1name) == 64, "offsetof NRadEngine::SGSoundPortalData::volume1name");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume1ambienttransition) == 72, "offsetof NRadEngine::SGSoundPortalData::volume1ambienttransition");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume13dtransition) == 80, "offsetof NRadEngine::SGSoundPortalData::volume13dtransition");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume2index) == 88, "offsetof NRadEngine::SGSoundPortalData::volume2index");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume2name) == 96, "offsetof NRadEngine::SGSoundPortalData::volume2name");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume2ambienttransition) == 104, "offsetof NRadEngine::SGSoundPortalData::volume2ambienttransition");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, volume23dtransition) == 112, "offsetof NRadEngine::SGSoundPortalData::volume23dtransition");
static_assert(offsetof(::NRadEngine::SGSoundPortalData, parentindex) == 120, "offsetof NRadEngine::SGSoundPortalData::parentindex");
namespace NRadEngine {
struct SGSoundPortalGroupData {
public:
    ::NRadEngine::CTable<unsigned __int64> portals;
    int AttachToStream(::NRadEngine::CStream &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGSoundPortalGroupData) == 56, "sizeof NRadEngine::SGSoundPortalGroupData");
static_assert(offsetof(::NRadEngine::SGSoundPortalGroupData, portals) == 0, "offsetof NRadEngine::SGSoundPortalGroupData::portals");
namespace NRadEngine {
struct SGPOIData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 instancedag;
    unsigned int id;
    ::NRadEngine::SPad<4> pad;
    SGPOIData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGPOIData) == 24, "sizeof NRadEngine::SGPOIData");
static_assert(offsetof(::NRadEngine::SGPOIData, name) == 0, "offsetof NRadEngine::SGPOIData::name");
static_assert(offsetof(::NRadEngine::SGPOIData, instancedag) == 8, "offsetof NRadEngine::SGPOIData::instancedag");
static_assert(offsetof(::NRadEngine::SGPOIData, id) == 16, "offsetof NRadEngine::SGPOIData::id");
static_assert(offsetof(::NRadEngine::SGPOIData, pad) == 20, "offsetof NRadEngine::SGPOIData::pad");
namespace NRadEngine {
struct SGBVHUserData {
public:
    enum EContext : int { eMaterialFX = 0, eInstanceID = 1, ePOIindex = 2, eMaterialIndex = 3, eContextCount = 4 };
    unsigned int context;
    unsigned int id;
    SGBVHUserData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGBVHUserData) == 8, "sizeof NRadEngine::SGBVHUserData");
static_assert(offsetof(::NRadEngine::SGBVHUserData, context) == 0, "offsetof NRadEngine::SGBVHUserData::context");
static_assert(offsetof(::NRadEngine::SGBVHUserData, id) == 4, "offsetof NRadEngine::SGBVHUserData::id");
namespace NRadEngine {
struct SGSceneDebugData {
public:
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> lightids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> vlightids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> particleids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> gpuparticleids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> aovolumeids;
    ::NRadEngine::CTable<::NRadEngine::CBox> instanceaabbs;
    ::NRadEngine::CTable<::NRadEngine::CBox> decalaabbs;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SGSceneDebugData) == 392, "sizeof NRadEngine::SGSceneDebugData");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, lightids) == 0, "offsetof NRadEngine::SGSceneDebugData::lightids");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, vlightids) == 56, "offsetof NRadEngine::SGSceneDebugData::vlightids");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, particleids) == 112, "offsetof NRadEngine::SGSceneDebugData::particleids");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, gpuparticleids) == 168, "offsetof NRadEngine::SGSceneDebugData::gpuparticleids");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, aovolumeids) == 224, "offsetof NRadEngine::SGSceneDebugData::aovolumeids");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, instanceaabbs) == 280, "offsetof NRadEngine::SGSceneDebugData::instanceaabbs");
static_assert(offsetof(::NRadEngine::SGSceneDebugData, decalaabbs) == 336, "offsetof NRadEngine::SGSceneDebugData::decalaabbs");
namespace NRadEngine {
class CGSceneData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SBVHTreeData bvhtreedata;
    ::NRadEngine::CTable<::NRadEngine::SGLightParams> lights;
    ::NRadEngine::CTable<::NRadEngine::SGVolumetricLightParams> vlights;
    ::NRadEngine::CTable<::NRadEngine::SGAtmosphericVolumeParams> avolumes;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> dirlightdirections;
    ::NRadEngine::CTable<unsigned int> dirlightindices;
    ::NRadEngine::CGIrradianceVolumesData ivdata;
    ::NRadEngine::CTable<::NRadEngine::SGInstanceData> psystems;
    ::NRadEngine::CTable<::NRadEngine::CBox> psystemboxes;
    ::NRadEngine::CTable<::NRadEngine::SGInstanceData> gpupsystems;
    ::NRadEngine::CTable<::NRadEngine::CBox> gpupsystemboxes;
    unsigned int bonecount;
    unsigned int boundingboxidx;
    ::NRadEngine::CTable<::NRadEngine::SGActorData> actors;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> materialfx;
    ::NRadEngine::CMemBlock shapelist;
    ::NRadEngine::SShapeLists shapelists;
    ::NRadEngine::SNodeGraph nodegraph;
    ::NRadEngine::CMemBlock poidata;
    ::NRadEngine::CTable<::NRadEngine::SGStaticSoundData> staticsoundlist;
    ::NRadEngine::CTableXT<::NRadEngine::SGSoundVolumeData> soundvolumelist;
    ::NRadEngine::CTable<::NRadEngine::SGSoundPortalData> soundportallist;
    ::NRadEngine::CTableXT<::NRadEngine::SGSoundPortalGroupData> soundportalgrouplist;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> materials;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> shadersets;
    ::NRadEngine::CTable<::NRadEngine::SGPOIData> pois;
    ::NRadEngine::CSymbol64 lightinglevel;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CBox boundingbox;
    ::NRadEngine::CGSceneSetsData sets;
    ::NRadEngine::CTable<::NRadEngine::SGAOVolumeData> aovolumes;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> cachedjoints;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> jointoffsets;
    ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> bvhuserdata16;
    ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> bvhuserdata8;
    ::NRadEngine::CTable<::NRadEngine::SGDamageDecal> damagedecals;
    ::NRadEngine::CTable<::NRadEngine::SGBloodDecal> blooddecals;
    ::NRadEngine::CTable<::NRadEngine::SGScorchDecal> scorchdecals;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> decaltextureids;
    ::NRadEngine::CFrustumCullBoxTree boxtree;
    ::NRadEngine::CFrustumCullBoxTree instanceboxtree;
    ::NRadEngine::SGSceneDebugData debugdata;
    static const ::NRadEngine::CSymbol64 kMaterialSchemesGroup;
    static const ::NRadEngine::CSymbol64 kDefaultMaterialScheme;
    CGSceneData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    void Reset();
    void Detach();
    const ::NRadEngine::CTable<::NRadEngine::SGLightParams> & Lights() const;
    ::NRadEngine::CTable<::NRadEngine::SGLightParams> & Lights();
    const ::NRadEngine::CTable<::NRadEngine::SGVolumetricLightParams> & VolumeLights() const;
    ::NRadEngine::CTable<::NRadEngine::SGVolumetricLightParams> & VolumeLights();
    const ::NRadEngine::CTable<::NRadEngine::SGAtmosphericVolumeParams> & AVolumetrics() const;
    ::NRadEngine::CTable<::NRadEngine::SGAtmosphericVolumeParams> & AVolumetrics();
    const ::NRadEngine::CTable<::NRadEngine::C3Vector> & DirLightDirections() const;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> & DirLightDirections();
    const ::NRadEngine::CGIrradianceVolumesData & IrradianceVolumesData() const;
    ::NRadEngine::CGIrradianceVolumesData & IrradianceVolumesData();
    const ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & ParticleSystems() const;
    ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & ParticleSystems();
    const ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & GPUParticleSystems() const;
    ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & GPUParticleSystems();
    unsigned int BoneCount() const;
    unsigned int & BoneCount();
    unsigned int BoundingBoxIndex() const;
    unsigned int & BoundingBoxIndex();
    const ::NRadEngine::CTable<::NRadEngine::SGActorData> & Actors() const;
    ::NRadEngine::CTable<::NRadEngine::SGActorData> & Actors();
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & MaterialFX() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & MaterialFX();
    const ::NRadEngine::SBVHTreeData & BVHTreeData() const;
    ::NRadEngine::SBVHTreeData & BVHTreeData();
    const ::NRadEngine::CShapeList & ShapeList() const;
    ::NRadEngine::CMemBlock & ShapeListMem();
    unsigned int POIDataValid() const;
    const ::NRadEngine::CPOIGameDataList & POIData() const;
    ::NRadEngine::CMemBlock & POIDataMem();
    const ::NRadEngine::CTable<::NRadEngine::SGStaticSoundData> & StaticSoundList() const;
    ::NRadEngine::CTable<::NRadEngine::SGStaticSoundData> & StaticSoundList();
    const ::NRadEngine::CTableXT<::NRadEngine::SGSoundVolumeData> & SoundVolumeList() const;
    ::NRadEngine::CTableXT<::NRadEngine::SGSoundVolumeData> & SoundVolumeList();
    const ::NRadEngine::CTable<::NRadEngine::SGSoundPortalData> & SoundPortalList() const;
    ::NRadEngine::CTable<::NRadEngine::SGSoundPortalData> & SoundPortalList();
    const ::NRadEngine::CTableXT<::NRadEngine::SGSoundPortalGroupData> & SoundPortalGroupList() const;
    ::NRadEngine::CTableXT<::NRadEngine::SGSoundPortalGroupData> & SoundPortalGroupList();
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & Materials() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & Materials();
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & ShaderSets() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & ShaderSets();
    const ::NRadEngine::CTable<::NRadEngine::SGPOIData> & POIs() const;
    ::NRadEngine::CTable<::NRadEngine::SGPOIData> & POIs();
    ::NRadEngine::CSymbol64 LightingLevel() const;
    void SetLightingLevel(::NRadEngine::CSymbol64);
    const ::NRadEngine::CBox & BoundingBox() const;
    ::NRadEngine::CBox & BoundingBox();
    const ::NRadEngine::CSphere BoundingSphere() const;
    const ::NRadEngine::CGSceneSetsData & Sets() const;
    ::NRadEngine::CGSceneSetsData & Sets();
    const ::NRadEngine::CTable<::NRadEngine::SGAOVolumeData> & AOVolumes() const;
    ::NRadEngine::CTable<::NRadEngine::SGAOVolumeData> & AOVolumes();
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & CachedJoints() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & CachedJoints();
    const ::NRadEngine::CTable<::NRadEngine::CTransfQ> & JointOffsets() const;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> & JointOffsets();
    const ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> & BVHUserData16() const;
    ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> & BVHUserData16();
    const ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> & BVHUserData8() const;
    ::NRadEngine::CTable<::NRadEngine::SGBVHUserData> & BVHUserData8();
    unsigned int FindContextID(const ::NRadEngine::CBVHHitUserData &, ::NRadEngine::SGBVHUserData::EContext) const;
    void SetHasPhysics(unsigned int);
    unsigned int HasPhysics() const;
    void SetHasSkeleton(unsigned int);
    unsigned int HasSkeleton() const;
    void SetUsePhysicsBounds(unsigned int);
    unsigned int UsePhysicsBounds() const;
    void SetStartRagdoll(unsigned int);
    unsigned int StartRagdoll() const;
    void SetRagdollSoft(unsigned int);
    unsigned int RagdollSoft() const;
    void SetRagdollAveraged(unsigned int);
    unsigned int RagdollAveraged() const;
    void SetRagdollResolveDrivers(unsigned int);
    unsigned int RagdollResolveDrivers() const;
    void SetSimplePhysics(unsigned int);
    unsigned int SimplePhysics() const;
    const ::NRadEngine::SGSceneDebugData & DebugData() const;
    ::NRadEngine::SGSceneDebugData & DebugData();
};
}
static_assert(sizeof(::NRadEngine::CGSceneData) == 4392, "sizeof NRadEngine::CGSceneData");
static_assert(offsetof(::NRadEngine::CGSceneData, bvhtreedata) == 0, "offsetof NRadEngine::CGSceneData::bvhtreedata");
static_assert(offsetof(::NRadEngine::CGSceneData, lights) == 64, "offsetof NRadEngine::CGSceneData::lights");
static_assert(offsetof(::NRadEngine::CGSceneData, vlights) == 120, "offsetof NRadEngine::CGSceneData::vlights");
static_assert(offsetof(::NRadEngine::CGSceneData, avolumes) == 176, "offsetof NRadEngine::CGSceneData::avolumes");
static_assert(offsetof(::NRadEngine::CGSceneData, dirlightdirections) == 232, "offsetof NRadEngine::CGSceneData::dirlightdirections");
static_assert(offsetof(::NRadEngine::CGSceneData, dirlightindices) == 288, "offsetof NRadEngine::CGSceneData::dirlightindices");
static_assert(offsetof(::NRadEngine::CGSceneData, ivdata) == 344, "offsetof NRadEngine::CGSceneData::ivdata");
static_assert(offsetof(::NRadEngine::CGSceneData, psystems) == 728, "offsetof NRadEngine::CGSceneData::psystems");
static_assert(offsetof(::NRadEngine::CGSceneData, psystemboxes) == 784, "offsetof NRadEngine::CGSceneData::psystemboxes");
static_assert(offsetof(::NRadEngine::CGSceneData, gpupsystems) == 840, "offsetof NRadEngine::CGSceneData::gpupsystems");
static_assert(offsetof(::NRadEngine::CGSceneData, gpupsystemboxes) == 896, "offsetof NRadEngine::CGSceneData::gpupsystemboxes");
static_assert(offsetof(::NRadEngine::CGSceneData, bonecount) == 952, "offsetof NRadEngine::CGSceneData::bonecount");
static_assert(offsetof(::NRadEngine::CGSceneData, boundingboxidx) == 956, "offsetof NRadEngine::CGSceneData::boundingboxidx");
static_assert(offsetof(::NRadEngine::CGSceneData, actors) == 960, "offsetof NRadEngine::CGSceneData::actors");
static_assert(offsetof(::NRadEngine::CGSceneData, materialfx) == 1016, "offsetof NRadEngine::CGSceneData::materialfx");
static_assert(offsetof(::NRadEngine::CGSceneData, shapelist) == 1072, "offsetof NRadEngine::CGSceneData::shapelist");
static_assert(offsetof(::NRadEngine::CGSceneData, shapelists) == 1096, "offsetof NRadEngine::CGSceneData::shapelists");
static_assert(offsetof(::NRadEngine::CGSceneData, nodegraph) == 2016, "offsetof NRadEngine::CGSceneData::nodegraph");
static_assert(offsetof(::NRadEngine::CGSceneData, poidata) == 2672, "offsetof NRadEngine::CGSceneData::poidata");
static_assert(offsetof(::NRadEngine::CGSceneData, staticsoundlist) == 2696, "offsetof NRadEngine::CGSceneData::staticsoundlist");
static_assert(offsetof(::NRadEngine::CGSceneData, soundvolumelist) == 2752, "offsetof NRadEngine::CGSceneData::soundvolumelist");
static_assert(offsetof(::NRadEngine::CGSceneData, soundportallist) == 2808, "offsetof NRadEngine::CGSceneData::soundportallist");
static_assert(offsetof(::NRadEngine::CGSceneData, soundportalgrouplist) == 2864, "offsetof NRadEngine::CGSceneData::soundportalgrouplist");
static_assert(offsetof(::NRadEngine::CGSceneData, materials) == 2920, "offsetof NRadEngine::CGSceneData::materials");
static_assert(offsetof(::NRadEngine::CGSceneData, shadersets) == 2976, "offsetof NRadEngine::CGSceneData::shadersets");
static_assert(offsetof(::NRadEngine::CGSceneData, pois) == 3032, "offsetof NRadEngine::CGSceneData::pois");
static_assert(offsetof(::NRadEngine::CGSceneData, lightinglevel) == 3088, "offsetof NRadEngine::CGSceneData::lightinglevel");
static_assert(offsetof(::NRadEngine::CGSceneData, flags) == 3096, "offsetof NRadEngine::CGSceneData::flags");
static_assert(offsetof(::NRadEngine::CGSceneData, padding) == 3100, "offsetof NRadEngine::CGSceneData::padding");
static_assert(offsetof(::NRadEngine::CGSceneData, boundingbox) == 3104, "offsetof NRadEngine::CGSceneData::boundingbox");
static_assert(offsetof(::NRadEngine::CGSceneData, sets) == 3128, "offsetof NRadEngine::CGSceneData::sets");
static_assert(offsetof(::NRadEngine::CGSceneData, aovolumes) == 3368, "offsetof NRadEngine::CGSceneData::aovolumes");
static_assert(offsetof(::NRadEngine::CGSceneData, cachedjoints) == 3424, "offsetof NRadEngine::CGSceneData::cachedjoints");
static_assert(offsetof(::NRadEngine::CGSceneData, jointoffsets) == 3480, "offsetof NRadEngine::CGSceneData::jointoffsets");
static_assert(offsetof(::NRadEngine::CGSceneData, bvhuserdata16) == 3536, "offsetof NRadEngine::CGSceneData::bvhuserdata16");
static_assert(offsetof(::NRadEngine::CGSceneData, bvhuserdata8) == 3592, "offsetof NRadEngine::CGSceneData::bvhuserdata8");
static_assert(offsetof(::NRadEngine::CGSceneData, damagedecals) == 3648, "offsetof NRadEngine::CGSceneData::damagedecals");
static_assert(offsetof(::NRadEngine::CGSceneData, blooddecals) == 3704, "offsetof NRadEngine::CGSceneData::blooddecals");
static_assert(offsetof(::NRadEngine::CGSceneData, scorchdecals) == 3760, "offsetof NRadEngine::CGSceneData::scorchdecals");
static_assert(offsetof(::NRadEngine::CGSceneData, decaltextureids) == 3816, "offsetof NRadEngine::CGSceneData::decaltextureids");
static_assert(offsetof(::NRadEngine::CGSceneData, boxtree) == 3872, "offsetof NRadEngine::CGSceneData::boxtree");
static_assert(offsetof(::NRadEngine::CGSceneData, instanceboxtree) == 3936, "offsetof NRadEngine::CGSceneData::instanceboxtree");
static_assert(offsetof(::NRadEngine::CGSceneData, debugdata) == 4000, "offsetof NRadEngine::CGSceneData::debugdata");
namespace NRadEngine {
class CGSceneResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGSceneData data;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> animlookup;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType;
        static unsigned int computed = 0;
        static CSymbol64 assettypes[kNumAssetSubTypes];
        if (!computed) {
            for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
                if (subtypes & (1 << i))
                    assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
            }
            computed = 1;
        }
        RAD_ASSERT(subtype < kNumAssetSubTypes);
        return assettypes[subtype];
    }
    static void RegisterResourceType()
    {
        for (unsigned int i = 0; i < 2; i++) {
            CSymbol64 type = AssetType_((EAssetSubType)i);
            if (type != kEmptySymbol)
                RegisterAssetType(Identity_(), type, 0x30b85abae, (EAssetSubType)i);
        }
    }
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x30b85abaeull; }
    CGSceneResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGSceneResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGSceneData & Data() const;
    ::NRadEngine::CGSceneData & Data();
    const ::NRadEngine::SGSceneDebugData & DebugData() const;
};
}
static_assert(sizeof(::NRadEngine::CGSceneResource) == 4544, "sizeof NRadEngine::CGSceneResource");
static_assert(offsetof(::NRadEngine::CGSceneResource, data) == 88, "offsetof NRadEngine::CGSceneResource::data");
static_assert(offsetof(::NRadEngine::CGSceneResource, animlookup) == 4480, "offsetof NRadEngine::CGSceneResource::animlookup");

inline ::NRadEngine::CTable<::NRadEngine::SGLightParams> & NRadEngine::CGSceneData::Lights() { return lights; }
inline ::NRadEngine::CTable<::NRadEngine::SGVolumetricLightParams> & NRadEngine::CGSceneData::VolumeLights() { return vlights; }

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
namespace NRadEngine {
inline int SAmbientInfo::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &sound));
    RAD_RETURN_ON_ERROR(stream.Read(1, &quadambientvolume));
    RAD_RETURN_ON_ERROR(overrideswitches.AttachToStream(stream));
    return 0;
}
inline int SGSoundVolumeData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(stream.Read(1, &name));
    RAD_RETURN_ON_ERROR(reverb.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Read(1, &priority));
    RAD_RETURN_ON_ERROR(stream.Read(1, &portalprogression));
    RAD_RETURN_ON_ERROR(ambient.AttachElementsToStream(stream));
    RAD_RETURN_ON_ERROR(switches.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(volumes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(connectiondata.AttachToStream(stream));
    return 0;
}
}

#include "engine/libs/numerics/csphere.h"
inline ::NRadEngine::CGIrradianceVolumesData &NRadEngine::CGSceneData::IrradianceVolumesData() { return ivdata; }
namespace NRadEngine { inline const CSphere CGSceneData::BoundingSphere() const { return CSphere::Bounding(boundingbox); } }

namespace NRadEngine {
}

namespace NRadEngine {
inline CGSceneData::CGSceneData() : bonecount(0), boundingboxidx(0xffffffff) {}
}

namespace NRadEngine {
inline unsigned int CGSceneResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGSceneResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline int SGSoundPortalGroupData::AttachToStream(CStream &stream) {
    RAD_RETURN_ON_ERROR(portals.AttachToStream(stream));
    return 0;
}
}

#include "gs/cgvolumetriclight.h"
#include "gs/cgvolumetrics.h"
#include "gs/data/decaltypes.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline const SBVHTreeData &CGSceneData::BVHTreeData() const { return bvhtreedata; }
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CTable<::NRadEngine::SGAOVolumeData> & NRadEngine::CGSceneData::AOVolumes() const { return aovolumes; }
inline const ::NRadEngine::CTable<::NRadEngine::SGActorData> & NRadEngine::CGSceneData::Actors() const { return actors; }
inline const ::NRadEngine::CBox & NRadEngine::CGSceneData::BoundingBox() const { return boundingbox; }
inline unsigned int NRadEngine::CGSceneData::BoundingBoxIndex() const { return boundingboxidx; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGSceneData::CachedJoints() const { return cachedjoints; }
inline const ::NRadEngine::SGSceneDebugData & NRadEngine::CGSceneData::DebugData() const { return debugdata; }
inline const ::NRadEngine::CTable<::NRadEngine::C3Vector> & NRadEngine::CGSceneData::DirLightDirections() const { return dirlightdirections; }
inline ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & NRadEngine::CGSceneData::GPUParticleSystems() { return gpupsystems; }
inline const ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & NRadEngine::CGSceneData::GPUParticleSystems() const { return gpupsystems; }
inline unsigned int NRadEngine::CGSceneData::HasPhysics() const { return flags.True(2); }
inline unsigned int NRadEngine::CGSceneData::HasSkeleton() const { return flags.True(1); }
inline const ::NRadEngine::CTable<::NRadEngine::CTransfQ> & NRadEngine::CGSceneData::JointOffsets() const { return jointoffsets; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGSceneData::MaterialFX() const { return materialfx; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGSceneData::Materials() const { return materials; }
inline ::NRadEngine::CMemBlock & NRadEngine::CGSceneData::POIDataMem() { return poidata; }
inline unsigned int NRadEngine::CGSceneData::POIDataValid() const { return 0; }
inline ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & NRadEngine::CGSceneData::ParticleSystems() { return psystems; }
inline const ::NRadEngine::CTable<::NRadEngine::SGInstanceData> & NRadEngine::CGSceneData::ParticleSystems() const { return psystems; }
inline unsigned int NRadEngine::CGSceneData::RagdollAveraged() const { return flags.True(32); }
inline unsigned int NRadEngine::CGSceneData::RagdollResolveDrivers() const { return flags.True(64); }
inline unsigned int NRadEngine::CGSceneData::RagdollSoft() const { return flags.True(16); }
inline ::NRadEngine::CGSceneSetsData & NRadEngine::CGSceneData::Sets() { return sets; }
inline const ::NRadEngine::CGSceneSetsData & NRadEngine::CGSceneData::Sets() const { return sets; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGSceneData::ShaderSets() const { return shadersets; }
inline ::NRadEngine::CMemBlock & NRadEngine::CGSceneData::ShapeListMem() { return shapelist; }
inline unsigned int NRadEngine::CGSceneData::SimplePhysics() const { return flags.True(128); }
inline const ::NRadEngine::CTableXT<::NRadEngine::SGSoundPortalGroupData> & NRadEngine::CGSceneData::SoundPortalGroupList() const { return soundportalgrouplist; }
inline const ::NRadEngine::CTable<::NRadEngine::SGSoundPortalData> & NRadEngine::CGSceneData::SoundPortalList() const { return soundportallist; }
inline const ::NRadEngine::CTableXT<::NRadEngine::SGSoundVolumeData> & NRadEngine::CGSceneData::SoundVolumeList() const { return soundvolumelist; }
inline unsigned int NRadEngine::CGSceneData::StartRagdoll() const { return flags.True(8); }
inline unsigned int NRadEngine::CGSceneData::UsePhysicsBounds() const { return flags.True(4); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGSceneResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGSceneResource::Identity_() { return RAD_SYM("CGSceneResource"); }
inline unsigned int NRadEngine::CGSceneResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGSceneResource::Category_() && a1 == ::NRadEngine::CGSceneResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGSceneResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGSceneResource::Version_() { return 13078211502; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
