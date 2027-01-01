#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPxParticleData; }
namespace NRadEngine { struct SPxData; }
namespace NRadEngine { struct SPxEdgeData; }
namespace NRadEngine { struct SPxTriangleData; }
namespace NRadEngine { struct SPxTetraData; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { struct SPxGeoData; }
namespace NRadEngine { struct SPxSkinData; }
namespace NRadEngine { struct SPxSphereData; }
namespace NRadEngine { struct SPxBoxData; }
namespace NRadEngine { struct SPxCapsuleData; }
namespace NRadEngine { struct SPxCtDistanceData; }
namespace NRadEngine { struct SPxCtPolarizationData; }
namespace NRadEngine { struct SPxCtShapeData; }
namespace NRadEngine { struct SPxCtPressureData; }
namespace NRadEngine { struct SPxCtRangeData; }
namespace NRadEngine { struct SPxCtShapeRangeData; }
namespace NRadEngine { struct SPxCtPressureRangeData; }
namespace NRadEngine { struct SPxBodyData; }
namespace NRadEngine { struct SPxRegionData; }
namespace NRadEngine { struct SPxClusterData; }
namespace NRadEngine { struct SPxAnchorData; }
namespace NRadEngine { struct SPxUniversalConstraintData; }
namespace NRadEngine { struct SPxJointData; }
namespace NRadEngine {
struct SPxBodyFlags {
public:
};
}
static_assert(sizeof(::NRadEngine::SPxBodyFlags) == 1, "sizeof NRadEngine::SPxBodyFlags");
namespace NRadEngine {
struct SPxInteraction {
public:
};
}
static_assert(sizeof(::NRadEngine::SPxInteraction) == 1, "sizeof NRadEngine::SPxInteraction");
namespace NRadEngine {
struct SPxConstraintTypes {
public:
};
}
static_assert(sizeof(::NRadEngine::SPxConstraintTypes) == 1, "sizeof NRadEngine::SPxConstraintTypes");
namespace NRadEngine {
struct SPxRangeData {
public:
    unsigned int index;
    unsigned int count;
    SPxRangeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxRangeData) == 8, "sizeof NRadEngine::SPxRangeData");
static_assert(offsetof(::NRadEngine::SPxRangeData, index) == 0, "offsetof NRadEngine::SPxRangeData::index");
static_assert(offsetof(::NRadEngine::SPxRangeData, count) == 4, "offsetof NRadEngine::SPxRangeData::count");
namespace NRadEngine {
struct SPxCtRangeData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int geo;
    unsigned int index;
    unsigned int count;
    unsigned int iters;
    float k;
    unsigned int pad;
    SPxCtRangeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtRangeData) == 32, "sizeof NRadEngine::SPxCtRangeData");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, name) == 0, "offsetof NRadEngine::SPxCtRangeData::name");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, geo) == 8, "offsetof NRadEngine::SPxCtRangeData::geo");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, index) == 12, "offsetof NRadEngine::SPxCtRangeData::index");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, count) == 16, "offsetof NRadEngine::SPxCtRangeData::count");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, iters) == 20, "offsetof NRadEngine::SPxCtRangeData::iters");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, k) == 24, "offsetof NRadEngine::SPxCtRangeData::k");
static_assert(offsetof(::NRadEngine::SPxCtRangeData, pad) == 28, "offsetof NRadEngine::SPxCtRangeData::pad");
namespace NRadEngine {
struct SPxCtShapeRangeData : public ::NRadEngine::SPxCtRangeData {
public:
    SPxCtShapeRangeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtShapeRangeData) == 32, "sizeof NRadEngine::SPxCtShapeRangeData");
namespace NRadEngine {
struct SPxCtPressureRangeData : public ::NRadEngine::SPxCtRangeData {
public:
    float pressure;
    unsigned int pad;
    SPxCtPressureRangeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtPressureRangeData) == 40, "sizeof NRadEngine::SPxCtPressureRangeData");
static_assert(offsetof(::NRadEngine::SPxCtPressureRangeData, pressure) == 32, "offsetof NRadEngine::SPxCtPressureRangeData::pressure");
static_assert(offsetof(::NRadEngine::SPxCtPressureRangeData, pad) == 36, "offsetof NRadEngine::SPxCtPressureRangeData::pad");
namespace NRadEngine {
struct SPxFeatureRangeData {
public:
    unsigned int index;
    unsigned short count;
    unsigned short bcount;
    SPxFeatureRangeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxFeatureRangeData) == 8, "sizeof NRadEngine::SPxFeatureRangeData");
static_assert(offsetof(::NRadEngine::SPxFeatureRangeData, index) == 0, "offsetof NRadEngine::SPxFeatureRangeData::index");
static_assert(offsetof(::NRadEngine::SPxFeatureRangeData, count) == 4, "offsetof NRadEngine::SPxFeatureRangeData::count");
static_assert(offsetof(::NRadEngine::SPxFeatureRangeData, bcount) == 6, "offsetof NRadEngine::SPxFeatureRangeData::bcount");
namespace NRadEngine {
struct SPxParticleData {
public:
    ::NRadEngine::C3Vector p;
    ::NRadEngine::SPxFeatureRangeData edges;
    ::NRadEngine::SPxFeatureRangeData triangles;
    ::NRadEngine::SPxFeatureRangeData tetras;
    SPxParticleData();
    SPxParticleData(const ::NRadEngine::C3Vector &);
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxParticleData) == 36, "sizeof NRadEngine::SPxParticleData");
static_assert(offsetof(::NRadEngine::SPxParticleData, p) == 0, "offsetof NRadEngine::SPxParticleData::p");
static_assert(offsetof(::NRadEngine::SPxParticleData, edges) == 12, "offsetof NRadEngine::SPxParticleData::edges");
static_assert(offsetof(::NRadEngine::SPxParticleData, triangles) == 20, "offsetof NRadEngine::SPxParticleData::triangles");
static_assert(offsetof(::NRadEngine::SPxParticleData, tetras) == 28, "offsetof NRadEngine::SPxParticleData::tetras");
namespace NRadEngine {
struct SPxEdgeData {
public:
    unsigned short p0;
    unsigned short p1;
    unsigned short p2;
    unsigned short p3;
    unsigned short t0;
    unsigned short t1;
    SPxEdgeData();
    SPxEdgeData(unsigned short, unsigned short);
    void Reset();
    unsigned int Contains(unsigned short);
    unsigned short Difference(unsigned short);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxEdgeData) == 12, "sizeof NRadEngine::SPxEdgeData");
