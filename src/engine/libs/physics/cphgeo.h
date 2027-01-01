#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "essentials/cstream.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "engine/libs/containers/cgrid3d.h"
#include "numerics/cgeomath.h"
#include "numerics/cquaternion.h"
#include "physics/cphparticle.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstreamtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/cpointer64.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/physics/cphparticle.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { template <class T0> class CStreamTable; }
namespace NRadEngine { struct SPhSubBody; }
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhRange; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { struct SPhSkinAnchor; }
namespace NRadEngine { struct SPhAttachPoint; }
namespace NRadEngine { struct SPhCtDistanceData; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { struct SPhSphereTreeNode; }
namespace NRadEngine { struct SPhVertex; }
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine {
struct SPhTetraParms {
public:
    ::NRadEngine::CSymbol64 tname;
    unsigned int verbose;
    unsigned int genparticles;
    unsigned int mergecoplanar;
    float radiusedgeratio;
    float maxtetravolume;
    unsigned int pad;
    ::NRadEngine::CTable<unsigned int> * imap;
    SPhTetraParms(::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::SPhTetraParms) == 40, "sizeof NRadEngine::SPhTetraParms");
static_assert(offsetof(::NRadEngine::SPhTetraParms, tname) == 0, "offsetof NRadEngine::SPhTetraParms::tname");
static_assert(offsetof(::NRadEngine::SPhTetraParms, verbose) == 8, "offsetof NRadEngine::SPhTetraParms::verbose");
static_assert(offsetof(::NRadEngine::SPhTetraParms, genparticles) == 12, "offsetof NRadEngine::SPhTetraParms::genparticles");
static_assert(offsetof(::NRadEngine::SPhTetraParms, mergecoplanar) == 16, "offsetof NRadEngine::SPhTetraParms::mergecoplanar");
static_assert(offsetof(::NRadEngine::SPhTetraParms, radiusedgeratio) == 20, "offsetof NRadEngine::SPhTetraParms::radiusedgeratio");
static_assert(offsetof(::NRadEngine::SPhTetraParms, maxtetravolume) == 24, "offsetof NRadEngine::SPhTetraParms::maxtetravolume");
static_assert(offsetof(::NRadEngine::SPhTetraParms, pad) == 28, "offsetof NRadEngine::SPhTetraParms::pad");
static_assert(offsetof(::NRadEngine::SPhTetraParms, imap) == 32, "offsetof NRadEngine::SPhTetraParms::imap");
namespace NRadEngine {
struct SPhSkinAnchor {
public:
    unsigned short jointidx;
    unsigned short triangle;
    float u;
    float v;
    float w;
    ::NRadEngine::C3Vector def;
    ::NRadEngine::C33Matrix off;
    SPhSkinAnchor();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhSkinAnchor) == 64, "sizeof NRadEngine::SPhSkinAnchor");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, jointidx) == 0, "offsetof NRadEngine::SPhSkinAnchor::jointidx");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, triangle) == 2, "offsetof NRadEngine::SPhSkinAnchor::triangle");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, u) == 4, "offsetof NRadEngine::SPhSkinAnchor::u");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, v) == 8, "offsetof NRadEngine::SPhSkinAnchor::v");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, w) == 12, "offsetof NRadEngine::SPhSkinAnchor::w");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, def) == 16, "offsetof NRadEngine::SPhSkinAnchor::def");
static_assert(offsetof(::NRadEngine::SPhSkinAnchor, off) == 28, "offsetof NRadEngine::SPhSkinAnchor::off");
namespace NRadEngine {
struct SPhAttachPoint {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int triangle;
    float u;
    float v;
    float w;
    ::NRadEngine::C34Matrix xform;
    ::NRadEngine::C34Matrix xforminv;
    ::NRadEngine::C33Matrix off;
    ::NRadEngine::SPad<4> pad0;
    SPhAttachPoint();
    ::NRadEngine::CPhSamplePoint SamplePoint() const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhAttachPoint) == 160, "sizeof NRadEngine::SPhAttachPoint");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, name) == 0, "offsetof NRadEngine::SPhAttachPoint::name");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, triangle) == 8, "offsetof NRadEngine::SPhAttachPoint::triangle");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, u) == 12, "offsetof NRadEngine::SPhAttachPoint::u");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, v) == 16, "offsetof NRadEngine::SPhAttachPoint::v");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, w) == 20, "offsetof NRadEngine::SPhAttachPoint::w");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, xform) == 24, "offsetof NRadEngine::SPhAttachPoint::xform");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, xforminv) == 72, "offsetof NRadEngine::SPhAttachPoint::xforminv");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, off) == 120, "offsetof NRadEngine::SPhAttachPoint::off");
