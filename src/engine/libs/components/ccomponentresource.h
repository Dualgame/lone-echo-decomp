#pragma once
#include "components/sactordata.h"
#include "components/sncacomponentdata.h"
#include "containers/ctablext.h"
#include "error/cerrmsg.h"
#include "essentials/csymbol64.h"
#include "io/cbinarystreaminspectorattach.h"
#include "resource/cresource.h"

#define RAD_CCOMPONENTRESOURCE_H_SRC RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\components/ccomponentresource.h"

namespace NRadEngine {

template <class CD, __int64 N> class CComponentResource : public CResource {
public:
    CTableXT<typename CD::SProperties> *data;
    static const unsigned __int64 kDataVersion;
    CComponentResource(const CPresenceInit &init) : CResource(init), data(0) {}
    virtual void Reset() {
        if (data) {
            data->Detach();
            data = 0;
        }
    }
    virtual int Load(SResourceLoadContext &context);
    const CTableXT<typename CD::SProperties> *DataPtr() const { return data; }
    const CTableXT<typename CD::SProperties> &Data() const { return *data; }
    int BakeActorIDs(const SActorData::SResource &actors) {
        const unsigned __int64 count = data->Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            typename CD::SProperties &props = (*data)[i];
            props.lookup.actorid = actors.ActorID(props.lookup.actornodeid);
            if (props.lookup.actorid == 0xffff)
                return CErrMsg::CreateAndAddError(RAD_CCOMPONENTRESOURCE_H_SRC, 265, RAD_SYM("RAD:CODE ERROR"),
                                                  "Missing actor with nodeid %s", props.lookup.actornodeid.String());
        }
        return 0;
    }
};

template <class CD> class CComponentResource<CD, 1> : public CResource {
public:
    CTableXT<typename CD::SBuilt> *data;
    static const unsigned __int64 kDataVersion;
    CComponentResource(const CPresenceInit &init) : CResource(init), data(0) {}
    virtual void Reset() {
        if (data) {
            data->Detach();
            data = 0;
        }
    }
    virtual int Load(SResourceLoadContext &context);
    const CTableXT<typename CD::SBuilt> *DataPtr() const { return data; }
    const CTableXT<typename CD::SBuilt> &Data() const { return *data; }
    int BakeActorIDs(const SActorData::SResource &actors) {
        const unsigned __int64 count = data->Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            typename CD::SBuilt &built = (*data)[i];
            built.lookup.actorid = actors.ActorID(built.lookup.actornodeid);
            if (built.lookup.actorid == 0xffff)
                return CErrMsg::CreateAndAddError(RAD_CCOMPONENTRESOURCE_H_SRC, 377, RAD_SYM("RAD:CODE ERROR"),
                                                  "Missing actor with nodeid %s", built.lookup.actornodeid.String());
        }
        return 0;
    }
};

template <class CD> class CComponentResource<CD, 2> : public CResource {
public:
    SncaComponentData::SCombinedData<CD> *data;
    static const unsigned __int64 kDataVersion;
    CComponentResource(const CPresenceInit &init) : CResource(init), data(0) {}
    virtual void Reset() {
        if (data) {
            data->Detach();
            data = 0;
        }
    }
    virtual int Load(SResourceLoadContext &context);
    const SncaComponentData::SCombinedData<CD> *DataPtr() const { return data; }
    const SncaComponentData::SCombinedData<CD> &Data() const { return *data; }
    int BakeActorIDs(const SActorData::SResource &actors) {
        for (unsigned __int64 i = 0, count = data->resource.lookuptable.Used(); i < count; ++i) {
            SncaComponentData::SLookupData &lookup = data->resource.lookuptable[i];
            lookup.actorid = actors.ActorID(lookup.actornodeid);
            if (lookup.actorid == 0xffff)
                return CErrMsg::CreateAndAddError(RAD_CCOMPONENTRESOURCE_H_SRC, 508, RAD_SYM("RAD:CODE ERROR"),
                                                  "Missing actor with nodeid %s", lookup.actornodeid.String());
        }
        for (unsigned __int64 i = 0, count = data->properties.Used(); i < count; ++i) {
            typename CD::SProperties &props = data->properties[i];
            props.lookup.actorid = actors.ActorID(props.lookup.actornodeid);
            if (props.lookup.actorid == 0xffff)
                return CErrMsg::CreateAndAddError(RAD_CCOMPONENTRESOURCE_H_SRC, 515, RAD_SYM("RAD:CODE ERROR"),
                                                  "Missing actor with nodeid %s", props.lookup.actornodeid.String());
        }
        return 0;
    }
};