static_assert(offsetof(::NRadEngine::SPxEdgeData, p0) == 0, "offsetof NRadEngine::SPxEdgeData::p0");
static_assert(offsetof(::NRadEngine::SPxEdgeData, p1) == 2, "offsetof NRadEngine::SPxEdgeData::p1");
static_assert(offsetof(::NRadEngine::SPxEdgeData, p2) == 4, "offsetof NRadEngine::SPxEdgeData::p2");
static_assert(offsetof(::NRadEngine::SPxEdgeData, p3) == 6, "offsetof NRadEngine::SPxEdgeData::p3");
static_assert(offsetof(::NRadEngine::SPxEdgeData, t0) == 8, "offsetof NRadEngine::SPxEdgeData::t0");
static_assert(offsetof(::NRadEngine::SPxEdgeData, t1) == 10, "offsetof NRadEngine::SPxEdgeData::t1");
namespace NRadEngine {
struct SPxTriangleData {
public:
    unsigned short p0;
    unsigned short p1;
    unsigned short p2;
    unsigned short p3;
    unsigned short p4;
    unsigned short e0;
    unsigned short e1;
    unsigned short e2;
    SPxTriangleData();
    SPxTriangleData(unsigned short, unsigned short, unsigned short);
    void Reset();
    unsigned int Contains(unsigned short);
    unsigned int Contains(unsigned short, unsigned short);
    unsigned short Difference(unsigned short, unsigned short);
    void SetEdge(unsigned short, unsigned short, unsigned short);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxTriangleData) == 16, "sizeof NRadEngine::SPxTriangleData");
static_assert(offsetof(::NRadEngine::SPxTriangleData, p0) == 0, "offsetof NRadEngine::SPxTriangleData::p0");
static_assert(offsetof(::NRadEngine::SPxTriangleData, p1) == 2, "offsetof NRadEngine::SPxTriangleData::p1");
static_assert(offsetof(::NRadEngine::SPxTriangleData, p2) == 4, "offsetof NRadEngine::SPxTriangleData::p2");
static_assert(offsetof(::NRadEngine::SPxTriangleData, p3) == 6, "offsetof NRadEngine::SPxTriangleData::p3");
static_assert(offsetof(::NRadEngine::SPxTriangleData, p4) == 8, "offsetof NRadEngine::SPxTriangleData::p4");
static_assert(offsetof(::NRadEngine::SPxTriangleData, e0) == 10, "offsetof NRadEngine::SPxTriangleData::e0");
static_assert(offsetof(::NRadEngine::SPxTriangleData, e1) == 12, "offsetof NRadEngine::SPxTriangleData::e1");
static_assert(offsetof(::NRadEngine::SPxTriangleData, e2) == 14, "offsetof NRadEngine::SPxTriangleData::e2");
namespace NRadEngine {
struct SPxTetraData {
public:
    unsigned short p0;
    unsigned short p1;
    unsigned short p2;
    unsigned short p3;
    unsigned short p4;
    unsigned short p5;
    unsigned short p6;
    unsigned short p7;
    SPxTetraData();
    SPxTetraData(unsigned short, unsigned short, unsigned short, unsigned short);
    void Reset();
    unsigned int Contains(unsigned short);
    unsigned int Contains(unsigned short, unsigned short);
    unsigned int Contains(unsigned short, unsigned short, unsigned short);
    unsigned short Difference(unsigned short, unsigned short, unsigned short);
    void AddOpposed(unsigned short);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxTetraData) == 16, "sizeof NRadEngine::SPxTetraData");
static_assert(offsetof(::NRadEngine::SPxTetraData, p0) == 0, "offsetof NRadEngine::SPxTetraData::p0");
static_assert(offsetof(::NRadEngine::SPxTetraData, p1) == 2, "offsetof NRadEngine::SPxTetraData::p1");
static_assert(offsetof(::NRadEngine::SPxTetraData, p2) == 4, "offsetof NRadEngine::SPxTetraData::p2");
static_assert(offsetof(::NRadEngine::SPxTetraData, p3) == 6, "offsetof NRadEngine::SPxTetraData::p3");
static_assert(offsetof(::NRadEngine::SPxTetraData, p4) == 8, "offsetof NRadEngine::SPxTetraData::p4");
static_assert(offsetof(::NRadEngine::SPxTetraData, p5) == 10, "offsetof NRadEngine::SPxTetraData::p5");
static_assert(offsetof(::NRadEngine::SPxTetraData, p6) == 12, "offsetof NRadEngine::SPxTetraData::p6");
static_assert(offsetof(::NRadEngine::SPxTetraData, p7) == 14, "offsetof NRadEngine::SPxTetraData::p7");
namespace NRadEngine {
struct SPxSamplePoint {
public:
    enum EFeatureType : int { eParticle = 0, eEdge = 1, eTriangle = 2 };
    unsigned int feature;
    unsigned int type;
    float u;
    float v;
    float w;
    SPxSamplePoint(unsigned int);
    SPxSamplePoint(unsigned int, ::NRadEngine::SPxSamplePoint::EFeatureType, float, float, float);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxSamplePoint) == 20, "sizeof NRadEngine::SPxSamplePoint");
static_assert(offsetof(::NRadEngine::SPxSamplePoint, feature) == 0, "offsetof NRadEngine::SPxSamplePoint::feature");
static_assert(offsetof(::NRadEngine::SPxSamplePoint, type) == 4, "offsetof NRadEngine::SPxSamplePoint::type");
static_assert(offsetof(::NRadEngine::SPxSamplePoint, u) == 8, "offsetof NRadEngine::SPxSamplePoint::u");
static_assert(offsetof(::NRadEngine::SPxSamplePoint, v) == 12, "offsetof NRadEngine::SPxSamplePoint::v");
static_assert(offsetof(::NRadEngine::SPxSamplePoint, w) == 16, "offsetof NRadEngine::SPxSamplePoint::w");
namespace NRadEngine {
struct SPxSkinData {
public:
    unsigned char j0;
    unsigned char j1;
    unsigned char j2;
    unsigned char j3;
    unsigned char w0;
    unsigned char w1;
    unsigned char w2;
    unsigned char w3;
    SPxSkinData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxSkinData) == 8, "sizeof NRadEngine::SPxSkinData");
