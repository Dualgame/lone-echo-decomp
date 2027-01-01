#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CAnimTriggerInit; }
namespace NRadEngine { struct SAnimTrigger; }
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine {
class CAnimBindings {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CBlender *> blenders;
    ::NRadEngine::CAnimTriggerInit * animtriggerinit;
    ::NRadEngine::CTable<::NRadEngine::SAnimTrigger> animtriggers;
protected:
    unsigned int FindFirstAnimTriggerIdx(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64 &) const;
public:
    CAnimBindings();
    ~CAnimBindings();
    void RegisterBlender(::NRadEngine::CSymbol64, ::NRadEngine::CBlender *);
    void RegisterAnimTriggerInit(::NRadEngine::CAnimTriggerInit *);
    void RegisterAnimTrigger(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTrigger *);
    void UnregisterBlender(::NRadEngine::CSymbol64);
    void UnregisterAnimTriggerInit();
    void UnregisterAnimTrigger(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTrigger *);
    ::NRadEngine::CBlender * FindBlender(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CAnimTriggerInit * AnimTriggerInit() const;
    ::NRadEngine::CAnimTrigger * FindAnimTrigger(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    unsigned __int64 FindAllAnimTriggers(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::SAnimTrigger *> &, ::NRadEngine::CSymbol64) const;
    void SetMaxBlenders(unsigned __int64);
    void SetMaxAnimTriggers(unsigned __int64);
    void AdvanceTime(__int64);
};
}
static_assert(sizeof(::NRadEngine::CAnimBindings) == 128, "sizeof NRadEngine::CAnimBindings");
static_assert(offsetof(::NRadEngine::CAnimBindings, blenders) == 0, "offsetof NRadEngine::CAnimBindings::blenders");
static_assert(offsetof(::NRadEngine::CAnimBindings, animtriggerinit) == 64, "offsetof NRadEngine::CAnimBindings::animtriggerinit");
static_assert(offsetof(::NRadEngine::CAnimBindings, animtriggers) == 72, "offsetof NRadEngine::CAnimBindings::animtriggers");
namespace NRadEngine {
inline CAnimBindings::~CAnimBindings() {  }
}

namespace NRadEngine {
inline void CAnimBindings::SetMaxBlenders(unsigned __int64 maxblenders) {
    RAD_ASSERT(blenders.Allocated() == 0);
    blenders.Reset(0, maxblenders);
    blenders.SetExpansion(0);
}
inline void CAnimBindings::SetMaxAnimTriggers(unsigned __int64 maxanimtriggers) {
    RAD_ASSERT(animtriggers.Allocated() == 0);
    animtriggers.Reset(0, maxanimtriggers);
    animtriggers.SetExpansion(0);
}
}

namespace NRadEngine {
inline CBlender *CAnimBindings::FindBlender(CSymbol64 name) const {
    unsigned __int64 idx = 0;
    if (blenders.FindKey(name, idx))
        return blenders[idx].Value();
    return 0;
}
}

#include "engine/libs/animation/canimtrigger.h"
#include "engine/libs/animation/ctransitionmanager.h"
namespace NRadEngine {
inline __int64 SAnimTrigger::Compare(const SAnimTrigger &a, const CSymbol64 &b) {
    if ((__int64)a.name < (__int64)b)
        return -1;
    if ((__int64)a.name > (__int64)b)
        return 1;
    return 0;
}
inline unsigned int CAnimBindings::FindFirstAnimTriggerIdx(CSymbol64 name, CSymbol64 parentnode, unsigned __int64 &idx) const {
    if (!animtriggers.BinarySearch<SAnimTrigger, CSymbol64>(name, idx))
        return 0;
    while (idx > 0 && animtriggers[idx - 1].name == name)
        --idx;
    if (parentnode == kEmptySymbol)
        return 1;
    while (idx < animtriggers.Used() - 1 && animtriggers[idx].parentnode != parentnode)
        ++idx;
    if (idx >= animtriggers.Used() || animtriggers[idx].name != name)
        return 0;
    return 1;
}
inline CAnimTrigger *CAnimBindings::FindAnimTrigger(CSymbol64 name, CSymbol64 parentnode) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (FindFirstAnimTriggerIdx(name, parentnode, idx))
        return animtriggers[idx].trigger;
    return 0;
}
inline unsigned __int64 CAnimBindings::FindAllAnimTriggers(CSymbol64 name, CTable<SAnimTrigger *> &triggers, CSymbol64 parentnode) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (FindFirstAnimTriggerIdx(name, parentnode, idx)) {
        const unsigned __int64 used = animtriggers.Used();
        const unsigned __int64 start = triggers.Used();
        while (idx < used && animtriggers[idx].name == name && (parentnode == kEmptySymbol || animtriggers[idx].parentnode == parentnode))
            triggers.Grow(&animtriggers[idx++]);
        return triggers.Used() - start;
    }
    return 0;
}
inline void CAnimBindings::RegisterAnimTrigger(CSymbol64 name, CAnimTrigger *trigger) {
    unsigned __int64 idx = (unsigned __int64)-1;
    CSymbol64 parentnode = trigger->Anim()->ParentTree()->ParentNode();
    FindFirstAnimTriggerIdx(name, kEmptySymbol, idx);
    animtriggers.Insert(idx, SAnimTrigger(name, parentnode, trigger));
}
inline void CAnimBindings::UnregisterBlender(CSymbol64 name) {
    unsigned __int64 blenderidx = (unsigned __int64)-1;
    if (blenders.FindKey(name, blenderidx))
        blenders.RemoveKeyAt(blenderidx);
}
inline void CAnimBindings::UnregisterAnimTrigger(CSymbol64 name, CAnimTrigger *trigger) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (FindFirstAnimTriggerIdx(name, kEmptySymbol, idx)) {
        while (idx < animtriggers.Used() && animtriggers[idx].name == name) {
            if (animtriggers[idx].trigger == trigger)
                animtriggers.Remove(idx, 1);
            else
                ++idx;
        }
    }
}
}

namespace NRadEngine {
inline void CAnimBindings::RegisterBlender(CSymbol64 name, CBlender *blender) {
    unsigned __int64 idx = 0;
    if (blenders.FindKey(name, idx))
        blenders[idx].Value() = blender;
    else if (!blenders.Full())
        blenders.AddKeyAtIndex(name, blender, idx);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to register blender '%s' because we are now full (%llu).Stopping.", name.String(), blenders.Used()); } while (0);
}
}

#include "engine/libs/animation/cblender.h"
namespace NRadEngine {
inline void CAnimBindings::AdvanceTime(__int64 elapsed) {
    const unsigned __int64 used = blenders.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        CBlender *blender = blenders[i].Value();
        if (blender)
            blender->AdvanceUTime(elapsed);
    }
}
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/animation/canimtrigger.h"
#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CAnimBindings::CAnimBindings() : animtriggerinit(nullptr) {}

inline ::NRadEngine::CAnimTriggerInit * NRadEngine::CAnimBindings::AnimTriggerInit() const { return animtriggerinit; }
