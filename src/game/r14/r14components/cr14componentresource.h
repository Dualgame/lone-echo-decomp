#pragma once

#include "engine/libs/components/ccomponentresource.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "game/r14/r14components/cr14acknowledgementcs.h"
#include "game/r14/r14components/cr14approxphysicssimcs.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14bouncecs.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14components/cr14creditsuics.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14components/cr14dartcs.h"
#include "game/r14/r14components/cr14debughelmetuics.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "game/r14/r14components/cr14furymodulecs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/cr14gesturetargetcs.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14headlookcs.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohandtouchtypecs.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "game/r14/r14components/cr14inductiontouchinteractcs.h"
#include "game/r14/r14components/cr14inputpointercs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "game/r14/r14components/cr14killconditioncs.h"
#include "game/r14/r14components/cr14killvolcs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14menucontrollermodelcs.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14parentedconstraintcs.h"
#include "game/r14/r14components/cr14platformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14pointscancs.h"
#include "game/r14/r14components/cr14pointscanoverridecs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "game/r14/r14components/cr14propinputcs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14ragdollcs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14components/cr14rocketmancs.h"
#include "game/r14/r14components/cr14rotationconstraintcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14sandycs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/cr14standardpoics.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14components/cr14stickycs.h"
#include "game/r14/r14components/cr14stickysurfacecs.h"
#include "game/r14/r14components/cr14syncgrabcs.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "game/r14/r14components/cr14testmirrorcs.h"
#include "game/r14/r14components/cr14thrustcs.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14translatetohandtouchtypecs.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { namespace NRadGame {
class CR14AreaDialogueCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14AreaDialogueCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14AreaDialogueCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15dbde2c4ull; }
    CR14AreaDialogueCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AreaDialogueCR) == 96, "sizeof NRadEngine::NRadGame::CR14AreaDialogueCR");
namespace NRadEngine { namespace NRadGame {
class CR14AreaDialogueCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14AreaDialogueCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AreaDialogueCRI) == 24, "sizeof NRadEngine::NRadGame::CR14AreaDialogueCRI");
namespace NRadEngine { namespace NRadGame {
class CR14AtmosphereChangeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14AtmosphereChangeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14AtmosphereChangeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e1f67efull; }
    CR14AtmosphereChangeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AtmosphereChangeCR) == 96, "sizeof NRadEngine::NRadGame::CR14AtmosphereChangeCR");
namespace NRadEngine { namespace NRadGame {
class CR14AtmosphereChangeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14AtmosphereChangeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AtmosphereChangeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14AtmosphereChangeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14BatteryPackCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14BatteryPackCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14BatteryPackCR"); }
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
    virtual unsigned __int64 Version() const { return 0x36e579538ull; }
    CR14BatteryPackCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryPackCR) == 96, "sizeof NRadEngine::NRadGame::CR14BatteryPackCR");
namespace NRadEngine { namespace NRadGame {
class CR14BatteryPackCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14BatteryPackCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryPackCRI) == 24, "sizeof NRadEngine::NRadGame::CR14BatteryPackCRI");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14BioSporeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14BioSporeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f00e812ull; }
    CR14BioSporeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCR) == 96, "sizeof NRadEngine::NRadGame::CR14BioSporeCR");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14BioSporeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14BioSporeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeSpawnerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14BioSporeSpawnerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b5916885ull; }
    CR14BioSporeSpawnerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCR) == 96, "sizeof NRadEngine::NRadGame::CR14BioSporeSpawnerCR");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeSpawnerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14BioSporeSpawnerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14BioSporeSpawnerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14BodyCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14BodyCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14BodyCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15ee7b629ull; }
    CR14BodyCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BodyCR) == 96, "sizeof NRadEngine::NRadGame::CR14BodyCR");
namespace NRadEngine { namespace NRadGame {
class CR14BodyCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14BodyCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BodyCRI) == 24, "sizeof NRadEngine::NRadGame::CR14BodyCRI");
namespace NRadEngine { namespace NRadGame {
class CR14BounceCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14BounceCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14BounceCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e91e727ull; }
    CR14BounceCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BounceCR) == 96, "sizeof NRadEngine::NRadGame::CR14BounceCR");
namespace NRadEngine { namespace NRadGame {
class CR14BounceCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14BounceCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BounceCRI) == 24, "sizeof NRadEngine::NRadGame::CR14BounceCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ButtonInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ButtonInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ButtonInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f563de4ull; }
    CR14ButtonInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14ButtonInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14ButtonInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ButtonInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ButtonInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14CollisionCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14CollisionCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14CollisionCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e23077bull; }
    CR14CollisionCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionCR) == 96, "sizeof NRadEngine::NRadGame::CR14CollisionCR");
namespace NRadEngine { namespace NRadGame {
class CR14CollisionCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14CollisionCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionCRI) == 24, "sizeof NRadEngine::NRadGame::CR14CollisionCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ContactTrackerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ContactTrackerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ContactTrackerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e849feaull; }
    CR14ContactTrackerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ContactTrackerCR) == 96, "sizeof NRadEngine::NRadGame::CR14ContactTrackerCR");
namespace NRadEngine { namespace NRadGame {
class CR14ContactTrackerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ContactTrackerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ContactTrackerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ContactTrackerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14CreepyBioCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14CreepyBioCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14CreepyBioCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e94c341ull; }
    CR14CreepyBioCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepyBioCR) == 96, "sizeof NRadEngine::NRadGame::CR14CreepyBioCR");
namespace NRadEngine { namespace NRadGame {
class CR14CreepyBioCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14CreepyBioCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepyBioCRI) == 24, "sizeof NRadEngine::NRadGame::CR14CreepyBioCRI");
namespace NRadEngine { namespace NRadGame {
class CR14CutterToolCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14CutterToolCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14CutterToolCR"); }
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
    virtual unsigned __int64 Version() const { return 0x36a6778e7ull; }
    CR14CutterToolCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolCR) == 96, "sizeof NRadEngine::NRadGame::CR14CutterToolCR");
namespace NRadEngine { namespace NRadGame {
class CR14CutterToolCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14CutterToolCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolCRI) == 24, "sizeof NRadEngine::NRadGame::CR14CutterToolCRI");
namespace NRadEngine { namespace NRadGame {
class CR14DampenerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14DampenerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14DampenerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fe36998ull; }
    CR14DampenerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DampenerCR) == 96, "sizeof NRadEngine::NRadGame::CR14DampenerCR");
namespace NRadEngine { namespace NRadGame {
class CR14DampenerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14DampenerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DampenerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14DampenerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14DartCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14DartCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14DartCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e4d2f5dull; }
    CR14DartCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DartCR) == 96, "sizeof NRadEngine::NRadGame::CR14DartCR");
namespace NRadEngine { namespace NRadGame {
class CR14DartCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14DartCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DartCRI) == 24, "sizeof NRadEngine::NRadGame::CR14DartCRI");
namespace NRadEngine { namespace NRadGame {
class CR14DebugHelmetUICR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14DebugHelmetUICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14DebugHelmetUICR"); }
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
    virtual unsigned __int64 Version() const { return 0x15cb32405ull; }
    CR14DebugHelmetUICR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DebugHelmetUICR) == 96, "sizeof NRadEngine::NRadGame::CR14DebugHelmetUICR");
namespace NRadEngine { namespace NRadGame {
class CR14DebugHelmetUICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14DebugHelmetUICR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DebugHelmetUICRI) == 24, "sizeof NRadEngine::NRadGame::CR14DebugHelmetUICRI");
namespace NRadEngine { namespace NRadGame {
class CR14DialoguePOICR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14DialoguePOICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14DialoguePOICR"); }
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
    virtual unsigned __int64 Version() const { return 0x16002e804ull; }
    CR14DialoguePOICR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOICR) == 96, "sizeof NRadEngine::NRadGame::CR14DialoguePOICR");
namespace NRadEngine { namespace NRadGame {
class CR14DialoguePOICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14DialoguePOICR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DialoguePOICRI) == 24, "sizeof NRadEngine::NRadGame::CR14DialoguePOICRI");
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14FutureCuttableCD,1> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14FutureCuttableCR"); }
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
    virtual unsigned __int64 Version() const { return 0x20cbf1931ull; }
    CR14FutureCuttableCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCR) == 96, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCR");
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14FutureCuttableCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableCRI) == 24, "sizeof NRadEngine::NRadGame::CR14FutureCuttableCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HeadlookCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HeadlookCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HeadlookCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e029807ull; }
    CR14HeadlookCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadlookCR) == 96, "sizeof NRadEngine::NRadGame::CR14HeadlookCR");
