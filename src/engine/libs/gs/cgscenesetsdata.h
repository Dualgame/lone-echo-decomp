#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSceneSetMaskData; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SSceneSetMask; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGSceneSetsData; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SSceneSetMaskData {
public:
    unsigned __int64 data[4];
    void SetBit(unsigned __int64);
    void ClearBit(unsigned __int64);
    void SetMask(const ::NRadEngine::SSceneSetMaskData &) __restrict;
    void ClearMask(const ::NRadEngine::SSceneSetMaskData &) __restrict;
    void SetAll();
    void ClearAll();
    unsigned int GetBit(unsigned __int64) const;
    SSceneSetMaskData();
    SSceneSetMaskData(const ::NRadEngine::SSceneSetMaskData &);
    ::NRadEngine::SSceneSetMaskData & operator=(const ::NRadEngine::SSceneSetMaskData &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSceneSetMaskData) == 32, "sizeof NRadEngine::SSceneSetMaskData");
static_assert(offsetof(::NRadEngine::SSceneSetMaskData, data) == 0, "offsetof NRadEngine::SSceneSetMaskData::data");
namespace NRadEngine {
struct SSceneSetMask {
public:
    ::NRadEngine::SSceneSetMaskData mask;
    unsigned __int64 mincount = 0;
    unsigned int IsEnabled() const;
    unsigned int IsSetActive(const ::NRadEngine::SSceneSetMaskData &) const;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSceneSetMask) == 40, "sizeof NRadEngine::SSceneSetMask");
