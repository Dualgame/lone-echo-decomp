#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstreamtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cmutex.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { template <class T0> class CStreamTable; }
namespace NRadEngine { class CPhParticle; }
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CPhTriangle; }
namespace NRadEngine { class CPhTetra; }
namespace NRadEngine { class CPhTetraX; }
namespace NRadEngine { class CPhTetraXP; }
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine { class CPhJointRef; }
namespace NRadEngine { class CPhGeoCluster; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine {
class CPhParticle {
public:
    ::NRadEngine::C3Vector p;
    CPhParticle();
    CPhParticle(unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhParticle) == 12, "sizeof NRadEngine::CPhParticle");
static_assert(offsetof(::NRadEngine::CPhParticle, p) == 0, "offsetof NRadEngine::CPhParticle::p");
namespace NRadEngine {
class CPhParticleQ {
public:
    ::NRadEngine::C3Vector q;
    CPhParticleQ();
    CPhParticleQ(unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhParticleQ) == 12, "sizeof NRadEngine::CPhParticleQ");
static_assert(offsetof(::NRadEngine::CPhParticleQ, q) == 0, "offsetof NRadEngine::CPhParticleQ::q");
namespace NRadEngine {
class CPhParticleX {
public:
    ::NRadEngine::CMutex mutex;
    ::NRadEngine::C3Vector pa;
    float pan;
    ::NRadEngine::C3Vector pvib;
    unsigned int tvib;
    unsigned int ptag;
    unsigned int rtag;
    unsigned int crfi;
    float crft;
    CPhParticleX();
};
}
static_assert(sizeof(::NRadEngine::CPhParticleX) == 56, "sizeof NRadEngine::CPhParticleX");
static_assert(offsetof(::NRadEngine::CPhParticleX, mutex) == 0, "offsetof NRadEngine::CPhParticleX::mutex");
static_assert(offsetof(::NRadEngine::CPhParticleX, pa) == 8, "offsetof NRadEngine::CPhParticleX::pa");
static_assert(offsetof(::NRadEngine::CPhParticleX, pan) == 20, "offsetof NRadEngine::CPhParticleX::pan");
static_assert(offsetof(::NRadEngine::CPhParticleX, pvib) == 24, "offsetof NRadEngine::CPhParticleX::pvib");
static_assert(offsetof(::NRadEngine::CPhParticleX, tvib) == 36, "offsetof NRadEngine::CPhParticleX::tvib");
static_assert(offsetof(::NRadEngine::CPhParticleX, ptag) == 40, "offsetof NRadEngine::CPhParticleX::ptag");
static_assert(offsetof(::NRadEngine::CPhParticleX, rtag) == 44, "offsetof NRadEngine::CPhParticleX::rtag");
static_assert(offsetof(::NRadEngine::CPhParticleX, crfi) == 48, "offsetof NRadEngine::CPhParticleX::crfi");
static_assert(offsetof(::NRadEngine::CPhParticleX, crft) == 52, "offsetof NRadEngine::CPhParticleX::crft");
namespace NRadEngine {
struct SPhParticleA {
public:
    ::NRadEngine::C3Vector pa;
    float pan;
    static void Accumulate(::NRadEngine::SPhParticleA *, unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &, float);
};
}
static_assert(sizeof(::NRadEngine::SPhParticleA) == 16, "sizeof NRadEngine::SPhParticleA");
static_assert(offsetof(::NRadEngine::SPhParticleA, pa) == 0, "offsetof NRadEngine::SPhParticleA::pa");
static_assert(offsetof(::NRadEngine::SPhParticleA, pan) == 12, "offsetof NRadEngine::SPhParticleA::pan");
namespace NRadEngine {
class CPhTriangle {
public:
    unsigned int p0;
    unsigned int p1;
    unsigned int p2;
    unsigned int n0;
    unsigned int n1;
    unsigned int n2;
    unsigned int e0;
    unsigned int e1;
    unsigned int e2;
    unsigned int p3;
    unsigned int p4;
    float polendef;
    float polen;
    CPhTriangle();
    CPhTriangle(unsigned int, unsigned int, unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhTriangle) == 52, "sizeof NRadEngine::CPhTriangle");
static_assert(offsetof(::NRadEngine::CPhTriangle, p0) == 0, "offsetof NRadEngine::CPhTriangle::p0");
static_assert(offsetof(::NRadEngine::CPhTriangle, p1) == 4, "offsetof NRadEngine::CPhTriangle::p1");
static_assert(offsetof(::NRadEngine::CPhTriangle, p2) == 8, "offsetof NRadEngine::CPhTriangle::p2");
static_assert(offsetof(::NRadEngine::CPhTriangle, n0) == 12, "offsetof NRadEngine::CPhTriangle::n0");
static_assert(offsetof(::NRadEngine::CPhTriangle, n1) == 16, "offsetof NRadEngine::CPhTriangle::n1");
static_assert(offsetof(::NRadEngine::CPhTriangle, n2) == 20, "offsetof NRadEngine::CPhTriangle::n2");
static_assert(offsetof(::NRadEngine::CPhTriangle, e0) == 24, "offsetof NRadEngine::CPhTriangle::e0");
static_assert(offsetof(::NRadEngine::CPhTriangle, e1) == 28, "offsetof NRadEngine::CPhTriangle::e1");
static_assert(offsetof(::NRadEngine::CPhTriangle, e2) == 32, "offsetof NRadEngine::CPhTriangle::e2");
static_assert(offsetof(::NRadEngine::CPhTriangle, p3) == 36, "offsetof NRadEngine::CPhTriangle::p3");
static_assert(offsetof(::NRadEngine::CPhTriangle, p4) == 40, "offsetof NRadEngine::CPhTriangle::p4");
static_assert(offsetof(::NRadEngine::CPhTriangle, polendef) == 44, "offsetof NRadEngine::CPhTriangle::polendef");
static_assert(offsetof(::NRadEngine::CPhTriangle, polen) == 48, "offsetof NRadEngine::CPhTriangle::polen");
namespace NRadEngine {
class CPhTriangleX {
public:
    ::NRadEngine::C3Vector t0;
    ::NRadEngine::C3Vector t1;
    ::NRadEngine::C3Vector t2;
    CPhTriangleX();
};
}
static_assert(sizeof(::NRadEngine::CPhTriangleX) == 36, "sizeof NRadEngine::CPhTriangleX");
static_assert(offsetof(::NRadEngine::CPhTriangleX, t0) == 0, "offsetof NRadEngine::CPhTriangleX::t0");
static_assert(offsetof(::NRadEngine::CPhTriangleX, t1) == 12, "offsetof NRadEngine::CPhTriangleX::t1");
static_assert(offsetof(::NRadEngine::CPhTriangleX, t2) == 24, "offsetof NRadEngine::CPhTriangleX::t2");
namespace NRadEngine {
class CPhTetra {
public:
    unsigned int p0;
    unsigned int p1;
    unsigned int p2;
    unsigned int p3;
    unsigned int p4;
    unsigned int p5;
    unsigned int p6;
    unsigned int p7;
    float voldef;
    float vol;
    CPhTetra();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhTetra) == 40, "sizeof NRadEngine::CPhTetra");
static_assert(offsetof(::NRadEngine::CPhTetra, p0) == 0, "offsetof NRadEngine::CPhTetra::p0");
static_assert(offsetof(::NRadEngine::CPhTetra, p1) == 4, "offsetof NRadEngine::CPhTetra::p1");
static_assert(offsetof(::NRadEngine::CPhTetra, p2) == 8, "offsetof NRadEngine::CPhTetra::p2");
static_assert(offsetof(::NRadEngine::CPhTetra, p3) == 12, "offsetof NRadEngine::CPhTetra::p3");
static_assert(offsetof(::NRadEngine::CPhTetra, p4) == 16, "offsetof NRadEngine::CPhTetra::p4");
static_assert(offsetof(::NRadEngine::CPhTetra, p5) == 20, "offsetof NRadEngine::CPhTetra::p5");
static_assert(offsetof(::NRadEngine::CPhTetra, p6) == 24, "offsetof NRadEngine::CPhTetra::p6");
static_assert(offsetof(::NRadEngine::CPhTetra, p7) == 28, "offsetof NRadEngine::CPhTetra::p7");
static_assert(offsetof(::NRadEngine::CPhTetra, voldef) == 32, "offsetof NRadEngine::CPhTetra::voldef");
static_assert(offsetof(::NRadEngine::CPhTetra, vol) == 36, "offsetof NRadEngine::CPhTetra::vol");
namespace NRadEngine {
class CPhTetraX {
public:
    ::NRadEngine::C3Vector ofs[4];
    CPhTetraX();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhTetraX) == 48, "sizeof NRadEngine::CPhTetraX");
static_assert(offsetof(::NRadEngine::CPhTetraX, ofs) == 0, "offsetof NRadEngine::CPhTetraX::ofs");
namespace NRadEngine {
class CPhTetraXP {
public:
    ::NRadEngine::C3Vector ofs[8];
    unsigned int pnum;
    CPhTetraXP();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhTetraXP) == 100, "sizeof NRadEngine::CPhTetraXP");
static_assert(offsetof(::NRadEngine::CPhTetraXP, ofs) == 0, "offsetof NRadEngine::CPhTetraXP::ofs");
static_assert(offsetof(::NRadEngine::CPhTetraXP, pnum) == 96, "offsetof NRadEngine::CPhTetraXP::pnum");
namespace NRadEngine {
class CPhEdge {
public:
    unsigned int p0;
    unsigned int p1;
    unsigned int p2;
    unsigned int p3;
    unsigned int t0;
    unsigned int t1;
    unsigned int tcount;
    float len;
    float bend;
    float olen;
    unsigned int e0;
    unsigned int e1;
    CPhEdge();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhEdge) == 48, "sizeof NRadEngine::CPhEdge");
static_assert(offsetof(::NRadEngine::CPhEdge, p0) == 0, "offsetof NRadEngine::CPhEdge::p0");
static_assert(offsetof(::NRadEngine::CPhEdge, p1) == 4, "offsetof NRadEngine::CPhEdge::p1");
static_assert(offsetof(::NRadEngine::CPhEdge, p2) == 8, "offsetof NRadEngine::CPhEdge::p2");
static_assert(offsetof(::NRadEngine::CPhEdge, p3) == 12, "offsetof NRadEngine::CPhEdge::p3");
static_assert(offsetof(::NRadEngine::CPhEdge, t0) == 16, "offsetof NRadEngine::CPhEdge::t0");
static_assert(offsetof(::NRadEngine::CPhEdge, t1) == 20, "offsetof NRadEngine::CPhEdge::t1");
static_assert(offsetof(::NRadEngine::CPhEdge, tcount) == 24, "offsetof NRadEngine::CPhEdge::tcount");
static_assert(offsetof(::NRadEngine::CPhEdge, len) == 28, "offsetof NRadEngine::CPhEdge::len");
static_assert(offsetof(::NRadEngine::CPhEdge, bend) == 32, "offsetof NRadEngine::CPhEdge::bend");
static_assert(offsetof(::NRadEngine::CPhEdge, olen) == 36, "offsetof NRadEngine::CPhEdge::olen");
static_assert(offsetof(::NRadEngine::CPhEdge, e0) == 40, "offsetof NRadEngine::CPhEdge::e0");
static_assert(offsetof(::NRadEngine::CPhEdge, e1) == 44, "offsetof NRadEngine::CPhEdge::e1");
namespace NRadEngine {
class CPhSamplePoint {
public:
    enum EFeatureType : int { eParticle = 0, eTriangle = 1, eEdge = 2, eInvalid = 3 };
    unsigned int feature;
    ::NRadEngine::CPhSamplePoint::EFeatureType type;
    float u;
    float v;
    float w;
    CPhSamplePoint(unsigned int = 0xffffffff, ::NRadEngine::CPhSamplePoint::EFeatureType = (::NRadEngine::CPhSamplePoint::EFeatureType)3, float = 0.0f, float = 0.0f, float = 0.0f);
};
}
static_assert(sizeof(::NRadEngine::CPhSamplePoint) == 20, "sizeof NRadEngine::CPhSamplePoint");
static_assert(offsetof(::NRadEngine::CPhSamplePoint, feature) == 0, "offsetof NRadEngine::CPhSamplePoint::feature");
static_assert(offsetof(::NRadEngine::CPhSamplePoint, type) == 4, "offsetof NRadEngine::CPhSamplePoint::type");
static_assert(offsetof(::NRadEngine::CPhSamplePoint, u) == 8, "offsetof NRadEngine::CPhSamplePoint::u");
static_assert(offsetof(::NRadEngine::CPhSamplePoint, v) == 12, "offsetof NRadEngine::CPhSamplePoint::v");
static_assert(offsetof(::NRadEngine::CPhSamplePoint, w) == 16, "offsetof NRadEngine::CPhSamplePoint::w");
namespace NRadEngine {
class CPhJointRef {
public:
    unsigned char j0;
    unsigned char j1;
    unsigned char j2;
    unsigned char j3;
    unsigned char w0;
    unsigned char w1;
    unsigned char w2;
    unsigned char w3;
    CPhJointRef();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhJointRef) == 8, "sizeof NRadEngine::CPhJointRef");
static_assert(offsetof(::NRadEngine::CPhJointRef, j0) == 0, "offsetof NRadEngine::CPhJointRef::j0");
static_assert(offsetof(::NRadEngine::CPhJointRef, j1) == 1, "offsetof NRadEngine::CPhJointRef::j1");
static_assert(offsetof(::NRadEngine::CPhJointRef, j2) == 2, "offsetof NRadEngine::CPhJointRef::j2");
static_assert(offsetof(::NRadEngine::CPhJointRef, j3) == 3, "offsetof NRadEngine::CPhJointRef::j3");
static_assert(offsetof(::NRadEngine::CPhJointRef, w0) == 4, "offsetof NRadEngine::CPhJointRef::w0");
static_assert(offsetof(::NRadEngine::CPhJointRef, w1) == 5, "offsetof NRadEngine::CPhJointRef::w1");
static_assert(offsetof(::NRadEngine::CPhJointRef, w2) == 6, "offsetof NRadEngine::CPhJointRef::w2");
static_assert(offsetof(::NRadEngine::CPhJointRef, w3) == 7, "offsetof NRadEngine::CPhJointRef::w3");
namespace NRadEngine {
class CPhGeoCluster {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int first;
    unsigned int count;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int jointidx;
    ::NRadEngine::C3Vector pos;
    float skinadd;
    CPhGeoCluster();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CPhGeoCluster) == 40, "sizeof NRadEngine::CPhGeoCluster");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, name) == 0, "offsetof NRadEngine::CPhGeoCluster::name");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, first) == 8, "offsetof NRadEngine::CPhGeoCluster::first");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, count) == 12, "offsetof NRadEngine::CPhGeoCluster::count");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, flags) == 16, "offsetof NRadEngine::CPhGeoCluster::flags");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, jointidx) == 20, "offsetof NRadEngine::CPhGeoCluster::jointidx");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, pos) == 24, "offsetof NRadEngine::CPhGeoCluster::pos");
