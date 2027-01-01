#pragma once
namespace NRadEngine {
class CiRange {
protected:
    int _rnd(int) const;
public:
    int l;
    int h;
    CiRange(int);
    CiRange(int, int);
    void Get(int &, int &) const;
    void Set(int, int);
    int Low() const;
    int High() const;
    ::NRadEngine::CiRange & operator+=(const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange & operator-=(const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange & operator*=(const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange & operator/=(const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange operator-() const;
    unsigned int Empty() const;
    unsigned int NotEmpty() const;
    unsigned int Invalid() const;
    unsigned int NotInvalid() const;
    unsigned int Encloses(const ::NRadEngine::CiRange &) const;
    unsigned int Contains(const ::NRadEngine::CiRange &) const;
    unsigned int InClosedRange(int) const;
    unsigned int InOpenRange(int) const;
    int Magnitude() const;
    int Center() const;
    void Center(const ::NRadEngine::CiRange &);
    void Stretch(int);
    void Offset(int);
    void AlignLow(const ::NRadEngine::CiRange &);
    void AlignHigh(const ::NRadEngine::CiRange &);
    int ClampClosed(int) const;
    int ClampOpen(int) const;
    static ::NRadEngine::CiRange Intersection(const ::NRadEngine::CiRange &, const ::NRadEngine::CiRange &);
    static ::NRadEngine::CiRange Union(const ::NRadEngine::CiRange &, const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange Intersect(const ::NRadEngine::CiRange &);
    ::NRadEngine::CiRange Unite(const ::NRadEngine::CiRange &);
    int Value() const;
    static unsigned int InRange(int, int, int);
};
static_assert(sizeof(::NRadEngine::CiRange) == 8, "sizeof NRadEngine::CiRange");
}
namespace NRadEngine {
inline int CiRange::Low() const { return l; }
}

namespace NRadEngine {
inline int CiRange::Magnitude() const { return h - l; }
}
namespace NRadEngine {
inline CiRange::CiRange(int low, int high) : l(low), h(high) {}
}

inline int NRadEngine::CiRange::High() const { return h; }