static_assert(offsetof(::NRadEngine::SPxSkinData, j0) == 0, "offsetof NRadEngine::SPxSkinData::j0");
static_assert(offsetof(::NRadEngine::SPxSkinData, j1) == 1, "offsetof NRadEngine::SPxSkinData::j1");
static_assert(offsetof(::NRadEngine::SPxSkinData, j2) == 2, "offsetof NRadEngine::SPxSkinData::j2");
static_assert(offsetof(::NRadEngine::SPxSkinData, j3) == 3, "offsetof NRadEngine::SPxSkinData::j3");
static_assert(offsetof(::NRadEngine::SPxSkinData, w0) == 4, "offsetof NRadEngine::SPxSkinData::w0");
static_assert(offsetof(::NRadEngine::SPxSkinData, w1) == 5, "offsetof NRadEngine::SPxSkinData::w1");
static_assert(offsetof(::NRadEngine::SPxSkinData, w2) == 6, "offsetof NRadEngine::SPxSkinData::w2");
static_assert(offsetof(::NRadEngine::SPxSkinData, w3) == 7, "offsetof NRadEngine::SPxSkinData::w3");
namespace NRadEngine {
struct SPxShapeData {
public:
    unsigned int anchor;
    ::NRadEngine::C3Vector pos;
    SPxShapeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxShapeData) == 16, "sizeof NRadEngine::SPxShapeData");
static_assert(offsetof(::NRadEngine::SPxShapeData, anchor) == 0, "offsetof NRadEngine::SPxShapeData::anchor");
static_assert(offsetof(::NRadEngine::SPxShapeData, pos) == 4, "offsetof NRadEngine::SPxShapeData::pos");
namespace NRadEngine {
struct SPxSphereData : public ::NRadEngine::SPxShapeData {
public:
    float radius;
    SPxSphereData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxSphereData) == 20, "sizeof NRadEngine::SPxSphereData");
static_assert(offsetof(::NRadEngine::SPxSphereData, radius) == 16, "offsetof NRadEngine::SPxSphereData::radius");
namespace NRadEngine {
struct SPxBoxData : public ::NRadEngine::SPxShapeData {
public:
    ::NRadEngine::CQuaternion orient;
    ::NRadEngine::C3Vector halfdims;
    SPxBoxData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBoxData) == 44, "sizeof NRadEngine::SPxBoxData");
static_assert(offsetof(::NRadEngine::SPxBoxData, orient) == 16, "offsetof NRadEngine::SPxBoxData::orient");
static_assert(offsetof(::NRadEngine::SPxBoxData, halfdims) == 32, "offsetof NRadEngine::SPxBoxData::halfdims");
namespace NRadEngine {
struct SPxCapsuleData : public ::NRadEngine::SPxShapeData {
public:
    float radius;
    ::NRadEngine::C3Vector halfsweep;
    SPxCapsuleData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCapsuleData) == 32, "sizeof NRadEngine::SPxCapsuleData");
