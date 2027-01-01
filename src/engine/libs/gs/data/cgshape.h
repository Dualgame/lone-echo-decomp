#pragma once

namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CGShape {
public:
    static ::NRadEngine::C3Vector MapPolarSphere(unsigned __int64, unsigned __int64, unsigned __int64);
    static ::NRadEngine::C3Vector MapPolarHalfSphere(unsigned __int64, unsigned __int64, unsigned __int64);
    static void SetupIndexedLineArrow(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedLineCircle(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineCircleTessellated(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineHalfCircle(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineSquare(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedLineBox(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedLineSphere(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineCone(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedLineHalfSphere(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineCylinder(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedLineLocator(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedLineCamera(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidArrow(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidCircle(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedSolidSquare(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidBox(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidSphere(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedSolidSphere(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, float *, unsigned __int64);
    static void SetupIndexedSolidCone(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidCone(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, float *);
    static void SetupIndexedSolidPyramid(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static void SetupIndexedSolidHalfSphere(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedSolidCylinder(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *, unsigned __int64);
    static void SetupIndexedSolidLocator(unsigned short &, unsigned short &, ::NRadEngine::C3Vector *, unsigned short *);
    static unsigned __int64 NumIndicesForLineCircle(unsigned __int64);
    static unsigned __int64 NumIndicesForLineCircleTessellated(unsigned __int64);
    static unsigned __int64 NumIndicesForLineHalfCircle(unsigned __int64);
    static unsigned __int64 NumIndicesForSolidCircle(unsigned __int64);
    static unsigned __int64 NumVerticesForLineCircle(unsigned __int64);
    static unsigned __int64 NumVerticesForLineCircleTessellated(unsigned __int64);
    static unsigned __int64 NumVerticesForLineHalfCircle(unsigned __int64);
    static unsigned __int64 NumVerticesForSolidCircle(unsigned __int64);
    static unsigned __int64 NumIndicesForLineSphere(unsigned __int64);
    static unsigned __int64 NumIndicesForSolidSphere(unsigned __int64);
    static unsigned __int64 NumVerticesForLineSphere(unsigned __int64);
    static unsigned __int64 NumVerticesForSolidSphere(unsigned __int64);
    static unsigned __int64 NumIndicesForLineHalfSphere(unsigned __int64);
    static unsigned __int64 NumIndicesForSolidHalfSphere(unsigned __int64);
    static unsigned __int64 NumVerticesForHalfSphere(unsigned __int64);
    static unsigned __int64 NumIndicesForLineCylinder(unsigned __int64);
    static unsigned __int64 NumIndicesForSolidCylinder(unsigned __int64);
    static unsigned __int64 NumVerticesForLineCylinder(unsigned __int64);
    static unsigned __int64 NumVerticesForSolidCylinder(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGShape) == 1, "sizeof NRadEngine::CGShape");
