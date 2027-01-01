#pragma once
#include "engine/libs/properties/cpropertylist.h"
#include "containers/cbitmap.h"
#include "containers/cmap.h"
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "essentials/csymbol64.h"

namespace NRadEngine {

template <class T0> class CMemParmsT;

struct SActorData {
    struct SResource {
        static const unsigned __int64 kDataVersion;
        CMap<CSymbol64, unsigned short> lookup;
        CMapXT<CSymbol64, CTableXT<unsigned short> > prefablookup;
        CTable<CSymbol64> nodeids;
        CTable<CSymbol64> names;
        CTable<CSymbol64> prefabids;
        CTable<CSymbol64> actorarchives;
        CTable<unsigned short> numpooled;
        CBitMap save;
        CBitMap disabled;
        CBitMap transferable;
        unsigned short ActorCount() const;
        unsigned short ActorID(CSymbol64) const;
        const char *DisplayName(unsigned short) const;
        const char *ShortDisplayName(unsigned short) const;
        void Setup(const CMemParmsT<unsigned __int64> &);
        void Reset();
        void Detach();
        void Optimize();
        void Append(const SResource &);
    template <class T0> int Inspect(T0 &);
    };
};

}
static_assert(sizeof(::NRadEngine::SActorData::SResource) == 528, "sizeof NRadEngine::SActorData::SResource");
static_assert(offsetof(::NRadEngine::SActorData::SResource, save) == 408, "offsetof NRadEngine::SActorData::SResource::save");
namespace NRadEngine {
inline unsigned short SActorData::SResource::ActorID(CSymbol64 nodeid) const {
    unsigned __int64 idx;
    if (lookup.FindKey(nodeid, idx))
        return lookup.GetValue(idx);
    return (unsigned short)-1;
}
}

#include "containers/containerinspectors.h"
#include "error/errormacros.h"
namespace NRadEngine {
inline void SActorData::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SActorData::SResource::Inspect(I &inspector) {
    RAD_INSPECT(lookup);
    RAD_INSPECT_TABLE(prefablookup, "prefablookup");
    RAD_INSPECT_TABLE(nodeids, "nodeids");
    RAD_INSPECT_TABLE(names, "names");
    RAD_INSPECT_TABLE(prefabids, "prefabids");
    RAD_INSPECT_TABLE(actorarchives, "actorarchives");
    RAD_INSPECT_TABLE(numpooled, "numpooled");
    RAD_INSPECT(save);
    RAD_INSPECT(disabled);
    RAD_INSPECT(transferable);
    return 0;
}
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
template <> inline int CContainerDetachInspector::Inspect(CMap<CSymbol64, unsigned short> &value, CSymbol64) { return InspectContainer(value); }
template <> inline int CContainerDetachInspector::Inspect(CMapXT<CSymbol64, CTableXT<unsigned short> > &value, CSymbol64) { return InspectContainer(value); }
}
namespace NRadEngine {
inline void SActorData::SResource::Reset() {
    CContainerResetInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine {
inline const char *SActorData::SResource::DisplayName(unsigned short idx) const {
    if (names[idx] != kEmptySymbol)
        return names[idx].String();
    if (nodeids[idx] != kEmptySymbol)
        return nodeids[idx].String();
    return "<unknown>";
}
}

#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
inline unsigned short SActorData::SResource::ActorCount() const { return uint16_(nodeids.Used()); }
}

namespace NRadEngine {
inline void SActorData::SResource::Setup(const CMemParmsT<unsigned __int64> &mp) {
    lookup.Setup(CMemParmsT<unsigned __int64>(mp.Prealloc() * 2, mp.ExpandF(), mp.Allocator()));
    prefablookup.Setup(CMemParmsT<unsigned __int64>(mp.Prealloc() * 2, mp.ExpandF(), mp.Allocator()), 0);
    nodeids.Setup(mp);
    names.Setup(mp);
    prefabids.Setup(mp);
    actorarchives.Setup(mp);
    numpooled.Setup(mp);
    save.Setup(mp);
    disabled.Setup(mp);
    transferable.Setup(mp);
}
}

#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/cmemorycontext.h"

namespace NRadEngine {
inline const char *SActorData::SResource::ShortDisplayName(unsigned short actorid) const {
    char sep[] = "~~";
    const char *displayname = DisplayName(actorid);
    unsigned __int64 idx;
    idx = CString(displayname, 0, CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())).LastIndexOf({sep, 0, CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())}, 1, (unsigned __int64)-1);
    if (idx == (unsigned __int64)-1)
        idx = 0;
    else
        idx += 2;
    return displayname + idx;
}
}

namespace NRadEngine {
inline void SActorData::SResource::Append(const SResource &other) {
    const unsigned short actorcount = ActorCount();
    for (unsigned __int64 i = 0, iused = other.lookup.Used(); i < iused; ++i) {
        const CSymbol64 &nodeid = other.lookup[i].identifier;
        const unsigned short &actoridx = other.lookup[i].value;
        unsigned __int64 idx;
        lookup.FindKey(nodeid, idx);
        lookup.AddKeyAtIndex(nodeid, (unsigned short)(actoridx + actorcount), idx);
    }
    for (unsigned __int64 i = 0, iused = other.prefablookup.Used(); i < iused; ++i) {
        CSymbol64 prefabid = other.prefablookup.GetKeyID(i);
        prefablookup.AddKeySorted(prefabid);
        unsigned __int64 idx = prefablookup.FindKey(prefabid);
        CTableXT<unsigned short> &prefabactors = prefablookup.GetValue(idx);
        CTableXT<unsigned short> &otherprefabactors = other.prefablookup.GetValue(i);
        for (unsigned __int64 j = 0, jused = otherprefabactors.Used(); j < jused; ++j)
            prefabactors.Grow((unsigned short)(otherprefabactors[j] + actorcount));
    }
    nodeids.Append(other.nodeids);
    names.Append(other.names);
    prefabids.Append(other.prefabids);
    actorarchives.Append(other.actorarchives);
    numpooled.Append(other.numpooled);
    save.Append(other.save);
    disabled.Append(other.disabled);
    transferable.Append(other.transferable);
}
}
