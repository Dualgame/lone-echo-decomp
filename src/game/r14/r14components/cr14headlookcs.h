#pragma once

#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { class CLinearBlend; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14HeadlookCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HeadlookCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { namespace NRadGame {
struct SHeadLookBlender {
    SHeadLookBlender();
    int SaveLoad(::NRadEngine::CGameSaveStream &);
    void Initialize(::NRadEngine::CAllocator &);
    void Shutdown(::NRadEngine::CAllocator &);
    void SetLRValueRanges(float, float, float, float);
    void SetUDValueRanges(float, float, float, float);
    void SetBlenders(::NRadEngine::C2Vector);
    float leftright;
    float updown;
    ::NRadEngine::C2Vector lrinputrange;
    ::NRadEngine::C2Vector lroutputrange;
    float lrslope;
    ::NRadEngine::C2Vector udinputrange;
    ::NRadEngine::C2Vector udoutputrange;
    float udslope;
    ::NRadEngine::CLinearBlend * leftrightblend;
    ::NRadEngine::CLinearBlend * updownblend;
    ::NRadEngine::C2Vector blenderangles;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SHeadLookBlender) == 72, "sizeof NRadEngine::NRadGame::SHeadLookBlender");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, leftright) == 0, "offsetof NRadEngine::NRadGame::SHeadLookBlender::leftright");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, updown) == 4, "offsetof NRadEngine::NRadGame::SHeadLookBlender::updown");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, lrinputrange) == 8, "offsetof NRadEngine::NRadGame::SHeadLookBlender::lrinputrange");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, lroutputrange) == 16, "offsetof NRadEngine::NRadGame::SHeadLookBlender::lroutputrange");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, lrslope) == 24, "offsetof NRadEngine::NRadGame::SHeadLookBlender::lrslope");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, udinputrange) == 28, "offsetof NRadEngine::NRadGame::SHeadLookBlender::udinputrange");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, udoutputrange) == 36, "offsetof NRadEngine::NRadGame::SHeadLookBlender::udoutputrange");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, udslope) == 44, "offsetof NRadEngine::NRadGame::SHeadLookBlender::udslope");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, leftrightblend) == 48, "offsetof NRadEngine::NRadGame::SHeadLookBlender::leftrightblend");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, updownblend) == 56, "offsetof NRadEngine::NRadGame::SHeadLookBlender::updownblend");