static_assert(offsetof(::NRadEngine::SPxCapsuleData, radius) == 16, "offsetof NRadEngine::SPxCapsuleData::radius");
static_assert(offsetof(::NRadEngine::SPxCapsuleData, halfsweep) == 20, "offsetof NRadEngine::SPxCapsuleData::halfsweep");
namespace NRadEngine {
struct SPxGeoData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::SPxFeatureRangeData particles;
    ::NRadEngine::SPxFeatureRangeData edges;
    ::NRadEngine::SPxFeatureRangeData triangles;
    ::NRadEngine::SPxFeatureRangeData tetras;
    ::NRadEngine::SPxRangeData imap;
    ::NRadEngine::SPxRangeData invmap;
    ::NRadEngine::SPxRangeData offsets;
    ::NRadEngine::SPxRangeData triframes;
    ::NRadEngine::SPxRangeData skin;
    ::NRadEngine::SPxRangeData distimass;
    unsigned int constraints[10];
    unsigned int topology;
    ::NRadEngine::CKDop<3> bounds;
    float volume;
    float tedge;
    float tvolmin;
    float tvolmax;
    float tvolavg;
    ::NRadEngine::C3Vector comp;
    ::NRadEngine::C3Vector coms;
    ::NRadEngine::C3Vector comv;
    unsigned int pad;
    SPxGeoData();
    void Reset();
    ::NRadEngine::SPxParticleData & Particle(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::SPxParticleData & Particle(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::SPxEdgeData & Edge(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::SPxEdgeData & Edge(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::SPxTriangleData & Triangle(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::SPxTriangleData & Triangle(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::SPxTetraData & Tetra(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::SPxTetraData & Tetra(const ::NRadEngine::SPxData *, unsigned __int64) const;
    unsigned short & IMap(::NRadEngine::SPxData *, unsigned __int64);
    const unsigned short & IMap(const ::NRadEngine::SPxData *, unsigned __int64) const;
    unsigned short & InvMap(::NRadEngine::SPxData *, unsigned __int64);
    const unsigned short & InvMap(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::C3Vector & Offset(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::C3Vector & Offset(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::C34Matrix & TriFrame(::NRadEngine::SPxData *, unsigned __int64);
    const ::NRadEngine::C34Matrix & TriFrame(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::CGeoMath::SVectors Particles(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::SVectors BoundaryParticles(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::SVectors Offsets(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::SVectors BoundaryOffsets(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> Triangles(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> BoundaryTriangles(const ::NRadEngine::SPxData *) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxGeoData) == 264, "sizeof NRadEngine::SPxGeoData");
static_assert(offsetof(::NRadEngine::SPxGeoData, name) == 0, "offsetof NRadEngine::SPxGeoData::name");
static_assert(offsetof(::NRadEngine::SPxGeoData, particles) == 8, "offsetof NRadEngine::SPxGeoData::particles");
static_assert(offsetof(::NRadEngine::SPxGeoData, edges) == 16, "offsetof NRadEngine::SPxGeoData::edges");
static_assert(offsetof(::NRadEngine::SPxGeoData, triangles) == 24, "offsetof NRadEngine::SPxGeoData::triangles");
static_assert(offsetof(::NRadEngine::SPxGeoData, tetras) == 32, "offsetof NRadEngine::SPxGeoData::tetras");
static_assert(offsetof(::NRadEngine::SPxGeoData, imap) == 40, "offsetof NRadEngine::SPxGeoData::imap");
static_assert(offsetof(::NRadEngine::SPxGeoData, invmap) == 48, "offsetof NRadEngine::SPxGeoData::invmap");
static_assert(offsetof(::NRadEngine::SPxGeoData, offsets) == 56, "offsetof NRadEngine::SPxGeoData::offsets");
static_assert(offsetof(::NRadEngine::SPxGeoData, triframes) == 64, "offsetof NRadEngine::SPxGeoData::triframes");
static_assert(offsetof(::NRadEngine::SPxGeoData, skin) == 72, "offsetof NRadEngine::SPxGeoData::skin");
static_assert(offsetof(::NRadEngine::SPxGeoData, distimass) == 80, "offsetof NRadEngine::SPxGeoData::distimass");
static_assert(offsetof(::NRadEngine::SPxGeoData, constraints) == 88, "offsetof NRadEngine::SPxGeoData::constraints");
static_assert(offsetof(::NRadEngine::SPxGeoData, topology) == 128, "offsetof NRadEngine::SPxGeoData::topology");
static_assert(offsetof(::NRadEngine::SPxGeoData, bounds) == 132, "offsetof NRadEngine::SPxGeoData::bounds");
static_assert(offsetof(::NRadEngine::SPxGeoData, volume) == 204, "offsetof NRadEngine::SPxGeoData::volume");
static_assert(offsetof(::NRadEngine::SPxGeoData, tedge) == 208, "offsetof NRadEngine::SPxGeoData::tedge");
static_assert(offsetof(::NRadEngine::SPxGeoData, tvolmin) == 212, "offsetof NRadEngine::SPxGeoData::tvolmin");
static_assert(offsetof(::NRadEngine::SPxGeoData, tvolmax) == 216, "offsetof NRadEngine::SPxGeoData::tvolmax");
static_assert(offsetof(::NRadEngine::SPxGeoData, tvolavg) == 220, "offsetof NRadEngine::SPxGeoData::tvolavg");
static_assert(offsetof(::NRadEngine::SPxGeoData, comp) == 224, "offsetof NRadEngine::SPxGeoData::comp");
static_assert(offsetof(::NRadEngine::SPxGeoData, coms) == 236, "offsetof NRadEngine::SPxGeoData::coms");
static_assert(offsetof(::NRadEngine::SPxGeoData, comv) == 248, "offsetof NRadEngine::SPxGeoData::comv");
static_assert(offsetof(::NRadEngine::SPxGeoData, pad) == 260, "offsetof NRadEngine::SPxGeoData::pad");
namespace NRadEngine {
struct SPxGeoBuildData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int topology;
    float tvolmax;
    float tquality;
    SPxGeoBuildData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxGeoBuildData) == 24, "sizeof NRadEngine::SPxGeoBuildData");
static_assert(offsetof(::NRadEngine::SPxGeoBuildData, name) == 0, "offsetof NRadEngine::SPxGeoBuildData::name");
static_assert(offsetof(::NRadEngine::SPxGeoBuildData, flags) == 8, "offsetof NRadEngine::SPxGeoBuildData::flags");
static_assert(offsetof(::NRadEngine::SPxGeoBuildData, topology) == 12, "offsetof NRadEngine::SPxGeoBuildData::topology");
static_assert(offsetof(::NRadEngine::SPxGeoBuildData, tvolmax) == 16, "offsetof NRadEngine::SPxGeoBuildData::tvolmax");
static_assert(offsetof(::NRadEngine::SPxGeoBuildData, tquality) == 20, "offsetof NRadEngine::SPxGeoBuildData::tquality");
namespace NRadEngine {
struct SPxBodyInitializationData {
public:
    ::NRadEngine::SPxGeoBuildData build;
    ::NRadEngine::CFlagsT<unsigned int,1> intcons;
    float mass;
    float imass;
    float priority;
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::C3Vector linvel;
    ::NRadEngine::C3Vector angvel;
    unsigned int massmode;
    ::NRadEngine::C33Matrix partit;
    ::NRadEngine::C33Matrix partiit;
    ::NRadEngine::C33Matrix it;
    ::NRadEngine::C33Matrix iit;
    ::NRadEngine::CKDop<3> bounds;
    unsigned int pad;
    SPxBodyInitializationData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBodyInitializationData) == 320, "sizeof NRadEngine::SPxBodyInitializationData");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, build) == 0, "offsetof NRadEngine::SPxBodyInitializationData::build");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, intcons) == 24, "offsetof NRadEngine::SPxBodyInitializationData::intcons");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, mass) == 28, "offsetof NRadEngine::SPxBodyInitializationData::mass");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, imass) == 32, "offsetof NRadEngine::SPxBodyInitializationData::imass");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, priority) == 36, "offsetof NRadEngine::SPxBodyInitializationData::priority");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, transform) == 40, "offsetof NRadEngine::SPxBodyInitializationData::transform");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, linvel) == 72, "offsetof NRadEngine::SPxBodyInitializationData::linvel");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, angvel) == 84, "offsetof NRadEngine::SPxBodyInitializationData::angvel");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, massmode) == 96, "offsetof NRadEngine::SPxBodyInitializationData::massmode");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, partit) == 100, "offsetof NRadEngine::SPxBodyInitializationData::partit");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, partiit) == 136, "offsetof NRadEngine::SPxBodyInitializationData::partiit");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, it) == 172, "offsetof NRadEngine::SPxBodyInitializationData::it");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, iit) == 208, "offsetof NRadEngine::SPxBodyInitializationData::iit");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, bounds) == 244, "offsetof NRadEngine::SPxBodyInitializationData::bounds");