namespace NRadEngine { namespace NRadGame {
class CR14HeadlookCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HeadlookCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadlookCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HeadlookCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HoloArcInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HoloArcInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HoloArcInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x26127459dull; }
    CR14HoloArcInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloArcInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14HoloArcInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14HoloArcInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HoloArcInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloArcInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HoloArcInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HoloControlPanelInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HoloControlPanelInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x261368dd5ull; }
    CR14HoloControlPanelInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14HoloControlPanelInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14HoloControlPanelInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HoloControlPanelInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HoloControlPanelInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HoloHoldInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HoloHoldInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HoloHoldInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x2619e61afull; }
    CR14HoloHoldInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloHoldInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14HoloHoldInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14HoloHoldInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HoloHoldInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloHoldInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HoloHoldInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HoloJunctionInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HoloJunctionInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x261539225ull; }
    CR14HoloJunctionInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14HoloJunctionInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14HoloJunctionInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HoloJunctionInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HoloJunctionInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HoloRingsInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HoloRingsInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HoloRingsInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x2b6daa09full; }
    CR14HoloRingsInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloRingsInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14HoloRingsInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14HoloRingsInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HoloRingsInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloRingsInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HoloRingsInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHandTouchTypeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ImpulseToHandTouchTypeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fd4b670ull; }
    CR14ImpulseToHandTouchTypeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR) == 96, "sizeof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHandTouchTypeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHand2WayTouchTypeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ImpulseToHand2WayTouchTypeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ImpulseToHand2WayTouchTypeCR"); }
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
    CR14ImpulseToHand2WayTouchTypeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR) == 96, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHand2WayTouchTypeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHand2Way2HandTouchTypeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ImpulseToHand2Way2HandTouchTypeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f256805ull; }
    CR14ImpulseToHand2Way2HandTouchTypeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR) == 96, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHand2Way2HandTouchTypeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14InAtmosphereCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14InAtmosphereCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14InAtmosphereCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e4d5c95ull; }
    CR14InAtmosphereCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InAtmosphereCR) == 96, "sizeof NRadEngine::NRadGame::CR14InAtmosphereCR");
namespace NRadEngine { namespace NRadGame {
class CR14InAtmosphereCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14InAtmosphereCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InAtmosphereCRI) == 24, "sizeof NRadEngine::NRadGame::CR14InAtmosphereCRI");
namespace NRadEngine { namespace NRadGame {
class CR14InductionSliderInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14InductionSliderInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14InductionSliderInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x26090791eull; }
    CR14InductionSliderInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionSliderInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14InductionSliderInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14InductionSliderInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14InductionSliderInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionSliderInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14InductionSliderInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14InductionTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14InductionTouchInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14InductionTouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b405447full; }
    CR14InductionTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14InductionTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14InductionTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14InductionTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14InductionTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14InteractOutputCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14InteractOutputCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14InteractOutputCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15d2098b0ull; }
    CR14InteractOutputCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InteractOutputCR) == 96, "sizeof NRadEngine::NRadGame::CR14InteractOutputCR");
namespace NRadEngine { namespace NRadGame {
class CR14InteractOutputCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14InteractOutputCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InteractOutputCRI) == 24, "sizeof NRadEngine::NRadGame::CR14InteractOutputCRI");
namespace NRadEngine { namespace NRadGame {
class CR14JunctionTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14JunctionTouchInteractCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14JunctionTouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x263db499dull; }
    CR14JunctionTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14JunctionTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14JunctionTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14JunctionTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14JunctionTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14JunctionTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14KillConditionCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14KillConditionCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14KillConditionCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e9aeb09ull; }
    CR14KillConditionCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillConditionCR) == 96, "sizeof NRadEngine::NRadGame::CR14KillConditionCR");
namespace NRadEngine { namespace NRadGame {
class CR14KillConditionCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14KillConditionCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillConditionCRI) == 24, "sizeof NRadEngine::NRadGame::CR14KillConditionCRI");
namespace NRadEngine { namespace NRadGame {
class CR14KillVolCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14KillVolCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14KillVolCR"); }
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
    virtual unsigned __int64 Version() const { return 0x4c936b778ull; }
    CR14KillVolCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillVolCR) == 96, "sizeof NRadEngine::NRadGame::CR14KillVolCR");
namespace NRadEngine { namespace NRadGame {
class CR14KillVolCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14KillVolCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillVolCRI) == 24, "sizeof NRadEngine::NRadGame::CR14KillVolCRI");
namespace NRadEngine { namespace NRadGame {
class CR14LevelTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14LevelTouchInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14LevelTouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15dadc21dull; }
    CR14LevelTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14LevelTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14LevelTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14LevelTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14LevelTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14LinearConstraintTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14LinearConstraintTouchInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14LinearConstraintTouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x420d43dfbull; }
    CR14LinearConstraintTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14LinearConstraintTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14LinearPositionConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14LinearPositionConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14LinearPositionConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1605f45f3ull; }
    CR14LinearPositionConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14LinearPositionConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14LinearPositionConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14LinearPositionConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14LinearPositionConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14FlagCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14FlagCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14FlagCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b53a6865ull; }
    CR14FlagCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagCR) == 96, "sizeof NRadEngine::NRadGame::CR14FlagCR");
namespace NRadEngine { namespace NRadGame {
class CR14FlagCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14FlagCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagCRI) == 24, "sizeof NRadEngine::NRadGame::CR14FlagCRI");
namespace NRadEngine { namespace NRadGame {
class CR14FlagBaseCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14FlagBaseCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14FlagBaseCR"); }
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
    virtual unsigned __int64 Version() const { return 0x160129d9eull; }
    CR14FlagBaseCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseCR) == 96, "sizeof NRadEngine::NRadGame::CR14FlagBaseCR");
namespace NRadEngine { namespace NRadGame {
class CR14FlagBaseCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14FlagBaseCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseCRI) == 24, "sizeof NRadEngine::NRadGame::CR14FlagBaseCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveTrackerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ObjectiveTrackerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ObjectiveTrackerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b72bd2feull; }
    CR14ObjectiveTrackerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCR) == 96, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCR");
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveTrackerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ObjectiveTrackerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14OrientationConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14OrientationConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14OrientationConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1605f5d51ull; }
    CR14OrientationConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientationConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14OrientationConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14OrientationConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14OrientationConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientationConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14OrientationConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14OrientWithHandAroundAxisTouchTypeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14OrientWithHandAroundAxisTouchTypeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14OrientWithHandAroundAxisTouchTypeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e2f1535ull; }
    CR14OrientWithHandAroundAxisTouchTypeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR) == 96, "sizeof NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR");
namespace NRadEngine { namespace NRadGame {
class CR14OrientWithHandAroundAxisTouchTypeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PlatformCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PlatformCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PlatformCR"); }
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
    virtual unsigned __int64 Version() const { return 0x20b6df1ffull; }
    CR14PlatformCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlatformCR) == 96, "sizeof NRadEngine::NRadGame::CR14PlatformCR");
namespace NRadEngine { namespace NRadGame {
class CR14PlatformCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PlatformCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlatformCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PlatformCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerNavCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PlayerNavCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PlayerNavCR"); }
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
    virtual unsigned __int64 Version() const { return 0x2c010ea6cull; }
    CR14PlayerNavCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerNavCR) == 96, "sizeof NRadEngine::NRadGame::CR14PlayerNavCR");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerNavCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PlayerNavCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerNavCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PlayerNavCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PointScanCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PointScanCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PointScanCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b916cc79ull; }
    CR14PointScanCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanCR) == 96, "sizeof NRadEngine::NRadGame::CR14PointScanCR");
namespace NRadEngine { namespace NRadGame {
class CR14PointScanCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PointScanCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PointScanCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PositionConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PositionConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PositionConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1606750f8ull; }
    CR14PositionConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PositionConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14PositionConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14PositionConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PositionConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PositionConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PositionConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PowerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PowerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PowerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x20e460524ull; }
    CR14PowerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerCR) == 96, "sizeof NRadEngine::NRadGame::CR14PowerCR");
namespace NRadEngine { namespace NRadGame {
class CR14PowerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PowerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PowerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PowerFieldSensorCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PowerFieldSensorCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PowerFieldSensorCR"); }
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
    virtual unsigned __int64 Version() const { return 0x2c062b9a7ull; }
    CR14PowerFieldSensorCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerFieldSensorCR) == 96, "sizeof NRadEngine::NRadGame::CR14PowerFieldSensorCR");
namespace NRadEngine { namespace NRadGame {
class CR14PowerFieldSensorCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PowerFieldSensorCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerFieldSensorCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PowerFieldSensorCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PropInputCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PropInputCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PropInputCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e8cbddfull; }
    CR14PropInputCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PropInputCR) == 96, "sizeof NRadEngine::NRadGame::CR14PropInputCR");
namespace NRadEngine { namespace NRadGame {
class CR14PropInputCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PropInputCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PropInputCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PropInputCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RadiationCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RadiationCR"); }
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
    virtual unsigned __int64 Version() const { return 0x5bed39692ull; }
    CR14RadiationCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCR) == 96, "sizeof NRadEngine::NRadGame::CR14RadiationCR");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RadiationCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RadiationCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationShieldsCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RadiationShieldsCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RadiationShieldsCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e3335ceull; }
    CR14RadiationShieldsCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationShieldsCR) == 96, "sizeof NRadEngine::NRadGame::CR14RadiationShieldsCR");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationShieldsCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RadiationShieldsCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationShieldsCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RadiationShieldsCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RigidAttachConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RigidAttachConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RigidAttachConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1602c1ab7ull; }
    CR14RigidAttachConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14RigidAttachConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14RigidAttachConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RigidAttachConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RigidAttachConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RocketManCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RocketManCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RocketManCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15de50489ull; }
    CR14RocketManCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RocketManCR) == 96, "sizeof NRadEngine::NRadGame::CR14RocketManCR");
