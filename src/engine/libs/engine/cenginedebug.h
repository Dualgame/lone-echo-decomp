#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine { class CNodeUI; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CEngineDebug {
public:
    enum EDebugPrim : int { eBox = 0, eSphere = 1, eCylinder = 2, eArrow = 3, eLocator = 4, eCapsule = 5, eMayaSphere = 6, eLine = 7, eCircle = 8, eArc = 9, eArcArrow = 10, eTriangle = 11, eShearedBox = 12, eFrustum = 13, eSolidBox = 14, eSolidSphere = 15, eSolidCylinder = 16, eSolidLocator = 17, eSolidArrow = 18, eSolidCapsule = 19, eSolidCircle = 20, eSolidFrustum = 21, eText3D = 22, eCircle2D = 23, eSolidCircle2D = 24, eSquare2D = 25, eSolidSquare2D = 27, eLine2D = 28, eText2D = 29, kNumDebugPrims = 30 };
    struct SDebugPrim {
    public:
        ::NRadEngine::CEngineDebug::EDebugPrim primtype;
        ::NRadEngine::C3Vector pos;
        ::NRadEngine::C3Vector rot;
        ::NRadEngine::C3Vector endpos;
        ::NRadEngine::C3Vector scale;
        ::NRadEngine::C4Vector color;
        ::NRadEngine::C4Vector outlinecolor;
        ::NRadEngine::CFixedStringT<128> text;
    };
    ::NRadEngine::CFlagsT<unsigned int,1> opts;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CTimer playgotimer;
    ::NRadEngine::CTable<::NRadEngine::CEngineDebug::SDebugPrim> debugprims;
protected:
    static const unsigned __int64 kFrameTimeBufferSz;
public:
    unsigned __int64 frametimebuffer[64];
    unsigned __int64 curframe;
    double lastavgframetime;
    unsigned __int64 lastpeakframetime;
    float gputimebuffer[64];
    unsigned int hasrootuinode;
    unsigned int hasroot3dnode;
protected:
    void RenderFPS(unsigned int);
public:
    CEngineDebug()
        : opts(0), padding(0), playgotimer(), debugprims(), curframe(0), lastavgframetime(0.0), lastpeakframetime(0), hasrootuinode(1), hasroot3dnode(0) {
        EnableFPS(1);
    }
    int Initialize(::NRadEngine::CNodeUI *, ::NRadEngine::CNode3D *);
    int Shutdown();
    void Render(unsigned int, unsigned int);
    void DumpPerformanceSamples() const;
    void EnableGrid(unsigned int);
    void EnableWorldAxis(unsigned int);
    void EnableFPS(unsigned int);
    void EnablePrintFPS(unsigned int);
    unsigned int GridEnabled() const;
    unsigned int WorldAxisEnabled() const;
    unsigned int FPSEnabled() const;
    unsigned int PrintFPSEnabled() const;
    unsigned __int64 LastFrameTime() const;
    double LastAvgFrameTime() const;
    unsigned __int64 LastPeakFrameTime() const;
    void SetGridColor(const ::NRadEngine::C3Vector &);
    void ResetGridColor();
    void AddDebugPrim(::NRadEngine::CEngineDebug::EDebugPrim, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C4Vector, ::NRadEngine::C4Vector, const char *);
    void RemoveDebugPrims();
    int SetMaterialFX(::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CEngineDebug) == 896, "sizeof NRadEngine::CEngineDebug");
static_assert(offsetof(::NRadEngine::CEngineDebug, opts) == 0, "offsetof NRadEngine::CEngineDebug::opts");
static_assert(offsetof(::NRadEngine::CEngineDebug, padding) == 4, "offsetof NRadEngine::CEngineDebug::padding");
static_assert(offsetof(::NRadEngine::CEngineDebug, playgotimer) == 8, "offsetof NRadEngine::CEngineDebug::playgotimer");
static_assert(offsetof(::NRadEngine::CEngineDebug, debugprims) == 40, "offsetof NRadEngine::CEngineDebug::debugprims");
static_assert(offsetof(::NRadEngine::CEngineDebug, frametimebuffer) == 96, "offsetof NRadEngine::CEngineDebug::frametimebuffer");
static_assert(offsetof(::NRadEngine::CEngineDebug, curframe) == 608, "offsetof NRadEngine::CEngineDebug::curframe");
static_assert(offsetof(::NRadEngine::CEngineDebug, lastavgframetime) == 616, "offsetof NRadEngine::CEngineDebug::lastavgframetime");
static_assert(offsetof(::NRadEngine::CEngineDebug, lastpeakframetime) == 624, "offsetof NRadEngine::CEngineDebug::lastpeakframetime");
static_assert(offsetof(::NRadEngine::CEngineDebug, gputimebuffer) == 632, "offsetof NRadEngine::CEngineDebug::gputimebuffer");
static_assert(offsetof(::NRadEngine::CEngineDebug, hasrootuinode) == 888, "offsetof NRadEngine::CEngineDebug::hasrootuinode");
static_assert(offsetof(::NRadEngine::CEngineDebug, hasroot3dnode) == 892, "offsetof NRadEngine::CEngineDebug::hasroot3dnode");
static_assert(sizeof(::NRadEngine::CEngineDebug::SDebugPrim) == 212, "sizeof NRadEngine::CEngineDebug::SDebugPrim");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, primtype) == 0, "offsetof NRadEngine::CEngineDebug::SDebugPrim::primtype");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, pos) == 4, "offsetof NRadEngine::CEngineDebug::SDebugPrim::pos");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, rot) == 16, "offsetof NRadEngine::CEngineDebug::SDebugPrim::rot");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, endpos) == 28, "offsetof NRadEngine::CEngineDebug::SDebugPrim::endpos");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, scale) == 40, "offsetof NRadEngine::CEngineDebug::SDebugPrim::scale");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, color) == 52, "offsetof NRadEngine::CEngineDebug::SDebugPrim::color");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, outlinecolor) == 68, "offsetof NRadEngine::CEngineDebug::SDebugPrim::outlinecolor");
static_assert(offsetof(::NRadEngine::CEngineDebug::SDebugPrim, text) == 84, "offsetof NRadEngine::CEngineDebug::SDebugPrim::text");

namespace NRadEngine {
}

inline void NRadEngine::CEngineDebug::EnableFPS(unsigned int a0) { opts.SetTo(8, a0); }
inline void NRadEngine::CEngineDebug::EnablePrintFPS(unsigned int a0) { opts.SetTo(16, a0); }
inline double NRadEngine::CEngineDebug::LastAvgFrameTime() const { return lastavgframetime; }