static_assert(offsetof(::NRadEngine::SPxBodyInitializationData, pad) == 316, "offsetof NRadEngine::SPxBodyInitializationData::pad");
namespace NRadEngine {
struct SPxBodyBehaviorData {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float ddamp;
    float rdamp;
    float vdamp;
    float sfric;
    float dfric;
    float rigidthresh;
    float softness;
    ::NRadEngine::C33Matrix defstiff;
    ::NRadEngine::C33Matrix defmax;
    float motiont;
    float sleept;
    float motiond;
    float sleepd;
    float timescale;
    SPxBodyBehaviorData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBodyBehaviorData) == 124, "sizeof NRadEngine::SPxBodyBehaviorData");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, flags) == 0, "offsetof NRadEngine::SPxBodyBehaviorData::flags");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, ddamp) == 4, "offsetof NRadEngine::SPxBodyBehaviorData::ddamp");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, rdamp) == 8, "offsetof NRadEngine::SPxBodyBehaviorData::rdamp");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, vdamp) == 12, "offsetof NRadEngine::SPxBodyBehaviorData::vdamp");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, sfric) == 16, "offsetof NRadEngine::SPxBodyBehaviorData::sfric");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, dfric) == 20, "offsetof NRadEngine::SPxBodyBehaviorData::dfric");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, rigidthresh) == 24, "offsetof NRadEngine::SPxBodyBehaviorData::rigidthresh");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, softness) == 28, "offsetof NRadEngine::SPxBodyBehaviorData::softness");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, defstiff) == 32, "offsetof NRadEngine::SPxBodyBehaviorData::defstiff");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, defmax) == 68, "offsetof NRadEngine::SPxBodyBehaviorData::defmax");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, motiont) == 104, "offsetof NRadEngine::SPxBodyBehaviorData::motiont");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, sleept) == 108, "offsetof NRadEngine::SPxBodyBehaviorData::sleept");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, motiond) == 112, "offsetof NRadEngine::SPxBodyBehaviorData::motiond");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, sleepd) == 116, "offsetof NRadEngine::SPxBodyBehaviorData::sleepd");
static_assert(offsetof(::NRadEngine::SPxBodyBehaviorData, timescale) == 120, "offsetof NRadEngine::SPxBodyBehaviorData::timescale");
namespace NRadEngine {
struct SPxBodyInteractionData {
public:
    unsigned int itfmode;
    ::NRadEngine::CFlagsT<unsigned int,1> bodytype;
    ::NRadEngine::CFlagsT<unsigned int,1> collmask;
    ::NRadEngine::CFlagsT<unsigned int,1> fricmask;
    ::NRadEngine::CFlagsT<unsigned int,1> regnmask;
    unsigned int bodyset;
    ::NRadEngine::CFlagsT<unsigned int,1> bsettype;
    ::NRadEngine::CFlagsT<unsigned int,1> bsetmask;
    SPxBodyInteractionData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBodyInteractionData) == 32, "sizeof NRadEngine::SPxBodyInteractionData");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, itfmode) == 0, "offsetof NRadEngine::SPxBodyInteractionData::itfmode");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, bodytype) == 4, "offsetof NRadEngine::SPxBodyInteractionData::bodytype");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, collmask) == 8, "offsetof NRadEngine::SPxBodyInteractionData::collmask");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, fricmask) == 12, "offsetof NRadEngine::SPxBodyInteractionData::fricmask");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, regnmask) == 16, "offsetof NRadEngine::SPxBodyInteractionData::regnmask");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, bodyset) == 20, "offsetof NRadEngine::SPxBodyInteractionData::bodyset");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, bsettype) == 24, "offsetof NRadEngine::SPxBodyInteractionData::bsettype");
static_assert(offsetof(::NRadEngine::SPxBodyInteractionData, bsetmask) == 28, "offsetof NRadEngine::SPxBodyInteractionData::bsetmask");
namespace NRadEngine {
struct SPxBodyDebugData {
public:
    ::NRadEngine::C4Vector vcols[14];
    SPxBodyDebugData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBodyDebugData) == 224, "sizeof NRadEngine::SPxBodyDebugData");
static_assert(offsetof(::NRadEngine::SPxBodyDebugData, vcols) == 0, "offsetof NRadEngine::SPxBodyDebugData::vcols");
namespace NRadEngine {
struct SPxBodyData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int geo;
    unsigned int skidx;
    ::NRadEngine::SPxBodyInitializationData init;
    ::NRadEngine::SPxBodyBehaviorData behavior;
    ::NRadEngine::SPxBodyInteractionData interaction;
    ::NRadEngine::SPxBodyDebugData debug;
    unsigned int pad;
    SPxBodyData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxBodyData) == 720, "sizeof NRadEngine::SPxBodyData");
static_assert(offsetof(::NRadEngine::SPxBodyData, name) == 0, "offsetof NRadEngine::SPxBodyData::name");
static_assert(offsetof(::NRadEngine::SPxBodyData, geo) == 8, "offsetof NRadEngine::SPxBodyData::geo");
static_assert(offsetof(::NRadEngine::SPxBodyData, skidx) == 12, "offsetof NRadEngine::SPxBodyData::skidx");
static_assert(offsetof(::NRadEngine::SPxBodyData, init) == 16, "offsetof NRadEngine::SPxBodyData::init");
static_assert(offsetof(::NRadEngine::SPxBodyData, behavior) == 336, "offsetof NRadEngine::SPxBodyData::behavior");
static_assert(offsetof(::NRadEngine::SPxBodyData, interaction) == 460, "offsetof NRadEngine::SPxBodyData::interaction");
static_assert(offsetof(::NRadEngine::SPxBodyData, debug) == 492, "offsetof NRadEngine::SPxBodyData::debug");
static_assert(offsetof(::NRadEngine::SPxBodyData, pad) == 716, "offsetof NRadEngine::SPxBodyData::pad");
namespace NRadEngine {
struct SPxCtDistanceData {
public:
    unsigned int p0;
    unsigned int p1;
    float dist;
    SPxCtDistanceData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtDistanceData) == 12, "sizeof NRadEngine::SPxCtDistanceData");
static_assert(offsetof(::NRadEngine::SPxCtDistanceData, p0) == 0, "offsetof NRadEngine::SPxCtDistanceData::p0");
static_assert(offsetof(::NRadEngine::SPxCtDistanceData, p1) == 4, "offsetof NRadEngine::SPxCtDistanceData::p1");
static_assert(offsetof(::NRadEngine::SPxCtDistanceData, dist) == 8, "offsetof NRadEngine::SPxCtDistanceData::dist");
namespace NRadEngine {
struct SPxCtPolarizationData {
public:
    unsigned int p0;
    unsigned int p1;
    ::NRadEngine::C3Vector ori;
    SPxCtPolarizationData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtPolarizationData) == 20, "sizeof NRadEngine::SPxCtPolarizationData");