static_assert(offsetof(::NRadEngine::SSceneSetMask, mask) == 0, "offsetof NRadEngine::SSceneSetMask::mask");
static_assert(offsetof(::NRadEngine::SSceneSetMask, mincount) == 32, "offsetof NRadEngine::SSceneSetMask::mincount");
namespace NRadEngine {
class CActiveSceneSets {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::SSceneSetMaskData> activemasks;
    void Initialize(unsigned int);
    void Shutdown();
    unsigned int IsActive(const ::NRadEngine::SSceneSetMask &) const;
    unsigned int IsActiveInViewport(const ::NRadEngine::SSceneSetMask &, unsigned int) const;
    unsigned int IsActiveInViewports(const ::NRadEngine::SSceneSetMask &, unsigned int) const;
    unsigned int IsSetActive(unsigned int) const;
    unsigned int IsSetActiveInViewport(unsigned int, unsigned int) const;
    unsigned int IsSetActiveInViewports(unsigned int, unsigned int) const;
    unsigned int GetActiveViewportMask(const ::NRadEngine::SSceneSetMask &) const;
    unsigned int GetActiveViewportMask(unsigned int) const;
    void SetAll();
    void ClearAll();
    unsigned int NumMasks() const;
    ::NRadEngine::SSceneSetMaskData & Mask(unsigned int);
    const ::NRadEngine::SSceneSetMaskData & Mask(unsigned int) const;
    ::NRadEngine::CSimpleTable<::NRadEngine::SSceneSetMaskData> & ActiveMasks();
};
}
static_assert(sizeof(::NRadEngine::CActiveSceneSets) == 32, "sizeof NRadEngine::CActiveSceneSets");
static_assert(offsetof(::NRadEngine::CActiveSceneSets, activemasks) == 0, "offsetof NRadEngine::CActiveSceneSets::activemasks");
namespace NRadEngine {
class CGSceneSetsData {
public:
    struct SSet;
    struct SGroup;
    ::NRadEngine::CTable<::NRadEngine::CGSceneSetsData::SSet> sets;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> setnames;
    ::NRadEngine::CTable<::NRadEngine::CGSceneSetsData::SGroup> groups;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> groupnames;
private:
    int AddSetsInternal(unsigned int, unsigned int, unsigned int &);
    int SetDataInternal(::NRadEngine::CSymbol64, unsigned int, unsigned int);
public:
    CGSceneSetsData();
    ::NRadEngine::CGSceneSetsData & operator=(const ::NRadEngine::CGSceneSetsData &);
    int AddSet(::NRadEngine::CSymbol64, unsigned int);
    int AddGroup(::NRadEngine::CSymbol64, unsigned int, unsigned int &);
    int SetGroupSetData(::NRadEngine::CSymbol64, unsigned int, unsigned int, unsigned int);
    unsigned int LookupSet(::NRadEngine::CSymbol64) const;
    unsigned int LookupSet(unsigned int, unsigned int) const;
    unsigned int LookupGroup(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CGSceneSetsData::SSet & Set(unsigned int) const;
    const ::NRadEngine::CGSceneSetsData::SGroup & Group(unsigned int) const;
    unsigned __int64 NumSets() const;
    unsigned __int64 NumSets(unsigned int) const;
    unsigned __int64 NumGroups() const;
    void ActivateSet(unsigned int, unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void ActivateSet(unsigned int, unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void ActivateSetInGroup(unsigned int, unsigned int, unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void ActivateSetInGroup(unsigned int, unsigned int, unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateSet(unsigned int, unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateSet(unsigned int, unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateSetInGroup(unsigned int, unsigned int, unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateSetInGroup(unsigned int, unsigned int, unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void ActivateGroup(unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void ActivateGroup(unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateGroup(unsigned int, ::NRadEngine::SSceneSetMaskData &, const ::NRadEngine::SSceneSetMaskData *) const;
    void DeactivateGroup(unsigned int, ::NRadEngine::CActiveSceneSets &, unsigned int, const ::NRadEngine::SSceneSetMaskData *) const;
    void Reset();
    void Detach();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CGSceneSetsData) == 240, "sizeof NRadEngine::CGSceneSetsData");
static_assert(offsetof(::NRadEngine::CGSceneSetsData, sets) == 0, "offsetof NRadEngine::CGSceneSetsData::sets");
static_assert(offsetof(::NRadEngine::CGSceneSetsData, setnames) == 56, "offsetof NRadEngine::CGSceneSetsData::setnames");
static_assert(offsetof(::NRadEngine::CGSceneSetsData, groups) == 120, "offsetof NRadEngine::CGSceneSetsData::groups");
static_assert(offsetof(::NRadEngine::CGSceneSetsData, groupnames) == 176, "offsetof NRadEngine::CGSceneSetsData::groupnames");
struct NRadEngine::CGSceneSetsData::SGroup {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int start = 0;
    unsigned int count = 0;
    ::NRadEngine::SSceneSetMaskData mask;
    int Serialize(::NRadEngine::CSerializer &);
};
static_assert(sizeof(::NRadEngine::CGSceneSetsData::SGroup) == 48, "sizeof NRadEngine::CGSceneSetsData::SGroup");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SGroup, name) == 0, "offsetof NRadEngine::CGSceneSetsData::SGroup::name");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SGroup, start) == 8, "offsetof NRadEngine::CGSceneSetsData::SGroup::start");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SGroup, count) == 12, "offsetof NRadEngine::CGSceneSetsData::SGroup::count");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SGroup, mask) == 16, "offsetof NRadEngine::CGSceneSetsData::SGroup::mask");
struct NRadEngine::CGSceneSetsData::SSet {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int group = 0xffffffff;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    int Serialize(::NRadEngine::CSerializer &);
};
static_assert(sizeof(::NRadEngine::CGSceneSetsData::SSet) == 16, "sizeof NRadEngine::CGSceneSetsData::SSet");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SSet, name) == 0, "offsetof NRadEngine::CGSceneSetsData::SSet::name");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SSet, group) == 8, "offsetof NRadEngine::CGSceneSetsData::SSet::group");
static_assert(offsetof(::NRadEngine::CGSceneSetsData::SSet, flags) == 12, "offsetof NRadEngine::CGSceneSetsData::SSet::flags");
namespace NRadEngine {
inline unsigned int SSceneSetMaskData::GetBit(unsigned __int64 bit) const {
    const unsigned __int64 majoridx = bit / 64;
    const unsigned __int64 minoridx = bit % 64;
    return (data[majoridx] & ((unsigned __int64)1 << minoridx)) ? 1 : 0;
}
}
namespace NRadEngine {
inline SSceneSetMaskData::SSceneSetMaskData() { data[0] = 0; data[1] = 0; data[2] = 0; data[3] = 0; }
}
namespace NRadEngine {
inline unsigned int CActiveSceneSets::IsSetActiveInViewport(unsigned int setidx, unsigned int viewport) const {
    return activemasks[viewport].GetBit(setidx);
}
}

