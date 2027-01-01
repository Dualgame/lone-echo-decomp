#pragma once

#include "engine/libs/components/ccomponentresource.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { namespace NRadGame {
class CR14FrisbeeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14FrisbeeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14FrisbeeCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x15f3a6afeull; }
    CR14FrisbeeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeCR) == 96, "sizeof NRadEngine::NRadGame::CR14FrisbeeCR");
namespace NRadEngine { namespace NRadGame {
class CR14FrisbeeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14FrisbeeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14FrisbeeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetBotCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetBotCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetBotCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x1070499beull; }
    CR14NetBotCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetBotCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetBotCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetBotCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetBotCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetBotCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetBotCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetLeaderboardUICR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetLeaderboardUICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetLeaderboardUICR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x212bb76a4ull; }
    CR14NetLeaderboardUICR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLeaderboardUICR) == 96, "sizeof NRadEngine::NRadGame::CR14NetLeaderboardUICR");
namespace NRadEngine { namespace NRadGame {
class CR14NetLeaderboardUICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetLeaderboardUICR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLeaderboardUICRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetLeaderboardUICRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetPhysicsCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetPhysicsCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetPhysicsCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const;
    CR14NetPhysicsCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPhysicsCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetPhysicsCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetPhysicsCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetPhysicsCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPhysicsCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetPhysicsCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetSpectatorCameraCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetSpectatorCameraCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetSpectatorCameraCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x160cf7793ull; }
    CR14NetSpectatorCameraCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetSpectatorCameraCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetSpectatorCameraCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetSpectatorCameraCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSpectatorCameraCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetSpectatorCameraCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetPunchCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetPunchCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x20f0206a8ull; }
    CR14NetPunchCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetPunchCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetPunchCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetPunchCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchableCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetPunchableCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetPunchableCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x15eb18177ull; }
    CR14NetPunchableCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchableCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetPunchableCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchableCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetPunchableCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchableCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetPunchableCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetTouchInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetTouchInteractCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x15ef255b2ull; }
    CR14NetTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipBroadcasterCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetVoipBroadcasterCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x211107715ull; }
    CR14NetVoipBroadcasterCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetVoipBroadcasterCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipBroadcasterCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetVoipBroadcasterCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetVoipBroadcasterCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipReceiverCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetVoipReceiverCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetVoipReceiverCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const;
    CR14NetVoipReceiverCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipReceiverCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetVoipReceiverCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipReceiverCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetVoipReceiverCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipReceiverCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetVoipReceiverCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerBroadcasterCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PlayerBroadcasterCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PlayerBroadcasterCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x15f09fc89ull; }
    CR14PlayerBroadcasterCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCR) == 96, "sizeof NRadEngine::NRadGame::CR14PlayerBroadcasterCR");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerBroadcasterCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PlayerBroadcasterCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PlayerBroadcasterCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NetTeleportGroupCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NetTeleportGroupCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NetTeleportGroupCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const;
    CR14NetTeleportGroupCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeleportGroupCR) == 96, "sizeof NRadEngine::NRadGame::CR14NetTeleportGroupCR");
namespace NRadEngine { namespace NRadGame {
class CR14NetTeleportGroupCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NetTeleportGroupCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeleportGroupCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NetTeleportGroupCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RemotePlayerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RemotePlayerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RemotePlayerCR"); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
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
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0x15f208d57ull; }
    CR14RemotePlayerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemotePlayerCR) == 96, "sizeof NRadEngine::NRadGame::CR14RemotePlayerCR");