static_assert(offsetof(::NRadEngine::CPhGeoCluster, skinadd) == 36, "offsetof NRadEngine::CPhGeoCluster::skinadd");
namespace NRadEngine {
class CPhInfluenceInfo {
public:
    ::NRadEngine::CSymbol64 name[12];
    unsigned int index[12];
    float weight[12];
    CPhInfluenceInfo();
    CPhInfluenceInfo(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhSamplePoint &);
    void AddInfluence(const ::NRadEngine::CPhTarget &, unsigned int, float);
    void SortInfluences();
};
}
static_assert(sizeof(::NRadEngine::CPhInfluenceInfo) == 192, "sizeof NRadEngine::CPhInfluenceInfo");
static_assert(offsetof(::NRadEngine::CPhInfluenceInfo, name) == 0, "offsetof NRadEngine::CPhInfluenceInfo::name");
static_assert(offsetof(::NRadEngine::CPhInfluenceInfo, index) == 96, "offsetof NRadEngine::CPhInfluenceInfo::index");
static_assert(offsetof(::NRadEngine::CPhInfluenceInfo, weight) == 144, "offsetof NRadEngine::CPhInfluenceInfo::weight");
namespace NRadEngine {
inline CPhSamplePoint::CPhSamplePoint(unsigned int feature_, EFeatureType type_, float u_, float v_, float w_)
    : feature(feature_), type(type_), u(u_), v(v_), w(w_) {}
}