static_assert(offsetof(::NRadEngine::SPxCtPolarizationData, p0) == 0, "offsetof NRadEngine::SPxCtPolarizationData::p0");
static_assert(offsetof(::NRadEngine::SPxCtPolarizationData, p1) == 4, "offsetof NRadEngine::SPxCtPolarizationData::p1");
static_assert(offsetof(::NRadEngine::SPxCtPolarizationData, ori) == 8, "offsetof NRadEngine::SPxCtPolarizationData::ori");
namespace NRadEngine {
struct SPxCtShapeData {
public:
    unsigned int cluster;
    SPxCtShapeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtShapeData) == 4, "sizeof NRadEngine::SPxCtShapeData");
static_assert(offsetof(::NRadEngine::SPxCtShapeData, cluster) == 0, "offsetof NRadEngine::SPxCtShapeData::cluster");
namespace NRadEngine {
struct SPxCtPressureData {
public:
    float volume;
    unsigned short origin;
    unsigned short pad;
    ::NRadEngine::SPxRangeData particles;
    ::NRadEngine::SPxFeatureRangeData triangles;
    unsigned int localtris;
    SPxCtPressureData();
    void Reset();
    unsigned int ParticleIndex(const ::NRadEngine::SPxData *, unsigned int) const;
    unsigned int OriginIndex(const ::NRadEngine::SPxData *) const;
    unsigned int ParticleCount(const ::NRadEngine::SPxGeoData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> Triangles(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> VolumeTriangles(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> LocalTris(const ::NRadEngine::SPxData *) const;
    ::NRadEngine::CGeoMath::STriangles<unsigned short> VolumeLocalTris(const ::NRadEngine::SPxData *) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxCtPressureData) == 28, "sizeof NRadEngine::SPxCtPressureData");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, volume) == 0, "offsetof NRadEngine::SPxCtPressureData::volume");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, origin) == 4, "offsetof NRadEngine::SPxCtPressureData::origin");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, pad) == 6, "offsetof NRadEngine::SPxCtPressureData::pad");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, particles) == 8, "offsetof NRadEngine::SPxCtPressureData::particles");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, triangles) == 16, "offsetof NRadEngine::SPxCtPressureData::triangles");
static_assert(offsetof(::NRadEngine::SPxCtPressureData, localtris) == 24, "offsetof NRadEngine::SPxCtPressureData::localtris");
namespace NRadEngine {
struct SPxRegionData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 eventtype;
    unsigned int eventindex;
    unsigned int mask;
    ::NRadEngine::SPxRangeData spheres;
    ::NRadEngine::SPxRangeData boxes;
    ::NRadEngine::SPxRangeData capsules;
    SPxRegionData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxRegionData) == 48, "sizeof NRadEngine::SPxRegionData");
static_assert(offsetof(::NRadEngine::SPxRegionData, name) == 0, "offsetof NRadEngine::SPxRegionData::name");
static_assert(offsetof(::NRadEngine::SPxRegionData, eventtype) == 8, "offsetof NRadEngine::SPxRegionData::eventtype");
static_assert(offsetof(::NRadEngine::SPxRegionData, eventindex) == 16, "offsetof NRadEngine::SPxRegionData::eventindex");
static_assert(offsetof(::NRadEngine::SPxRegionData, mask) == 20, "offsetof NRadEngine::SPxRegionData::mask");
static_assert(offsetof(::NRadEngine::SPxRegionData, spheres) == 24, "offsetof NRadEngine::SPxRegionData::spheres");
static_assert(offsetof(::NRadEngine::SPxRegionData, boxes) == 32, "offsetof NRadEngine::SPxRegionData::boxes");
static_assert(offsetof(::NRadEngine::SPxRegionData, capsules) == 40, "offsetof NRadEngine::SPxRegionData::capsules");
namespace NRadEngine {
struct SPxClusterData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int geoidx;
    unsigned int pad_;
    ::NRadEngine::SPxRangeData indices;
    ::NRadEngine::SPxRangeData weights;
    ::NRadEngine::SPxRangeData offsets;
    SPxClusterData();
    void Reset();
    unsigned short Index(const ::NRadEngine::SPxData *, unsigned __int64) const;
    float Weight(const ::NRadEngine::SPxData *, unsigned __int64) const;
    const ::NRadEngine::C3Vector & Offset(const ::NRadEngine::SPxData *, unsigned __int64) const;
    ::NRadEngine::CGeoMath::SCluster Cluster(const ::NRadEngine::SPxData *) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxClusterData) == 40, "sizeof NRadEngine::SPxClusterData");
static_assert(offsetof(::NRadEngine::SPxClusterData, name) == 0, "offsetof NRadEngine::SPxClusterData::name");
static_assert(offsetof(::NRadEngine::SPxClusterData, geoidx) == 8, "offsetof NRadEngine::SPxClusterData::geoidx");
static_assert(offsetof(::NRadEngine::SPxClusterData, pad_) == 12, "offsetof NRadEngine::SPxClusterData::pad_");
static_assert(offsetof(::NRadEngine::SPxClusterData, indices) == 16, "offsetof NRadEngine::SPxClusterData::indices");
static_assert(offsetof(::NRadEngine::SPxClusterData, weights) == 24, "offsetof NRadEngine::SPxClusterData::weights");
static_assert(offsetof(::NRadEngine::SPxClusterData, offsets) == 32, "offsetof NRadEngine::SPxClusterData::offsets");
namespace NRadEngine {
struct SPxAnchorData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int clustidx;
    ::NRadEngine::C3Vector off;
    ::NRadEngine::CQuaternion rot;
    SPxAnchorData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxAnchorData) == 40, "sizeof NRadEngine::SPxAnchorData");