namespace NRadEngine { namespace NRadGame {
class CR14RemotePlayerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RemotePlayerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemotePlayerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RemotePlayerCRI");

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FrisbeeCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetBotCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetLeaderboardUICR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetPhysicsCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetPunchCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetPunchableCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetSpectatorCameraCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetTeleportGroupCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetTouchInteractCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetVoipBroadcasterCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14NetVoipReceiverCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14PlayerBroadcasterCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned int CR14RemotePlayerCR::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
inline unsigned __int64 CR14NetPhysicsCR::Version() const { return 0x1070499beull; }
inline unsigned __int64 CR14NetTeleportGroupCR::Version() const { return 0x1070499beull; }
inline unsigned __int64 CR14NetVoipReceiverCR::Version() const { return 0x1070499beull; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14FrisbeeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14FrisbeeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetBotCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetBotCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetLeaderboardUICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetLeaderboardUICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetPhysicsCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetPhysicsCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetPunchCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetPunchCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetPunchableCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetPunchableCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetSpectatorCameraCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetSpectatorCameraCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetTeleportGroupCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetTeleportGroupCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetVoipBroadcasterCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetVoipBroadcasterCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14NetVoipReceiverCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NetVoipReceiverCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14PlayerBroadcasterCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PlayerBroadcasterCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline void CR14RemotePlayerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RemotePlayerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14FrisbeeCR::CR14FrisbeeCR(const CPresenceInit &init) : CComponentResource<SR14FrisbeeCD, 0>(init) {}
inline CR14NetBotCR::CR14NetBotCR(const CPresenceInit &init) : CComponentResource<SR14NetBotCD, 0>(init) {}
inline CR14NetLeaderboardUICR::CR14NetLeaderboardUICR(const CPresenceInit &init) : CComponentResource<SR14NetLeaderboardUICD, 0>(init) {}
inline CR14NetPhysicsCR::CR14NetPhysicsCR(const CPresenceInit &init) : CComponentResource<SR14NetPhysicsCD, 0>(init) {}
inline CR14NetPunchCR::CR14NetPunchCR(const CPresenceInit &init) : CComponentResource<SR14NetPunchCD, 0>(init) {}
inline CR14NetPunchableCR::CR14NetPunchableCR(const CPresenceInit &init) : CComponentResource<SR14NetPunchableCD, 0>(init) {}
inline CR14NetSpectatorCameraCR::CR14NetSpectatorCameraCR(const CPresenceInit &init) : CComponentResource<SR14NetSpectatorCameraCD, 0>(init) {}
inline CR14NetTeleportGroupCR::CR14NetTeleportGroupCR(const CPresenceInit &init) : CComponentResource<SR14NetTeleportGroupCD, 0>(init) {}
inline CR14NetTouchInteractCR::CR14NetTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14NetTouchInteractCD, 0>(init) {}
inline CR14NetVoipBroadcasterCR::CR14NetVoipBroadcasterCR(const CPresenceInit &init) : CComponentResource<SR14NetVoipBroadcasterCD, 0>(init) {}
inline CR14NetVoipReceiverCR::CR14NetVoipReceiverCR(const CPresenceInit &init) : CComponentResource<SR14NetVoipReceiverCD, 0>(init) {}
inline CR14PlayerBroadcasterCR::CR14PlayerBroadcasterCR(const CPresenceInit &init) : CComponentResource<SR14PlayerBroadcasterCD, 0>(init) {}
inline CR14RemotePlayerCR::CR14RemotePlayerCR(const CPresenceInit &init) : CComponentResource<SR14RemotePlayerCD, 0>(init) {}
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14FrisbeeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14FrisbeeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FrisbeeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14FrisbeeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14FrisbeeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14FrisbeeCR::Version_() { return 5892631294; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetBotCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetBotCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetBotCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetBotCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetBotCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetBotCR::Version_() { return 4412709310; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetLeaderboardUICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetLeaderboardUICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetLeaderboardUICR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetLeaderboardUICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetLeaderboardUICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetLeaderboardUICR::Version_() { return 8904210084; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetPhysicsCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetPhysicsCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPhysicsCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPhysicsCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetPhysicsCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetPhysicsCR::Version_() { return 4412709310; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetPunchCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetPunchCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPunchCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPunchCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetPunchCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetPunchCR::Version_() { return 8841725608; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetPunchableCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetPunchableCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPunchableCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPunchableCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetPunchableCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetPunchableCR::Version_() { return 5883658615; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetSpectatorCameraCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetSpectatorCameraCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetSpectatorCameraCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetSpectatorCameraCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetSpectatorCameraCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetSpectatorCameraCR::Version_() { return 5919176595; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetTeleportGroupCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetTeleportGroupCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetTeleportGroupCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetTeleportGroupCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetTeleportGroupCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetTeleportGroupCR::Version_() { return 4412709310; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetTouchInteractCR::Version_() { return 5887907250; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetVoipBroadcasterCR::Version_() { return 8876226325; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NetVoipReceiverCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NetVoipReceiverCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetVoipReceiverCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetVoipReceiverCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NetVoipReceiverCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetVoipReceiverCR::Version_() { return 4412709310; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PlayerBroadcasterCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PlayerBroadcasterCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlayerBroadcasterCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlayerBroadcasterCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PlayerBroadcasterCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PlayerBroadcasterCR::Version_() { return 5889457289; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RemotePlayerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RemotePlayerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RemotePlayerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RemotePlayerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RemotePlayerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RemotePlayerCR::Version_() { return 5890936151; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine { namespace NRadGame {
}}
