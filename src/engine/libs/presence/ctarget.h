#pragma once

#include "presence/cpresencetagged.h"
#include <stddef.h>
namespace NRadEngine { class CPresenceTagged; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine {
class CTarget {
public:
    unsigned int tag;
    unsigned int btag;
    CTarget(const ::NRadEngine::CPresenceTagged * = 0);
    unsigned int Tag() const;
    unsigned int BirthTag() const;
    void SetTarget(const ::NRadEngine::CPresenceTagged *);
    const ::NRadEngine::CPresenceTagged * Target() const;
    ::NRadEngine::CPresenceTagged * Target_() const;
    __int64 Compare(const ::NRadEngine::CTarget &) const;
    unsigned int operator==(const ::NRadEngine::CTarget &) const;
    unsigned int operator!=(const ::NRadEngine::CTarget &) const;
};
}
static_assert(sizeof(::NRadEngine::CTarget) == 8, "sizeof NRadEngine::CTarget");
static_assert(offsetof(::NRadEngine::CTarget, tag) == 0, "offsetof NRadEngine::CTarget::tag");
static_assert(offsetof(::NRadEngine::CTarget, btag) == 4, "offsetof NRadEngine::CTarget::btag");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {

inline CTarget::CTarget(const CPresenceTagged *t) { SetTarget(t); }
inline void CTarget::SetTarget(const CPresenceTagged *t) {
    if (t) {
        tag = t->Tag();
        btag = t->BirthTag();
    } else {
        tag = 0xffffffff;
        btag = 0xffffffff;
    }
}
inline CPresenceTagged *CTarget::Target_() const {
    RAD_ASSERT(tag == (unsigned int)-1 || btag != (unsigned int)-1);
    return tag != 0xffffffff ? CPresenceTagged::TagsToPresence(tag, btag) : 0;
}

}

namespace NRadEngine { inline unsigned int CTarget::operator==(const CTarget &t) const { return tag == t.tag && btag == t.btag; } }
