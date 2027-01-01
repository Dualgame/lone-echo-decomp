#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include "engine/libs/script/cscriptinstance.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SocketTransform; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { struct SR14SocketCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SR14SocketQuery; }}
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14SocketTransform {
    static const unsigned __int64 kDataVersion;
    unsigned int type;
    ::NRadEngine::C3Vector angleranges;
    ::NRadEngine::SActorComponentPair transform;
    ::NRadEngine::CSymbol64 attachmodelname;
    ::NRadEngine::CSymbol64 attachjointname;
    ::NRadEngine::CSymbol64 attachrefpointname;
    ::NRadEngine::C3Vector modelattachoffset;
    ::NRadEngine::CTransfQ legacytransform;
    unsigned short axis;
    unsigned short poses;
    SR14SocketTransform();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(type);
        RAD_INSPECT(angleranges);
        RAD_INSPECT(transform);
        RAD_INSPECT(attachmodelname);
        RAD_INSPECT(attachjointname);
        RAD_INSPECT(attachrefpointname);
        RAD_INSPECT(modelattachoffset);
        RAD_INSPECT(legacytransform);
        RAD_INSPECT(axis);
        RAD_INSPECT(poses);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketTransform) == 112, "sizeof NRadEngine::NRadGame::SR14SocketTransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, type) == 0, "offsetof NRadEngine::NRadGame::SR14SocketTransform::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, angleranges) == 4, "offsetof NRadEngine::NRadGame::SR14SocketTransform::angleranges");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, transform) == 16, "offsetof NRadEngine::NRadGame::SR14SocketTransform::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, attachmodelname) == 40, "offsetof NRadEngine::NRadGame::SR14SocketTransform::attachmodelname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, attachjointname) == 48, "offsetof NRadEngine::NRadGame::SR14SocketTransform::attachjointname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, attachrefpointname) == 56, "offsetof NRadEngine::NRadGame::SR14SocketTransform::attachrefpointname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, modelattachoffset) == 64, "offsetof NRadEngine::NRadGame::SR14SocketTransform::modelattachoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, legacytransform) == 76, "offsetof NRadEngine::NRadGame::SR14SocketTransform::legacytransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, axis) == 108, "offsetof NRadEngine::NRadGame::SR14SocketTransform::axis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketTransform, poses) == 110, "offsetof NRadEngine::NRadGame::SR14SocketTransform::poses");