namespace NRadEngine { namespace NRadGame {
class CR14RocketManCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RocketManCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RocketManCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RocketManCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RotationConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RotationConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RotationConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x41ff294ebull; }
    CR14RotationConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RotationConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14RotationConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14RotationConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RotationConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RotationConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RotationConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RumbleCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RumbleCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RumbleCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e9ae8eeull; }
    CR14RumbleCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleCR) == 96, "sizeof NRadEngine::NRadGame::CR14RumbleCR");
namespace NRadEngine { namespace NRadGame {
class CR14RumbleCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RumbleCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RumbleCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SandyCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SandyCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SandyCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e018228ull; }
    CR14SandyCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SandyCR) == 96, "sizeof NRadEngine::NRadGame::CR14SandyCR");
namespace NRadEngine { namespace NRadGame {
class CR14SandyCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SandyCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SandyCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SandyCRI");
namespace NRadEngine { namespace NRadGame {
class CR14AcknowledgementCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14AcknowledgementCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14AcknowledgementCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f8f3bd5ull; }
    CR14AcknowledgementCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AcknowledgementCR) == 96, "sizeof NRadEngine::NRadGame::CR14AcknowledgementCR");
namespace NRadEngine { namespace NRadGame {
class CR14AcknowledgementCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14AcknowledgementCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AcknowledgementCRI) == 24, "sizeof NRadEngine::NRadGame::CR14AcknowledgementCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ScanningToolCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ScanningToolCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ScanningToolCR"); }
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
    virtual unsigned __int64 Version() const { return 0x36a135a1full; }
    CR14ScanningToolCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolCR) == 96, "sizeof NRadEngine::NRadGame::CR14ScanningToolCR");
namespace NRadEngine { namespace NRadGame {
class CR14ScanningToolCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ScanningToolCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ScanningToolCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SnapshotToolCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SnapshotToolCR"); }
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
    virtual unsigned __int64 Version() const { return 0x263ccd25aull; }
    CR14SnapshotToolCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolCR) == 96, "sizeof NRadEngine::NRadGame::CR14SnapshotToolCR");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SnapshotToolCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SnapshotToolCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SocketCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SocketCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SocketCR"); }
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
    virtual unsigned __int64 Version() const { return 0x2666f3ae8ull; }
    CR14SocketCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketCR) == 96, "sizeof NRadEngine::NRadGame::CR14SocketCR");
namespace NRadEngine { namespace NRadGame {
class CR14SocketCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SocketCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SocketCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SocketPlugCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SocketPlugCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SocketPlugCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b6eff9e8ull; }
    CR14SocketPlugCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketPlugCR) == 96, "sizeof NRadEngine::NRadGame::CR14SocketPlugCR");
namespace NRadEngine { namespace NRadGame {
class CR14SocketPlugCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SocketPlugCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SocketPlugCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SocketPlugCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SpaceballCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SpaceballCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SpaceballCR"); }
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
    virtual unsigned __int64 Version() const { return 0x41cd97a71ull; }
    CR14SpaceballCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpaceballCR) == 96, "sizeof NRadEngine::NRadGame::CR14SpaceballCR");
namespace NRadEngine { namespace NRadGame {
class CR14SpaceballCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SpaceballCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpaceballCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SpaceballCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SpawnPointCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SpawnPointCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SpawnPointCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fbc2270ull; }
    CR14SpawnPointCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnPointCR) == 96, "sizeof NRadEngine::NRadGame::CR14SpawnPointCR");
namespace NRadEngine { namespace NRadGame {
class CR14SpawnPointCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SpawnPointCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnPointCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SpawnPointCRI");
namespace NRadEngine { namespace NRadGame {
class CR14StaticArtTouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14StaticArtTouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15dadc1ceull; }
    CR14StaticArtTouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StaticArtTouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14StaticArtTouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14StaticArtTouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14StaticArtTouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StaticArtTouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14StaticArtTouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14StickyCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14StickyCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14StickyCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1605129d8ull; }
    CR14StickyCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickyCR) == 96, "sizeof NRadEngine::NRadGame::CR14StickyCR");
namespace NRadEngine { namespace NRadGame {
class CR14StickyCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14StickyCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickyCRI) == 24, "sizeof NRadEngine::NRadGame::CR14StickyCRI");
namespace NRadEngine { namespace NRadGame {
class CR14StickySurfaceCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14StickySurfaceCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14StickySurfaceCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e53ba64ull; }
    CR14StickySurfaceCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickySurfaceCR) == 96, "sizeof NRadEngine::NRadGame::CR14StickySurfaceCR");
namespace NRadEngine { namespace NRadGame {
class CR14StickySurfaceCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14StickySurfaceCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickySurfaceCRI) == 24, "sizeof NRadEngine::NRadGame::CR14StickySurfaceCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SyncGrabCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SyncGrabCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SyncGrabCR"); }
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
    virtual unsigned __int64 Version() const { return 0x264f92918ull; }
    CR14SyncGrabCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SyncGrabCR) == 96, "sizeof NRadEngine::NRadGame::CR14SyncGrabCR");
namespace NRadEngine { namespace NRadGame {
class CR14SyncGrabCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SyncGrabCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SyncGrabCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SyncGrabCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ThrustCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ThrustCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ThrustCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e274f4aull; }
    CR14ThrustCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrustCR) == 96, "sizeof NRadEngine::NRadGame::CR14ThrustCR");
namespace NRadEngine { namespace NRadGame {
class CR14ThrustCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ThrustCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrustCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ThrustCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ToolAbilityCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ToolAbilityCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15d40548dull; }
    CR14ToolAbilityCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityCR) == 96, "sizeof NRadEngine::NRadGame::CR14ToolAbilityCR");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ToolAbilityCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ToolAbilityCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityManagerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ToolAbilityManagerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ToolAbilityManagerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15ceebbffull; }
    CR14ToolAbilityManagerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCR) == 96, "sizeof NRadEngine::NRadGame::CR14ToolAbilityManagerCR");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityManagerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ToolAbilityManagerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ToolAbilityManagerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14TouchAnimBlendersCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14TouchAnimBlendersCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14TouchAnimBlendersCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15d2353e6ull; }
    CR14TouchAnimBlendersCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCR) == 96, "sizeof NRadEngine::NRadGame::CR14TouchAnimBlendersCR");
namespace NRadEngine { namespace NRadGame {
class CR14TouchAnimBlendersCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14TouchAnimBlendersCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchAnimBlendersCRI) == 24, "sizeof NRadEngine::NRadGame::CR14TouchAnimBlendersCRI");
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14TouchInteractCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14TouchInteractCR"); }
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
    virtual unsigned __int64 Version() const { return 0x16011b1b9ull; }
    CR14TouchInteractCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCR) == 96, "sizeof NRadEngine::NRadGame::CR14TouchInteractCR");
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14TouchInteractCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCRI) == 24, "sizeof NRadEngine::NRadGame::CR14TouchInteractCRI");
namespace NRadEngine { namespace NRadGame {
class CR14GripSurfaceCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14GripSurfaceCD,2> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14GripSurfaceCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e9b095full; }
    CR14GripSurfaceCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GripSurfaceCR) == 96, "sizeof NRadEngine::NRadGame::CR14GripSurfaceCR");
namespace NRadEngine { namespace NRadGame {
class CR14GripSurfaceCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14GripSurfaceCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GripSurfaceCRI) == 24, "sizeof NRadEngine::NRadGame::CR14GripSurfaceCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HandAnimatorCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HandAnimatorCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HandAnimatorCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15edbd084ull; }
    CR14HandAnimatorCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandAnimatorCR) == 96, "sizeof NRadEngine::NRadGame::CR14HandAnimatorCR");
namespace NRadEngine { namespace NRadGame {
class CR14HandAnimatorCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HandAnimatorCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandAnimatorCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HandAnimatorCRI");
namespace NRadEngine { namespace NRadGame {
class CR14TranslateToHandTouchTypeCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14TranslateToHandTouchTypeCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14TranslateToHandTouchTypeCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15e2de344ull; }
    CR14TranslateToHandTouchTypeCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR) == 96, "sizeof NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR");
namespace NRadEngine { namespace NRadGame {
class CR14TranslateToHandTouchTypeCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCRI) == 24, "sizeof NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCRI");
namespace NRadEngine { namespace NRadGame {
class CR14NoLinearVelocityUntilTouchedCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14NoLinearVelocityUntilTouchedCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15ed3e6ffull; }
    CR14NoLinearVelocityUntilTouchedCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR) == 96, "sizeof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR");
namespace NRadEngine { namespace NRadGame {
class CR14NoLinearVelocityUntilTouchedCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCRI) == 24, "sizeof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCRI");
namespace NRadEngine { namespace NRadGame {
class CR14TestMirrorCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14TestMirrorCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14TestMirrorCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15eb0487aull; }
    CR14TestMirrorCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TestMirrorCR) == 96, "sizeof NRadEngine::NRadGame::CR14TestMirrorCR");
