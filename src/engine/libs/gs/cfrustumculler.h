#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/simd/creal4.h"
#include <stddef.h>
namespace NRadEngine { class CReal4; }
namespace NRadEngine { class CReal4x4; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CCone; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CFrustumCuller {
protected:
    static const ::NRadEngine::CReal4 initcorners[8];
public:
    ::NRadEngine::CReal4 nearplane;
    ::NRadEngine::CReal4 farplane;
    ::NRadEngine::CReal4 leftplane;
    ::NRadEngine::CReal4 rightplane;
    ::NRadEngine::CReal4 bottomplane;
    ::NRadEngine::CReal4 topplane;
    ::NRadEngine::CReal4 leftsign;
    ::NRadEngine::CReal4 rightsign;
    ::NRadEngine::CReal4 bottomsign;
    ::NRadEngine::CReal4 topsign;
    ::NRadEngine::CReal4 nearsign;
    ::NRadEngine::CReal4 farsign;
    ::NRadEngine::CReal4 nf_dist;
    ::NRadEngine::CReal4 lrbt_dist;
    ::NRadEngine::CReal4 frustumcorners[8];
    unsigned int isortho;
    unsigned int computedcorners;
    unsigned int prepared;
    ::NRadEngine::SPad<4> _pad0;
protected:
    static ::NRadEngine::CReal4 NormalizedPlane(const ::NRadEngine::CReal4 &);
    static void ComputeFrustumCorners(const ::NRadEngine::CReal4x4 &, ::NRadEngine::CReal4 * const);
    static void GetPointDots(::NRadEngine::CReal4 &, ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &);
    void GetPointDots(::NRadEngine::CReal4 &, ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &) const;
    void GetPointDistances(::NRadEngine::CReal4 &, ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &) const;
public:
    CFrustumCuller();
    void Prepare(const ::NRadEngine::C44Matrix &, unsigned int);
    void AABBVisible(const ::NRadEngine::CBox &, unsigned int &, unsigned int &) const;
    unsigned int AABBVisible(const ::NRadEngine::CBox &) const;
    void AABBVisibleIgnoreNearZ(const ::NRadEngine::CBox &, unsigned int &, unsigned int &) const;
    unsigned int AABBVisibleIgnoreNearZ(const ::NRadEngine::CBox &) const;
    unsigned int SphereVisible(const ::NRadEngine::CSphere &) const;
    unsigned int SphereVisibleOrtho(const ::NRadEngine::CSphere &) const;
    unsigned int SphereVisibleOrthoIgnoreNearZ(const ::NRadEngine::CSphere &) const;
    unsigned int ConeVisible(const ::NRadEngine::CCone &) const;
    unsigned int FrustumVisible(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &) const;
    unsigned int CapsuleVisible(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float) const;
    static unsigned int PointVisible(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &);
    unsigned int Prepared() const;
    void GetPlanes(::NRadEngine::CReal4 * const);
};
}
static_assert(sizeof(::NRadEngine::CFrustumCuller) == 368, "sizeof NRadEngine::CFrustumCuller");
static_assert(offsetof(::NRadEngine::CFrustumCuller, nearplane) == 0, "offsetof NRadEngine::CFrustumCuller::nearplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, farplane) == 16, "offsetof NRadEngine::CFrustumCuller::farplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, leftplane) == 32, "offsetof NRadEngine::CFrustumCuller::leftplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, rightplane) == 48, "offsetof NRadEngine::CFrustumCuller::rightplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, bottomplane) == 64, "offsetof NRadEngine::CFrustumCuller::bottomplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, topplane) == 80, "offsetof NRadEngine::CFrustumCuller::topplane");
static_assert(offsetof(::NRadEngine::CFrustumCuller, leftsign) == 96, "offsetof NRadEngine::CFrustumCuller::leftsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, rightsign) == 112, "offsetof NRadEngine::CFrustumCuller::rightsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, bottomsign) == 128, "offsetof NRadEngine::CFrustumCuller::bottomsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, topsign) == 144, "offsetof NRadEngine::CFrustumCuller::topsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, nearsign) == 160, "offsetof NRadEngine::CFrustumCuller::nearsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, farsign) == 176, "offsetof NRadEngine::CFrustumCuller::farsign");
static_assert(offsetof(::NRadEngine::CFrustumCuller, nf_dist) == 192, "offsetof NRadEngine::CFrustumCuller::nf_dist");
static_assert(offsetof(::NRadEngine::CFrustumCuller, lrbt_dist) == 208, "offsetof NRadEngine::CFrustumCuller::lrbt_dist");
static_assert(offsetof(::NRadEngine::CFrustumCuller, frustumcorners) == 224, "offsetof NRadEngine::CFrustumCuller::frustumcorners");
static_assert(offsetof(::NRadEngine::CFrustumCuller, isortho) == 352, "offsetof NRadEngine::CFrustumCuller::isortho");
static_assert(offsetof(::NRadEngine::CFrustumCuller, computedcorners) == 356, "offsetof NRadEngine::CFrustumCuller::computedcorners");
static_assert(offsetof(::NRadEngine::CFrustumCuller, prepared) == 360, "offsetof NRadEngine::CFrustumCuller::prepared");
static_assert(offsetof(::NRadEngine::CFrustumCuller, _pad0) == 364, "offsetof NRadEngine::CFrustumCuller::_pad0");

#include "engine/libs/simd/constants.h"
namespace NRadEngine {
inline CFrustumCuller::CFrustumCuller()
    : nearplane(eNoInit), farplane(eNoInit), leftplane(eNoInit), rightplane(eNoInit), bottomplane(eNoInit), topplane(eNoInit),
      leftsign(eNoInit), rightsign(eNoInit), bottomsign(eNoInit), topsign(eNoInit), nearsign(eNoInit), farsign(eNoInit),
      nf_dist(eNoInit), lrbt_dist(eNoInit), isortho(0), computedcorners(0), prepared(0) {}
}