static_assert(offsetof(::NRadEngine::NRadGame::SHeadLookBlender, blenderangles) == 64, "offsetof NRadEngine::NRadGame::SHeadLookBlender::blenderangles");
namespace NRadEngine { namespace NRadGame {
enum EHeadlookStates : int { eHeadlookIdle = 0, eHeadlookHasTarget = 1, eHeadlookLooking = 2, eHeadlookLostTarget = 3, eHeadlookStateNeverIndex = 4 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14HeadlookCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HeadlookCD) == 1, "sizeof NRadEngine::NRadGame::SR14HeadlookCD");
struct NRadEngine::NRadGame::SR14HeadlookCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 headanimationcomponentname;
    ::NRadEngine::CAssetName headlookanimset;
    ::NRadEngine::CSymbol64 headlookanimation;
    ::NRadEngine::CSymbol64 headlookblenderleftright;
    ::NRadEngine::CSymbol64 headlookblenderupdown;
    ::NRadEngine::CSymbol64 headlooklayer;
    float headlookblendtime;
    float headlooktimetotarget;
    float headlookenablerange;
    float headlookdisablerange;
    float headlooktimeatmaxextent;
    unsigned int pad0_;
    ::NRadEngine::CSymbol64 headlookorientationjoint;
    float headlookleftrightminangleinput;
    float headlookleftrightmaxangleinput;
    float headlookleftrightminangleoutput;
    float headlookleftrightmaxangleoutput;
    float headlookupdownminangleinput;
    float headlookupdownmaxangleinput;
    float headlookupdownminangleoutput;
    float headlookupdownmaxangleoutput;
    unsigned int AllowAdditiveHeadlookMovements() const;
    ::NRadEngine::CSymbol64 headlookadditivelayer;
    unsigned int AllowSmoothPursuit() const;
    ::NRadEngine::CAssetName smoothpursuitanimset;
    ::NRadEngine::CSymbol64 smoothpursuitanimation;
    ::NRadEngine::CSymbol64 smoothpursuitblenderleftright;
    ::NRadEngine::CSymbol64 smoothpursuitblenderupdown;
    ::NRadEngine::CSymbol64 smoothpursuitlayer;
    float smoothpursuitblendtime;
    float smoothpursuitleftrightminangleinput;
    float smoothpursuitleftrightmaxangleinput;
    float smoothpursuitleftrightminangleoutput;
    float smoothpursuitleftrightmaxangleoutput;
    float smoothpursuitupdownminangleinput;
    float smoothpursuitupdownmaxangleinput;
    float smoothpursuitupdownminangleoutput;
    float smoothpursuitupdownmaxangleoutput;
    ::NRadEngine::SPad<4> pad1_;
    unsigned int AllowVergenceMovement() const;
    ::NRadEngine::CAssetName vergenceanimset;
    ::NRadEngine::CSymbol64 vergenceanimation;
    ::NRadEngine::CSymbol64 vergenceblender;
    ::NRadEngine::CSymbol64 vergencelayer;
    float vergencemindistance;
    float vergencemaxdistance;
    unsigned int AllowSaccadeMovement() const;
    ::NRadEngine::CAssetName saccadeanimset;
    ::NRadEngine::CSymbol64 saccadeanimation;
    ::NRadEngine::CSymbol64 saccadelayer;
    unsigned int AllowProceduralBlinks() const;
    ::NRadEngine::CAssetName blinksanimset;
    ::NRadEngine::CTableXT<::NRadEngine::CSymbol64> blinkanimations;
    ::NRadEngine::CSymbol64 blinkstatechangeanimation;
    ::NRadEngine::CSymbol64 blinklayer;
    float blinkratemin;
    float blinkratemax;
    SProperties() : name(::NRadEngine::CSymbol64((__int64)-1)), headanimationcomponentname(::NRadEngine::CSymbol64((__int64)-1)), headlookanimation(::NRadEngine::CSymbol64((__int64)-1)), headlookblenderleftright(::NRadEngine::CSymbol64((__int64)-1)), headlookblenderupdown(::NRadEngine::CSymbol64((__int64)-1)), headlooklayer(::NRadEngine::CSymbol64((__int64)-1)), headlookorientationjoint(::NRadEngine::CSymbol64((__int64)-1)), headlookadditivelayer(::NRadEngine::CSymbol64((__int64)-1)), smoothpursuitanimation(::NRadEngine::CSymbol64((__int64)-1)), smoothpursuitblenderleftright(::NRadEngine::CSymbol64((__int64)-1)), smoothpursuitblenderupdown(::NRadEngine::CSymbol64((__int64)-1)), smoothpursuitlayer(::NRadEngine::CSymbol64((__int64)-1)), vergenceanimation(::NRadEngine::CSymbol64((__int64)-1)), vergenceblender(::NRadEngine::CSymbol64((__int64)-1)), vergencelayer(::NRadEngine::CSymbol64((__int64)-1)), saccadeanimation(::NRadEngine::CSymbol64((__int64)-1)), saccadelayer(::NRadEngine::CSymbol64((__int64)-1)), blinkstatechangeanimation(::NRadEngine::CSymbol64((__int64)-1)), blinklayer(::NRadEngine::CSymbol64((__int64)-1)) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(name);
        RAD_INSPECT(headanimationcomponentname);
        RAD_INSPECT(headlookanimset);
        RAD_INSPECT(headlookanimation);
        RAD_INSPECT(headlookblenderleftright);
        RAD_INSPECT(headlookblenderupdown);
        RAD_INSPECT(headlooklayer);
        RAD_INSPECT(headlookblendtime);
        RAD_INSPECT(headlooktimetotarget);
        RAD_INSPECT(headlookenablerange);
        RAD_INSPECT(headlookdisablerange);
        RAD_INSPECT(headlooktimeatmaxextent);
        RAD_INSPECT(pad0_);
        RAD_INSPECT(headlookorientationjoint);
        RAD_INSPECT(headlookleftrightminangleinput);
        RAD_INSPECT(headlookleftrightmaxangleinput);
        RAD_INSPECT(headlookleftrightminangleoutput);
        RAD_INSPECT(headlookleftrightmaxangleoutput);
        RAD_INSPECT(headlookupdownminangleinput);
        RAD_INSPECT(headlookupdownmaxangleinput);
        RAD_INSPECT(headlookupdownminangleoutput);
        RAD_INSPECT(headlookupdownmaxangleoutput);
        RAD_INSPECT_FLAG(flags, 0x20u, "AllowAdditiveHeadlookMovements");
        RAD_INSPECT(headlookadditivelayer);
        RAD_INSPECT_FLAG(flags, 0x2u, "AllowSmoothPursuit");
        RAD_INSPECT(smoothpursuitanimset);
        RAD_INSPECT(smoothpursuitanimation);
        RAD_INSPECT(smoothpursuitblenderleftright);
        RAD_INSPECT(smoothpursuitblenderupdown);
        RAD_INSPECT(smoothpursuitlayer);
        RAD_INSPECT(smoothpursuitblendtime);
        RAD_INSPECT(smoothpursuitleftrightminangleinput);
        RAD_INSPECT(smoothpursuitleftrightmaxangleinput);
        RAD_INSPECT(smoothpursuitleftrightminangleoutput);
        RAD_INSPECT(smoothpursuitleftrightmaxangleoutput);
        RAD_INSPECT(smoothpursuitupdownminangleinput);
        RAD_INSPECT(smoothpursuitupdownmaxangleinput);
        RAD_INSPECT(smoothpursuitupdownminangleoutput);
        RAD_INSPECT(smoothpursuitupdownmaxangleoutput);
        RAD_INSPECT(pad1_);
        RAD_INSPECT_FLAG(flags, 0x4u, "AllowVergenceMovement");
        RAD_INSPECT(vergenceanimset);
        RAD_INSPECT(vergenceanimation);
        RAD_INSPECT(vergenceblender);
        RAD_INSPECT(vergencelayer);
        RAD_INSPECT(vergencemindistance);
        RAD_INSPECT(vergencemaxdistance);
        RAD_INSPECT_FLAG(flags, 0x8u, "AllowSaccadeMovement");
        RAD_INSPECT(saccadeanimset);
        RAD_INSPECT(saccadeanimation);
        RAD_INSPECT(saccadelayer);
        RAD_INSPECT_FLAG(flags, 0x10u, "AllowProceduralBlinks");
        RAD_INSPECT(blinksanimset);
        RAD_INSPECT_TABLE(blinkanimations, "blinkanimations");
        RAD_INSPECT(blinkstatechangeanimation);
        RAD_INSPECT(blinklayer);
        RAD_INSPECT(blinkratemin);
        RAD_INSPECT(blinkratemax);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties) == 392, "sizeof NRadEngine::NRadGame::SR14HeadlookCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, name) == 32, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headanimationcomponentname) == 40, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headanimationcomponentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookanimset) == 48, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookanimation) == 56, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookblenderleftright) == 64, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookblenderleftright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookblenderupdown) == 72, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookblenderupdown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlooklayer) == 80, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlooklayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookblendtime) == 88, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookblendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlooktimetotarget) == 92, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlooktimetotarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookenablerange) == 96, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookenablerange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookdisablerange) == 100, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookdisablerange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlooktimeatmaxextent) == 104, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlooktimeatmaxextent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, pad0_) == 108, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::pad0_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookorientationjoint) == 112, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookorientationjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookleftrightminangleinput) == 120, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookleftrightminangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookleftrightmaxangleinput) == 124, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookleftrightmaxangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookleftrightminangleoutput) == 128, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookleftrightminangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookleftrightmaxangleoutput) == 132, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookleftrightmaxangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookupdownminangleinput) == 136, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookupdownminangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookupdownmaxangleinput) == 140, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookupdownmaxangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookupdownminangleoutput) == 144, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookupdownminangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookupdownmaxangleoutput) == 148, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookupdownmaxangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, headlookadditivelayer) == 152, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::headlookadditivelayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitanimset) == 160, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitanimation) == 168, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitblenderleftright) == 176, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitblenderleftright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitblenderupdown) == 184, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitblenderupdown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitlayer) == 192, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitlayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitblendtime) == 200, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitblendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitleftrightminangleinput) == 204, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitleftrightminangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitleftrightmaxangleinput) == 208, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitleftrightmaxangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitleftrightminangleoutput) == 212, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitleftrightminangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitleftrightmaxangleoutput) == 216, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitleftrightmaxangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitupdownminangleinput) == 220, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitupdownminangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitupdownmaxangleinput) == 224, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitupdownmaxangleinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitupdownminangleoutput) == 228, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitupdownminangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, smoothpursuitupdownmaxangleoutput) == 232, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::smoothpursuitupdownmaxangleoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, pad1_) == 236, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::pad1_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergenceanimset) == 240, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergenceanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergenceanimation) == 248, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergenceanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergenceblender) == 256, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergenceblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergencelayer) == 264, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergencelayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergencemindistance) == 272, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergencemindistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, vergencemaxdistance) == 276, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::vergencemaxdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, saccadeanimset) == 280, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::saccadeanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, saccadeanimation) == 288, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::saccadeanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, saccadelayer) == 296, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::saccadelayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinksanimset) == 304, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinksanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinkanimations) == 312, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinkanimations");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinkstatechangeanimation) == 368, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinkstatechangeanimation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinklayer) == 376, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinklayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinkratemin) == 384, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinkratemin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCD::SProperties, blinkratemax) == 388, "offsetof NRadEngine::NRadGame::SR14HeadlookCD::SProperties::blinkratemax");