static_assert(offsetof(::NRadEngine::SPhAttachPoint, pad0) == 156, "offsetof NRadEngine::SPhAttachPoint::pad0");
namespace NRadEngine {
struct SPhRange {
public:
    unsigned int first;
    unsigned int count;
    SPhRange();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhRange) == 8, "sizeof NRadEngine::SPhRange");
static_assert(offsetof(::NRadEngine::SPhRange, first) == 0, "offsetof NRadEngine::SPhRange::first");
static_assert(offsetof(::NRadEngine::SPhRange, count) == 4, "offsetof NRadEngine::SPhRange::count");
namespace NRadEngine {
struct SPhCtDistanceData {
public:
    unsigned int p0;
    unsigned int p1;
    float k;
    float dist;
    SPhCtDistanceData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhCtDistanceData) == 16, "sizeof NRadEngine::SPhCtDistanceData");
static_assert(offsetof(::NRadEngine::SPhCtDistanceData, p0) == 0, "offsetof NRadEngine::SPhCtDistanceData::p0");
static_assert(offsetof(::NRadEngine::SPhCtDistanceData, p1) == 4, "offsetof NRadEngine::SPhCtDistanceData::p1");
static_assert(offsetof(::NRadEngine::SPhCtDistanceData, k) == 8, "offsetof NRadEngine::SPhCtDistanceData::k");
static_assert(offsetof(::NRadEngine::SPhCtDistanceData, dist) == 12, "offsetof NRadEngine::SPhCtDistanceData::dist");
namespace NRadEngine {
struct SPhCtShapeData {
public:
    unsigned int firstbind;
    unsigned int bindcount;
    ::NRadEngine::C3Vector com;
    float k;
    SPhCtShapeData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhCtShapeData) == 24, "sizeof NRadEngine::SPhCtShapeData");
static_assert(offsetof(::NRadEngine::SPhCtShapeData, firstbind) == 0, "offsetof NRadEngine::SPhCtShapeData::firstbind");
static_assert(offsetof(::NRadEngine::SPhCtShapeData, bindcount) == 4, "offsetof NRadEngine::SPhCtShapeData::bindcount");
static_assert(offsetof(::NRadEngine::SPhCtShapeData, com) == 8, "offsetof NRadEngine::SPhCtShapeData::com");
static_assert(offsetof(::NRadEngine::SPhCtShapeData, k) == 20, "offsetof NRadEngine::SPhCtShapeData::k");
namespace NRadEngine {
struct SPhSubBody {
public:
    unsigned short p0;
    unsigned short pc;
    unsigned short e0;
    unsigned short ec;
    unsigned short t0;
    unsigned short tc;
    ::NRadEngine::CKDop<3> dop;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhSubBody) == 84, "sizeof NRadEngine::SPhSubBody");
