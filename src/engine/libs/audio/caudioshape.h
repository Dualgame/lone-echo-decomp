#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { class CSoundListener; }
namespace NRadEngine { struct SEmitterHandle; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CAudioShapeData; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { class CTransformData; }
namespace NRadEngine { class CConnection; }
namespace NRadEngine { class CSplineData; }
namespace NRadEngine { class CSphereData; }
namespace NRadEngine { class CBoxData; }
namespace NRadEngine { class CListenerNodePair; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SAudioShapeSetupInfo; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { class CAudioShape; }
namespace NRadEngine { class CCurveAudioShape; }
namespace NRadEngine { class CLinearAudioShape; }
namespace NRadEngine { class CBoxAudioShape; }
namespace NRadEngine { class CSphereAudioShape; }
namespace NRadEngine {
class CListenerNodePair {
public:
    const ::NRadEngine::CSoundListener * listener;
    ::NRadEngine::SEmitterHandle * emitterhandle;
};
}
static_assert(sizeof(::NRadEngine::CListenerNodePair) == 16, "sizeof NRadEngine::CListenerNodePair");
static_assert(offsetof(::NRadEngine::CListenerNodePair, listener) == 0, "offsetof NRadEngine::CListenerNodePair::listener");
static_assert(offsetof(::NRadEngine::CListenerNodePair, emitterhandle) == 8, "offsetof NRadEngine::CListenerNodePair::emitterhandle");
namespace NRadEngine {
struct SAudioShapeSetupInfo {
public:
    const ::NRadEngine::CTransfQ & trans;
    const ::NRadEngine::CAudioShapeData & data;
    ::NRadEngine::CNode3D & parent;
    const ::NRadEngine::CShapeList & shapes;
    const ::NRadEngine::CTransformData * FindConnectedTransform(const ::NRadEngine::CConnection &) const;
    const ::NRadEngine::CSplineData * FindConnectedSpline(const ::NRadEngine::CConnection &) const;
    const ::NRadEngine::CSphereData * FindConnectedSphere(const ::NRadEngine::CConnection &) const;
    const ::NRadEngine::CBoxData * FindConnectedBox(const ::NRadEngine::CConnection &) const;
    SAudioShapeSetupInfo(const ::NRadEngine::CTransfQ &, const ::NRadEngine::CAudioShapeData &, ::NRadEngine::CNode3D &, const ::NRadEngine::CShapeList &);
};
}
static_assert(sizeof(::NRadEngine::SAudioShapeSetupInfo) == 32, "sizeof NRadEngine::SAudioShapeSetupInfo");
namespace NRadEngine {
class CAudioShape : public ::NRadEngine::CNode3D {
public:
    ::NRadEngine::CTable<::NRadEngine::CListenerNodePair> emitters;
    const ::NRadEngine::CAudioShapeData * shapedata;
protected:
    virtual unsigned int NeedsEarPositionInShapeSpace();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CAudioShape(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CAudioShape();
    virtual void Setup(::NRadEngine::SAudioShapeSetupInfo &);
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    virtual void OnSimulationBefore(float);
    void UpdateEmitters();
    virtual ::NRadEngine::C3Vector CalcNodePositionForEar(const ::NRadEngine::C3Vector &, float, float);
    unsigned __int64 EmitterCount() const;
    ::NRadEngine::CSoundEmitter * Emitter(unsigned __int64);
    void AddListener(const ::NRadEngine::CSoundListener *);
    void RemoveListener(const ::NRadEngine::CSoundListener *);
};
}
static_assert(sizeof(::NRadEngine::CAudioShape) == 216, "sizeof NRadEngine::CAudioShape");
static_assert(offsetof(::NRadEngine::CAudioShape, emitters) == 152, "offsetof NRadEngine::CAudioShape::emitters");
static_assert(offsetof(::NRadEngine::CAudioShape, shapedata) == 208, "offsetof NRadEngine::CAudioShape::shapedata");
namespace NRadEngine {
class CCurveAudioShape : public ::NRadEngine::CAudioShape {
public:
    ::NRadEngine::CNurbsCurve spline;
    ::NRadEngine::C44Matrix shapetolevel;
    const ::NRadEngine::CSplineData * splinedata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CAudioShape::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    virtual CSymbol64 Type() const { return RAD_SYM("CurveAudioShape"); }
    CCurveAudioShape(const CPresenceTaggedInit &init) : CAudioShape(init) {}
    virtual void Setup(::NRadEngine::SAudioShapeSetupInfo &);
    virtual ::NRadEngine::C3Vector CalcNodePositionForEar(const ::NRadEngine::C3Vector &, float, float);
    virtual unsigned int NeedsEarPositionInShapeSpace();
};
}
static_assert(sizeof(::NRadEngine::CCurveAudioShape) == 360, "sizeof NRadEngine::CCurveAudioShape");
static_assert(offsetof(::NRadEngine::CCurveAudioShape, spline) == 216, "offsetof NRadEngine::CCurveAudioShape::spline");
static_assert(offsetof(::NRadEngine::CCurveAudioShape, shapetolevel) == 288, "offsetof NRadEngine::CCurveAudioShape::shapetolevel");
static_assert(offsetof(::NRadEngine::CCurveAudioShape, splinedata) == 352, "offsetof NRadEngine::CCurveAudioShape::splinedata");
namespace NRadEngine {
class CLinearAudioShape : public ::NRadEngine::CAudioShape {
public:
    ::NRadEngine::CRay segment;
    const ::NRadEngine::CSplineData * splinedata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CAudioShape::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    virtual CSymbol64 Type() const { return RAD_SYM("LinearAudioShape"); }
    CLinearAudioShape(const CPresenceTaggedInit &init) : CAudioShape(init), segment(C3Vector(0.0f), C3Vector(0.0f))
    {
    }
    virtual void Setup(::NRadEngine::SAudioShapeSetupInfo &);
    virtual ::NRadEngine::C3Vector CalcNodePositionForEar(const ::NRadEngine::C3Vector &, float, float);
    void SetSegment(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
};
}
static_assert(sizeof(::NRadEngine::CLinearAudioShape) == 248, "sizeof NRadEngine::CLinearAudioShape");
static_assert(offsetof(::NRadEngine::CLinearAudioShape, segment) == 216, "offsetof NRadEngine::CLinearAudioShape::segment");
static_assert(offsetof(::NRadEngine::CLinearAudioShape, splinedata) == 240, "offsetof NRadEngine::CLinearAudioShape::splinedata");
namespace NRadEngine {
class CBoxAudioShape : public ::NRadEngine::CAudioShape {
public:
    ::NRadEngine::C3Vector center;
    ::NRadEngine::CQuaternion ori;
    ::NRadEngine::C3Vector halfdims;
    const ::NRadEngine::CBoxData * boxdata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CAudioShape::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    virtual CSymbol64 Type() const { return RAD_SYM("BoxAudioShape"); }
    CBoxAudioShape(const CPresenceTaggedInit &i) : CAudioShape(i), center(0.0f), ori(), halfdims(0.0f) {}
    virtual void Setup(::NRadEngine::SAudioShapeSetupInfo &);
    virtual ::NRadEngine::C3Vector CalcNodePositionForEar(const ::NRadEngine::C3Vector &, float, float);
};
}
static_assert(sizeof(::NRadEngine::CBoxAudioShape) == 264, "sizeof NRadEngine::CBoxAudioShape");
static_assert(offsetof(::NRadEngine::CBoxAudioShape, center) == 216, "offsetof NRadEngine::CBoxAudioShape::center");
static_assert(offsetof(::NRadEngine::CBoxAudioShape, ori) == 228, "offsetof NRadEngine::CBoxAudioShape::ori");
static_assert(offsetof(::NRadEngine::CBoxAudioShape, halfdims) == 244, "offsetof NRadEngine::CBoxAudioShape::halfdims");
static_assert(offsetof(::NRadEngine::CBoxAudioShape, boxdata) == 256, "offsetof NRadEngine::CBoxAudioShape::boxdata");
namespace NRadEngine {
class CSphereAudioShape : public ::NRadEngine::CAudioShape {
public:
    ::NRadEngine::CSphere sphere;
    const ::NRadEngine::CSphereData * spheredata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CAudioShape::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    virtual CSymbol64 Type() const { return RAD_SYM("SphereAudioShape"); }
    CSphereAudioShape(const CPresenceTaggedInit &init) : CAudioShape(init)
    {
    }
    virtual void Setup(::NRadEngine::SAudioShapeSetupInfo &);
    virtual ::NRadEngine::C3Vector CalcNodePositionForEar(const ::NRadEngine::C3Vector &, float, float);
    void SetSphere(const ::NRadEngine::C3Vector &, const float);
};
}
static_assert(sizeof(::NRadEngine::CSphereAudioShape) == 240, "sizeof NRadEngine::CSphereAudioShape");
static_assert(offsetof(::NRadEngine::CSphereAudioShape, sphere) == 216, "offsetof NRadEngine::CSphereAudioShape::sphere");
static_assert(offsetof(::NRadEngine::CSphereAudioShape, spheredata) == 232, "offsetof NRadEngine::CSphereAudioShape::spheredata");
namespace NRadEngine {
class CAudioShapeFactories {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CAudioShape,::NRadEngine::CFactory> audioshapefactory;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CCurveAudioShape,::NRadEngine::CFactory> curveaudioshapefactory;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CLinearAudioShape,::NRadEngine::CFactory> linearaudioshapefactory;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CBoxAudioShape,::NRadEngine::CFactory> boxaudioshapefactory;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CSphereAudioShape,::NRadEngine::CFactory> sphereaudioshapefactory;
};
}
static_assert(sizeof(::NRadEngine::CAudioShapeFactories) == 80, "sizeof NRadEngine::CAudioShapeFactories");
static_assert(offsetof(::NRadEngine::CAudioShapeFactories, audioshapefactory) == 0, "offsetof NRadEngine::CAudioShapeFactories::audioshapefactory");
static_assert(offsetof(::NRadEngine::CAudioShapeFactories, curveaudioshapefactory) == 16, "offsetof NRadEngine::CAudioShapeFactories::curveaudioshapefactory");
static_assert(offsetof(::NRadEngine::CAudioShapeFactories, linearaudioshapefactory) == 32, "offsetof NRadEngine::CAudioShapeFactories::linearaudioshapefactory");
static_assert(offsetof(::NRadEngine::CAudioShapeFactories, boxaudioshapefactory) == 48, "offsetof NRadEngine::CAudioShapeFactories::boxaudioshapefactory");
static_assert(offsetof(::NRadEngine::CAudioShapeFactories, sphereaudioshapefactory) == 64, "offsetof NRadEngine::CAudioShapeFactories::sphereaudioshapefactory");
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CAudioShape::Identity_() { return RAD_SYM("AudioShape"); }
inline CSymbol64 CCurveAudioShape::Identity_() { return RAD_SYM("CurveAudioShape"); }
inline CSymbol64 CLinearAudioShape::Identity_() { return RAD_SYM("LinearAudioShape"); }
inline CSymbol64 CBoxAudioShape::Identity_() { return RAD_SYM("BoxAudioShape"); }
inline CSymbol64 CSphereAudioShape::Identity_() { return RAD_SYM("SphereAudioShape"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CBoxAudioShape::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CCurveAudioShape::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CLinearAudioShape::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CSphereAudioShape::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline void CCurveAudioShape::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline void CLinearAudioShape::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline void CSphereAudioShape::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline unsigned int CAudioShape::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CAudioShape::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline unsigned int CAudioShape::NeedsEarPositionInShapeSpace() { return 1; }
inline unsigned int CCurveAudioShape::NeedsEarPositionInShapeSpace() { return 1; }
}

namespace NRadEngine {
inline void CBoxAudioShape::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAudioShape::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline void NRadEngine::CAudioShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CBoxAudioShape::Category_() { return ::NRadEngine::CAudioShape::Category_(); }
inline void NRadEngine::CBoxAudioShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CAudioShape::Category_(); a1 = ::NRadEngine::CAudioShape::Identity_(); } else ::NRadEngine::CAudioShape::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CCurveAudioShape::Category_() { return ::NRadEngine::CAudioShape::Category_(); }
inline void NRadEngine::CCurveAudioShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CAudioShape::Category_(); a1 = ::NRadEngine::CAudioShape::Identity_(); } else ::NRadEngine::CAudioShape::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CLinearAudioShape::Category_() { return ::NRadEngine::CAudioShape::Category_(); }
inline void NRadEngine::CLinearAudioShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CAudioShape::Category_(); a1 = ::NRadEngine::CAudioShape::Identity_(); } else ::NRadEngine::CAudioShape::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSphereAudioShape::Category_() { return ::NRadEngine::CAudioShape::Category_(); }
inline void NRadEngine::CSphereAudioShape::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CAudioShape::Category_(); a1 = ::NRadEngine::CAudioShape::Identity_(); } else ::NRadEngine::CAudioShape::StaticParentInfo(a0, a1, a2 - 1); }
