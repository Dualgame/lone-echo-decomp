#include "presence/cpresencefactory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/clinkedlist.h"

namespace NRadEngine {
CFactoryBase *CPresenceFactory::FindFactory(CSymbol64 factorycategory, CSymbol64 factoryidentity, CSymbol64 category, CSymbol64 identity, unsigned __int64 &catidx,
                                            unsigned __int64 &identidx)
{
    CFactoryCategory *factorycat;
    if (categories.FindKey(category, catidx)) {
        factorycat = static_cast<CFactoryCategory *>(categories.GetKey(catidx));
    } else {
        factorycat = RAD_NEW(CFactoryCategory)(CFactoryCategory::DefaultInit());
        categories.AddKeyByIndex(category, factorycat, catidx);
    }
    CFactoryList *factorylist;
    if (factorycat->identities.FindKey(identity, identidx)) {
        factorylist = prcast_<CFactoryList>(factorycat->identities.GetKey(identidx));
    } else {
        factorylist = RAD_NEW(CFactoryList)();
        factorycat->identities.AddKeyByIndex(identity, factorylist, identidx);
    }
    CFactoryBase *curr = factorylist->list.Head();
    while (curr) {
        if (curr->Category() == factorycategory && curr->Identity() == factoryidentity)
            break;
        curr = curr->Next();
    }
    return curr;
}
}

namespace NRadEngine {
void CPresenceFactory::InstallFactory(CFactoryBase *factory, unsigned __int64 catidx, unsigned __int64 identidx) {
    RAD_ASSERT(factory != 0);
    RAD_ASSERT(catidx < categories.Used());
    CFactoryCategory *factorycat = static_cast<CFactoryCategory *>(categories.GetKey(catidx));
    RAD_ASSERT(identidx < factorycat->identities.Used());
    CFactoryList *factorylist = prcast_<CFactoryList>(factorycat->identities.GetKey(identidx));
    CFactoryBase *curr = factorylist->list.Head();
    while (curr != 0) {
        if (factory->IsA(curr->Category(), curr->Identity()))
            break;
        curr = curr->Next();
    }
    RAD_ASSERT(curr == 0 || factory->Category() != curr->Category() || factory->Identity() != curr->Identity());
    if (curr == 0)
        factorylist->list.InsertAtEnd(factory);
    else
        factorylist->list.InsertBefore(factory, curr);
}
}

namespace NRadEngine {
void CPresenceFactory::UninstallFactory(CFactoryBase *factory, CSymbol64 category, CSymbol64 identity) {
    RAD_ASSERT(factory != 0);
    RAD_ASSERT(factory->References() == 0);
    unsigned __int64 catidx;
    if (!categories.FindKey(category, catidx))
        return;
    CFactoryCategory *factorycat = prcast_<CFactoryCategory>(categories.GetKey(catidx));
    RAD_ASSERT(factorycat != 0);
    unsigned __int64 identidx;
    if (!factorycat->identities.FindKey(identity, identidx))
        return;
    CFactoryList *factorylist = prcast_<CFactoryList>(factorycat->identities.GetKey(identidx));
    RAD_ASSERT(&factorylist->list == factory->Root());
    RAD_DELETE(factory);
    if (!factorylist->list.Head())
        factorycat->identities.RemoveKeyByIndex(identidx);
    if (!factorycat->identities.Used())
        categories.RemoveKeyByIndex(catidx);
}
}
#include "presence/cpresencefactory.h"
namespace NRadEngine {
void CPresenceFactory::Purge() {
    unsigned __int64 numcategories = categories.Used();
    for (unsigned __int64 i = 0; i < numcategories; ++i) {
        CFactoryCategory *category = prcast_<CFactoryCategory>(categories.GetKey(i));
        RAD_ASSERT(category != nullptr);
        unsigned __int64 numidents = category->identities.Used();
        for (unsigned __int64 j = 0; j < numidents; ++j) {
            CFactoryList *factorylist = prcast_<CFactoryList>(category->identities.GetKey(j));
            while (factorylist->list.Head())
                RAD_DELETE(factorylist->list.Head());
        }
        category->identities.RemoveAllKeys(0);
    }
    categories.RemoveAllKeys(0);
}
}

namespace NRadEngine {
CFactoryBase *CPresenceFactory::FindFactory(CSymbol64 factorycategory, CSymbol64 factoryidentity) {
    CFactoryCategory *category = FindCategory(factorycategory);
    RAD_ASSERT(category != 0);
    return category->FindFactory(factoryidentity);
}
CPresence *CPresenceFactory::CreateInstance(CSymbol64 category, CSymbol64 identity, CPresenceInit *data) {
    CFactoryBase *factory = FindFactory(category, identity);
    if (factory == nullptr)
        return nullptr;
    return factory->CreateInstance(data);
}
}
