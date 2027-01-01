#pragma once
#include "essentials/csymbol64.h"
#include "containers/clinkedlist.h"
#include "essentials/cmemorycontext.h"

namespace NRadEngine {

class CAllocator;
class CEvent;
class CEventParms;

class CPresenceInit {
public:
    CSymbol64 category;
    CSymbol64 identity;
    CPresenceInit(CSymbol64 c, CSymbol64 i) : category(c), identity(i) {}
    virtual ~CPresenceInit() { RAD_ASSERT(initialized);}
    CSymbol64 Category() const { return category; }
    CSymbol64 Identity() const { return identity; }
    void SetCategory(CSymbol64 c) { category = c; }
    void SetIdentity(CSymbol64 i) { identity = i; }
    void SetInitialized() const {}
};
static_assert(sizeof(::NRadEngine::CPresenceInit) == 24, "sizeof NRadEngine::CPresenceInit");

class CPresence : public CLinkedNode<CPresence> {
public:
    CSymbol64 category;
    CSymbol64 identity;
    CAllocator *mspace;
protected:
    static CLinkedList<CPresence> deathl;
public:
    CPresence(const CPresenceInit &);
    virtual ~CPresence() { RAD_ASSERT(mspace == &CMemoryContext::Current());}
    static CSymbol64 Category_() { return RAD_SYM("CPresence"); }
    static CSymbol64 Identity_() { return RAD_SYM("CPresence"); }
    typedef CPresenceInit TInit;
    static const CPresenceInit &DefaultInit();
    CSymbol64 Category() const { return category; }
    CSymbol64 Identity() const { return identity; }
    CAllocator &Allocator() const { RAD_ASSERT(mspace != 0); return *mspace; }
    template <class T> unsigned int IsType() const { return IsA(T::Category_(), T::Identity_()); }
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) {
        return category == Category_() && identity == Identity_();
    }
    virtual unsigned int IsA(CSymbol64, CSymbol64) const;
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64) {
        category = kEmptySymbol;
        identity = kEmptySymbol;
    }
    virtual void ParentInfo(CSymbol64 &, CSymbol64 &, unsigned __int64) const;
    virtual void Condemn();
    virtual void Event(const CEvent &, const CEventParms &, CSymbol64);
    virtual void Notify(CSymbol64);
    static void ProcessDeathLists(unsigned __int64);
    static void ProcessDeathList(CAllocator *);
    static void StartProcessDeathLists(unsigned __int64);
    static void SyncProcessDeathLists();
};
static_assert(sizeof(::NRadEngine::CPresence) == 56, "sizeof NRadEngine::CPresence");

inline CPresence::CPresence(const CPresenceInit &init)
    : category(init.Category())
    , identity(init.Identity())
    , mspace(&CMemoryContext::Current())
{
    init.SetInitialized();
}

template <class T> T *prcast_(CPresence *p) {
    do {} while (0);
    return static_cast<T *>(p);
}

}

namespace NRadEngine {
inline void CPresence::Event(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &, ::NRadEngine::CSymbol64) {}
inline void CPresence::Notify(::NRadEngine::CSymbol64) {}
}

namespace NRadEngine {
inline unsigned int CPresence::IsA(CSymbol64 cat, CSymbol64 id) const { return cat == RAD_SYM("CPresence") && id == RAD_SYM("CPresence"); }
inline void CPresence::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
}