template <class CD, __int64 N> int CComponentResource<CD, N>::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach inspector(context.data[0]);
    return inspector.Fixup(data);
}
template <class CD> int CComponentResource<CD, 1>::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach inspector(context.data[0]);
    return inspector.Fixup(data);
}
template <class CD> int CComponentResource<CD, 2>::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach inspector(context.data[0]);
    return inspector.Fixup(data);
}

}
#include "engine/libs/components/cactorlodcs.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/ccheckpointcs.h"
#include "engine/libs/components/ccomponentlodcs.h"
#include "engine/libs/components/ccomponentlodzonecs.h"
#include "engine/libs/components/cdialoguecs2.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/cdialogueuics.h"
#include "engine/libs/components/ceventcs.h"
#include "engine/libs/components/cforcefieldcs.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/clevelloadeventcs.h"
#include "engine/libs/components/clightcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cparticlecs.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cplugincs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/ctestmodelcs.h"
#include "engine/libs/components/ctransformautoscalecs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine {
class CAnimationCR : public ::NRadEngine::CComponentResource<::NRadEngine::SAnimationCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CAnimationCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CAnimationCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CAnimationCR) == 96, "sizeof NRadEngine::CAnimationCR");
namespace NRadEngine {
class CAnimationCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CAnimationCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CAnimationCRI) == 24, "sizeof NRadEngine::CAnimationCRI");
namespace NRadEngine {
class CBillboardCR : public ::NRadEngine::CComponentResource<::NRadEngine::SBillboardCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CBillboardCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CBillboardCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CBillboardCR) == 96, "sizeof NRadEngine::CBillboardCR");
namespace NRadEngine {
class CBillboardCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CBillboardCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CBillboardCRI) == 24, "sizeof NRadEngine::CBillboardCRI");
namespace NRadEngine {
class CCharacterAnimationCR : public ::NRadEngine::CComponentResource<::NRadEngine::SCharacterAnimationCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CCharacterAnimationCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CCharacterAnimationCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CCharacterAnimationCR) == 96, "sizeof NRadEngine::CCharacterAnimationCR");
namespace NRadEngine {
class CCharacterAnimationCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CCharacterAnimationCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CCharacterAnimationCRI) == 24, "sizeof NRadEngine::CCharacterAnimationCRI");
namespace NRadEngine {
class CCheckpointCR : public ::NRadEngine::CComponentResource<::NRadEngine::SCheckpointCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CCheckpointCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CCheckpointCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CCheckpointCR) == 96, "sizeof NRadEngine::CCheckpointCR");
namespace NRadEngine {
class CCheckpointCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CCheckpointCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CCheckpointCRI) == 24, "sizeof NRadEngine::CCheckpointCRI");
namespace NRadEngine {
class CComponentLODCR : public ::NRadEngine::CComponentResource<::NRadEngine::SComponentLODCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CComponentLODCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CComponentLODCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CComponentLODCR) == 96, "sizeof NRadEngine::CComponentLODCR");
namespace NRadEngine {
class CComponentLODCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CComponentLODCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CComponentLODCRI) == 24, "sizeof NRadEngine::CComponentLODCRI");
namespace NRadEngine {
class CDialogue2CR : public ::NRadEngine::CComponentResource<::NRadEngine::SDialogue2CD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CDialogue2CR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CDialogue2CR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CDialogue2CR) == 96, "sizeof NRadEngine::CDialogue2CR");
namespace NRadEngine {
class CDialogue2CRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CDialogue2CR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CDialogue2CRI) == 24, "sizeof NRadEngine::CDialogue2CRI");
namespace NRadEngine {
class CDialogueSceneCR : public ::NRadEngine::CComponentResource<::NRadEngine::SDialogueSceneCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CDialogueSceneCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CDialogueSceneCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneCR) == 96, "sizeof NRadEngine::CDialogueSceneCR");
namespace NRadEngine {
class CDialogueSceneCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CDialogueSceneCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneCRI) == 24, "sizeof NRadEngine::CDialogueSceneCRI");
namespace NRadEngine {
class CDialogueUICR : public ::NRadEngine::CComponentResource<::NRadEngine::SDialogueUICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CDialogueUICR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CDialogueUICR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CDialogueUICR) == 96, "sizeof NRadEngine::CDialogueUICR");
namespace NRadEngine {
class CDialogueUICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CDialogueUICR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CDialogueUICRI) == 24, "sizeof NRadEngine::CDialogueUICRI");
namespace NRadEngine {
class CEventCR : public ::NRadEngine::CComponentResource<::NRadEngine::SEventCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CEventCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CEventCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CEventCR) == 96, "sizeof NRadEngine::CEventCR");
namespace NRadEngine {
class CEventCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CEventCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CEventCRI) == 24, "sizeof NRadEngine::CEventCRI");
namespace NRadEngine {
class CIKCR : public ::NRadEngine::CComponentResource<::NRadEngine::SIKCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CIKCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CIKCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CIKCR) == 96, "sizeof NRadEngine::CIKCR");
namespace NRadEngine {
class CIKCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CIKCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CIKCRI) == 24, "sizeof NRadEngine::CIKCRI");
namespace NRadEngine {
class CInputCR : public ::NRadEngine::CComponentResource<::NRadEngine::SInputCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CInputCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CInputCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CInputCR) == 96, "sizeof NRadEngine::CInputCR");
namespace NRadEngine {
class CInputCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CInputCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CInputCRI) == 24, "sizeof NRadEngine::CInputCRI");
namespace NRadEngine {
class CInstanceModelCR : public ::NRadEngine::CComponentResource<::NRadEngine::SInstanceModelCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CInstanceModelCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CInstanceModelCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CInstanceModelCR) == 96, "sizeof NRadEngine::CInstanceModelCR");
namespace NRadEngine {
class CInstanceModelCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CInstanceModelCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CInstanceModelCRI) == 24, "sizeof NRadEngine::CInstanceModelCRI");
namespace NRadEngine {
class CLevelLoadEventCR : public ::NRadEngine::CComponentResource<::NRadEngine::SLevelLoadEventCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CLevelLoadEventCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CLevelLoadEventCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadEventCR) == 96, "sizeof NRadEngine::CLevelLoadEventCR");
namespace NRadEngine {
class CLevelLoadEventCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CLevelLoadEventCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadEventCRI) == 24, "sizeof NRadEngine::CLevelLoadEventCRI");
namespace NRadEngine {
class CLightCR : public ::NRadEngine::CComponentResource<::NRadEngine::SLightCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CLightCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CLightCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CLightCR) == 96, "sizeof NRadEngine::CLightCR");
namespace NRadEngine {
class CLightCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CLightCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CLightCRI) == 24, "sizeof NRadEngine::CLightCRI");
namespace NRadEngine {
class CModelCR : public ::NRadEngine::CComponentResource<::NRadEngine::SModelCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CModelCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CModelCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CModelCR) == 96, "sizeof NRadEngine::CModelCR");
namespace NRadEngine {
class CModelCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CModelCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CModelCRI) == 24, "sizeof NRadEngine::CModelCRI");
namespace NRadEngine {
class CParticleCR : public ::NRadEngine::CComponentResource<::NRadEngine::SParticleCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CParticleCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CParticleCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CParticleCR) == 96, "sizeof NRadEngine::CParticleCR");
namespace NRadEngine {
class CParticleCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CParticleCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CParticleCRI) == 24, "sizeof NRadEngine::CParticleCRI");
namespace NRadEngine {
class CParticleForceCR : public ::NRadEngine::CComponentResource<::NRadEngine::SParticleForceCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CParticleForceCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CParticleForceCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CParticleForceCR) == 96, "sizeof NRadEngine::CParticleForceCR");
namespace NRadEngine {
class CParticleForceCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CParticleForceCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CParticleForceCRI) == 24, "sizeof NRadEngine::CParticleForceCRI");
namespace NRadEngine {
class CPhysicsCR : public ::NRadEngine::CComponentResource<::NRadEngine::SPhysicsCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CPhysicsCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CPhysicsCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsCR) == 96, "sizeof NRadEngine::CPhysicsCR");
namespace NRadEngine {
class CPhysicsCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CPhysicsCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CPhysicsCRI) == 24, "sizeof NRadEngine::CPhysicsCRI");
namespace NRadEngine {
class CPluginCR : public ::NRadEngine::CComponentResource<::NRadEngine::SPluginCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CPluginCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CPluginCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CPluginCR) == 96, "sizeof NRadEngine::CPluginCR");
namespace NRadEngine {
class CPluginCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CPluginCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CPluginCRI) == 24, "sizeof NRadEngine::CPluginCRI");
namespace NRadEngine {
class CScriptCR : public ::NRadEngine::CComponentResource<::NRadEngine::SScriptCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CScriptCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CScriptCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CScriptCR) == 96, "sizeof NRadEngine::CScriptCR");
namespace NRadEngine {
class CScriptCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CScriptCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CScriptCRI) == 24, "sizeof NRadEngine::CScriptCRI");
namespace NRadEngine {
class CSimpleFullBodyCR : public ::NRadEngine::CComponentResource<::NRadEngine::SSimpleFullBodyCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CSimpleFullBodyCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CSimpleFullBodyCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CSimpleFullBodyCR) == 96, "sizeof NRadEngine::CSimpleFullBodyCR");
namespace NRadEngine {
class CSimpleFullBodyCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CSimpleFullBodyCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CSimpleFullBodyCRI) == 24, "sizeof NRadEngine::CSimpleFullBodyCRI");
namespace NRadEngine {
class CSoundCR : public ::NRadEngine::CComponentResource<::NRadEngine::SSoundCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CSoundCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CSoundCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CSoundCR) == 96, "sizeof NRadEngine::CSoundCR");
namespace NRadEngine {
class CSoundCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CSoundCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CSoundCRI) == 24, "sizeof NRadEngine::CSoundCRI");
namespace NRadEngine {
class CSyncCR : public ::NRadEngine::CComponentResource<::NRadEngine::SSyncCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CSyncCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CSyncCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CSyncCR) == 96, "sizeof NRadEngine::CSyncCR");
namespace NRadEngine {
class CSyncCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CSyncCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CSyncCRI) == 24, "sizeof NRadEngine::CSyncCRI");
namespace NRadEngine {
class CTestModelCR : public ::NRadEngine::CComponentResource<::NRadEngine::STestModelCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CTestModelCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CTestModelCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CTestModelCR) == 96, "sizeof NRadEngine::CTestModelCR");
namespace NRadEngine {
class CTestModelCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CTestModelCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CTestModelCRI) == 24, "sizeof NRadEngine::CTestModelCRI");
namespace NRadEngine {
class CTransformCR : public ::NRadEngine::CComponentResource<::NRadEngine::STransformCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CTransformCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CTransformCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CTransformCR) == 96, "sizeof NRadEngine::CTransformCR");
namespace NRadEngine {
class CTransformCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CTransformCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CTransformCRI) == 24, "sizeof NRadEngine::CTransformCRI");
namespace NRadEngine {
class CForceFieldCR : public ::NRadEngine::CComponentResource<::NRadEngine::SForceFieldCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CForceFieldCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CForceFieldCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CForceFieldCR) == 96, "sizeof NRadEngine::CForceFieldCR");
namespace NRadEngine {
class CForceFieldCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CForceFieldCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CForceFieldCRI) == 24, "sizeof NRadEngine::CForceFieldCRI");
namespace NRadEngine {
class CTransformAutoScaleCR : public ::NRadEngine::CComponentResource<::NRadEngine::STransformAutoScaleCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CTransformAutoScaleCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CTransformAutoScaleCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CTransformAutoScaleCR) == 96, "sizeof NRadEngine::CTransformAutoScaleCR");
namespace NRadEngine {
class CTransformAutoScaleCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CTransformAutoScaleCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CTransformAutoScaleCRI) == 24, "sizeof NRadEngine::CTransformAutoScaleCRI");
namespace NRadEngine {
class CComponentLODZoneCR : public ::NRadEngine::CComponentResource<::NRadEngine::SComponentLODZoneCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CComponentLODZoneCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CComponentLODZoneCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CComponentLODZoneCR) == 96, "sizeof NRadEngine::CComponentLODZoneCR");
namespace NRadEngine {
class CComponentLODZoneCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CComponentLODZoneCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CComponentLODZoneCRI) == 24, "sizeof NRadEngine::CComponentLODZoneCRI");
namespace NRadEngine {
class CActorLODCR : public ::NRadEngine::CComponentResource<::NRadEngine::SActorLODCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CActorLODCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CActorLODCR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CActorLODCR) == 96, "sizeof NRadEngine::CActorLODCR");
namespace NRadEngine {
class CActorLODCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CActorLODCR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CActorLODCRI) == 24, "sizeof NRadEngine::CActorLODCRI");
namespace NRadEngine {
class CCanvasUICR : public ::NRadEngine::CComponentResource<::NRadEngine::SCanvasUICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CCanvasUICR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CCanvasUICR(const ::NRadEngine::CPresenceInit &);
};
}
static_assert(sizeof(::NRadEngine::CCanvasUICR) == 96, "sizeof NRadEngine::CCanvasUICR");
namespace NRadEngine {
class CCanvasUICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CCanvasUICR> {
public:
};
}
static_assert(sizeof(::NRadEngine::CCanvasUICRI) == 24, "sizeof NRadEngine::CCanvasUICRI");