namespace NRadEngine {
inline unsigned int CActiveSceneSets::IsSetActiveInViewports(unsigned int setidx, unsigned int vpmask) const
{
    unsigned __int64 bit = 1;
    for (unsigned __int64 i = 0; i < activemasks.Used(); ++i, bit <<= 1) {
        if (bit & vpmask) {
            if (IsSetActiveInViewport(setidx, i)) {
                return 1;
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
void ClearMaskLocked(SSceneSetMaskData &, const SSceneSetMaskData &, const SSceneSetMaskData *);

static unsigned int ActiveMaskCount(const CActiveSceneSets &activesets) { return activesets.activemasks.n; }

inline void CGSceneSetsData::ActivateSet(unsigned int index, unsigned int exclusive, CActiveSceneSets &activesets, unsigned int vpmask, const SSceneSetMaskData *locked) const
{
    RAD_ASSERT(index < sets.Used());
    if (vpmask == 0 || (locked && locked->GetBit(index)))
        return;
    const SGroup *group = 0;
    if (exclusive && sets[index].group != (unsigned int)-1)
        group = &groups[sets[index].group];
    for (unsigned int i = 0, bit = 1; i < activesets.NumMasks(); ++i, bit <<= 1) {
        if (!(vpmask & bit))
            continue;
        SSceneSetMaskData &mask = activesets.Mask(i);
        if (group)
            ClearMaskLocked(mask, group->mask, locked);
        mask.SetBit(index);
    }
}
}

namespace NRadEngine {
void SetMaskLocked(SSceneSetMaskData &mask, const SSceneSetMaskData &setmask, const SSceneSetMaskData *locked);

inline void CGSceneSetsData::DeactivateSet(unsigned int index, unsigned int exclusive, CActiveSceneSets &activesets, unsigned int vpmask, const SSceneSetMaskData *locked) const
{
    RAD_ASSERT(index < sets.Used());
    if (!vpmask)
        return;
    if (locked && locked->GetBit(index))
        return;

    const SGroup *group = 0;
    if (exclusive)
    {
        unsigned int groupindex = sets[index].group;
        if (groupindex != (unsigned int)-1)
            group = &groups[groupindex];
    }

    for (unsigned int i = 0, bit = 1; i < (unsigned int)activesets.activemasks.n; ++i, bit <<= 1)
    {
        if (!(vpmask & bit))
            continue;
        SSceneSetMaskData &mask = activesets.Mask(i);
        if (group)
            SetMaskLocked(mask, group->mask, locked);
        mask.ClearBit(index);
    }
}
}

inline void NRadEngine::SSceneSetMaskData::SetBit(unsigned __int64 bit)
{
    const unsigned __int64 majoridx = bit / 64;
    const unsigned __int64 minoridx = bit % 64;
    data[majoridx] |= 1ull << minoridx;
}

inline void NRadEngine::SSceneSetMaskData::ClearBit(unsigned __int64 bit)
{
    const unsigned __int64 majoridx = bit / 64;
    const unsigned __int64 minoridx = bit % 64;
    data[majoridx] &= ~(1ull << minoridx);
}

#include "engine/libs/essentials/safecast.h"
#include "engine/libs/containers/csimpletable.h"
namespace NRadEngine {
inline void SSceneSetMaskData::ClearAll() { for (unsigned __int64 i = 0; i < 4; ++i) data[i] = 0; }
inline void SSceneSetMaskData::SetAll() { for (unsigned __int64 i = 0; i < 4; ++i) data[i] = STypeTraits<unsigned __int64>::NeverIndex(); }
inline void CActiveSceneSets::ClearAll() { for (SSceneSetMaskData &mask : activemasks) mask.ClearAll(); }
inline void CActiveSceneSets::SetAll() { for (SSceneSetMaskData &mask : activemasks) mask.SetAll(); }
}

inline NRadEngine::CSimpleTable<NRadEngine::SSceneSetMaskData> &NRadEngine::CActiveSceneSets::ActiveMasks() { return activemasks; }

#include "engine/libs/essentials/utils.h"
namespace NRadEngine {
inline SSceneSetMaskData::SSceneSetMaskData(const SSceneSetMaskData &rhs)
{
    for (unsigned __int64 i = 0; i < 4; ++i)
        data[i] = rhs.data[i];
}
inline SSceneSetMaskData &SSceneSetMaskData::operator=(const SSceneSetMaskData &rhs)
{
    for (unsigned __int64 i = 0; i < 4; ++i)
        data[i] = rhs.data[i];
    return *this;
}
inline unsigned int SSceneSetMask::IsEnabled() const { return mincount > 0 ? 1 : 0; }
inline unsigned int SSceneSetMask::IsSetActive(const SSceneSetMaskData &activesets) const
{
    if (mincount == 0)
        return 0;
    const unsigned __int64 *maskdata = mask.data;
    const unsigned __int64 *activedata = activesets.data;
    if (mincount > 1) {
        unsigned __int64 setsactive = 0;
        for (unsigned __int64 i = 0; i < 4; ++i)
            setsactive += HowManyBitsSet(maskdata[i] & activedata[i]);
        return setsactive >= mincount ? 1 : 0;
    }
    for (unsigned __int64 i = 0; i < 4; ++i) {
        if ((maskdata[i] & activedata[i]) > 0)
            return 1;
    }
    return 0;
}
inline const CGSceneSetsData::SGroup &CGSceneSetsData::Group(unsigned int index) const { RAD_ASSERT(index < groups.Used()); return groups[index]; }
inline const CGSceneSetsData::SSet &CGSceneSetsData::Set(unsigned int index) const { return sets[index]; }
inline unsigned __int64 CGSceneSetsData::NumSets() const { return sets.Used(); }
}

namespace NRadEngine {
inline void CGSceneSetsData::ActivateGroup(unsigned int index, CActiveSceneSets &activesets, unsigned int vpmask, const SSceneSetMaskData *locked) const
{
    const SGroup &group = Group(index);
    for (unsigned int i = 0, bit = 1; i < activesets.NumMasks(); ++i, bit <<= 1) {
        if ((bit & vpmask) == 0)
            continue;
        SetMaskLocked(activesets.Mask(i), group.mask, locked);
    }
}
inline void CGSceneSetsData::DeactivateGroup(unsigned int index, CActiveSceneSets &activesets, unsigned int vpmask, const SSceneSetMaskData *locked) const
{
    const SGroup &group = Group(index);
    for (unsigned int i = 0, bit = 1; i < activesets.NumMasks(); ++i, bit <<= 1) {
        if ((bit & vpmask) == 0)
            continue;
        ClearMaskLocked(activesets.Mask(i), group.mask, locked);
    }
}
}

inline unsigned int NRadEngine::CActiveSceneSets::IsActive(const SSceneSetMask &mask) const { return IsActiveInViewports(mask, 0xffffffff); }

namespace NRadEngine {
inline unsigned int CActiveSceneSets::IsActiveInViewports(const SSceneSetMask &sets, unsigned int viewports) const
{
    for (unsigned __int64 i = 0, bit = 1; i < activemasks.Used(); ++i, bit <<= 1) {
        if ((bit & viewports) && IsActiveInViewport(sets, (unsigned int)i))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
inline unsigned int CActiveSceneSets::GetActiveViewportMask(const SSceneSetMask &sets) const
{
    unsigned int ret = 0;
    for (unsigned __int64 i = 0; i < activemasks.Used(); ++i) {
        if (IsActiveInViewport(sets, (unsigned int)i))
            ret |= 1 << i;
    }
    return ret;
}
}

namespace NRadEngine {
inline unsigned int CActiveSceneSets::IsActiveInViewport(const SSceneSetMask &sets, unsigned int viewport) const
{
    RAD_ASSERT(viewport < activemasks.Used());
    return sets.IsSetActive(activemasks[viewport]);
}
}

namespace NRadEngine {
inline void SSceneSetMaskData::SetMask(const SSceneSetMaskData &o) __restrict {
    for (unsigned __int64 i = 0; i < 4; i++)
        data[i] |= o.data[i];
}
inline void SSceneSetMaskData::ClearMask(const SSceneSetMaskData &o) __restrict {
    for (unsigned __int64 i = 0; i < 4; i++)
        data[i] &= ~o.data[i];
}

inline void SetMaskLocked(SSceneSetMaskData &mask, const SSceneSetMaskData &setmask, const SSceneSetMaskData *locked) {
    if (locked) {
        SSceneSetMaskData unlocked(setmask);
        unlocked.ClearMask(*locked);
        mask.SetMask(unlocked);
    } else {
        mask.SetMask(setmask);
    }
}

inline void ClearMaskLocked(SSceneSetMaskData &mask, const SSceneSetMaskData &clearmask, const SSceneSetMaskData *locked) {
    if (locked) {
        SSceneSetMaskData unlocked(clearmask);
        unlocked.ClearMask(*locked);
        mask.ClearMask(unlocked);
    } else {
        mask.ClearMask(clearmask);
    }
}
}

namespace NRadEngine {
inline void CActiveSceneSets::Initialize(unsigned int maxviewports) { activemasks.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr()); }
}

namespace NRadEngine {
inline unsigned int CActiveSceneSets::GetActiveViewportMask(unsigned int setidx) const {
    unsigned int mask = 0;
    for (unsigned __int64 i = 0; i < activemasks.Used(); ++i) {
        if (IsSetActiveInViewport(setidx, (unsigned int)i))
            mask |= 1 << i;
    }
    return mask;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGSceneSetsData::CGSceneSetsData() {}

inline ::NRadEngine::SSceneSetMaskData & NRadEngine::CActiveSceneSets::Mask(unsigned int a0) { return activemasks[a0]; }
inline unsigned int NRadEngine::CActiveSceneSets::NumMasks() const { return activemasks.Used(); }
inline void NRadEngine::CActiveSceneSets::Shutdown() { activemasks.Reset(0); }
inline unsigned __int64 NRadEngine::CGSceneSetsData::NumGroups() const { return groups.Used(); }

namespace NRadEngine {
inline unsigned int CGSceneSetsData::LookupSet(CSymbol64 name) const
{
    unsigned __int64 idx;
    if (setnames.FindKey(name, idx))
        return setnames.GetValue(idx);
    return 0xffffffff;
}
}
namespace NRadEngine {
inline unsigned int CGSceneSetsData::LookupGroup(CSymbol64 name) const
{
    unsigned __int64 idx;
    if (groupnames.FindKey(name, idx))
        return groupnames.GetValue(idx);
    return (unsigned int)-1;
}
}
