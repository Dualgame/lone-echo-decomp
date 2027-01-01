#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/ctarget.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { struct STransitionParms; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine {
class CAttachment {
public:
    ::NRadEngine::CTarget childtree;
    unsigned int hasresumecache;
    ::NRadEngine::SPad<4> padding;
    unsigned __int64 changetag;
    void (* onattachcb)(void *, ::NRadEngine::CAnimTree *);
    void *onattachctxt;
    CAttachment();
    ~CAttachment();
    void Set(::NRadEngine::CTarget);
    void TransitionTo(::NRadEngine::CTarget, const ::NRadEngine::STransitionParms &, ::NRadEngine::CAnimSampleMask *, ::NRadEngine::CTarget);
    ::NRadEngine::CTarget Detach();
    ::NRadEngine::CTarget GetAttachment() const;
    ::NRadEngine::CAnimTree * GetTree() const;
    unsigned __int64 ChangeTag() const;
    unsigned int HasResumeCache() const;
    void SetHasResumeCache(unsigned int);
    void SetOnAttachCb(void (*)(void *, ::NRadEngine::CAnimTree *), void *);
    void ClearOnAttachCb();
    void IncChangeTag();
};
}
static_assert(sizeof(::NRadEngine::CAttachment) == 40, "sizeof NRadEngine::CAttachment");
static_assert(offsetof(::NRadEngine::CAttachment, childtree) == 0, "offsetof NRadEngine::CAttachment::childtree");
static_assert(offsetof(::NRadEngine::CAttachment, hasresumecache) == 8, "offsetof NRadEngine::CAttachment::hasresumecache");
static_assert(offsetof(::NRadEngine::CAttachment, padding) == 12, "offsetof NRadEngine::CAttachment::padding");
static_assert(offsetof(::NRadEngine::CAttachment, changetag) == 16, "offsetof NRadEngine::CAttachment::changetag");
static_assert(offsetof(::NRadEngine::CAttachment, onattachcb) == 24, "offsetof NRadEngine::CAttachment::onattachcb");
static_assert(offsetof(::NRadEngine::CAttachment, onattachctxt) == 32, "offsetof NRadEngine::CAttachment::onattachctxt");

namespace NRadEngine { inline void CAttachment::IncChangeTag() { changetag = changetag == (unsigned __int64)-1 ? 0 : changetag + 1; } }

inline unsigned __int64 NRadEngine::CAttachment::ChangeTag() const { return changetag; }
inline ::NRadEngine::CTarget NRadEngine::CAttachment::GetAttachment() const { return childtree; }
inline unsigned int NRadEngine::CAttachment::HasResumeCache() const { return hasresumecache; }
inline void NRadEngine::CAttachment::SetHasResumeCache(unsigned int a0) { hasresumecache = a0; }