static_assert(offsetof(::NRadEngine::SPxAnchorData, name) == 0, "offsetof NRadEngine::SPxAnchorData::name");
static_assert(offsetof(::NRadEngine::SPxAnchorData, clustidx) == 8, "offsetof NRadEngine::SPxAnchorData::clustidx");
static_assert(offsetof(::NRadEngine::SPxAnchorData, off) == 12, "offsetof NRadEngine::SPxAnchorData::off");
static_assert(offsetof(::NRadEngine::SPxAnchorData, rot) == 24, "offsetof NRadEngine::SPxAnchorData::rot");
namespace NRadEngine {
struct SPxUniversalConstraint {
public:
    unsigned int limitmode;
    ::NRadEngine::C3Vector limitlin;
    float limitang;
    float limitpercent;
    ::NRadEngine::C3Vector angles;
    ::NRadEngine::CQuaternion orient;
    float sfric;
    float dfric;
    unsigned int iterations;
    float k;
    SPxUniversalConstraint();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxUniversalConstraint) == 68, "sizeof NRadEngine::SPxUniversalConstraint");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, limitmode) == 0, "offsetof NRadEngine::SPxUniversalConstraint::limitmode");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, limitlin) == 4, "offsetof NRadEngine::SPxUniversalConstraint::limitlin");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, limitang) == 16, "offsetof NRadEngine::SPxUniversalConstraint::limitang");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, limitpercent) == 20, "offsetof NRadEngine::SPxUniversalConstraint::limitpercent");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, angles) == 24, "offsetof NRadEngine::SPxUniversalConstraint::angles");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, orient) == 36, "offsetof NRadEngine::SPxUniversalConstraint::orient");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, sfric) == 52, "offsetof NRadEngine::SPxUniversalConstraint::sfric");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, dfric) == 56, "offsetof NRadEngine::SPxUniversalConstraint::dfric");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, iterations) == 60, "offsetof NRadEngine::SPxUniversalConstraint::iterations");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraint, k) == 64, "offsetof NRadEngine::SPxUniversalConstraint::k");
namespace NRadEngine {
struct SPxUniversalConstraintData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int anchoridx;
    unsigned int childidx;
    ::NRadEngine::SPxUniversalConstraint parms;
    unsigned int pad;
    SPxUniversalConstraintData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxUniversalConstraintData) == 88, "sizeof NRadEngine::SPxUniversalConstraintData");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraintData, name) == 0, "offsetof NRadEngine::SPxUniversalConstraintData::name");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraintData, anchoridx) == 8, "offsetof NRadEngine::SPxUniversalConstraintData::anchoridx");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraintData, childidx) == 12, "offsetof NRadEngine::SPxUniversalConstraintData::childidx");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraintData, parms) == 16, "offsetof NRadEngine::SPxUniversalConstraintData::parms");
static_assert(offsetof(::NRadEngine::SPxUniversalConstraintData, pad) == 84, "offsetof NRadEngine::SPxUniversalConstraintData::pad");
namespace NRadEngine {
struct SPxJointData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int parentidx;
    unsigned int anchoridx;
    unsigned int parentexpidx;
    unsigned int constraintidx;
    unsigned int proxyidx;
    ::NRadEngine::CTransfQ local;
    float simulation;
    SPxJointData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxJointData) == 64, "sizeof NRadEngine::SPxJointData");
static_assert(offsetof(::NRadEngine::SPxJointData, name) == 0, "offsetof NRadEngine::SPxJointData::name");
static_assert(offsetof(::NRadEngine::SPxJointData, parentidx) == 8, "offsetof NRadEngine::SPxJointData::parentidx");
static_assert(offsetof(::NRadEngine::SPxJointData, anchoridx) == 12, "offsetof NRadEngine::SPxJointData::anchoridx");
static_assert(offsetof(::NRadEngine::SPxJointData, parentexpidx) == 16, "offsetof NRadEngine::SPxJointData::parentexpidx");
static_assert(offsetof(::NRadEngine::SPxJointData, constraintidx) == 20, "offsetof NRadEngine::SPxJointData::constraintidx");
static_assert(offsetof(::NRadEngine::SPxJointData, proxyidx) == 24, "offsetof NRadEngine::SPxJointData::proxyidx");
static_assert(offsetof(::NRadEngine::SPxJointData, local) == 28, "offsetof NRadEngine::SPxJointData::local");
static_assert(offsetof(::NRadEngine::SPxJointData, simulation) == 60, "offsetof NRadEngine::SPxJointData::simulation");
namespace NRadEngine {
struct SPxSceneData {
public:
    unsigned int bonecount;
    ::NRadEngine::C3Vector size;
    float fscell;
    unsigned int fssnap;
    float bscell;
    unsigned int bres;
    unsigned int eres;
    SPxSceneData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxSceneData) == 36, "sizeof NRadEngine::SPxSceneData");