static_assert(offsetof(::NRadEngine::SPhSubBody, p0) == 0, "offsetof NRadEngine::SPhSubBody::p0");
static_assert(offsetof(::NRadEngine::SPhSubBody, pc) == 2, "offsetof NRadEngine::SPhSubBody::pc");
static_assert(offsetof(::NRadEngine::SPhSubBody, e0) == 4, "offsetof NRadEngine::SPhSubBody::e0");
static_assert(offsetof(::NRadEngine::SPhSubBody, ec) == 6, "offsetof NRadEngine::SPhSubBody::ec");
static_assert(offsetof(::NRadEngine::SPhSubBody, t0) == 8, "offsetof NRadEngine::SPhSubBody::t0");
static_assert(offsetof(::NRadEngine::SPhSubBody, tc) == 10, "offsetof NRadEngine::SPhSubBody::tc");
static_assert(offsetof(::NRadEngine::SPhSubBody, dop) == 12, "offsetof NRadEngine::SPhSubBody::dop");
namespace NRadEngine {
struct SPhGeoFull {
public:
    ::NRadEngine::CStreamTable<::NRadEngine::CPhParticle> particles;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhTriangle> triangles;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhEdge> edges;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhTetra> tetras;
    unsigned int bpartsn;
    unsigned int btrisn;
    unsigned int bedgesn;
    ::NRadEngine::CKDop<3> dop;
    float volume;
    float farpart;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhSubBody> subbodies;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> pnormals;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> poffsetp;
    ::NRadEngine::CStreamTable<unsigned int> partown;
    ::NRadEngine::CStreamTable<unsigned int> edgeown;
    ::NRadEngine::CStreamTable<unsigned int> adjacency;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhRange> adjpar;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhRange> adjedg;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhRange> adjtri;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhRange> adjtet;
    ::NRadEngine::CStreamTable<unsigned int> indepidx;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhRange> indedgepass;
    ::NRadEngine::CFlagsT<unsigned int,1> topology;
    float tvolmin;
    float tvolmax;
    float tvolave;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> tnormals;
    ::NRadEngine::CStreamTable<::NRadEngine::C34Matrix> qqinv;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhJointRef> partj;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhSkinAnchor> anchors;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhAttachPoint> attachpoints;
    ::NRadEngine::CStreamTable<unsigned short> clindices;
    ::NRadEngine::CStreamTable<float> clweights;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> cloffsets;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhGeoCluster> clusters;
    ::NRadEngine::CStreamTable<unsigned short> pindices;
    ::NRadEngine::CStreamTable<float> pweights;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> poffsets;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhTetraX> tetraxs;
    ::NRadEngine::CStreamTable<::NRadEngine::CPhTetraXP> tetraxps;
    ::NRadEngine::CStreamTable<int> trifx;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhCtDistanceData> longrangect;
    SPhGeoFull();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhGeoFull) == 632, "sizeof NRadEngine::SPhGeoFull");