namespace NRadEngine {
inline unsigned int CActorLODCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CAnimationCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CBillboardCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CCanvasUICR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CCharacterAnimationCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CCheckpointCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CComponentLODCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CComponentLODZoneCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CDialogue2CR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CDialogueSceneCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CDialogueUICR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CEventCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CForceFieldCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CIKCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CInputCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CInstanceModelCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CLevelLoadEventCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CLightCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CModelCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CParticleCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CParticleForceCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CPhysicsCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CPluginCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CScriptCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CSimpleFullBodyCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CSoundCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CSyncCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CTestModelCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CTransformAutoScaleCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CTransformCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned __int64 CDialogueUICR::Version() const { return 0x15d4afe23ull; }
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
inline void CActorLODCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CActorLODCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CAnimationCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CAnimationCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CBillboardCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CBillboardCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CCanvasUICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CCanvasUICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CCharacterAnimationCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CCharacterAnimationCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CCheckpointCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CCheckpointCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CComponentLODCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CComponentLODCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CComponentLODZoneCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CComponentLODZoneCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CDialogue2CR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CDialogue2CR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CDialogueSceneCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CDialogueSceneCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CDialogueUICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CDialogueUICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CEventCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CEventCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CForceFieldCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CForceFieldCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CIKCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CIKCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CInputCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CInputCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CInstanceModelCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CInstanceModelCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CLevelLoadEventCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CLevelLoadEventCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CLightCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CLightCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CModelCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CModelCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CParticleCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CParticleCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CParticleForceCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CParticleForceCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CPhysicsCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CPhysicsCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CPluginCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CPluginCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CScriptCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CScriptCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CSimpleFullBodyCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CSimpleFullBodyCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CSoundCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CSoundCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CSyncCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CSyncCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CTestModelCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CTestModelCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CTransformAutoScaleCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CTransformAutoScaleCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CTransformCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CTransformCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
}