namespace NRadEngine { namespace NRadGame {
class CR14TestMirrorCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14TestMirrorCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TestMirrorCRI) == 24, "sizeof NRadEngine::NRadGame::CR14TestMirrorCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ApproxPhysicsSimCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ApproxPhysicsSimCR"); }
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
    virtual unsigned __int64 Version() const { return 0x160400e68ull; }
    CR14ApproxPhysicsSimCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCR) == 96, "sizeof NRadEngine::NRadGame::CR14ApproxPhysicsSimCR");
namespace NRadEngine { namespace NRadGame {
class CR14ApproxPhysicsSimCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ApproxPhysicsSimCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ApproxPhysicsSimCRI");
namespace NRadEngine { namespace NRadGame {
class CR14PointScanOverrideCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14PointScanOverrideCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14PointScanOverrideCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1601ee3f3ull; }
    CR14PointScanOverrideCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanOverrideCR) == 96, "sizeof NRadEngine::NRadGame::CR14PointScanOverrideCR");
namespace NRadEngine { namespace NRadGame {
class CR14PointScanOverrideCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PointScanOverrideCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanOverrideCRI) == 24, "sizeof NRadEngine::NRadGame::CR14PointScanOverrideCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HandGestureOverrideCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HandGestureOverrideCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HandGestureOverrideCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f26e62cull; }
    CR14HandGestureOverrideCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandGestureOverrideCR) == 96, "sizeof NRadEngine::NRadGame::CR14HandGestureOverrideCR");
namespace NRadEngine { namespace NRadGame {
class CR14HandGestureOverrideCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HandGestureOverrideCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandGestureOverrideCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HandGestureOverrideCRI");
namespace NRadEngine { namespace NRadGame {
class CR14GestureTargetCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14GestureTargetCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14GestureTargetCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f3296f8ull; }
    CR14GestureTargetCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GestureTargetCR) == 96, "sizeof NRadEngine::NRadGame::CR14GestureTargetCR");
namespace NRadEngine { namespace NRadGame {
class CR14GestureTargetCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14GestureTargetCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GestureTargetCRI) == 24, "sizeof NRadEngine::NRadGame::CR14GestureTargetCRI");
namespace NRadEngine { namespace NRadGame {
class CR14SliderCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SliderCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SliderCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1b677f6dcull; }
    CR14SliderCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderCR) == 96, "sizeof NRadEngine::NRadGame::CR14SliderCR");
namespace NRadEngine { namespace NRadGame {
class CR14SliderCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SliderCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SliderCRI");
namespace NRadEngine { namespace NRadGame {
class CR14HuskCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14HuskCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14HuskCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1605fb8f8ull; }
    CR14HuskCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCR) == 96, "sizeof NRadEngine::NRadGame::CR14HuskCR");
namespace NRadEngine { namespace NRadGame {
class CR14HuskCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14HuskCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCRI) == 24, "sizeof NRadEngine::NRadGame::CR14HuskCRI");
namespace NRadEngine { namespace NRadGame {
class CR14VRMenuWidgetCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14VRMenuWidgetCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14VRMenuWidgetCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15dc17274ull; }
    CR14VRMenuWidgetCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14VRMenuWidgetCR) == 96, "sizeof NRadEngine::NRadGame::CR14VRMenuWidgetCR");
namespace NRadEngine { namespace NRadGame {
class CR14VRMenuWidgetCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14VRMenuWidgetCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14VRMenuWidgetCRI) == 24, "sizeof NRadEngine::NRadGame::CR14VRMenuWidgetCRI");
namespace NRadEngine { namespace NRadGame {
class CR14InputPointerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14InputPointerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14InputPointerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fc5278aull; }
    CR14InputPointerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InputPointerCR) == 96, "sizeof NRadEngine::NRadGame::CR14InputPointerCR");
namespace NRadEngine { namespace NRadGame {
class CR14InputPointerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14InputPointerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InputPointerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14InputPointerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationReadoutCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RadiationReadoutCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RadiationReadoutCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fce2683ull; }
    CR14RadiationReadoutCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationReadoutCR) == 96, "sizeof NRadEngine::NRadGame::CR14RadiationReadoutCR");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationReadoutCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RadiationReadoutCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationReadoutCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RadiationReadoutCRI");
namespace NRadEngine { namespace NRadGame {
class CR14ParentedConstraintCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14ParentedConstraintCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14ParentedConstraintCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15fd501c5ull; }
    CR14ParentedConstraintCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ParentedConstraintCR) == 96, "sizeof NRadEngine::NRadGame::CR14ParentedConstraintCR");
namespace NRadEngine { namespace NRadGame {
class CR14ParentedConstraintCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14ParentedConstraintCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ParentedConstraintCRI) == 24, "sizeof NRadEngine::NRadGame::CR14ParentedConstraintCRI");
namespace NRadEngine { namespace NRadGame {
class CR14MenuControllerModelCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14MenuControllerModelCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14MenuControllerModelCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15ffef5e0ull; }
    CR14MenuControllerModelCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuControllerModelCR) == 96, "sizeof NRadEngine::NRadGame::CR14MenuControllerModelCR");
namespace NRadEngine { namespace NRadGame {
class CR14MenuControllerModelCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14MenuControllerModelCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuControllerModelCRI) == 24, "sizeof NRadEngine::NRadGame::CR14MenuControllerModelCRI");
namespace NRadEngine { namespace NRadGame {
class CR14MenuPlayerCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14MenuPlayerCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14MenuPlayerCR"); }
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
    virtual unsigned __int64 Version() const { return 0x160646a06ull; }
    CR14MenuPlayerCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerCR) == 96, "sizeof NRadEngine::NRadGame::CR14MenuPlayerCR");
namespace NRadEngine { namespace NRadGame {
class CR14MenuPlayerCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14MenuPlayerCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerCRI) == 24, "sizeof NRadEngine::NRadGame::CR14MenuPlayerCRI");
namespace NRadEngine { namespace NRadGame {
class CR14CreditsUICR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14CreditsUICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14CreditsUICR"); }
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
    virtual unsigned __int64 Version() const { return 0x1604a2775ull; }
    CR14CreditsUICR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreditsUICR) == 96, "sizeof NRadEngine::NRadGame::CR14CreditsUICR");
namespace NRadEngine { namespace NRadGame {
class CR14CreditsUICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14CreditsUICR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreditsUICRI) == 24, "sizeof NRadEngine::NRadGame::CR14CreditsUICRI");
namespace NRadEngine { namespace NRadGame {
class CR14SmoothAttacherCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14SmoothAttacherCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14SmoothAttacherCR"); }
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
    virtual unsigned __int64 Version() const { return 0x1605758afull; }
    CR14SmoothAttacherCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SmoothAttacherCR) == 96, "sizeof NRadEngine::NRadGame::CR14SmoothAttacherCR");
namespace NRadEngine { namespace NRadGame {
class CR14SmoothAttacherCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14SmoothAttacherCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SmoothAttacherCRI) == 24, "sizeof NRadEngine::NRadGame::CR14SmoothAttacherCRI");
namespace NRadEngine { namespace NRadGame {
class CR14StandardPOICR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14StandardPOICD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14StandardPOICR"); }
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
    virtual unsigned __int64 Version() const { return 0x1603d3820ull; }
    CR14StandardPOICR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StandardPOICR) == 96, "sizeof NRadEngine::NRadGame::CR14StandardPOICR");
namespace NRadEngine { namespace NRadGame {
class CR14StandardPOICRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14StandardPOICR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StandardPOICRI) == 24, "sizeof NRadEngine::NRadGame::CR14StandardPOICRI");
namespace NRadEngine { namespace NRadGame {
class CR14FuryModuleCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14FuryModuleCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14FuryModuleCR"); }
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
    virtual unsigned __int64 Version() const { return 0x16097cbc4ull; }
    CR14FuryModuleCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryModuleCR) == 96, "sizeof NRadEngine::NRadGame::CR14FuryModuleCR");
namespace NRadEngine { namespace NRadGame {
class CR14FuryModuleCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14FuryModuleCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryModuleCRI) == 24, "sizeof NRadEngine::NRadGame::CR14FuryModuleCRI");
namespace NRadEngine { namespace NRadGame {
class CR14RagdollCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14RagdollCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14RagdollCR"); }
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
    CR14RagdollCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RagdollCR) == 96, "sizeof NRadEngine::NRadGame::CR14RagdollCR");