static_assert(offsetof(::NRadEngine::SPxSceneData, bonecount) == 0, "offsetof NRadEngine::SPxSceneData::bonecount");
static_assert(offsetof(::NRadEngine::SPxSceneData, size) == 4, "offsetof NRadEngine::SPxSceneData::size");
static_assert(offsetof(::NRadEngine::SPxSceneData, fscell) == 16, "offsetof NRadEngine::SPxSceneData::fscell");
static_assert(offsetof(::NRadEngine::SPxSceneData, fssnap) == 20, "offsetof NRadEngine::SPxSceneData::fssnap");
static_assert(offsetof(::NRadEngine::SPxSceneData, bscell) == 24, "offsetof NRadEngine::SPxSceneData::bscell");
static_assert(offsetof(::NRadEngine::SPxSceneData, bres) == 28, "offsetof NRadEngine::SPxSceneData::bres");
static_assert(offsetof(::NRadEngine::SPxSceneData, eres) == 32, "offsetof NRadEngine::SPxSceneData::eres");
namespace NRadEngine {
struct SPxData {
public:
    ::NRadEngine::SPxSceneData scene;
    unsigned int pad;
    ::NRadEngine::CTable<::NRadEngine::SPxParticleData> particles;
    ::NRadEngine::CTable<::NRadEngine::SPxEdgeData> edges;
    ::NRadEngine::CTable<::NRadEngine::SPxTriangleData> triangles;
    ::NRadEngine::CTable<::NRadEngine::SPxTetraData> tetras;
    ::NRadEngine::CTable<::NRadEngine::SPxSkinData> skin;
    ::NRadEngine::CTable<::NRadEngine::SPxSphereData> spheres;
    ::NRadEngine::CTable<::NRadEngine::SPxBoxData> boxes;
    ::NRadEngine::CTable<::NRadEngine::SPxCapsuleData> capsules;
    ::NRadEngine::CTable<::NRadEngine::SPxCtDistanceData> distct;
    ::NRadEngine::CTable<::NRadEngine::SPxCtPolarizationData> polarct;
    ::NRadEngine::CTable<::NRadEngine::SPxCtShapeData> shapect;
    ::NRadEngine::CTable<::NRadEngine::SPxCtPressureData> pressurect;
    ::NRadEngine::CTable<::NRadEngine::SPxCtRangeData> distcts;
    ::NRadEngine::CTable<::NRadEngine::SPxCtRangeData> polarcts;
    ::NRadEngine::CTable<::NRadEngine::SPxCtShapeRangeData> shapects;
    ::NRadEngine::CTable<::NRadEngine::SPxCtPressureRangeData> pressurects;
    ::NRadEngine::CTable<float> imass;
    ::NRadEngine::CTable<unsigned short> indices;
    ::NRadEngine::CTable<float> weights;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> offsets;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> triframes;
    ::NRadEngine::CTable<::NRadEngine::SPxGeoData> geo;
    ::NRadEngine::CTable<::NRadEngine::SPxBodyData> bodies;
    ::NRadEngine::CTable<::NRadEngine::SPxRegionData> regions;
    ::NRadEngine::CTable<::NRadEngine::SPxClusterData> clusters;
    ::NRadEngine::CTable<::NRadEngine::SPxAnchorData> anchors;
    ::NRadEngine::CTable<::NRadEngine::SPxUniversalConstraintData> unicons;
    ::NRadEngine::CTable<::NRadEngine::SPxUniversalConstraintData> jointcons;
    ::NRadEngine::CTable<::NRadEngine::SPxJointData> joints;
    SPxData();
    ~SPxData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPxData) == 1664, "sizeof NRadEngine::SPxData");
static_assert(offsetof(::NRadEngine::SPxData, scene) == 0, "offsetof NRadEngine::SPxData::scene");
static_assert(offsetof(::NRadEngine::SPxData, pad) == 36, "offsetof NRadEngine::SPxData::pad");
static_assert(offsetof(::NRadEngine::SPxData, particles) == 40, "offsetof NRadEngine::SPxData::particles");
static_assert(offsetof(::NRadEngine::SPxData, edges) == 96, "offsetof NRadEngine::SPxData::edges");
static_assert(offsetof(::NRadEngine::SPxData, triangles) == 152, "offsetof NRadEngine::SPxData::triangles");
static_assert(offsetof(::NRadEngine::SPxData, tetras) == 208, "offsetof NRadEngine::SPxData::tetras");
static_assert(offsetof(::NRadEngine::SPxData, skin) == 264, "offsetof NRadEngine::SPxData::skin");
static_assert(offsetof(::NRadEngine::SPxData, spheres) == 320, "offsetof NRadEngine::SPxData::spheres");
static_assert(offsetof(::NRadEngine::SPxData, boxes) == 376, "offsetof NRadEngine::SPxData::boxes");
static_assert(offsetof(::NRadEngine::SPxData, capsules) == 432, "offsetof NRadEngine::SPxData::capsules");
static_assert(offsetof(::NRadEngine::SPxData, distct) == 488, "offsetof NRadEngine::SPxData::distct");
static_assert(offsetof(::NRadEngine::SPxData, polarct) == 544, "offsetof NRadEngine::SPxData::polarct");
static_assert(offsetof(::NRadEngine::SPxData, shapect) == 600, "offsetof NRadEngine::SPxData::shapect");
static_assert(offsetof(::NRadEngine::SPxData, pressurect) == 656, "offsetof NRadEngine::SPxData::pressurect");
static_assert(offsetof(::NRadEngine::SPxData, distcts) == 712, "offsetof NRadEngine::SPxData::distcts");
static_assert(offsetof(::NRadEngine::SPxData, polarcts) == 768, "offsetof NRadEngine::SPxData::polarcts");
static_assert(offsetof(::NRadEngine::SPxData, shapects) == 824, "offsetof NRadEngine::SPxData::shapects");
static_assert(offsetof(::NRadEngine::SPxData, pressurects) == 880, "offsetof NRadEngine::SPxData::pressurects");
static_assert(offsetof(::NRadEngine::SPxData, imass) == 936, "offsetof NRadEngine::SPxData::imass");
static_assert(offsetof(::NRadEngine::SPxData, indices) == 992, "offsetof NRadEngine::SPxData::indices");
static_assert(offsetof(::NRadEngine::SPxData, weights) == 1048, "offsetof NRadEngine::SPxData::weights");
static_assert(offsetof(::NRadEngine::SPxData, offsets) == 1104, "offsetof NRadEngine::SPxData::offsets");
static_assert(offsetof(::NRadEngine::SPxData, triframes) == 1160, "offsetof NRadEngine::SPxData::triframes");
static_assert(offsetof(::NRadEngine::SPxData, geo) == 1216, "offsetof NRadEngine::SPxData::geo");
static_assert(offsetof(::NRadEngine::SPxData, bodies) == 1272, "offsetof NRadEngine::SPxData::bodies");
static_assert(offsetof(::NRadEngine::SPxData, regions) == 1328, "offsetof NRadEngine::SPxData::regions");
static_assert(offsetof(::NRadEngine::SPxData, clusters) == 1384, "offsetof NRadEngine::SPxData::clusters");
static_assert(offsetof(::NRadEngine::SPxData, anchors) == 1440, "offsetof NRadEngine::SPxData::anchors");
static_assert(offsetof(::NRadEngine::SPxData, unicons) == 1496, "offsetof NRadEngine::SPxData::unicons");
static_assert(offsetof(::NRadEngine::SPxData, jointcons) == 1552, "offsetof NRadEngine::SPxData::jointcons");
static_assert(offsetof(::NRadEngine::SPxData, joints) == 1608, "offsetof NRadEngine::SPxData::joints");

namespace NRadEngine {
inline void SPxRangeData::Reset() {
    index = 0xffffffff;
    count = 0;
}
inline void SPxFeatureRangeData::Reset() {
    index = 0xffffffff;
    count = 0;
    bcount = 0;
}
}
