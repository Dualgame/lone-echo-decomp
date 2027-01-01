#pragma once
#include "essentials/padding.h"
#include "essentials/utils.h"
#include "essentials/csymbol.h"

namespace NRadEngine {

struct SActor {
    unsigned short idx;
    unsigned short poolidx;
    unsigned short genidx;
    SPad<2> pad_;
    SActor(unsigned short i = 0xffff) : idx(i), poolidx(0xffff), genidx(0xffff) {}
    SActor(unsigned __int64 v) { *(unsigned __int64 *)this = v; }
    operator unsigned __int64() const { return *(const unsigned __int64 *)this; }
    static __int64 Compare(const SActor &a, const SActor &b) {
        __int64 r = CompareSimpleTypes<unsigned short, unsigned short>::Compare(a.idx, b.idx);
        if (r == 0) {
            r = CompareSimpleTypes<unsigned short, unsigned short>::Compare(a.poolidx, b.poolidx);
            if (r == 0)
                r = CompareSimpleTypes<unsigned short, unsigned short>::Compare(a.genidx, b.genidx);
        }
        return r;
    }
    unsigned int operator==(const SActor &o) const { return Compare(*this, o) == 0; }
    unsigned int operator!=(const SActor &o) const { return Compare(*this, o) != 0; }
    unsigned int operator>(const SActor &o) const { return Compare(*this, o) > 0; }
    unsigned int operator>=(const SActor &o) const { return Compare(*this, o) >= 0; }
    unsigned int operator<(const SActor &o) const { return Compare(*this, o) < 0; }
    unsigned int operator<=(const SActor &o) const { return Compare(*this, o) <= 0; }
    unsigned int Valid() const { return idx != 0xffff; }
    void Invalidate() { idx = poolidx = genidx = 0xffff; }
};
static_assert(sizeof(::NRadEngine::SActor) == 8, "sizeof NRadEngine::SActor");

}
namespace NRadEngine {
struct SActorGUID {
public:
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::SActor actor;
    SActorGUID(::NRadEngine::CSymbol64 = ::NRadEngine::kEmptySymbol, unsigned short = 0xffff);
    SActorGUID(::NRadEngine::CSymbol64, const ::NRadEngine::SActor &);
    SActorGUID(::NRadEngine::CSymbol64, unsigned __int64);
    static __int64 Compare(const ::NRadEngine::SActorGUID &, const ::NRadEngine::SActorGUID &);
    unsigned int operator==(const ::NRadEngine::SActorGUID &) const;
    unsigned int operator!=(const ::NRadEngine::SActorGUID &) const;
    unsigned int operator>(const ::NRadEngine::SActorGUID &) const;
    unsigned int operator>=(const ::NRadEngine::SActorGUID &) const;
    unsigned int operator<(const ::NRadEngine::SActorGUID &) const;
    unsigned int operator<=(const ::NRadEngine::SActorGUID &) const;
    unsigned int Valid() const;
    void Invalidate();
};
static_assert(sizeof(::NRadEngine::SActorGUID) == 16, "sizeof NRadEngine::SActorGUID");
}
namespace NRadEngine {
inline SActorGUID::SActorGUID(CSymbol64 gs, const SActor &a) : gamespace(gs), actor(a) {}
inline SActorGUID::SActorGUID(CSymbol64 gs, unsigned short idx) : gamespace(gs), actor(idx) {}
inline __int64 SActorGUID::Compare(const SActorGUID &a, const SActorGUID &b) {
    __int64 r = CompareSimpleTypes<CSymbol64, CSymbol64>::Compare(a.gamespace, b.gamespace);
    if (r == 0)
        r = SActor::Compare(a.actor, b.actor);
    return r;
}
inline unsigned int SActorGUID::operator==(const SActorGUID &rhs) const { return Compare(*this, rhs) == 0; }
inline void SActorGUID::Invalidate() { gamespace = kEmptySymbol; actor.Invalidate(); }
inline unsigned int SActorGUID::operator!=(const SActorGUID &rhs) const { return Compare(*this, rhs) != 0; }
inline unsigned int SActorGUID::Valid() const { return gamespace != kEmptySymbol && actor.Valid(); }
}
