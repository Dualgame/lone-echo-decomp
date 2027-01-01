#include "engine/libs/physics/data/spxdata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/io/serializenumerics.h"

namespace NRadEngine {
int SPxBodyDebugData::Serialize(CSerializer &s) {
    for (unsigned int i = 0; i < sizeof(vcols) / sizeof(vcols[0]); ++i)
        RAD_RETURN_ON_ERROR(SerializeItem(s, vcols[i], RAD_SYM("vcols[i]")));
    return 0;
}
int SPxCtShapeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, cluster, RAD_SYM("cluster")));
    return 0;
}
int SPxRangeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, index, RAD_SYM("index")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    return 0;
}
int SPxCtRangeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, geo, RAD_SYM("geo")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, index, RAD_SYM("index")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iters, RAD_SYM("iters")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, k, RAD_SYM("k")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxCtPressureRangeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SPxCtRangeData::Serialize(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pressure, RAD_SYM("pressure")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxFeatureRangeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, index, RAD_SYM("index")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bcount, RAD_SYM("bcount")));
    return 0;
}
int SPxParticleData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p, RAD_SYM("p")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edges, RAD_SYM("edges")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangles, RAD_SYM("triangles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tetras, RAD_SYM("tetras")));
    return 0;
}
int SPxEdgeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    return 0;
}
int SPxTriangleData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p4, RAD_SYM("p4")));
    return 0;
}
int SPxTetraData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p4, RAD_SYM("p4")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p5, RAD_SYM("p5")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p6, RAD_SYM("p6")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p7, RAD_SYM("p7")));
    return 0;
}
int SPxSamplePoint::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, feature, RAD_SYM("feature")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, type, RAD_SYM("type")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, u, RAD_SYM("u")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, v, RAD_SYM("v")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w, RAD_SYM("w")));
    return 0;
}
int SPxSkinData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, j0, RAD_SYM("j0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j1, RAD_SYM("j1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j2, RAD_SYM("j2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j3, RAD_SYM("j3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w0, RAD_SYM("w0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w1, RAD_SYM("w1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w2, RAD_SYM("w2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w3, RAD_SYM("w3")));
    return 0;
}
int SPxShapeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, anchor, RAD_SYM("anchor")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pos, RAD_SYM("pos")));
    return 0;
}
int SPxSphereData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SPxShapeData::Serialize(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, radius, RAD_SYM("radius")));
    return 0;
}
int SPxBoxData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SPxShapeData::Serialize(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, orient, RAD_SYM("orient")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, halfdims, RAD_SYM("halfdims")));
    return 0;
}
int SPxCapsuleData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SPxShapeData::Serialize(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, radius, RAD_SYM("radius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, halfsweep, RAD_SYM("halfsweep")));
    return 0;
}
int SPxGeoData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particles, RAD_SYM("particles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edges, RAD_SYM("edges")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangles, RAD_SYM("triangles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tetras, RAD_SYM("tetras")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, imap, RAD_SYM("imap")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, invmap, RAD_SYM("invmap")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsets, RAD_SYM("offsets")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triframes, RAD_SYM("triframes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skin, RAD_SYM("skin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, distimass, RAD_SYM("distimass")));
    for (unsigned int i = 0; i < sizeof(constraints) / sizeof(constraints[0]); ++i)
        RAD_RETURN_ON_ERROR(SerializeItem(s, constraints[i], RAD_SYM("constraints[i]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, topology, RAD_SYM("topology")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bounds, RAD_SYM("bounds")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, volume, RAD_SYM("volume")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tedge, RAD_SYM("tedge")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolmin, RAD_SYM("tvolmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolmax, RAD_SYM("tvolmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolavg, RAD_SYM("tvolavg")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, comp, RAD_SYM("comp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, coms, RAD_SYM("coms")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, comv, RAD_SYM("comv")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxGeoBuildData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, topology, RAD_SYM("topology")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolmax, RAD_SYM("tvolmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tquality, RAD_SYM("tquality")));
    return 0;
}
int SPxBodyInitializationData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, build, RAD_SYM("build")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, intcons, RAD_SYM("intcons")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, mass, RAD_SYM("mass")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, imass, RAD_SYM("imass")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, priority, RAD_SYM("priority")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, linvel, RAD_SYM("linvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angvel, RAD_SYM("angvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, massmode, RAD_SYM("massmode")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, partit, RAD_SYM("partit")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, it, RAD_SYM("it")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, partiit, RAD_SYM("partiit")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iit, RAD_SYM("iit")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bounds, RAD_SYM("bounds")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxBodyBehaviorData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ddamp, RAD_SYM("ddamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rdamp, RAD_SYM("rdamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, vdamp, RAD_SYM("vdamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sfric, RAD_SYM("sfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dfric, RAD_SYM("dfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rigidthresh, RAD_SYM("rigidthresh")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, softness, RAD_SYM("softness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, defstiff, RAD_SYM("defstiff")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, defmax, RAD_SYM("defmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, motiont, RAD_SYM("motiont")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sleept, RAD_SYM("sleept")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, motiond, RAD_SYM("motiond")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sleepd, RAD_SYM("sleepd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, timescale, RAD_SYM("timescale")));
    return 0;
}
int SPxBodyInteractionData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, itfmode, RAD_SYM("itfmode")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodytype, RAD_SYM("bodytype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, collmask, RAD_SYM("collmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fricmask, RAD_SYM("fricmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, regnmask, RAD_SYM("regnmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodyset, RAD_SYM("bodyset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bsettype, RAD_SYM("bsettype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bsetmask, RAD_SYM("bsetmask")));
    return 0;
}
int SPxBodyData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, geo, RAD_SYM("geo")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skidx, RAD_SYM("skidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, init, RAD_SYM("init")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, behavior, RAD_SYM("behavior")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, interaction, RAD_SYM("interaction")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, debug, RAD_SYM("debug")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxCtDistanceData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dist, RAD_SYM("dist")));
    return 0;
}
int SPxCtPolarizationData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ori, RAD_SYM("ori")));
    return 0;
}
int SPxCtPressureData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, volume, RAD_SYM("volume")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, origin, RAD_SYM("origin")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(s, localtris, RAD_SYM("localtris")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particles, RAD_SYM("particles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangles, RAD_SYM("triangles")));
    return 0;
}
int SPxRegionData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventtype, RAD_SYM("eventtype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventindex, RAD_SYM("eventindex")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, mask, RAD_SYM("mask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spheres, RAD_SYM("spheres")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, boxes, RAD_SYM("boxes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, capsules, RAD_SYM("capsules")));
    return 0;
}
int SPxClusterData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, geoidx, RAD_SYM("geoidx")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad_, "pad_", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(s, indices, RAD_SYM("indices")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, weights, RAD_SYM("weights")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsets, RAD_SYM("offsets")));
    return 0;
}
int SPxAnchorData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, clustidx, RAD_SYM("clustidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, off, RAD_SYM("off")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rot, RAD_SYM("rot")));
    return 0;
}
int SPxUniversalConstraint::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, limitmode, RAD_SYM("limitmode")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, limitlin, RAD_SYM("limitlin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, limitang, RAD_SYM("limitang")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, limitpercent, RAD_SYM("limitpercent")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angles, RAD_SYM("angles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, orient, RAD_SYM("orient")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sfric, RAD_SYM("sfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dfric, RAD_SYM("dfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterations, RAD_SYM("iterations")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, k, RAD_SYM("k")));
    return 0;
}
int SPxUniversalConstraintData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, anchoridx, RAD_SYM("anchoridx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, childidx, RAD_SYM("childidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parms, RAD_SYM("parms")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPxJointData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parentidx, RAD_SYM("parentidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, anchoridx, RAD_SYM("anchoridx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parentexpidx, RAD_SYM("parentexpidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, constraintidx, RAD_SYM("constraintidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, proxyidx, RAD_SYM("proxyidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, local, RAD_SYM("local")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, simulation, RAD_SYM("simulation")));
    return 0;
}
int SPxSceneData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, bonecount, RAD_SYM("bonecount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, size, RAD_SYM("size")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fscell, RAD_SYM("FeatureCellSize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fssnap, RAD_SYM("SnapshotCount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bscell, RAD_SYM("BodyCellSize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bres, RAD_SYM("BoundsVoxelResolution")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eres, RAD_SYM("EventVoxelResolution")));
    return 0;
}
int SPxData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, scene, RAD_SYM("scene")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particles, RAD_SYM("particles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edges, RAD_SYM("edges")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangles, RAD_SYM("triangles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tetras, RAD_SYM("tetras")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skin, RAD_SYM("skin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spheres, RAD_SYM("spheres")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, boxes, RAD_SYM("boxes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, capsules, RAD_SYM("capsules")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, distcts, RAD_SYM("distcts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, polarcts, RAD_SYM("polarcts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shapects, RAD_SYM("shapects")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pressurects, RAD_SYM("pressurects")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, imass, RAD_SYM("imass")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, indices, RAD_SYM("indices")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, weights, RAD_SYM("weights")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsets, RAD_SYM("offsets")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triframes, RAD_SYM("triframes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, geo, RAD_SYM("geo")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodies, RAD_SYM("bodies")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, regions, RAD_SYM("regions")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, clusters, RAD_SYM("clusters")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, anchors, RAD_SYM("anchors")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, unicons, RAD_SYM("unicons")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, jointcons, RAD_SYM("jointcons")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, joints, RAD_SYM("joints")));
    return 0;
}
}

namespace NRadEngine {
void SPxCtPressureData::Reset() {
    volume = 0.0f;
    origin = 0xffff;
    pad = 0;
    localtris = 0xffffffff;
    particles.Reset();
    triangles.Reset();
}
}

namespace NRadEngine {
void SPxClusterData::Reset() {
    name = kEmptySymbol;
    geoidx = 0xffffffff;
    pad_ = 0;
    indices.Reset();
    weights.Reset();
    offsets.Reset();
}
}

namespace NRadEngine {
SPxSceneData::SPxSceneData() : size(0.0f) { Reset(); }
void SPxSceneData::Reset() {
    bonecount = 0;
    size = C3Vector(300.0f, 300.0f, 300.0f);
    fscell = 50.0f;
    fssnap = 30;
    bscell = 80.0f;
    bres = 16;
    eres = 1;
}
}
