#pragma once
#include "components/sactor.h"
#include "essentials/csymbol.h"

namespace NRadEngine {

struct SComponentID {
    SActor actor;
    CSymbol64 componentname;
    SComponentID() : componentname(kEmptySymbol) {}
    SComponentID(SActor a, CSymbol64 n) : actor(a), componentname(n) {}
    static __int64 Compare(const SComponentID &a, const SComponentID &b) {
        __int64 r = CompareSimpleTypes<SActor, SActor>::Compare(a.actor, b.actor);
        if (r == 0)
            r = CompareSimpleTypes<CSymbol64, CSymbol64>::Compare(a.componentname, b.componentname);
        return r;
    }
    unsigned int operator==(const SComponentID &o) const { return Compare(*this, o) == 0; }
    unsigned int operator!=(const SComponentID &o) const { return Compare(*this, o) != 0; }
    unsigned int operator>(const SComponentID &o) const { return Compare(*this, o) > 0; }
    unsigned int operator>=(const SComponentID &o) const { return Compare(*this, o) >= 0; }
    unsigned int operator<(const SComponentID &o) const { return Compare(*this, o) < 0; }
    unsigned int operator<=(const SComponentID &o) const { return Compare(*this, o) <= 0; }
};
static_assert(sizeof(::NRadEngine::SComponentID) == 16, "sizeof NRadEngine::SComponentID");

}