namespace NRadEngine {
inline void SPhParticleA::Accumulate(SPhParticleA *accum, unsigned __int64 idx, unsigned __int64 pcount, unsigned __int64 core, const C3Vector &v, float w) {
    SPhParticleA &out = accum[core * pcount + idx];
    out.pa += v;
    out.pan += w;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPhEdge::CPhEdge() : p0(0xffffffff), p1(0xffffffff), p2(0xffffffff), p3(0xffffffff), t0(0xffffffff), t1(0xffffffff), tcount(1), len(0.0f), bend(0.0f), olen(0.0f), e0(0xffffffff), e1(0xffffffff) {}
inline NRadEngine::CPhParticle::CPhParticle() : p(0.0f) {}
inline NRadEngine::CPhTetra::CPhTetra() : p0(0xffffffff), p1(0xffffffff), p2(0xffffffff), p3(0xffffffff), p4(0xffffffff), p5(0xffffffff), p6(0xffffffff), p7(0xffffffff), voldef(0.0f), vol(0.0f) {}
inline NRadEngine::CPhTetraX::CPhTetraX() {}
inline NRadEngine::CPhTetraXP::CPhTetraXP() : pnum(0) {}
inline NRadEngine::CPhTriangle::CPhTriangle() : p0(0xffffffff), p1(0xffffffff), p2(0xffffffff), n0(0xffffffff), n1(0xffffffff), n2(0xffffffff), e0(0xffffffff), e1(0xffffffff), e2(0xffffffff), p3(0xffffffff), p4(0xffffffff), polendef(0.0f), polen(0.0f) {}