namespace NRadEngine { namespace NRadGame {
struct SR14SocketCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketCD) == 1, "sizeof NRadEngine::NRadGame::SR14SocketCD");
struct NRadEngine::NRadGame::SR14SocketCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    ::NRadEngine::CSymbol64 cansyncevent;
    ::NRadEngine::CSymbol64 cannotsyncevent;
    ::NRadEngine::CSymbol64 canlinkevent;
    ::NRadEngine::CSymbol64 cannotlinkevent;
    ::NRadEngine::CSymbol64 linkevent;
    ::NRadEngine::CSymbol64 linkbyplayerevent;
    ::NRadEngine::CSymbol64 unlinkevent;
    ::NRadEngine::CSymbol64 unlinkbyplayerevent;
    unsigned __int64 mask;
    ::NRadEngine::CSymbol64 category;
    float linkmaxdistancex;
    float linkmaxdistancey;
    float linkmaxdistancez;
    float syncmaxdistancez;
    ::NRadEngine::NRadGame::SR14SocketTransform primarytransform;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketTransform> transforms;
    ::NRadEngine::SActorComponentPair linearconstraintdir;
    SProperties() : targetcomponent(::NRadEngine::CSymbol64((__int64)-1)), cansyncevent(::NRadEngine::CSymbol64((__int64)-1)), cannotsyncevent(::NRadEngine::CSymbol64((__int64)-1)), canlinkevent(::NRadEngine::CSymbol64((__int64)-1)), cannotlinkevent(::NRadEngine::CSymbol64((__int64)-1)), linkevent(::NRadEngine::CSymbol64((__int64)-1)), linkbyplayerevent(::NRadEngine::CSymbol64((__int64)-1)), unlinkevent(::NRadEngine::CSymbol64((__int64)-1)), unlinkbyplayerevent(::NRadEngine::CSymbol64((__int64)-1)), category(::NRadEngine::CSymbol64((__int64)-1)) {}
    unsigned int CanLink() const;
    unsigned int CanUnlink() const;
    unsigned int SyncToLinearConstraint() const;
    unsigned int IgnoreYaw() const;
    unsigned int IgnorePitch() const;
    unsigned int IgnoreRoll() const;
    unsigned int UsePhysics() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targetcomponent);
        RAD_INSPECT(cansyncevent);
        RAD_INSPECT(cannotsyncevent);
        RAD_INSPECT(canlinkevent);
        RAD_INSPECT(cannotlinkevent);
        RAD_INSPECT(linkevent);
        RAD_INSPECT(linkbyplayerevent);
        RAD_INSPECT(unlinkevent);
        RAD_INSPECT(unlinkbyplayerevent);
        RAD_INSPECT(mask);
        RAD_INSPECT(category);
        RAD_INSPECT(linkmaxdistancex);
        RAD_INSPECT(linkmaxdistancey);
        RAD_INSPECT(linkmaxdistancez);
        RAD_INSPECT(syncmaxdistancez);
        RAD_INSPECT(primarytransform);
        RAD_INSPECT(transforms);
        RAD_INSPECT(linearconstraintdir);
        RAD_INSPECT_FLAG(flags, 0x2u, "CanLink");
        RAD_INSPECT_FLAG(flags, 0x4u, "CanUnlink");
        RAD_INSPECT_FLAG(flags, 0x8u, "SyncToLinearConstraint");
        RAD_INSPECT_FLAG(flags, 0x10u, "IgnoreYaw");
        RAD_INSPECT_FLAG(flags, 0x20u, "IgnorePitch");
        RAD_INSPECT_FLAG(flags, 0x40u, "IgnoreRoll");
        RAD_INSPECT_FLAG(flags, 0x80u, "UsePhysics");
        RAD_INSPECT_FLAG(flags, 0x100u, "PhysicsPlugCanMoveSocket");
        if (!transforms.Used() && primarytransform.type == 4)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14socketcs.h", 184, RAD_SYM("RAD:DATA ERROR"),
                                              "Socket component '%s' / '%s' requires at least 1 transform and/or a primary transform specified.",
                                              lookup.actornodeid.String(), lookup.name.String());
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketCD::SProperties) == 344, "sizeof NRadEngine::NRadGame::SR14SocketCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, targetactor) == 32, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, targetcomponent) == 48, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::targetcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, cansyncevent) == 56, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::cansyncevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, cannotsyncevent) == 64, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::cannotsyncevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, canlinkevent) == 72, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::canlinkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, cannotlinkevent) == 80, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::cannotlinkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linkevent) == 88, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linkbyplayerevent) == 96, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linkbyplayerevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, unlinkevent) == 104, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::unlinkevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, unlinkbyplayerevent) == 112, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::unlinkbyplayerevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, mask) == 120, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::mask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, category) == 128, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linkmaxdistancex) == 136, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linkmaxdistancex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linkmaxdistancey) == 140, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linkmaxdistancey");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linkmaxdistancez) == 144, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linkmaxdistancez");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, syncmaxdistancez) == 148, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::syncmaxdistancez");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, primarytransform) == 152, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::primarytransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, transforms) == 264, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::transforms");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCD::SProperties, linearconstraintdir) == 320, "offsetof NRadEngine::NRadGame::SR14SocketCD::SProperties::linearconstraintdir");
namespace NRadEngine { namespace NRadGame {
struct SR14SocketCI {
public:
    struct SR14SocketRTTransform;
    ::NRadEngine::NRadGame::SR14SocketCD::SProperties * cd;
    unsigned __int64 dataidx;
    unsigned __int64 owningpluguid;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hpower;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hsocketplug;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hprevioussocketplug;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> hplugconstraint;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> hpooledrigidconstraint;
    ::NRadEngine::SComponentEvent rtevents[8];
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> linearconstraintdir;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hmysocketplug;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CFlagsT<unsigned int,1> loadflags;
    unsigned short transformindex;
    unsigned short prevtransformindex;
    ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason linkreason;
    unsigned short linkstate;
    ::NRadEngine::SPad<6> dapperpad_;
    SR14SocketCI();
    unsigned int FinishedLinkChange() const;
    unsigned int LinkingEnabled() const;
    void SetLinkingEnabled(unsigned int);
    unsigned int UnlinkingEnabled() const;
    void SetUnlinkingEnabled(unsigned int);
    unsigned int PreviouslyLinked() const;
    void SetPreviouslyLinked(unsigned int);
    unsigned int Linked() const;
    void SetLinked(unsigned int);
    unsigned int ReservedForLink() const;
    void SetReservedForLink(unsigned int);
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketCI) == 864, "sizeof NRadEngine::NRadGame::SR14SocketCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, cd) == 0, "offsetof NRadEngine::NRadGame::SR14SocketCI::cd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, dataidx) == 8, "offsetof NRadEngine::NRadGame::SR14SocketCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, owningpluguid) == 16, "offsetof NRadEngine::NRadGame::SR14SocketCI::owningpluguid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hpower) == 24, "offsetof NRadEngine::NRadGame::SR14SocketCI::hpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hsocketplug) == 72, "offsetof NRadEngine::NRadGame::SR14SocketCI::hsocketplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hprevioussocketplug) == 120, "offsetof NRadEngine::NRadGame::SR14SocketCI::hprevioussocketplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hself) == 168, "offsetof NRadEngine::NRadGame::SR14SocketCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hphysics) == 216, "offsetof NRadEngine::NRadGame::SR14SocketCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hplugconstraint) == 232, "offsetof NRadEngine::NRadGame::SR14SocketCI::hplugconstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hpooledrigidconstraint) == 280, "offsetof NRadEngine::NRadGame::SR14SocketCI::hpooledrigidconstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, rtevents) == 328, "offsetof NRadEngine::NRadGame::SR14SocketCI::rtevents");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, linearconstraintdir) == 776, "offsetof NRadEngine::NRadGame::SR14SocketCI::linearconstraintdir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, hmysocketplug) == 824, "offsetof NRadEngine::NRadGame::SR14SocketCI::hmysocketplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, flags) == 840, "offsetof NRadEngine::NRadGame::SR14SocketCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, loadflags) == 844, "offsetof NRadEngine::NRadGame::SR14SocketCI::loadflags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, transformindex) == 848, "offsetof NRadEngine::NRadGame::SR14SocketCI::transformindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, prevtransformindex) == 850, "offsetof NRadEngine::NRadGame::SR14SocketCI::prevtransformindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, linkreason) == 852, "offsetof NRadEngine::NRadGame::SR14SocketCI::linkreason");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, linkstate) == 856, "offsetof NRadEngine::NRadGame::SR14SocketCI::linkstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI, dapperpad_) == 858, "offsetof NRadEngine::NRadGame::SR14SocketCI::dapperpad_");
struct NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform {
public:
    ::NRadEngine::CTransfQ linktransf;
    unsigned __int64 refpointidx = 0xffffffffffffffff;
    unsigned int jointidx = 0xffffffff;
    unsigned int type = 4;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> htransform;
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform) == 112, "sizeof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, linktransf) == 0, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::linktransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, refpointidx) == 32, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::refpointidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, jointidx) == 40, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::jointidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, type) == 44, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, hmodel) == 48, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform, htransform) == 64, "offsetof NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform::htransform");
namespace NRadEngine { namespace NRadGame {
class CR14SocketCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SocketCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform> ciprimarytransforms;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform>> citransforms;
    unsigned int savefileloaded;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 loadfileversion;
protected:
    int InitSocketCI(::NRadEngine::NRadGame::SR14SocketCI &, const ::NRadEngine::NRadGame::SR14SocketCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void CreateRTTransform(const ::NRadEngine::SCompactPoolHandle, unsigned __int64, ::NRadEngine::SComponentID);
    ::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform & PrimaryTransform(unsigned __int64) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14SocketCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SocketCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SocketCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SocketCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SocketCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SocketCS * GetST();
    const ::NRadEngine::NRadGame::CR14SocketCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SocketCS *> &);
    ::NRadEngine::NRadGame::CR14SocketCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SocketCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SocketCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SocketCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SocketCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SocketCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SocketCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SocketCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SocketCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SocketCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SocketCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SocketCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SocketCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14SocketCD>(*(CTableXT<SR14SocketCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SocketCD>(*(CTableXT<SR14SocketCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SocketCD::SProperties> *a0) { datatable = a0; }
    CR14SocketCS(const CComponentSystemInit &init)
        : CComponentSystem(init), components(), ciprimarytransforms(), citransforms(), savefileloaded(0), pad_(0), loadfileversion(saveversion) {
        saveversion = 1;
    }
    virtual ~CR14SocketCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledBeforeComponents();
    virtual int PrepareForLoad();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 ComponentName(::NRadEngine::SCompactPoolHandle) const;
    const char * ComponentDisplayName(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LinkingEnabled(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UnlinkingEnabled(::NRadEngine::SCompactPoolHandle) const;
    unsigned int SyncToLinearConstraint(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Linked(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ReservedForLink(::NRadEngine::SCompactPoolHandle) const;
    unsigned int MeetsRequirements(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14SocketQuery &) const;
    ::NRadEngine::CQuaternion ClampedAngles(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &, unsigned short, float) const;
    const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> & LinkedObject(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 LinkedObjectNodeID(::NRadEngine::SCompactPoolHandle) const;
    const unsigned __int64 LinkedObjectsMaskType(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ClosestOpenSocket(::NRadEngine::NRadGame::SR14SocketQuery &) const;
    static unsigned int ClosestGlobalOpenSocket(::NRadEngine::NRadGame::SR14SocketQuery &);
    ::NRadEngine::CTransfQ WorldLinkTransform(::NRadEngine::SCompactPoolHandle, unsigned short) const;
    ::NRadEngine::CTransfQ LocalLinkTransform(::NRadEngine::SCompactPoolHandle, unsigned short) const;
    unsigned int LinearConstraintDirection(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion &) const;
    ::NRadEngine::CTransfQ CalcIgnoreTransform(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &) const;
    unsigned int FinishedLinkChange(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LinkedWithPhysics(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> ActiveLinkPhysicsConstraint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> Physics(::NRadEngine::SCompactPoolHandle) const;
    unsigned int SaveFileLoaded() const;
    unsigned int Reserve(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void Release(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void StartLink(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS>, unsigned short, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    void CompleteLink(::NRadEngine::SCompactPoolHandle);
    void ClearLinkState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    void Unlink(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14SocketPlugCS::ER14LinkReason);
    void DeferredUnlink(SCompactPoolHandle component, CR14SocketPlugCS::ER14LinkReason reason) { CDeferredMethodQueue::SFunctor2<void, CR14SocketCS, SCompactPoolHandle, CR14SocketPlugCS::ER14LinkReason>::QueueMethod(__MethodQueue(), this, &CR14SocketCS::Unlink, component, reason); }
    void EnableLinking(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableLinking(SCompactPoolHandle h, unsigned int on) {
        CDeferredMethodQueue::SFunctor2<void,CR14SocketCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14SocketCS::EnableLinking, h, on);
    }
    void EnableUnlinking(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableUnlinking(SCompactPoolHandle a1, unsigned int a2) { CDeferredMethodQueue::SFunctor2<void, CR14SocketCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14SocketCS::EnableUnlinking, a1, a2); }
    void SendEvent(::NRadEngine::SCompactPoolHandle, unsigned short);
    void SetSocketedPlugVisible(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetSocketedPlugVisible(::NRadEngine::SCompactPoolHandle, unsigned int);
    void ReinitPhysics(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> &);
    void DetachPlug(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> &);
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14SocketCI::SR14SocketRTTransform> & Transforms(unsigned __int64) const;
    void EmitCanSync(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CanSync"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCannotSync(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CannotSync"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCanLink(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CanLink"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCannotLink(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CannotLink"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinked(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinked"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinkedByPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinkedByPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnUnlinked(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnUnlinked"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnUnlinkedByPlayer(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnUnlinkedByPlayer"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLinkChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLinkChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketCS) == 416, "sizeof NRadEngine::NRadGame::CR14SocketCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14SocketCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14SocketCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, ciprimarytransforms) == 288, "offsetof NRadEngine::NRadGame::CR14SocketCS::ciprimarytransforms");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, citransforms) == 344, "offsetof NRadEngine::NRadGame::CR14SocketCS::citransforms");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, savefileloaded) == 400, "offsetof NRadEngine::NRadGame::CR14SocketCS::savefileloaded");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, pad_) == 404, "offsetof NRadEngine::NRadGame::CR14SocketCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SocketCS, loadfileversion) == 408, "offsetof NRadEngine::NRadGame::CR14SocketCS::loadfileversion");
struct NRadEngine::NRadGame::CR14SocketCS::MT : public ::NRadEngine::NRadGame::CR14SocketCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketCS::MT) == 416, "sizeof NRadEngine::NRadGame::CR14SocketCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14SocketCS *CR14SocketCS::GetST() { return GetSTInternal<CR14SocketCS>(); }
inline unsigned int CR14SocketCS::SaveFileLoaded() const { return savefileloaded; }
}}

namespace NRadEngine { namespace NRadGame {
inline const char *CR14SocketCS::ComponentDisplayName(SCompactPoolHandle h) const { return ComponentName(h).String(); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine { namespace NRadGame {
inline SR14SocketCI::SR14SocketRTTransform &CR14SocketCS::PrimaryTransform(unsigned __int64 dataidx) const { RAD_ASSERT(dataidx < ciprimarytransforms.Used()); return ciprimarytransforms[dataidx]; }
inline CTable<SR14SocketCI::SR14SocketRTTransform> &CR14SocketCS::Transforms(unsigned __int64 dataidx) const { RAD_ASSERT(dataidx < citransforms.Used()); return citransforms[dataidx]; }
inline CSymbol64 SR14SocketCD::SProperties::ComponentType() { return RAD_SYM("R14Socket"); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketCI::PreviouslyLinked() const { return flags.True(0x4); }
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
inline void NRadGame::SR14SocketCI::SetLinkingEnabled(unsigned int on) { flags.SetTo(1, on); }
}

namespace NRadEngine { namespace NRadGame {
inline const char *CR14SocketCS::ActorDisplayName(SCompactPoolHandle hpool) const {
    const SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    return gamespace->ActorShortDisplayName(cd.lookup.actorid);
}
inline unsigned int SR14SocketCD::SProperties::IgnoreYaw() const { return flags.True(0x10); }
inline unsigned int SR14SocketCD::SProperties::IgnorePitch() const { return flags.True(0x20); }
inline unsigned int SR14SocketCD::SProperties::IgnoreRoll() const { return flags.True(0x40); }
inline CTransfQ CR14SocketCS::CalcIgnoreTransform(SCompactPoolHandle hpool, const CTransfQ &start, const CTransfQ &end) const {
    CQuaternion endinv = end.R().Inverse();
    CQuaternion startrot = endinv * start.R();
    float startyaw, startpitch, startroll;
    startrot.ToEulerAngles(startyaw, startpitch, startroll);
    const SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    float endyaw = cd.IgnoreYaw() ? startyaw : 0.0f;
    float endpitch = cd.IgnorePitch() ? startpitch : 0.0f;
    float endroll = cd.IgnoreRoll() ? startroll : 0.0f;
    CQuaternion targetr;
    targetr.FromEulerAngles(endyaw, endpitch, endroll);
    targetr = end.R() * targetr;
    return CTransfQ(end.T(), targetr);
}
inline unsigned int SR14SocketCI::UnlinkingEnabled() const { return flags.True(0x2); }
inline unsigned int CR14SocketCS::UnlinkingEnabled(SCompactPoolHandle hpool) const { const SR14SocketCI &ci = components.Get(hpool); return ci.UnlinkingEnabled(); }
}}

#include "engine/libs/components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14SocketCS::LinearConstraintDirection(SCompactPoolHandle hpool, CQuaternion &direction) const {
    SR14SocketCI &ci = components.Get(hpool);
    if (ci.linearconstraintdir.Valid()) {
        CTransformCS::MT *transformcs = ci.linearconstraintdir.ComponentSystem<CTransformCS>();
        SCompactPoolHandle htransform = ci.linearconstraintdir.Component();
        direction = transformcs->ComputeLocalToWorldTransfQ(htransform).R();
        return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketCD::SProperties::UsePhysics() const { return flags.True(0x80); }
inline unsigned int SR14SocketCI::LinkingEnabled() const { return flags.True(0x1); }
inline void SR14SocketCI::SetUnlinkingEnabled(unsigned int on) { flags.SetTo(0x2, on); }
inline void SR14SocketCI::SetPreviouslyLinked(unsigned int on) { flags.SetTo(0x4, on); }
inline unsigned int SR14SocketCI::Linked() const { return flags.True(0x8); }
inline void SR14SocketCI::SetLinked(unsigned int on) { flags.SetTo(0x8, on); }
inline unsigned int SR14SocketCI::ReservedForLink() const { return flags.True(0x10); }
inline void SR14SocketCI::SetReservedForLink(unsigned int on) { flags.SetTo(0x10, on); }
inline const CComponentHandle<CR14SocketPlugCS> &CR14SocketCS::LinkedObject(SCompactPoolHandle hpool) const { const SR14SocketCI &ci = components.Get(hpool); return ci.hsocketplug; }
inline CSymbol64 CR14SocketCS::ComponentName(SCompactPoolHandle hpool) const {
    const SR14SocketCI &ci = components.Get(hpool);
    const SR14SocketCD::SProperties &cd = (*datatable)[ci.dataidx];
    return cd.lookup.name;
}
inline unsigned int CR14SocketCS::LinkingEnabled(SCompactPoolHandle hpool) const { return components.Get(hpool).LinkingEnabled(); }
inline unsigned int CR14SocketCS::Linked(SCompactPoolHandle hpool) const {
    const SR14SocketCI &ci = components.Get(hpool);
    unsigned int linked = ci.Linked();
    unsigned int plugvalid = ci.hsocketplug.Valid();
    RAD_ASSERT(!linked || plugvalid);
    return linked && plugvalid;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketCI::FinishedLinkChange() const { return linkstate == 1; }
inline unsigned int CR14SocketCS::FinishedLinkChange(SCompactPoolHandle component) const { return components.Get(component).FinishedLinkChange(); }
inline unsigned int CR14SocketCS::ReservedForLink(SCompactPoolHandle component) const { return components.Get(component).ReservedForLink(); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketCD::SProperties::CanLink() const { return flags.True(0x2); }
inline unsigned int SR14SocketCD::SProperties::CanUnlink() const { return flags.True(0x4); }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14SocketPlugCS::Mask(SCompactPoolHandle hpool) const { return (*datatable)[components.Get(hpool).dataidx].mask; }
}}

namespace NRadEngine { namespace NRadGame {
inline const unsigned __int64 CR14SocketCS::LinkedObjectsMaskType(SCompactPoolHandle hpool) const {
    SR14SocketCI &ci = components.Get(hpool);
    return ci.hsocketplug.Valid() ? ci.hsocketplug.ComponentSystem<CR14SocketPlugCS>()->Mask(ci.hsocketplug.Component()) : 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14SocketCS::LinkedObjectNodeID(SCompactPoolHandle hpool) const {
    SR14SocketCI &ci = components.Get(hpool);
    CSymbol64 nodeid = kEmptySymbol;
    if (ci.hsocketplug.Valid())
        nodeid = ci.hsocketplug.NodeID();
    return nodeid;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14SocketCD::SProperties::SyncToLinearConstraint() const { return flags.True(8); }
}}

#include "components/cphysicscs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14SocketTransform::SR14SocketTransform() : type(4), angleranges(0.0f), attachmodelname(::NRadEngine::CSymbol64((__int64)-1)), attachjointname(::NRadEngine::CSymbol64((__int64)-1)), attachrefpointname(::NRadEngine::CSymbol64((__int64)-1)), modelattachoffset(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SocketCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14SocketCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14SocketCS::~CR14SocketCS() {}
}}