static_assert(offsetof(::NRadEngine::SPhGeoFull, particles) == 0, "offsetof NRadEngine::SPhGeoFull::particles");
static_assert(offsetof(::NRadEngine::SPhGeoFull, triangles) == 16, "offsetof NRadEngine::SPhGeoFull::triangles");
static_assert(offsetof(::NRadEngine::SPhGeoFull, edges) == 32, "offsetof NRadEngine::SPhGeoFull::edges");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tetras) == 48, "offsetof NRadEngine::SPhGeoFull::tetras");
static_assert(offsetof(::NRadEngine::SPhGeoFull, bpartsn) == 64, "offsetof NRadEngine::SPhGeoFull::bpartsn");
static_assert(offsetof(::NRadEngine::SPhGeoFull, btrisn) == 68, "offsetof NRadEngine::SPhGeoFull::btrisn");
static_assert(offsetof(::NRadEngine::SPhGeoFull, bedgesn) == 72, "offsetof NRadEngine::SPhGeoFull::bedgesn");
static_assert(offsetof(::NRadEngine::SPhGeoFull, dop) == 76, "offsetof NRadEngine::SPhGeoFull::dop");
static_assert(offsetof(::NRadEngine::SPhGeoFull, volume) == 148, "offsetof NRadEngine::SPhGeoFull::volume");
static_assert(offsetof(::NRadEngine::SPhGeoFull, farpart) == 152, "offsetof NRadEngine::SPhGeoFull::farpart");
static_assert(offsetof(::NRadEngine::SPhGeoFull, com) == 156, "offsetof NRadEngine::SPhGeoFull::com");
static_assert(offsetof(::NRadEngine::SPhGeoFull, subbodies) == 168, "offsetof NRadEngine::SPhGeoFull::subbodies");
static_assert(offsetof(::NRadEngine::SPhGeoFull, pnormals) == 184, "offsetof NRadEngine::SPhGeoFull::pnormals");
static_assert(offsetof(::NRadEngine::SPhGeoFull, poffsetp) == 200, "offsetof NRadEngine::SPhGeoFull::poffsetp");
static_assert(offsetof(::NRadEngine::SPhGeoFull, partown) == 216, "offsetof NRadEngine::SPhGeoFull::partown");
static_assert(offsetof(::NRadEngine::SPhGeoFull, edgeown) == 232, "offsetof NRadEngine::SPhGeoFull::edgeown");
static_assert(offsetof(::NRadEngine::SPhGeoFull, adjacency) == 248, "offsetof NRadEngine::SPhGeoFull::adjacency");
static_assert(offsetof(::NRadEngine::SPhGeoFull, adjpar) == 264, "offsetof NRadEngine::SPhGeoFull::adjpar");
static_assert(offsetof(::NRadEngine::SPhGeoFull, adjedg) == 280, "offsetof NRadEngine::SPhGeoFull::adjedg");
static_assert(offsetof(::NRadEngine::SPhGeoFull, adjtri) == 296, "offsetof NRadEngine::SPhGeoFull::adjtri");
static_assert(offsetof(::NRadEngine::SPhGeoFull, adjtet) == 312, "offsetof NRadEngine::SPhGeoFull::adjtet");
static_assert(offsetof(::NRadEngine::SPhGeoFull, indepidx) == 328, "offsetof NRadEngine::SPhGeoFull::indepidx");
static_assert(offsetof(::NRadEngine::SPhGeoFull, indedgepass) == 344, "offsetof NRadEngine::SPhGeoFull::indedgepass");
static_assert(offsetof(::NRadEngine::SPhGeoFull, topology) == 360, "offsetof NRadEngine::SPhGeoFull::topology");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tvolmin) == 364, "offsetof NRadEngine::SPhGeoFull::tvolmin");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tvolmax) == 368, "offsetof NRadEngine::SPhGeoFull::tvolmax");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tvolave) == 372, "offsetof NRadEngine::SPhGeoFull::tvolave");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tnormals) == 376, "offsetof NRadEngine::SPhGeoFull::tnormals");
static_assert(offsetof(::NRadEngine::SPhGeoFull, qqinv) == 392, "offsetof NRadEngine::SPhGeoFull::qqinv");
static_assert(offsetof(::NRadEngine::SPhGeoFull, partj) == 408, "offsetof NRadEngine::SPhGeoFull::partj");
static_assert(offsetof(::NRadEngine::SPhGeoFull, anchors) == 424, "offsetof NRadEngine::SPhGeoFull::anchors");
static_assert(offsetof(::NRadEngine::SPhGeoFull, attachpoints) == 440, "offsetof NRadEngine::SPhGeoFull::attachpoints");
static_assert(offsetof(::NRadEngine::SPhGeoFull, clindices) == 456, "offsetof NRadEngine::SPhGeoFull::clindices");
static_assert(offsetof(::NRadEngine::SPhGeoFull, clweights) == 472, "offsetof NRadEngine::SPhGeoFull::clweights");
static_assert(offsetof(::NRadEngine::SPhGeoFull, cloffsets) == 488, "offsetof NRadEngine::SPhGeoFull::cloffsets");
static_assert(offsetof(::NRadEngine::SPhGeoFull, clusters) == 504, "offsetof NRadEngine::SPhGeoFull::clusters");
static_assert(offsetof(::NRadEngine::SPhGeoFull, pindices) == 520, "offsetof NRadEngine::SPhGeoFull::pindices");
static_assert(offsetof(::NRadEngine::SPhGeoFull, pweights) == 536, "offsetof NRadEngine::SPhGeoFull::pweights");
static_assert(offsetof(::NRadEngine::SPhGeoFull, poffsets) == 552, "offsetof NRadEngine::SPhGeoFull::poffsets");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tetraxs) == 568, "offsetof NRadEngine::SPhGeoFull::tetraxs");
static_assert(offsetof(::NRadEngine::SPhGeoFull, tetraxps) == 584, "offsetof NRadEngine::SPhGeoFull::tetraxps");
static_assert(offsetof(::NRadEngine::SPhGeoFull, trifx) == 600, "offsetof NRadEngine::SPhGeoFull::trifx");
static_assert(offsetof(::NRadEngine::SPhGeoFull, longrangect) == 616, "offsetof NRadEngine::SPhGeoFull::longrangect");
namespace NRadEngine {
struct SPhSphereTreeNode {
public:
    unsigned int data;
    ::NRadEngine::CSphere bounds;
    unsigned short Begin() const;
    void SetBegin(unsigned short);
    unsigned short Count() const;
    void SetCount(unsigned short);
    unsigned int IsLeaf() const;
    void SetIsLeaf(unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SPhSphereTreeNode) == 20, "sizeof NRadEngine::SPhSphereTreeNode");
static_assert(offsetof(::NRadEngine::SPhSphereTreeNode, data) == 0, "offsetof NRadEngine::SPhSphereTreeNode::data");
static_assert(offsetof(::NRadEngine::SPhSphereTreeNode, bounds) == 4, "offsetof NRadEngine::SPhSphereTreeNode::bounds");
namespace NRadEngine {
struct SPhGeoSphere {
public:
    ::NRadEngine::CStreamTable<::NRadEngine::CPhParticle> particles;
    unsigned int bpartsn;
    ::NRadEngine::CKDop<3> dop;
    float volume;
    float farpart;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> pnormals;
    ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> poffsetp;
    ::NRadEngine::CStreamTable<::NRadEngine::CQuaternion> porient;
    ::NRadEngine::CStreamTable<::NRadEngine::SPhSphereTreeNode> sphnodes;
    float sphradius;
    ::NRadEngine::C3Vector sphscale;
    float sphpadding;
    float sphdist;
    ::NRadEngine::CGrid3D sphgrid;
    ::NRadEngine::C3Vector sphoffset;
    ::NRadEngine::CFlagsT<unsigned int,1> sphflags;
    SPhGeoSphere();
    float MinimalDistance(const ::NRadEngine::C3Vector &) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhGeoSphere) == 320, "sizeof NRadEngine::SPhGeoSphere");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, particles) == 0, "offsetof NRadEngine::SPhGeoSphere::particles");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, bpartsn) == 16, "offsetof NRadEngine::SPhGeoSphere::bpartsn");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, dop) == 20, "offsetof NRadEngine::SPhGeoSphere::dop");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, volume) == 92, "offsetof NRadEngine::SPhGeoSphere::volume");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, farpart) == 96, "offsetof NRadEngine::SPhGeoSphere::farpart");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, com) == 100, "offsetof NRadEngine::SPhGeoSphere::com");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, pnormals) == 112, "offsetof NRadEngine::SPhGeoSphere::pnormals");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, poffsetp) == 128, "offsetof NRadEngine::SPhGeoSphere::poffsetp");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, porient) == 144, "offsetof NRadEngine::SPhGeoSphere::porient");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphnodes) == 160, "offsetof NRadEngine::SPhGeoSphere::sphnodes");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphradius) == 176, "offsetof NRadEngine::SPhGeoSphere::sphradius");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphscale) == 180, "offsetof NRadEngine::SPhGeoSphere::sphscale");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphpadding) == 192, "offsetof NRadEngine::SPhGeoSphere::sphpadding");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphdist) == 196, "offsetof NRadEngine::SPhGeoSphere::sphdist");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphgrid) == 200, "offsetof NRadEngine::SPhGeoSphere::sphgrid");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphoffset) == 304, "offsetof NRadEngine::SPhGeoSphere::sphoffset");