namespace NRadEngine { namespace NRadGame {
class CR14RagdollCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14RagdollCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RagdollCRI) == 24, "sizeof NRadEngine::NRadGame::CR14RagdollCRI");
namespace NRadEngine { namespace NRadGame {
class CR14TagCR : public ::NRadEngine::CComponentResource<::NRadEngine::NRadGame::SR14TagCD,0> {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_() { return RAD_SYM("CR14TagCR"); }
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
    virtual unsigned __int64 Version() const { return 0x15f8f2bb8ull; }
    CR14TagCR(const ::NRadEngine::CPresenceInit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TagCR) == 96, "sizeof NRadEngine::NRadGame::CR14TagCR");
namespace NRadEngine { namespace NRadGame {
class CR14TagCRI : public ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14TagCR> {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TagCRI) == 24, "sizeof NRadEngine::NRadGame::CR14TagCRI");

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14ImpulseToHand2WayTouchTypeCR::Version() const { return 0x15f256805ull; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14AcknowledgementCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14AcknowledgementCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14AcknowledgementCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ApproxPhysicsSimCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ApproxPhysicsSimCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ApproxPhysicsSimCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14AreaDialogueCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14AreaDialogueCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14AreaDialogueCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14AtmosphereChangeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14AtmosphereChangeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14AtmosphereChangeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14BatteryPackCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14BatteryPackCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14BatteryPackCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14BioSporeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14BioSporeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14BioSporeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14BioSporeSpawnerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14BioSporeSpawnerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14BioSporeSpawnerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14BodyCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14BodyCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14BodyCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14BounceCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14BounceCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14BounceCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ButtonInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ButtonInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ButtonInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14CollisionCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14CollisionCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14CollisionCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ContactTrackerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ContactTrackerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ContactTrackerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14CreditsUICR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14CreditsUICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14CreditsUICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14CreepyBioCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14CreepyBioCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14CreepyBioCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14CutterToolCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14CutterToolCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14CutterToolCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14DampenerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14DampenerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14DampenerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14DartCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14DartCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14DartCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14DebugHelmetUICR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14DebugHelmetUICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14DebugHelmetUICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14DialoguePOICR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14DialoguePOICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14DialoguePOICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14FlagBaseCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14FlagBaseCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14FlagBaseCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14FlagCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14FlagCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14FlagCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14FuryModuleCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14FuryModuleCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14FuryModuleCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14FutureCuttableCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14FutureCuttableCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14FutureCuttableCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14GestureTargetCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14GestureTargetCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14GestureTargetCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14GripSurfaceCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14GripSurfaceCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14GripSurfaceCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HandAnimatorCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HandAnimatorCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HandAnimatorCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HandGestureOverrideCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HandGestureOverrideCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HandGestureOverrideCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HeadlookCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HeadlookCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HeadlookCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HoloArcInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HoloArcInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HoloArcInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HoloControlPanelInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HoloControlPanelInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HoloControlPanelInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HoloHoldInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HoloHoldInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HoloHoldInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HoloJunctionInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HoloJunctionInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HoloJunctionInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HoloRingsInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HoloRingsInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HoloRingsInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14HuskCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14HuskCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14HuskCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ImpulseToHand2Way2HandTouchTypeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ImpulseToHand2Way2HandTouchTypeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ImpulseToHand2Way2HandTouchTypeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ImpulseToHand2WayTouchTypeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ImpulseToHand2WayTouchTypeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ImpulseToHand2WayTouchTypeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ImpulseToHandTouchTypeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ImpulseToHandTouchTypeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ImpulseToHandTouchTypeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14InAtmosphereCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14InAtmosphereCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14InAtmosphereCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14InductionSliderInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14InductionSliderInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14InductionSliderInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14InductionTouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14InductionTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14InductionTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14InputPointerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14InputPointerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14InputPointerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14InteractOutputCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14InteractOutputCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14InteractOutputCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14JunctionTouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14JunctionTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14JunctionTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14KillConditionCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14KillConditionCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14KillConditionCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14KillVolCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14KillVolCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14KillVolCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14LevelTouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14LevelTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14LevelTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14LinearConstraintTouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14LinearConstraintTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14LinearConstraintTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14LinearPositionConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14LinearPositionConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14LinearPositionConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14MenuControllerModelCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14MenuControllerModelCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14MenuControllerModelCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14MenuPlayerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14MenuPlayerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14MenuPlayerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14NoLinearVelocityUntilTouchedCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14NoLinearVelocityUntilTouchedCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14NoLinearVelocityUntilTouchedCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ObjectiveTrackerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ObjectiveTrackerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ObjectiveTrackerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14OrientWithHandAroundAxisTouchTypeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14OrientWithHandAroundAxisTouchTypeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14OrientWithHandAroundAxisTouchTypeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14OrientationConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14OrientationConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14OrientationConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ParentedConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ParentedConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ParentedConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PlatformCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PlatformCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PlatformCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PlayerNavCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PlayerNavCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PlayerNavCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PointScanCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PointScanCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PointScanCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PointScanOverrideCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PointScanOverrideCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PointScanOverrideCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PositionConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PositionConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PositionConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PowerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PowerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PowerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PowerFieldSensorCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PowerFieldSensorCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PowerFieldSensorCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14PropInputCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14PropInputCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14PropInputCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RadiationCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RadiationCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RadiationCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RadiationReadoutCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RadiationReadoutCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RadiationReadoutCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RadiationShieldsCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RadiationShieldsCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RadiationShieldsCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RigidAttachConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RigidAttachConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RigidAttachConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RocketManCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RocketManCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RocketManCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RotationConstraintCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RotationConstraintCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RotationConstraintCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14RumbleCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RumbleCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RumbleCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SandyCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SandyCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SandyCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ScanningToolCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ScanningToolCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ScanningToolCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SliderCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SliderCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SliderCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SmoothAttacherCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SmoothAttacherCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SmoothAttacherCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SnapshotToolCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SnapshotToolCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SnapshotToolCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SocketCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SocketCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SocketCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SocketPlugCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SocketPlugCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SocketPlugCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SpaceballCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SpaceballCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SpaceballCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SpawnPointCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SpawnPointCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SpawnPointCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14StandardPOICR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14StandardPOICR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14StandardPOICR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14StaticArtTouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14StaticArtTouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14StaticArtTouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14StickyCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14StickyCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14StickyCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14StickySurfaceCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14StickySurfaceCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14StickySurfaceCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14SyncGrabCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14SyncGrabCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14SyncGrabCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14TagCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14TagCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14TagCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14TestMirrorCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14TestMirrorCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14TestMirrorCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ThrustCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ThrustCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ThrustCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ToolAbilityCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ToolAbilityCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ToolAbilityCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14ToolAbilityManagerCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14ToolAbilityManagerCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14ToolAbilityManagerCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14TouchAnimBlendersCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14TouchAnimBlendersCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14TouchAnimBlendersCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14TouchInteractCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14TouchInteractCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14TouchInteractCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14TranslateToHandTouchTypeCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14TranslateToHandTouchTypeCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14TranslateToHandTouchTypeCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline unsigned int CR14VRMenuWidgetCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14VRMenuWidgetCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14VRMenuWidgetCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14AcknowledgementCR::CR14AcknowledgementCR(const CPresenceInit &init) : CComponentResource<SR14AcknowledgementCD, 0>(init) {}
inline CR14ApproxPhysicsSimCR::CR14ApproxPhysicsSimCR(const CPresenceInit &init) : CComponentResource<SR14ApproxPhysicsSimCD, 0>(init) {}
inline CR14AreaDialogueCR::CR14AreaDialogueCR(const CPresenceInit &init) : CComponentResource<SR14AreaDialogueCD, 0>(init) {}
inline CR14AtmosphereChangeCR::CR14AtmosphereChangeCR(const CPresenceInit &init) : CComponentResource<SR14AtmosphereChangeCD, 0>(init) {}
inline CR14BatteryPackCR::CR14BatteryPackCR(const CPresenceInit &init) : CComponentResource<SR14BatteryPackCD, 0>(init) {}
inline CR14BioSporeCR::CR14BioSporeCR(const CPresenceInit &init) : CComponentResource<SR14BioSporeCD, 0>(init) {}
inline CR14BioSporeSpawnerCR::CR14BioSporeSpawnerCR(const CPresenceInit &init) : CComponentResource<SR14BioSporeSpawnerCD, 0>(init) {}
inline CR14BodyCR::CR14BodyCR(const CPresenceInit &init) : CComponentResource<SR14BodyCD, 0>(init) {}
inline CR14BounceCR::CR14BounceCR(const CPresenceInit &init) : CComponentResource<SR14BounceCD, 0>(init) {}
inline CR14ButtonInteractCR::CR14ButtonInteractCR(const CPresenceInit &init) : CComponentResource<SR14ButtonInteractCD, 0>(init) {}
inline CR14CollisionCR::CR14CollisionCR(const CPresenceInit &init) : CComponentResource<SR14CollisionCD, 0>(init) {}
inline CR14ContactTrackerCR::CR14ContactTrackerCR(const CPresenceInit &init) : CComponentResource<SR14ContactTrackerCD, 0>(init) {}
inline CR14CreditsUICR::CR14CreditsUICR(const CPresenceInit &init) : CComponentResource<SR14CreditsUICD, 0>(init) {}
inline CR14CreepyBioCR::CR14CreepyBioCR(const CPresenceInit &init) : CComponentResource<SR14CreepyBioCD, 0>(init) {}
inline CR14CutterToolCR::CR14CutterToolCR(const CPresenceInit &init) : CComponentResource<SR14CutterToolCD, 2>(init) {}
inline CR14DampenerCR::CR14DampenerCR(const CPresenceInit &init) : CComponentResource<SR14DampenerCD, 0>(init) {}
inline CR14DartCR::CR14DartCR(const CPresenceInit &init) : CComponentResource<SR14DartCD, 0>(init) {}
inline CR14DebugHelmetUICR::CR14DebugHelmetUICR(const CPresenceInit &init) : CComponentResource<SR14DebugHelmetUICD, 0>(init) {}
inline CR14DialoguePOICR::CR14DialoguePOICR(const CPresenceInit &init) : CComponentResource<SR14DialoguePOICD, 0>(init) {}
inline CR14FlagBaseCR::CR14FlagBaseCR(const CPresenceInit &init) : CComponentResource<SR14FlagBaseCD, 0>(init) {}
inline CR14FlagCR::CR14FlagCR(const CPresenceInit &init) : CComponentResource<SR14FlagCD, 0>(init) {}
inline CR14FuryModuleCR::CR14FuryModuleCR(const CPresenceInit &init) : CComponentResource<SR14FuryModuleCD, 0>(init) {}
inline CR14FutureCuttableCR::CR14FutureCuttableCR(const CPresenceInit &init) : CComponentResource<SR14FutureCuttableCD, 1>(init) {}
inline CR14GestureTargetCR::CR14GestureTargetCR(const CPresenceInit &init) : CComponentResource<SR14GestureTargetCD, 0>(init) {}
inline CR14GripSurfaceCR::CR14GripSurfaceCR(const CPresenceInit &init) : CComponentResource<SR14GripSurfaceCD, 2>(init) {}
inline CR14HandAnimatorCR::CR14HandAnimatorCR(const CPresenceInit &init) : CComponentResource<SR14HandAnimatorCD, 0>(init) {}
inline CR14HandGestureOverrideCR::CR14HandGestureOverrideCR(const CPresenceInit &init) : CComponentResource<SR14HandGestureOverrideCD, 0>(init) {}
inline CR14HeadlookCR::CR14HeadlookCR(const CPresenceInit &init) : CComponentResource<SR14HeadlookCD, 0>(init) {}
inline CR14HoloArcInteractCR::CR14HoloArcInteractCR(const CPresenceInit &init) : CComponentResource<SR14HoloArcInteractCD, 2>(init) {}
inline CR14HoloControlPanelInteractCR::CR14HoloControlPanelInteractCR(const CPresenceInit &init) : CComponentResource<SR14HoloControlPanelInteractCD, 2>(init) {}
inline CR14HoloHoldInteractCR::CR14HoloHoldInteractCR(const CPresenceInit &init) : CComponentResource<SR14HoloHoldInteractCD, 2>(init) {}
inline CR14HoloJunctionInteractCR::CR14HoloJunctionInteractCR(const CPresenceInit &init) : CComponentResource<SR14HoloJunctionInteractCD, 2>(init) {}
inline CR14HoloRingsInteractCR::CR14HoloRingsInteractCR(const CPresenceInit &init) : CComponentResource<SR14HoloRingsInteractCD, 2>(init) {}
inline CR14HuskCR::CR14HuskCR(const CPresenceInit &init) : CComponentResource<SR14HuskCD, 0>(init) {}
inline CR14ImpulseToHand2Way2HandTouchTypeCR::CR14ImpulseToHand2Way2HandTouchTypeCR(const CPresenceInit &init) : CComponentResource<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>(init) {}
inline CR14ImpulseToHand2WayTouchTypeCR::CR14ImpulseToHand2WayTouchTypeCR(const CPresenceInit &init) : CComponentResource<SR14ImpulseToHand2WayTouchTypeCD, 0>(init) {}
inline CR14ImpulseToHandTouchTypeCR::CR14ImpulseToHandTouchTypeCR(const CPresenceInit &init) : CComponentResource<SR14ImpulseToHandTouchTypeCD, 0>(init) {}
inline CR14InAtmosphereCR::CR14InAtmosphereCR(const CPresenceInit &init) : CComponentResource<SR14InAtmosphereCD, 0>(init) {}
inline CR14InductionSliderInteractCR::CR14InductionSliderInteractCR(const CPresenceInit &init) : CComponentResource<SR14InductionSliderInteractCD, 2>(init) {}
inline CR14InductionTouchInteractCR::CR14InductionTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14InductionTouchInteractCD, 2>(init) {}
inline CR14InputPointerCR::CR14InputPointerCR(const CPresenceInit &init) : CComponentResource<SR14InputPointerCD, 0>(init) {}
inline CR14InteractOutputCR::CR14InteractOutputCR(const CPresenceInit &init) : CComponentResource<SR14InteractOutputCD, 0>(init) {}
inline CR14JunctionTouchInteractCR::CR14JunctionTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14JunctionTouchInteractCD, 2>(init) {}
inline CR14KillConditionCR::CR14KillConditionCR(const CPresenceInit &init) : CComponentResource<SR14KillConditionCD, 0>(init) {}
inline CR14KillVolCR::CR14KillVolCR(const CPresenceInit &init) : CComponentResource<SR14KillVolCD, 2>(init) {}
inline CR14LevelTouchInteractCR::CR14LevelTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14LevelTouchInteractCD, 0>(init) {}
inline CR14LinearConstraintTouchInteractCR::CR14LinearConstraintTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14LinearConstraintTouchInteractCD, 0>(init) {}
inline CR14LinearPositionConstraintCR::CR14LinearPositionConstraintCR(const CPresenceInit &init) : CComponentResource<SR14LinearPositionConstraintCD, 0>(init) {}
inline CR14MenuControllerModelCR::CR14MenuControllerModelCR(const CPresenceInit &init) : CComponentResource<SR14MenuControllerModelCD, 0>(init) {}
inline CR14MenuPlayerCR::CR14MenuPlayerCR(const CPresenceInit &init) : CComponentResource<SR14MenuPlayerCD, 0>(init) {}
inline CR14NoLinearVelocityUntilTouchedCR::CR14NoLinearVelocityUntilTouchedCR(const CPresenceInit &init) : CComponentResource<SR14NoLinearVelocityUntilTouchedCD, 0>(init) {}
inline CR14ObjectiveTrackerCR::CR14ObjectiveTrackerCR(const CPresenceInit &init) : CComponentResource<SR14ObjectiveTrackerCD, 0>(init) {}
inline CR14OrientWithHandAroundAxisTouchTypeCR::CR14OrientWithHandAroundAxisTouchTypeCR(const CPresenceInit &init) : CComponentResource<SR14OrientWithHandAroundAxisTouchTypeCD, 0>(init) {}
inline CR14OrientationConstraintCR::CR14OrientationConstraintCR(const CPresenceInit &init) : CComponentResource<SR14OrientationConstraintCD, 0>(init) {}
inline CR14ParentedConstraintCR::CR14ParentedConstraintCR(const CPresenceInit &init) : CComponentResource<SR14ParentedConstraintCD, 0>(init) {}
inline CR14PlatformCR::CR14PlatformCR(const CPresenceInit &init) : CComponentResource<SR14PlatformCD, 2>(init) {}
inline CR14PlayerNavCR::CR14PlayerNavCR(const CPresenceInit &init) : CComponentResource<SR14PlayerNavCD, 0>(init) {}
inline CR14PointScanCR::CR14PointScanCR(const CPresenceInit &init) : CComponentResource<SR14PointScanCD, 0>(init) {}
inline CR14PointScanOverrideCR::CR14PointScanOverrideCR(const CPresenceInit &init) : CComponentResource<SR14PointScanOverrideCD, 0>(init) {}
inline CR14PositionConstraintCR::CR14PositionConstraintCR(const CPresenceInit &init) : CComponentResource<SR14PositionConstraintCD, 0>(init) {}
inline CR14PowerCR::CR14PowerCR(const CPresenceInit &init) : CComponentResource<SR14PowerCD, 0>(init) {}
inline CR14PowerFieldSensorCR::CR14PowerFieldSensorCR(const CPresenceInit &init) : CComponentResource<SR14PowerFieldSensorCD, 2>(init) {}
inline CR14PropInputCR::CR14PropInputCR(const CPresenceInit &init) : CComponentResource<SR14PropInputCD, 2>(init) {}
inline CR14RadiationCR::CR14RadiationCR(const CPresenceInit &init) : CComponentResource<SR14RadiationCD, 0>(init) {}
inline CR14RadiationReadoutCR::CR14RadiationReadoutCR(const CPresenceInit &init) : CComponentResource<SR14RadiationReadoutCD, 0>(init) {}
inline CR14RadiationShieldsCR::CR14RadiationShieldsCR(const CPresenceInit &init) : CComponentResource<SR14RadiationShieldsCD, 0>(init) {}
inline CR14RigidAttachConstraintCR::CR14RigidAttachConstraintCR(const CPresenceInit &init) : CComponentResource<SR14RigidAttachConstraintCD, 0>(init) {}
inline CR14RocketManCR::CR14RocketManCR(const CPresenceInit &init) : CComponentResource<SR14RocketManCD, 0>(init) {}
inline CR14RotationConstraintCR::CR14RotationConstraintCR(const CPresenceInit &init) : CComponentResource<SR14RotationConstraintCD, 0>(init) {}
inline CR14RumbleCR::CR14RumbleCR(const CPresenceInit &init) : CComponentResource<SR14RumbleCD, 0>(init) {}
inline CR14SandyCR::CR14SandyCR(const CPresenceInit &init) : CComponentResource<SR14SandyCD, 0>(init) {}
inline CR14ScanningToolCR::CR14ScanningToolCR(const CPresenceInit &init) : CComponentResource<SR14ScanningToolCD, 2>(init) {}
inline CR14SliderCR::CR14SliderCR(const CPresenceInit &init) : CComponentResource<SR14SliderCD, 0>(init) {}
inline CR14SmoothAttacherCR::CR14SmoothAttacherCR(const CPresenceInit &init) : CComponentResource<SR14SmoothAttacherCD, 0>(init) {}
inline CR14SnapshotToolCR::CR14SnapshotToolCR(const CPresenceInit &init) : CComponentResource<SR14SnapshotToolCD, 2>(init) {}
inline CR14SocketCR::CR14SocketCR(const CPresenceInit &init) : CComponentResource<SR14SocketCD, 0>(init) {}
inline CR14SocketPlugCR::CR14SocketPlugCR(const CPresenceInit &init) : CComponentResource<SR14SocketPlugCD, 0>(init) {}
inline CR14SpaceballCR::CR14SpaceballCR(const CPresenceInit &init) : CComponentResource<SR14SpaceballCD, 0>(init) {}
inline CR14SpawnPointCR::CR14SpawnPointCR(const CPresenceInit &init) : CComponentResource<SR14SpawnPointCD, 0>(init) {}
inline CR14StandardPOICR::CR14StandardPOICR(const CPresenceInit &init) : CComponentResource<SR14StandardPOICD, 0>(init) {}
inline CR14StaticArtTouchInteractCR::CR14StaticArtTouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14StaticArtTouchInteractCD, 0>(init) {}
inline CR14StickyCR::CR14StickyCR(const CPresenceInit &init) : CComponentResource<SR14StickyCD, 0>(init) {}
inline CR14StickySurfaceCR::CR14StickySurfaceCR(const CPresenceInit &init) : CComponentResource<SR14StickySurfaceCD, 0>(init) {}
inline CR14SyncGrabCR::CR14SyncGrabCR(const CPresenceInit &init) : CComponentResource<SR14SyncGrabCD, 2>(init) {}
inline CR14TagCR::CR14TagCR(const CPresenceInit &init) : CComponentResource<SR14TagCD, 0>(init) {}
inline CR14TestMirrorCR::CR14TestMirrorCR(const CPresenceInit &init) : CComponentResource<SR14TestMirrorCD, 0>(init) {}
inline CR14ThrustCR::CR14ThrustCR(const CPresenceInit &init) : CComponentResource<SR14ThrustCD, 0>(init) {}
inline CR14ToolAbilityCR::CR14ToolAbilityCR(const CPresenceInit &init) : CComponentResource<SR14ToolAbilityCD, 2>(init) {}
inline CR14ToolAbilityManagerCR::CR14ToolAbilityManagerCR(const CPresenceInit &init) : CComponentResource<SR14ToolAbilityManagerCD, 0>(init) {}
inline CR14TouchAnimBlendersCR::CR14TouchAnimBlendersCR(const CPresenceInit &init) : CComponentResource<SR14TouchAnimBlendersCD, 0>(init) {}
inline CR14TouchInteractCR::CR14TouchInteractCR(const CPresenceInit &init) : CComponentResource<SR14TouchInteractCD, 0>(init) {}
inline CR14TranslateToHandTouchTypeCR::CR14TranslateToHandTouchTypeCR(const CPresenceInit &init) : CComponentResource<SR14TranslateToHandTouchTypeCD, 0>(init) {}
inline CR14VRMenuWidgetCR::CR14VRMenuWidgetCR(const CPresenceInit &init) : CComponentResource<SR14VRMenuWidgetCD, 0>(init) {}
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14AcknowledgementCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14AcknowledgementCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AcknowledgementCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14AcknowledgementCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14AcknowledgementCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14AcknowledgementCR::Version_() { return 5898189781; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ApproxPhysicsSimCR::Version_() { return 5909778024; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14AreaDialogueCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14AreaDialogueCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AreaDialogueCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14AreaDialogueCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14AreaDialogueCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14AreaDialogueCR::Version_() { return 5867692740; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14AtmosphereChangeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14AtmosphereChangeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AtmosphereChangeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14AtmosphereChangeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14AtmosphereChangeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14AtmosphereChangeCR::Version_() { return 5874083823; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14BatteryPackCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14BatteryPackCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BatteryPackCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14BatteryPackCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14BatteryPackCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14BatteryPackCR::Version_() { return 14736135480; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14BioSporeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14BioSporeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BioSporeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14BioSporeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14BioSporeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14BioSporeCR::Version_() { return 5888862226; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14BioSporeSpawnerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14BioSporeSpawnerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BioSporeSpawnerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14BioSporeSpawnerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14BioSporeSpawnerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14BioSporeSpawnerCR::Version_() { return 7341172869; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14BodyCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14BodyCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BodyCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14BodyCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14BodyCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14BodyCR::Version_() { return 5887211049; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14BounceCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14BounceCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BounceCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14BounceCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14BounceCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14BounceCR::Version_() { return 5881587495; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ButtonInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ButtonInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ButtonInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ButtonInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ButtonInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ButtonInteractCR::Version_() { return 5894454756; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CollisionCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14CollisionCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CollisionCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14CollisionCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14CollisionCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14CollisionCR::Version_() { return 5874321275; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ContactTrackerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ContactTrackerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ContactTrackerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ContactTrackerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ContactTrackerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ContactTrackerCR::Version_() { return 5880717290; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CreditsUICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14CreditsUICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CreditsUICR::Category_() && a1 == ::NRadEngine::NRadGame::CR14CreditsUICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14CreditsUICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14CreditsUICR::Version_() { return 5910439797; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CreepyBioCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14CreepyBioCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CreepyBioCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14CreepyBioCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14CreepyBioCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14CreepyBioCR::Version_() { return 5881774913; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CutterToolCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14CutterToolCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CutterToolCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14CutterToolCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14CutterToolCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14CutterToolCR::Version_() { return 14670067943; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14DampenerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14DampenerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DampenerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14DampenerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14DampenerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14DampenerCR::Version_() { return 5903706520; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14DartCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14DartCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DartCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14DartCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14DartCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14DartCR::Version_() { return 5877083997; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14DebugHelmetUICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14DebugHelmetUICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DebugHelmetUICR::Category_() && a1 == ::NRadEngine::NRadGame::CR14DebugHelmetUICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14DebugHelmetUICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14DebugHelmetUICR::Version_() { return 5850211333; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14DialoguePOICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14DialoguePOICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DialoguePOICR::Category_() && a1 == ::NRadEngine::NRadGame::CR14DialoguePOICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14DialoguePOICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14DialoguePOICR::Version_() { return 5905770500; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14FlagBaseCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14FlagBaseCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FlagBaseCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14FlagBaseCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14FlagBaseCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14FlagBaseCR::Version_() { return 5906800030; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14FlagCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14FlagCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FlagCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14FlagCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14FlagCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14FlagCR::Version_() { return 7335471205; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14FuryModuleCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14FuryModuleCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FuryModuleCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14FuryModuleCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14FuryModuleCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14FuryModuleCR::Version_() { return 5915528132; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14FutureCuttableCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14FutureCuttableCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FutureCuttableCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14FutureCuttableCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14FutureCuttableCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14FutureCuttableCR::Version_() { return 8803785009; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14GestureTargetCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14GestureTargetCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14GestureTargetCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14GestureTargetCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14GestureTargetCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14GestureTargetCR::Version_() { return 5892118264; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14GripSurfaceCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14GripSurfaceCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14GripSurfaceCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14GripSurfaceCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14GripSurfaceCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14GripSurfaceCR::Version_() { return 5882186079; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HandAnimatorCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HandAnimatorCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HandAnimatorCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HandAnimatorCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HandAnimatorCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HandAnimatorCR::Version_() { return 5886431364; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HandGestureOverrideCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HandGestureOverrideCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HandGestureOverrideCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HandGestureOverrideCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HandGestureOverrideCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HandGestureOverrideCR::Version_() { return 5891352108; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HeadlookCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HeadlookCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HeadlookCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HeadlookCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HeadlookCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HeadlookCR::Version_() { return 5872195591; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HoloArcInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HoloArcInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloArcInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloArcInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HoloArcInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HoloArcInteractCR::Version_() { return 10219898269; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HoloControlPanelInteractCR::Version_() { return 10220899797; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HoloHoldInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HoloHoldInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloHoldInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloHoldInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HoloHoldInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HoloHoldInteractCR::Version_() { return 10227704239; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HoloJunctionInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HoloJunctionInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloJunctionInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloJunctionInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HoloJunctionInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HoloJunctionInteractCR::Version_() { return 10222801445; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HoloRingsInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HoloRingsInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloRingsInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloRingsInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HoloRingsInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HoloRingsInteractCR::Version_() { return 11657715871; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14HuskCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14HuskCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HuskCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14HuskCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14HuskCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14HuskCR::Version_() { return 5911853304; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCR::Version_() { return 5891254277; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCR::Version_() { return 5891254277; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCR::Version_() { return 5902743152; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14InAtmosphereCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14InAtmosphereCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InAtmosphereCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14InAtmosphereCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14InAtmosphereCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14InAtmosphereCR::Version_() { return 5877095573; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14InductionSliderInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14InductionSliderInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InductionSliderInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14InductionSliderInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14InductionSliderInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14InductionSliderInteractCR::Version_() { return 10210015518; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14InductionTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14InductionTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InductionTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14InductionTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14InductionTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14InductionTouchInteractCR::Version_() { return 7315211391; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14InputPointerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14InputPointerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InputPointerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14InputPointerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14InputPointerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14InputPointerCR::Version_() { return 5901723530; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14InteractOutputCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14InteractOutputCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InteractOutputCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14InteractOutputCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14InteractOutputCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14InteractOutputCR::Version_() { return 5857384624; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14JunctionTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14JunctionTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14JunctionTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14JunctionTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14JunctionTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14JunctionTouchInteractCR::Version_() { return 10265250205; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14KillConditionCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14KillConditionCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14KillConditionCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14KillConditionCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14KillConditionCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14KillConditionCR::Version_() { return 5882178313; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14KillVolCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14KillVolCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14KillVolCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14KillVolCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14KillVolCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14KillVolCR::Version_() { return 20555675512; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14LevelTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14LevelTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14LevelTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14LevelTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14LevelTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14LevelTouchInteractCR::Version_() { return 5866635805; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCR::Version_() { return 17730649595; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14LinearPositionConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14LinearPositionConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14LinearPositionConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14LinearPositionConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14LinearPositionConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14LinearPositionConstraintCR::Version_() { return 5911823859; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14MenuControllerModelCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14MenuControllerModelCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14MenuControllerModelCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14MenuControllerModelCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14MenuControllerModelCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14MenuControllerModelCR::Version_() { return 5905511904; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14MenuPlayerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14MenuPlayerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14MenuPlayerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14MenuPlayerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14MenuPlayerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14MenuPlayerCR::Version_() { return 5912160774; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCR::Version_() { return 5885912831; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ObjectiveTrackerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ObjectiveTrackerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ObjectiveTrackerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ObjectiveTrackerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ObjectiveTrackerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ObjectiveTrackerCR::Version_() { return 7368069886; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCR::Version_() { return 5875111221; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14OrientationConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14OrientationConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14OrientationConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14OrientationConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14OrientationConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14OrientationConstraintCR::Version_() { return 5911829841; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ParentedConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ParentedConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ParentedConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ParentedConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ParentedConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ParentedConstraintCR::Version_() { return 5902762437; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PlatformCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PlatformCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlatformCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlatformCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PlatformCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PlatformCR::Version_() { return 8781689343; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PlayerNavCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PlayerNavCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlayerNavCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlayerNavCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PlayerNavCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PlayerNavCR::Version_() { return 11812268652; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PointScanCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PointScanCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PointScanCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PointScanCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PointScanCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PointScanCR::Version_() { return 7400246393; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PointScanOverrideCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PointScanOverrideCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PointScanOverrideCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PointScanOverrideCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PointScanOverrideCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PointScanOverrideCR::Version_() { return 5907604467; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PositionConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PositionConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PositionConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PositionConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PositionConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PositionConstraintCR::Version_() { return 5912350968; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PowerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PowerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PowerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PowerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PowerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PowerCR::Version_() { return 8829404452; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PowerFieldSensorCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PowerFieldSensorCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PowerFieldSensorCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PowerFieldSensorCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PowerFieldSensorCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PowerFieldSensorCR::Version_() { return 11817630119; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PropInputCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PropInputCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PropInputCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14PropInputCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PropInputCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PropInputCR::Version_() { return 5881249247; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RadiationCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RadiationCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RadiationCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RadiationCR::Version_() { return 24676374162; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RadiationReadoutCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RadiationReadoutCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationReadoutCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationReadoutCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RadiationReadoutCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RadiationReadoutCR::Version_() { return 5902313091; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RadiationShieldsCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RadiationShieldsCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationShieldsCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationShieldsCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RadiationShieldsCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RadiationShieldsCR::Version_() { return 5875381710; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RigidAttachConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RigidAttachConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RigidAttachConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RigidAttachConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RigidAttachConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RigidAttachConstraintCR::Version_() { return 5908470455; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RocketManCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RocketManCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RocketManCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RocketManCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RocketManCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RocketManCR::Version_() { return 5870257289; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RotationConstraintCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RotationConstraintCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RotationConstraintCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RotationConstraintCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RotationConstraintCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RotationConstraintCR::Version_() { return 17715860715; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RumbleCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RumbleCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RumbleCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RumbleCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RumbleCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RumbleCR::Version_() { return 5882177774; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SandyCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SandyCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SandyCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SandyCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SandyCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SandyCR::Version_() { return 5872124456; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanningToolCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ScanningToolCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ScanningToolCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ScanningToolCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ScanningToolCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ScanningToolCR::Version_() { return 14664555039; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SliderCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SliderCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SliderCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SliderCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SliderCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SliderCR::Version_() { return 7356282588; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SmoothAttacherCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SmoothAttacherCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SmoothAttacherCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SmoothAttacherCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SmoothAttacherCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SmoothAttacherCR::Version_() { return 5911304367; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SnapshotToolCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SnapshotToolCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SnapshotToolCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SnapshotToolCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SnapshotToolCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SnapshotToolCR::Version_() { return 10264302170; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SocketCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SocketCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SocketCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SocketCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SocketCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SocketCR::Version_() { return 10308500200; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SocketPlugCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SocketPlugCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SocketPlugCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SocketPlugCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SocketPlugCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SocketPlugCR::Version_() { return 7364147688; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SpaceballCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SpaceballCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SpaceballCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SpaceballCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SpaceballCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SpaceballCR::Version_() { return 17663883889; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SpawnPointCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SpawnPointCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SpawnPointCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SpawnPointCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SpawnPointCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SpawnPointCR::Version_() { return 5901132400; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StandardPOICR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14StandardPOICR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StandardPOICR::Category_() && a1 == ::NRadEngine::NRadGame::CR14StandardPOICR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14StandardPOICR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14StandardPOICR::Version_() { return 5909592096; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14StaticArtTouchInteractCR::Version_() { return 5866635726; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StickyCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14StickyCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StickyCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14StickyCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14StickyCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14StickyCR::Version_() { return 5910899160; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StickySurfaceCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14StickySurfaceCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StickySurfaceCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14StickySurfaceCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14StickySurfaceCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14StickySurfaceCR::Version_() { return 5877512804; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SyncGrabCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14SyncGrabCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SyncGrabCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14SyncGrabCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14SyncGrabCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14SyncGrabCR::Version_() { return 10283985176; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14TagCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14TagCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TagCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14TagCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14TagCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14TagCR::Version_() { return 5898185656; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14TestMirrorCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14TestMirrorCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TestMirrorCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14TestMirrorCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14TestMirrorCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14TestMirrorCR::Version_() { return 5883578490; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ThrustCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ThrustCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ThrustCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ThrustCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ThrustCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ThrustCR::Version_() { return 5874601802; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ToolAbilityCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ToolAbilityCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ToolAbilityCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ToolAbilityCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ToolAbilityCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ToolAbilityCR::Version_() { return 5859464333; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ToolAbilityManagerCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14ToolAbilityManagerCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ToolAbilityManagerCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14ToolAbilityManagerCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ToolAbilityManagerCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14ToolAbilityManagerCR::Version_() { return 5854116863; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14TouchAnimBlendersCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14TouchAnimBlendersCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TouchAnimBlendersCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14TouchAnimBlendersCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14TouchAnimBlendersCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14TouchAnimBlendersCR::Version_() { return 5857563622; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14TouchInteractCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14TouchInteractCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TouchInteractCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14TouchInteractCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14TouchInteractCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14TouchInteractCR::Version_() { return 5906739641; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCR::Version_() { return 5875032900; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14VRMenuWidgetCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14VRMenuWidgetCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14VRMenuWidgetCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14VRMenuWidgetCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14VRMenuWidgetCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14VRMenuWidgetCR::Version_() { return 5867926132; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine { namespace NRadGame {
inline const ::NRadEngine::CPresenceInit &CR14RagdollCR::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
inline CSymbol64 CR14RagdollCR::AssetType_(EAssetSubType subtype) {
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
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14RagdollCR::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void CR14RagdollCR::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CR14RagdollCR::RegisterResourceType() { for (unsigned int i = 0; i < kNumAssetSubTypes; i++) { CSymbol64 type = AssetType_((EAssetSubType)i); if (type != kEmptySymbol) RegisterAssetType(Identity_(), type, Version_(), (EAssetSubType)i); } }
inline CR14RagdollCR::CR14RagdollCR(const CPresenceInit &init) : CComponentResource<SR14RagdollCD, 0>(init) {}
inline CSymbol64 CR14RagdollCR::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CR14RagdollCR::Version() const { return 0x160abc68eull; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14RagdollCR::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14RagdollCR::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RagdollCR::Category_() && a1 == ::NRadEngine::NRadGame::CR14RagdollCR::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14RagdollCR::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14RagdollCR::Version_() { return 5916837518; }
}}
