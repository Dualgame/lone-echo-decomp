#pragma once
#include "numerics/c3vector.h"

namespace NRadEngine {

class CBox;
class CTransfQ;

class CRay {
public:
    C3Vector origin;
    C3Vector dir;
    CRay(const C3Vector &o = C3Vector(), const C3Vector &d = C3Vector()) : origin(o), dir(d) {}
    void To(C3Vector &from, C3Vector &to) const { from = origin; to = origin + dir; }
    void From(const C3Vector &from, const C3Vector &to) { origin = from; dir = to - from; }
    void FromN(const C3Vector &from, const C3Vector &to) { From(from, to); dir.Normalize(); }
    unsigned int Intersects(const CBox &, float &, float &) const;
    C3Vector At(float t) const { return origin + dir * t; }
    CRay Transform(const CTransfQ &) const;
};

}