static_assert(offsetof(::NRadEngine::SPhGeoSphere, sphflags) == 316, "offsetof NRadEngine::SPhGeoSphere::sphflags");
namespace NRadEngine {
struct SPhVertex {
public:
    ::NRadEngine::C3Vector p;
    unsigned int i;
    SPhVertex();
};
}
static_assert(sizeof(::NRadEngine::SPhVertex) == 16, "sizeof NRadEngine::SPhVertex");
static_assert(offsetof(::NRadEngine::SPhVertex, p) == 0, "offsetof NRadEngine::SPhVertex::p");
static_assert(offsetof(::NRadEngine::SPhVertex, i) == 12, "offsetof NRadEngine::SPhVertex::i");
namespace NRadEngine {
struct SVertexSort {
public:
    static __int64 Compare(const ::NRadEngine::SPhVertex &, const ::NRadEngine::SPhVertex &);
};
}
static_assert(sizeof(::NRadEngine::SVertexSort) == 1, "sizeof NRadEngine::SVertexSort");
namespace NRadEngine {
struct SEdgesSort {
public:
    static __int64 Compare(const ::NRadEngine::CPhEdge &, const ::NRadEngine::CPhEdge &);
};
}
static_assert(sizeof(::NRadEngine::SEdgesSort) == 1, "sizeof NRadEngine::SEdgesSort");
inline unsigned short NRadEngine::SPhSphereTreeNode::Begin() const { return (unsigned short)data; }
inline unsigned short NRadEngine::SPhSphereTreeNode::Count() const { return (unsigned short)((data & 0xfff0000) >> 16); }
inline unsigned int NRadEngine::SPhSphereTreeNode::IsLeaf() const { return data >> 31; }
namespace NRadEngine { struct SPhGeoSphere; struct SPhSphereTreeBuilderNode; }
namespace NRadEngine {
class CPhGeo {
public:
    ::NRadEngine::SPhGeoFull * full;
    ::NRadEngine::SPhGeoSphere * sphere;
    struct {
        unsigned __int64 full : 1;
        unsigned __int64 sphere : 1;
        unsigned __int64 mode : 1;
        unsigned __int64 unused : 61;
    } runtime;
    CPhGeo();
    CPhGeo(const ::NRadEngine::CPhGeo &);
    ::NRadEngine::CPhGeo & operator=(const ::NRadEngine::CPhGeo &);
    ~CPhGeo();
    void Reset();
    void ResetFull();
    void ResetSphere();
    unsigned int FullMode() const;
    unsigned int SphereMode() const;
    void SetFullMode();
    void SetSphereMode();
    unsigned int HasFull() const;
    unsigned int HasSphere() const;
    const ::NRadEngine::SPhGeoFull & Full() const;
    ::NRadEngine::SPhGeoFull & Full();
    const ::NRadEngine::SPhGeoSphere & Sphere() const;
    ::NRadEngine::SPhGeoSphere & Sphere();
    unsigned int FullIsDynamic() const;
    unsigned int SphereIsDynamic() const;
    void PrepareDynamicFull();
    void PrepareDynamicSphere();
    unsigned int IsClosed() const;
    unsigned int IsOpen() const;
    unsigned int IsConvex() const;
    unsigned int IsConcave() const;
    unsigned int IsManifold() const;
    unsigned int IsNonManifold() const;
    unsigned int SphShell() const;
    unsigned int SphNonuniform() const;
    float MinimalDistanceToSurface(const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &) const;
    const ::NRadEngine::CStreamTable<::NRadEngine::CPhParticle> & Particles() const;
    unsigned __int64 BPartCount() const;
    const ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> & ParticleNormals() const;
    const ::NRadEngine::CStreamTable<::NRadEngine::C3Vector> & ParticleOffsets() const;
    const ::NRadEngine::CKDop<3> & DOP() const;
    float Volume() const;
    float FarthestParticle() const;
    const ::NRadEngine::C3Vector & CenterOfMass() const;
    ::NRadEngine::C3Vector CenterOfPinning() const;
    ::NRadEngine::C3Vector Sample(const ::NRadEngine::CPhSamplePoint &) const;
    ::NRadEngine::CGeoMath::SCluster Cluster(unsigned __int64) const;
    ::NRadEngine::CGeoMath::SVectors ClusterOffsets(unsigned __int64) const;
    void PrepareParticlesAndTriangles(::NRadEngine::CTable<::NRadEngine::SPhVertex> &);
    void PrepareEdgesData();
    void PrepareEdges();
    void PrepareFeatureOwnership();
    void PrepareFeatureAdjacency();
    void PrepareIndependentSets();
    void PrepareCenterOfMass();
    void PrepareDistances();
    void PrepareSphereDistances();
    void PrepareNormals();
    void PrepareSphereNormals();
    void PrepareProperties();
    void PrepareSkinning();
    void PrepareOthers();
    void RelaxSpheres(::NRadEngine::CTable<::NRadEngine::C3Vector> &, ::NRadEngine::CTable<::NRadEngine::CQuaternion> &, ::NRadEngine::C3Vector, unsigned int);
    void FinalizeSphereTree(unsigned __int64, ::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> &, unsigned __int64, unsigned __int64 &, unsigned __int64 &);
    void BuildSphereTree(::NRadEngine::CTable<::NRadEngine::C3Vector> &, ::NRadEngine::CTable<::NRadEngine::CQuaternion> &);
    void ComputePackedSpheres(float, ::NRadEngine::C3Vector, float, float, unsigned int);
    unsigned int Tetrahedralize(::NRadEngine::SPhTetraParms &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned __int64 MemoryUsage() const;
};
static_assert(sizeof(::NRadEngine::CPhGeo) == 24, "sizeof NRadEngine::CPhGeo");
static_assert(offsetof(::NRadEngine::CPhGeo, runtime) == 16, "offsetof NRadEngine::CPhGeo::runtime");
}

namespace NRadEngine {

inline unsigned int CPhGeo::HasSphere() const { return sphere != 0; }
inline unsigned int CPhGeo::HasFull() const { return full != 0; }
inline const SPhGeoFull &CPhGeo::Full() const { RAD_ASSERT(HasFull()); return *full; }

}
namespace NRadEngine {
inline const C3Vector & CPhGeo::CenterOfMass() const { return FullMode() ? full->com : sphere->com; }
}
namespace NRadEngine {
inline void CPhGeo::Reset() {
    ResetFull();
    ResetSphere();
    runtime.mode = 0;
}
inline CPhGeo::~CPhGeo() { Reset(); }
}

namespace NRadEngine {
inline const SPhGeoSphere &CPhGeo::Sphere() const { RAD_ASSERT(HasSphere()); return *sphere; }
inline unsigned int CPhGeo::SphNonuniform() const { return HasSphere() ? sphere->sphflags.True(2) : 0; }
inline unsigned int CPhGeo::FullMode() const { RAD_ASSERT((runtime.mode == false && HasFull()) || (runtime.mode && HasSphere())); return runtime.mode == 0; }
inline void CPhGeo::SetSphereMode() { RAD_ASSERT(HasSphere()); runtime.mode = 1; }
inline void CPhGeo::SetFullMode() { RAD_ASSERT(HasFull()); runtime.mode = 0; }
inline const CStreamTable<CPhParticle> &CPhGeo::Particles() const { return FullMode() ? full->particles : sphere->particles; }
inline const CStreamTable<C3Vector> &CPhGeo::ParticleOffsets() const { return FullMode() ? full->poffsetp : sphere->poffsetp; }
inline float CPhGeo::FarthestParticle() const { return FullMode() ? full->farpart : sphere->farpart; }
inline CGeoMath::SCluster CPhGeo::Cluster(unsigned __int64 i) const {
    RAD_ASSERT(HasFull());
    const CPhGeoCluster &cl = full->clusters[i];
    return CGeoMath::SCluster(cl.count, &full->pindices[cl.first], &full->pweights[cl.first]);
}
inline CGeoMath::SVectors CPhGeo::ClusterOffsets(unsigned __int64 i) const {
    RAD_ASSERT(HasFull());
    const CPhGeoCluster &cl = full->clusters[i];
    return CGeoMath::SVectors(&full->poffsets[cl.first].x, sizeof(C3Vector), cl.count);
}
}

namespace NRadEngine {
inline SPhGeoFull &CPhGeo::Full() { RAD_ASSERT(HasFull() && FullIsDynamic()); return *full; }
inline CPhTriangle::CPhTriangle(unsigned int a, unsigned int b, unsigned int c)
    : p0(a), p1(b), p2(c), n0(0xffffffff), n1(0xffffffff), n2(0xffffffff), e0(0xffffffff), e1(0xffffffff), e2(0xffffffff), p3(0xffffffff),
      p4(0xffffffff), polendef(0.0f), polen(0.0f) {}
}

#include "engine/libs/essentials/cmemorycontext.h"

namespace NRadEngine {
inline unsigned int CPhGeo::IsClosed() const { return HasFull() ? full->topology.True(1) : 0; }
inline unsigned __int64 CPhGeo::BPartCount() const { return FullMode() ? Full().bpartsn : Sphere().bpartsn; }
}

#include "engine/libs/physics/cphparticle.h"
namespace NRadEngine {
inline __int64 SVertexSort::Compare(const SPhVertex &a, const SPhVertex &b) { return a.p.Compare(b.p); }
inline __int64 SEdgesSort::Compare(const CPhEdge &a, const CPhEdge &b) {
    return a.p1 < b.p1 ? -1 : a.p1 > b.p1 ? 1 : a.p0 < b.p0 ? -1 : a.p0 > b.p0 ? 1 : a.t0 < b.t0 ? -1 : a.t0 > b.t0 ? 1 : 0;
}
}

namespace NRadEngine {
inline unsigned int CPhGeo::IsOpen() const { return HasFull() ? Full().topology.False(1) : 1; }
}

inline const NRadEngine::CKDop<3> &NRadEngine::CPhGeo::DOP() const { return FullMode() ? full->dop : sphere->dop; }

namespace NRadEngine {
inline CPhGeo::CPhGeo() : full(0), sphere(0) {
    runtime.mode = 0;
    runtime.sphere = 0;
    runtime.full = 0;
}
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline SPhGeoFull::SPhGeoFull()
    : particles(0), triangles(0), edges(0), tetras(0), bpartsn(0), btrisn(0), bedgesn(0), volume(0.0f), farpart(0.0f), com(0.0f), subbodies(0),
      pnormals(0), poffsetp(0), partown(0), edgeown(0), adjacency(0), adjpar(0), adjedg(0), adjtri(0), adjtet(0), indepidx(0), indedgepass(0),
      topology(0), tvolmin(0.0f), tvolmax(0.0f), tvolave(0.0f), tnormals(0), qqinv(0), partj(0), anchors(0), attachpoints(0), clindices(0),
      clweights(0), cloffsets(0), clusters(0), pindices(0), pweights(0), poffsets(0), tetraxs(0), tetraxps(0), trifx(0), longrangect(0) {}
inline unsigned int CPhGeo::FullIsDynamic() const { RAD_ASSERT(runtime.full == false || full != 0); return runtime.full; }
inline unsigned int CPhGeo::SphereIsDynamic() const { RAD_ASSERT(runtime.sphere == false || sphere != 0); return runtime.sphere; }
inline void CPhGeo::ResetFull() {
    if (FullIsDynamic())
        RAD_DELETE(full);
    full = 0;
    runtime.full = 0;
}
inline void CPhGeo::ResetSphere() {
    if (SphereIsDynamic())
        RAD_DELETE(sphere);
    sphere = 0;
    runtime.sphere = 0;
}
inline void CPhGeo::PrepareDynamicFull() {
    if (FullIsDynamic())
        RAD_DELETE(full);
    full = RAD_NEW(SPhGeoFull);
    runtime.full = 1;
}
inline C3Vector CPhGeo::Sample(const CPhSamplePoint &sp) const {
    if (HasFull()) {
        const SPhGeoFull &full = Full();
        const CStreamTable<CPhParticle> &parts = full.particles;
        if (sp.type == CPhSamplePoint::eParticle && sp.feature < full.particles.Used())
            return parts[sp.feature].p;
        if (sp.type == CPhSamplePoint::eEdge && sp.feature < full.edges.Used()) {
            const CPhEdge &e = full.edges[sp.feature];
            return CMath::Lerp(sp.u, parts[e.p0].p, parts[e.p1].p);
        }
        if (sp.type == CPhSamplePoint::eTriangle && sp.feature < full.triangles.Used()) {
            const CPhTriangle &t = full.triangles[sp.feature];
            return sp.u * parts[t.p0].p + sp.v * parts[t.p1].p + sp.w * parts[t.p2].p;
        }
    }
    return CenterOfMass();
}
}

inline NRadEngine::SPhGeoSphere::SPhGeoSphere()
    : particles(0), bpartsn(0), volume(0.0f), farpart(0.0f), com(0.0f), pnormals(0), poffsetp(0), porient(0), sphnodes(0), sphradius(0.0f),
      sphscale(0.0f), sphpadding(0.0f), sphdist(0.0f), sphoffset(0.0f), sphflags(1) {}
inline void NRadEngine::CPhGeo::PrepareDynamicSphere() {
    if (SphereIsDynamic())
        RAD_DELETE(sphere);
    sphere = RAD_NEW(SPhGeoSphere);
    runtime.sphere = 1;
}
inline NRadEngine::CPhGeo &NRadEngine::CPhGeo::operator=(const CPhGeo &o) {
    Reset();
    if (o.HasFull()) {
        PrepareDynamicFull();
        *full = *o.full;
    }
    if (o.HasSphere()) {
        PrepareDynamicSphere();
        *sphere = *o.sphere;
    }
    return *this;
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SPhAttachPoint::SPhAttachPoint() : name(::NRadEngine::kEmptySymbol), triangle(0xffffffff), u(0.0f), v(0.0f), w(0.0f) {}
inline NRadEngine::SPhRange::SPhRange() : first(0xffffffff), count(0) {}
inline NRadEngine::SPhSkinAnchor::SPhSkinAnchor() : jointidx(0xffff), triangle(0xffff), u(0.0f), v(0.0f), w(0.0f), def(0.0f) {}
inline NRadEngine::SPhVertex::SPhVertex() : p(0.0f), i(0xffffffff) {}