namespace NRadEngine { namespace NRadGame {
struct SR14HeadlookCI {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float currentblinktimer;
    ::NRadEngine::NRadGame::EHeadlookStates currentheadlookstate;
    ::NRadEngine::C3Vector headlooktargetpos;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> modelch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transformch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCharacterAnimationCS> animch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> headanimch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> headmodelch;
    ::NRadEngine::CAnimTreeTarget headlookanimtreetarget;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetactorgs;
    ::NRadEngine::CSymbol64 targetjoint;
    unsigned int targetplayer;
    unsigned int targetplayerlefthand;
    unsigned int targetplayerrighthand;
    unsigned int ignoremaxextent;
    ::NRadEngine::NRadGame::SHeadLookBlender headlookblender;
    ::NRadEngine::NRadGame::SHeadLookBlender smoothpursuitblender;
    ::NRadEngine::CLinearBlend * vergenceblender;
    ::NRadEngine::CLinearBlend * headaddblender;
    float vergenceblendvalue;
    float headaddblendvalue;
    float headlookenableblend;
    unsigned int hasheadmodel;
    ::NRadEngine::CSpring<float> headlookspringlr;
    ::NRadEngine::CSpring<float> headlookspringud;
    ::NRadEngine::CSpring<float> smoothpursuitenableblend;
    ::NRadEngine::CSpring<float> smoothpursuitspringlr;
    ::NRadEngine::CSpring<float> smoothpursuitspringud;
    ::NRadEngine::CSpring<float> headaddspring;
    float headlooksmoothtimelr;
    float headlooksmoothtimeud;
    float smoothpursuitsmoothtimelr;
    float smoothpursuitsmoothtimeud;
    float headlookneutralleftright;
    float headlookneutralupdown;
    float prevleftrightblendfactor;
    float prevupdownblendfactor;
    unsigned __int64 dataidx;
    void ResetHeadSpring();
    void ResetEyeSpring();
    ::NRadEngine::CQuaternion Orientation();
    ::NRadEngine::C3Vector Translation();
    ::NRadEngine::C3Vector Translation(::NRadEngine::CSymbol64);
    ::NRadEngine::C3Vector Left(::NRadEngine::CSymbol64);
    ::NRadEngine::C3Vector Up(::NRadEngine::CSymbol64);
    ::NRadEngine::C3Vector Forward(::NRadEngine::CSymbol64);
    ::NRadEngine::CQuaternion HeadOrientation();
    ::NRadEngine::C3Vector HeadTranslation();
    ::NRadEngine::C3Vector HeadLeft();
    ::NRadEngine::C3Vector HeadUp();
    ::NRadEngine::C3Vector HeadForward();
    ::NRadEngine::CTransfQ LeftEyeTransform();
    ::NRadEngine::CTransfQ RightEyeTransform();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    SR14HeadlookCI()
        : flags(0), currentblinktimer(0.0f), currentheadlookstate(eHeadlookIdle), headlooktargetpos(C3Vector::zero), modelch(), transformch(), animch(), headanimch(), headmodelch(),
          headlookanimtreetarget(), targetactor(kEmptySymbol), targetactorgs(), targetjoint(kEmptySymbol), targetplayer(1), targetplayerlefthand(0), targetplayerrighthand(0), ignoremaxextent(0),
          headlookblender(), smoothpursuitblender(), vergenceblender(nullptr), headaddblender(nullptr), vergenceblendvalue(0.0f), headaddblendvalue(0.0f), hasheadmodel(0),
          headlookspringlr(0.0f), headlookspringud(0.0f), smoothpursuitenableblend(0.0f), smoothpursuitspringlr(0.0f), smoothpursuitspringud(0.0f), headaddspring(0.0f),
          headlooksmoothtimelr(0.3f), headlooksmoothtimeud(0.3f), smoothpursuitsmoothtimelr(0.05f), smoothpursuitsmoothtimeud(0.05f), headlookneutralleftright(0.5f),
          headlookneutralupdown(1.57079637f), prevleftrightblendfactor(0.5f), prevupdownblendfactor(1.57079637f) {}
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HeadlookCI) == 472, "sizeof NRadEngine::NRadGame::SR14HeadlookCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, flags) == 0, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, currentblinktimer) == 4, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::currentblinktimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, currentheadlookstate) == 8, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::currentheadlookstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlooktargetpos) == 12, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlooktargetpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, modelch) == 24, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::modelch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, transformch) == 40, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::transformch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, animch) == 56, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::animch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headanimch) == 72, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headanimch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headmodelch) == 88, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headmodelch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookanimtreetarget) == 104, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookanimtreetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetactor) == 120, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetactorgs) == 128, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetactorgs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetjoint) == 136, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetplayer) == 144, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetplayerlefthand) == 148, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetplayerlefthand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, targetplayerrighthand) == 152, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::targetplayerrighthand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, ignoremaxextent) == 156, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::ignoremaxextent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookblender) == 160, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitblender) == 232, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, vergenceblender) == 304, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::vergenceblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headaddblender) == 312, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headaddblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, vergenceblendvalue) == 320, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::vergenceblendvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headaddblendvalue) == 324, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headaddblendvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookenableblend) == 328, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookenableblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, hasheadmodel) == 332, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::hasheadmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookspringlr) == 336, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookspringlr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookspringud) == 352, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookspringud");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitenableblend) == 368, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitenableblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitspringlr) == 384, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitspringlr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitspringud) == 400, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitspringud");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headaddspring) == 416, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headaddspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlooksmoothtimelr) == 432, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlooksmoothtimelr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlooksmoothtimeud) == 436, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlooksmoothtimeud");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitsmoothtimelr) == 440, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitsmoothtimelr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, smoothpursuitsmoothtimeud) == 444, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::smoothpursuitsmoothtimeud");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookneutralleftright) == 448, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookneutralleftright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, headlookneutralupdown) == 452, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::headlookneutralupdown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, prevleftrightblendfactor) == 456, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::prevleftrightblendfactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, prevupdownblendfactor) == 460, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::prevupdownblendfactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HeadlookCI, dataidx) == 464, "offsetof NRadEngine::NRadGame::SR14HeadlookCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14HeadlookCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HeadlookCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HeadlookCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
protected:
    int InitHeadlookCI(::NRadEngine::NRadGame::SR14HeadlookCI &, const ::NRadEngine::NRadGame::SR14HeadlookCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HeadlookCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HeadlookCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HeadlookCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HeadlookCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HeadlookCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HeadlookCS * GetST();
    const ::NRadEngine::NRadGame::CR14HeadlookCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HeadlookCS *> &);
    ::NRadEngine::NRadGame::CR14HeadlookCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HeadlookCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14HeadlookCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HeadlookCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HeadlookCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HeadlookCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HeadlookCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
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
        return GetComponentPropertiesDataT<SR14HeadlookCD>(*(CTableXT<SR14HeadlookCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14HeadlookCD>(*(CTableXT<SR14HeadlookCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HeadlookCD::SProperties> * p) { datatable = p; }
    CR14HeadlookCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HeadlookCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    void Update();
    void SetHeadLook(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetSmoothPursuit(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetVergence(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetSaccade(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetBlinks(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetAdditiveHeadAnimation(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetIgnoreMaxExtent(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int HeadLook(::NRadEngine::SCompactPoolHandle);
    unsigned int SmoothPursuit(::NRadEngine::SCompactPoolHandle);
    unsigned int Vergence(::NRadEngine::SCompactPoolHandle);
    unsigned int Saccade(::NRadEngine::SCompactPoolHandle);
    unsigned int Blinks(::NRadEngine::SCompactPoolHandle);
    unsigned int AdditiveHeadAnimations(::NRadEngine::SCompactPoolHandle);
    unsigned int IgnoreMaxExtent(::NRadEngine::SCompactPoolHandle);
    void StartHeadlook(::NRadEngine::SCompactPoolHandle);
    void EndHeadlook(::NRadEngine::SCompactPoolHandle);
    void StartEyelook(::NRadEngine::SCompactPoolHandle);
    void EndEyelook(::NRadEngine::SCompactPoolHandle);
    void InitializeHeadlookTech(::NRadEngine::SCompactPoolHandle);
    void InitializeEyelookTech(::NRadEngine::SCompactPoolHandle);
    void UpdateTarget(::NRadEngine::SCompactPoolHandle);
    void UpdateHeadLookBlenders(::NRadEngine::SCompactPoolHandle, float);
    void UpdateEyeLookBlenders(::NRadEngine::SCompactPoolHandle, float);
    void UpdateVergence(::NRadEngine::SCompactPoolHandle);
    void UpdateBlinks(::NRadEngine::SCompactPoolHandle, float, __int64);
    void TargetPlayer(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void TargetActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void PlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float, unsigned int, ::NRadEngine::CSymbol64, unsigned int);
    void PlayBlinkAnimation(::NRadEngine::SCompactPoolHandle);
    void PlayLongBlinkAnimation(::NRadEngine::SCompactPoolHandle);
    void RegisterBlender(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CBlender *, unsigned int);
    void UnregisterBlender(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadlookCS) == 336, "sizeof NRadEngine::NRadGame::CR14HeadlookCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadlookCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14HeadlookCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadlookCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14HeadlookCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadlookCS, hplayernav) == 288, "offsetof NRadEngine::NRadGame::CR14HeadlookCS::hplayernav");
struct NRadEngine::NRadGame::CR14HeadlookCS::MT : public ::NRadEngine::NRadGame::CR14HeadlookCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadlookCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14HeadlookCS::MT");

namespace NRadEngine { namespace NRadGame {
inline void SHeadLookBlender::SetLRValueRanges(float mininput, float maxinput, float minoutput, float maxoutput) {
    lrslope = 1.0f * (maxoutput - minoutput) / (maxinput - mininput);
    lrinputrange = C2Vector(mininput, maxinput);
    lroutputrange = C2Vector(minoutput, maxoutput);
}
inline void SHeadLookBlender::SetUDValueRanges(float mininput, float maxinput, float minoutput, float maxoutput) {
    udslope = 1.0f * (maxoutput - minoutput) / (maxinput - mininput);
    udinputrange = C2Vector(mininput, maxinput);
    udoutputrange = C2Vector(minoutput, maxoutput);
}
inline void SR14HeadlookCI::ResetHeadSpring() {
    headlookspringlr.SetSmoothTime(headlooksmoothtimelr);
    headlookspringud.SetSmoothTime(headlooksmoothtimeud);
    headlookspringlr.Reset(headlookneutralleftright);
    headlookspringud.Reset(headlookneutralupdown);
}
inline void SR14HeadlookCI::ResetEyeSpring() {
    smoothpursuitspringlr.SetSmoothTime(smoothpursuitsmoothtimelr);
    smoothpursuitspringud.SetSmoothTime(smoothpursuitsmoothtimeud);
    smoothpursuitenableblend.Reset(0.0f);
    smoothpursuitenableblend.ResetCurrent();
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline SHeadLookBlender::SHeadLookBlender() : lrinputrange(0.0f), lroutputrange(0.0f), udinputrange(0.0f), udoutputrange(0.0f), leftrightblend(nullptr), updownblend(nullptr), blenderangles(0.0f) {
    leftright = 0.0f;
    updown = 0.0f;
    lrslope = 0.0f;
    udslope = 0.0f;
    lrinputrange = C2Vector::zero;
    udinputrange = C2Vector::zero;
    lroutputrange = C2Vector::zero;
    udoutputrange = C2Vector::zero;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14HeadlookCS::StartHeadlook(SCompactPoolHandle comp) { InitializeHeadlookTech(comp); PlayLongBlinkAnimation(comp); }
}}

#include "components/canimationcs.h"
#include "components/ccharacteranimationcs.h"
#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::NRadGame::CR14HeadlookCS::StartEyelook(::NRadEngine::SCompactPoolHandle a0) { InitializeEyelookTech(a0); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HeadlookCD::SProperties::ComponentType() { return RAD_SYM("R14Headlook"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