namespace NRadEngine {
inline CActorLODCR::CActorLODCR(const CPresenceInit &init) : CComponentResource<SActorLODCD, 0>(init) {}
inline CAnimationCR::CAnimationCR(const CPresenceInit &init) : CComponentResource<SAnimationCD, 2>(init) {}
inline CBillboardCR::CBillboardCR(const CPresenceInit &init) : CComponentResource<SBillboardCD, 0>(init) {}
inline CCanvasUICR::CCanvasUICR(const CPresenceInit &init) : CComponentResource<SCanvasUICD, 0>(init) {}
inline CCharacterAnimationCR::CCharacterAnimationCR(const CPresenceInit &init) : CComponentResource<SCharacterAnimationCD, 2>(init) {}
inline CCheckpointCR::CCheckpointCR(const CPresenceInit &init) : CComponentResource<SCheckpointCD, 2>(init) {}
inline CComponentLODCR::CComponentLODCR(const CPresenceInit &init) : CComponentResource<SComponentLODCD, 0>(init) {}
inline CComponentLODZoneCR::CComponentLODZoneCR(const CPresenceInit &init) : CComponentResource<SComponentLODZoneCD, 0>(init) {}
inline CDialogue2CR::CDialogue2CR(const CPresenceInit &init) : CComponentResource<SDialogue2CD, 0>(init) {}
inline CDialogueSceneCR::CDialogueSceneCR(const CPresenceInit &init) : CComponentResource<SDialogueSceneCD, 0>(init) {}
inline CDialogueUICR::CDialogueUICR(const CPresenceInit &init) : CComponentResource<SDialogueUICD, 0>(init) {}
inline CEventCR::CEventCR(const CPresenceInit &init) : CComponentResource<SEventCD, 2>(init) {}
inline CForceFieldCR::CForceFieldCR(const CPresenceInit &init) : CComponentResource<SForceFieldCD, 0>(init) {}
inline CIKCR::CIKCR(const CPresenceInit &init) : CComponentResource<SIKCD, 0>(init) {}
inline CInputCR::CInputCR(const CPresenceInit &init) : CComponentResource<SInputCD, 0>(init) {}
inline CInstanceModelCR::CInstanceModelCR(const CPresenceInit &init) : CComponentResource<SInstanceModelCD, 0>(init) {}
inline CLevelLoadEventCR::CLevelLoadEventCR(const CPresenceInit &init) : CComponentResource<SLevelLoadEventCD, 2>(init) {}
inline CLightCR::CLightCR(const CPresenceInit &init) : CComponentResource<SLightCD, 0>(init) {}
inline CModelCR::CModelCR(const CPresenceInit &init) : CComponentResource<SModelCD, 2>(init) {}
inline CParticleCR::CParticleCR(const CPresenceInit &init) : CComponentResource<SParticleCD, 0>(init) {}
inline CParticleForceCR::CParticleForceCR(const CPresenceInit &init) : CComponentResource<SParticleForceCD, 0>(init) {}
inline CPhysicsCR::CPhysicsCR(const CPresenceInit &init) : CComponentResource<SPhysicsCD, 0>(init) {}
inline CPluginCR::CPluginCR(const CPresenceInit &init) : CComponentResource<SPluginCD, 0>(init) {}
inline CScriptCR::CScriptCR(const CPresenceInit &init) : CComponentResource<SScriptCD, 0>(init) {}
inline CSimpleFullBodyCR::CSimpleFullBodyCR(const CPresenceInit &init) : CComponentResource<SSimpleFullBodyCD, 0>(init) {}
inline CSoundCR::CSoundCR(const CPresenceInit &init) : CComponentResource<SSoundCD, 0>(init) {}
inline CSyncCR::CSyncCR(const CPresenceInit &init) : CComponentResource<SSyncCD, 0>(init) {}
inline CTestModelCR::CTestModelCR(const CPresenceInit &init) : CComponentResource<STestModelCD, 2>(init) {}
inline CTransformAutoScaleCR::CTransformAutoScaleCR(const CPresenceInit &init) : CComponentResource<STransformAutoScaleCD, 0>(init) {}
inline CTransformCR::CTransformCR(const CPresenceInit &init) : CComponentResource<STransformCD, 0>(init) {}
inline CSymbol64 CAnimationCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CAnimationCR::Version() const { return 0x2606429c0ull; }
inline CSymbol64 CBillboardCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CBillboardCR::Version() const { return 0x1602a743aull; }
inline CSymbol64 CCharacterAnimationCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CCharacterAnimationCR::Version() const { return 0x2b653b5d5ull; }
inline CSymbol64 CCheckpointCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CCheckpointCR::Version() const { return 0x312ccf1b0ull; }
inline CSymbol64 CComponentLODCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CComponentLODCR::Version() const { return 0x15e95cebdull; }
inline CSymbol64 CDialogue2CR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CDialogue2CR::Version() const { return 0x15eb854b1ull; }
inline CSymbol64 CDialogueSceneCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CDialogueSceneCR::Version() const { return 0x15d4afe23ull; }
inline CSymbol64 CDialogueUICR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline CSymbol64 CEventCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CEventCR::Version() const { return 0x2bc2a27b5ull; }
inline CSymbol64 CIKCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CIKCR::Version() const { return 0x20c25e6e7ull; }
inline CSymbol64 CInputCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CInputCR::Version() const { return 0x15e7a48d5ull; }
inline CSymbol64 CInstanceModelCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CInstanceModelCR::Version() const { return 0x16019a692ull; }
inline CSymbol64 CLevelLoadEventCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CLevelLoadEventCR::Version() const { return 0x3693331e7ull; }
inline CSymbol64 CLightCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CLightCR::Version() const { return 0x15cab9225ull; }
inline CSymbol64 CModelCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CModelCR::Version() const { return 0x20d599e88ull; }
inline CSymbol64 CParticleCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CParticleCR::Version() const { return 0x15e014c10ull; }
inline CSymbol64 CParticleForceCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CParticleForceCR::Version() const { return 0x15d740aa2ull; }
inline CSymbol64 CPhysicsCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CPhysicsCR::Version() const { return 0x16059d37eull; }
inline CSymbol64 CPluginCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CPluginCR::Version() const { return 0x5cead5661ull; }
inline CSymbol64 CScriptCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CScriptCR::Version() const { return 0x15f14473aull; }
inline CSymbol64 CSimpleFullBodyCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CSimpleFullBodyCR::Version() const { return 0x15dbf38bfull; }
inline CSymbol64 CSoundCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CSoundCR::Version() const { return 0x15e5e8737ull; }
inline CSymbol64 CSyncCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CSyncCR::Version() const { return 0x15cab93d0ull; }
inline CSymbol64 CTestModelCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CTestModelCR::Version() const { return 0x263352eb3ull; }
inline CSymbol64 CTransformCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CTransformCR::Version() const { return 0x1b57bfb5full; }
inline CSymbol64 CForceFieldCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline CSymbol64 CTransformAutoScaleCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CTransformAutoScaleCR::Version() const { return 0x15e4961c2ull; }
inline CSymbol64 CComponentLODZoneCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CComponentLODZoneCR::Version() const { return 0x1608e90fbull; }
inline CSymbol64 CActorLODCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CActorLODCR::Version() const { return 0x160be130cull; }
inline CSymbol64 CCanvasUICR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CCanvasUICR::Version() const { return 0x15f9dd740ull; }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CActorLODCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CActorLODCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CActorLODCR::Category_() && a1 == ::NRadEngine::CActorLODCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CActorLODCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CActorLODCR::Version_() { return 5918036748; }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimationCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CAnimationCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAnimationCR::Category_() && a1 == ::NRadEngine::CAnimationCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CAnimationCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CAnimationCR::Version_() { return 10207111616; }
inline ::NRadEngine::CSymbol64 NRadEngine::CBillboardCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CBillboardCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CBillboardCR::Category_() && a1 == ::NRadEngine::CBillboardCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CBillboardCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CBillboardCR::Version_() { return 5908362298; }
inline ::NRadEngine::CSymbol64 NRadEngine::CCanvasUICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CCanvasUICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CCanvasUICR::Category_() && a1 == ::NRadEngine::CCanvasUICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CCanvasUICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CCanvasUICR::Version_() { return 5899147072; }
inline ::NRadEngine::CSymbol64 NRadEngine::CCharacterAnimationCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CCharacterAnimationCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CCharacterAnimationCR::Category_() && a1 == ::NRadEngine::CCharacterAnimationCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CCharacterAnimationCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CCharacterAnimationCR::Version_() { return 11648873941; }
inline ::NRadEngine::CSymbol64 NRadEngine::CCheckpointCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CCheckpointCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CCheckpointCR::Category_() && a1 == ::NRadEngine::CCheckpointCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CCheckpointCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CCheckpointCR::Version_() { return 13200322992; }
inline ::NRadEngine::CSymbol64 NRadEngine::CComponentLODCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CComponentLODCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CComponentLODCR::Category_() && a1 == ::NRadEngine::CComponentLODCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CComponentLODCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CComponentLODCR::Version_() { return 5881843389; }
inline ::NRadEngine::CSymbol64 NRadEngine::CComponentLODZoneCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CComponentLODZoneCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CComponentLODZoneCR::Category_() && a1 == ::NRadEngine::CComponentLODZoneCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CComponentLODZoneCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CComponentLODZoneCR::Version_() { return 5914923259; }
inline ::NRadEngine::CSymbol64 NRadEngine::CDialogue2CR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CDialogue2CR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogue2CR::Category_() && a1 == ::NRadEngine::CDialogue2CR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CDialogue2CR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CDialogue2CR::Version_() { return 5884105905; }
inline ::NRadEngine::CSymbol64 NRadEngine::CDialogueSceneCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CDialogueSceneCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogueSceneCR::Category_() && a1 == ::NRadEngine::CDialogueSceneCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CDialogueSceneCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CDialogueSceneCR::Version_() { return 5860163107; }
inline ::NRadEngine::CSymbol64 NRadEngine::CDialogueUICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CDialogueUICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogueUICR::Category_() && a1 == ::NRadEngine::CDialogueUICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CDialogueUICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CDialogueUICR::Version_() { return 5860163107; }
inline ::NRadEngine::CSymbol64 NRadEngine::CEventCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CEventCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CEventCR::Category_() && a1 == ::NRadEngine::CEventCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CEventCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CEventCR::Version_() { return 11746813877; }
inline ::NRadEngine::CSymbol64 NRadEngine::CForceFieldCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CForceFieldCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CForceFieldCR::Category_() && a1 == ::NRadEngine::CForceFieldCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CForceFieldCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CIKCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CIKCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CIKCR::Category_() && a1 == ::NRadEngine::CIKCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CIKCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CIKCR::Version_() { return 8793745127; }
inline ::NRadEngine::CSymbol64 NRadEngine::CInputCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CInputCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CInputCR::Category_() && a1 == ::NRadEngine::CInputCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CInputCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CInputCR::Version_() { return 5880039637; }
inline ::NRadEngine::CSymbol64 NRadEngine::CInstanceModelCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CInstanceModelCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CInstanceModelCR::Category_() && a1 == ::NRadEngine::CInstanceModelCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CInstanceModelCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CInstanceModelCR::Version_() { return 5907261074; }
inline ::NRadEngine::CSymbol64 NRadEngine::CLevelLoadEventCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CLevelLoadEventCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CLevelLoadEventCR::Category_() && a1 == ::NRadEngine::CLevelLoadEventCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CLevelLoadEventCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CLevelLoadEventCR::Version_() { return 14649864679; }
inline ::NRadEngine::CSymbol64 NRadEngine::CLightCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CLightCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CLightCR::Category_() && a1 == ::NRadEngine::CLightCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CLightCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CLightCR::Version_() { return 5849715237; }
inline ::NRadEngine::CSymbol64 NRadEngine::CModelCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CModelCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CModelCR::Category_() && a1 == ::NRadEngine::CModelCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CModelCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CModelCR::Version_() { return 8813911688; }
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CParticleCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleCR::Category_() && a1 == ::NRadEngine::CParticleCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CParticleCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CParticleCR::Version_() { return 5872110608; }
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleForceCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CParticleForceCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleForceCR::Category_() && a1 == ::NRadEngine::CParticleForceCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CParticleForceCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CParticleForceCR::Version_() { return 5862853282; }
inline ::NRadEngine::CSymbol64 NRadEngine::CPhysicsCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CPhysicsCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPhysicsCR::Category_() && a1 == ::NRadEngine::CPhysicsCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CPhysicsCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CPhysicsCR::Version_() { return 5911466878; }
inline ::NRadEngine::CSymbol64 NRadEngine::CPluginCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CPluginCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPluginCR::Category_() && a1 == ::NRadEngine::CPluginCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CPluginCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CPluginCR::Version_() { return 24942302817; }
inline ::NRadEngine::CSymbol64 NRadEngine::CScriptCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CScriptCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CScriptCR::Category_() && a1 == ::NRadEngine::CScriptCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CScriptCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CScriptCR::Version_() { return 5890131770; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSimpleFullBodyCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CSimpleFullBodyCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSimpleFullBodyCR::Category_() && a1 == ::NRadEngine::CSimpleFullBodyCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CSimpleFullBodyCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CSimpleFullBodyCR::Version_() { return 5867780287; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CSoundCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSoundCR::Category_() && a1 == ::NRadEngine::CSoundCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CSoundCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CSoundCR::Version_() { return 5878220599; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSyncCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CSyncCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSyncCR::Category_() && a1 == ::NRadEngine::CSyncCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CSyncCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CSyncCR::Version_() { return 5849715664; }
inline ::NRadEngine::CSymbol64 NRadEngine::CTestModelCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CTestModelCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CTestModelCR::Category_() && a1 == ::NRadEngine::CTestModelCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CTestModelCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CTestModelCR::Version_() { return 10254364339; }
inline ::NRadEngine::CSymbol64 NRadEngine::CTransformAutoScaleCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CTransformAutoScaleCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CTransformAutoScaleCR::Category_() && a1 == ::NRadEngine::CTransformAutoScaleCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CTransformAutoScaleCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CTransformAutoScaleCR::Version_() { return 5876834754; }
inline ::NRadEngine::CSymbol64 NRadEngine::CTransformCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CTransformCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CTransformCR::Category_() && a1 == ::NRadEngine::CTransformCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CTransformCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CTransformCR::Version_() { return 7339768671; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
inline const ::NRadEngine::CPresenceInit &CAnimationCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CAnimationCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CBillboardCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CBillboardCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CCharacterAnimationCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CCharacterAnimationCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CCheckpointCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CCheckpointCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CComponentLODCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CComponentLODCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CDialogue2CR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CDialogue2CR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CDialogueSceneCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CDialogueSceneCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CDialogueUICR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CDialogueUICR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CEventCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CEventCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CIKCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CIKCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CInputCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CInputCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CInstanceModelCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CInstanceModelCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CLevelLoadEventCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CLevelLoadEventCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CLightCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CLightCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CModelCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CModelCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CParticleCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CParticleCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CParticleForceCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CParticleForceCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CPhysicsCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CPhysicsCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CPluginCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CPluginCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CScriptCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CScriptCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CSimpleFullBodyCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CSimpleFullBodyCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CSoundCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CSoundCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CSyncCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CSyncCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CTestModelCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CTestModelCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CTransformCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CTransformCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CForceFieldCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CForceFieldCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CTransformAutoScaleCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CTransformAutoScaleCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CComponentLODZoneCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CComponentLODZoneCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CActorLODCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CActorLODCR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
inline const ::NRadEngine::CPresenceInit &CCanvasUICR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CCanvasUICR::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
}

namespace NRadEngine {
inline unsigned __int64 CForceFieldCR::Version() const { return 0x160e5a4eaull; }
inline unsigned __int64 CForceFieldCR::Version_() { return 0x160e5a4eaull; }
}
