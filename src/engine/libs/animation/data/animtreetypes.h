#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { template <__int64 N0> struct SEvalMaskUsage; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SEvalHeader {
public:
    unsigned int type;
};
}
static_assert(sizeof(::NRadEngine::SEvalHeader) == 4, "sizeof NRadEngine::SEvalHeader");
static_assert(offsetof(::NRadEngine::SEvalHeader, type) == 0, "offsetof NRadEngine::SEvalHeader::type");
namespace NRadEngine {
struct SEvalTrigger {
public:
    unsigned int dataidx;
};
}
static_assert(sizeof(::NRadEngine::SEvalTrigger) == 4, "sizeof NRadEngine::SEvalTrigger");
static_assert(offsetof(::NRadEngine::SEvalTrigger, dataidx) == 0, "offsetof NRadEngine::SEvalTrigger::dataidx");
typedef ::NRadEngine::SEvalMaskUsage<256> NRadEngine_SEvalMaskUsage_256;
namespace NRadEngine {
template <> struct SEvalMaskUsage<256> {
public:
    unsigned __int64 count;
    unsigned char weights[256];
    SEvalMaskUsage();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SEvalMaskUsage_256) == 264, "sizeof NRadEngine_SEvalMaskUsage_256");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_256, count) == 0, "offsetof NRadEngine_SEvalMaskUsage_256::count");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_256, weights) == 8, "offsetof NRadEngine_SEvalMaskUsage_256::weights");
typedef ::NRadEngine::SEvalMaskUsage<8> NRadEngine_SEvalMaskUsage_8;
namespace NRadEngine {
template <> struct SEvalMaskUsage<8> {
public:
    unsigned __int64 count;
    unsigned char weights[8];
    SEvalMaskUsage();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SEvalMaskUsage_8) == 16, "sizeof NRadEngine_SEvalMaskUsage_8");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_8, count) == 0, "offsetof NRadEngine_SEvalMaskUsage_8::count");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_8, weights) == 8, "offsetof NRadEngine_SEvalMaskUsage_8::weights");
typedef ::NRadEngine::SEvalMaskUsage<1024> NRadEngine_SEvalMaskUsage_1024;
namespace NRadEngine {
template <> struct SEvalMaskUsage<1024> {
public:
    unsigned __int64 count;
    unsigned char weights[1024];
    SEvalMaskUsage();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SEvalMaskUsage_1024) == 1032, "sizeof NRadEngine_SEvalMaskUsage_1024");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_1024, count) == 0, "offsetof NRadEngine_SEvalMaskUsage_1024::count");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_1024, weights) == 8, "offsetof NRadEngine_SEvalMaskUsage_1024::weights");
typedef ::NRadEngine::SEvalMaskUsage<128> NRadEngine_SEvalMaskUsage_128;
namespace NRadEngine {
template <> struct SEvalMaskUsage<128> {
public:
    unsigned __int64 count;
    unsigned char weights[128];
    SEvalMaskUsage();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine_SEvalMaskUsage_128) == 136, "sizeof NRadEngine_SEvalMaskUsage_128");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_128, count) == 0, "offsetof NRadEngine_SEvalMaskUsage_128::count");
static_assert(offsetof(::NRadEngine_SEvalMaskUsage_128, weights) == 8, "offsetof NRadEngine_SEvalMaskUsage_128::weights");
namespace NRadEngine {
struct SEvalMask {
public:
    unsigned __int64 enabled;
    ::NRadEngine::SEvalMaskUsage<256> joints;
    ::NRadEngine::SEvalMaskUsage<8> gamenavs;
    ::NRadEngine::SEvalMaskUsage<8> gameitemparents;
    ::NRadEngine::SEvalMaskUsage<8> footpredicts;
    ::NRadEngine::SEvalMaskUsage<1024> blendshapes;
    ::NRadEngine::SEvalMaskUsage<128> materials;
    ::NRadEngine::SEvalMaskUsage<128> materialmaskweights;
    ::NRadEngine::SEvalMaskUsage<128> simpleanimation;
    SEvalMask() : enabled(0) {}
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalMask) == 1760, "sizeof NRadEngine::SEvalMask");
static_assert(offsetof(::NRadEngine::SEvalMask, enabled) == 0, "offsetof NRadEngine::SEvalMask::enabled");
static_assert(offsetof(::NRadEngine::SEvalMask, joints) == 8, "offsetof NRadEngine::SEvalMask::joints");
static_assert(offsetof(::NRadEngine::SEvalMask, gamenavs) == 272, "offsetof NRadEngine::SEvalMask::gamenavs");
static_assert(offsetof(::NRadEngine::SEvalMask, gameitemparents) == 288, "offsetof NRadEngine::SEvalMask::gameitemparents");
static_assert(offsetof(::NRadEngine::SEvalMask, footpredicts) == 304, "offsetof NRadEngine::SEvalMask::footpredicts");
static_assert(offsetof(::NRadEngine::SEvalMask, blendshapes) == 320, "offsetof NRadEngine::SEvalMask::blendshapes");
static_assert(offsetof(::NRadEngine::SEvalMask, materials) == 1352, "offsetof NRadEngine::SEvalMask::materials");
static_assert(offsetof(::NRadEngine::SEvalMask, materialmaskweights) == 1488, "offsetof NRadEngine::SEvalMask::materialmaskweights");
static_assert(offsetof(::NRadEngine::SEvalMask, simpleanimation) == 1624, "offsetof NRadEngine::SEvalMask::simpleanimation");
namespace NRadEngine {
struct SEvalEmpty {
public:
    ::NRadEngine::CSymbol64 name;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalEmpty) == 8, "sizeof NRadEngine::SEvalEmpty");
static_assert(offsetof(::NRadEngine::SEvalEmpty, name) == 0, "offsetof NRadEngine::SEvalEmpty::name");
namespace NRadEngine {
struct SEvalAnim {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animname;
    unsigned int triggercount;
    unsigned int padding;
    SEvalAnim();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalAnim) == 24, "sizeof NRadEngine::SEvalAnim");
static_assert(offsetof(::NRadEngine::SEvalAnim, name) == 0, "offsetof NRadEngine::SEvalAnim::name");
static_assert(offsetof(::NRadEngine::SEvalAnim, animname) == 8, "offsetof NRadEngine::SEvalAnim::animname");
static_assert(offsetof(::NRadEngine::SEvalAnim, triggercount) == 16, "offsetof NRadEngine::SEvalAnim::triggercount");
static_assert(offsetof(::NRadEngine::SEvalAnim, padding) == 20, "offsetof NRadEngine::SEvalAnim::padding");
namespace NRadEngine {
struct SEvalPhysics {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blendoverride;
    ::NRadEngine::CSymbol64 overridevalue;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalPhysics) == 24, "sizeof NRadEngine::SEvalPhysics");
static_assert(offsetof(::NRadEngine::SEvalPhysics, name) == 0, "offsetof NRadEngine::SEvalPhysics::name");
static_assert(offsetof(::NRadEngine::SEvalPhysics, blendoverride) == 8, "offsetof NRadEngine::SEvalPhysics::blendoverride");
static_assert(offsetof(::NRadEngine::SEvalPhysics, overridevalue) == 16, "offsetof NRadEngine::SEvalPhysics::overridevalue");
namespace NRadEngine {
struct SEvalSpeed {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    float minspeed;
    float maxspeed;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalSpeed) == 24, "sizeof NRadEngine::SEvalSpeed");
static_assert(offsetof(::NRadEngine::SEvalSpeed, name) == 0, "offsetof NRadEngine::SEvalSpeed::name");
static_assert(offsetof(::NRadEngine::SEvalSpeed, blender) == 8, "offsetof NRadEngine::SEvalSpeed::blender");
static_assert(offsetof(::NRadEngine::SEvalSpeed, minspeed) == 16, "offsetof NRadEngine::SEvalSpeed::minspeed");
static_assert(offsetof(::NRadEngine::SEvalSpeed, maxspeed) == 20, "offsetof NRadEngine::SEvalSpeed::maxspeed");
namespace NRadEngine {
struct SEvalScale {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    float minscale;
    float maxscale;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalScale) == 24, "sizeof NRadEngine::SEvalScale");
static_assert(offsetof(::NRadEngine::SEvalScale, name) == 0, "offsetof NRadEngine::SEvalScale::name");
static_assert(offsetof(::NRadEngine::SEvalScale, blender) == 8, "offsetof NRadEngine::SEvalScale::blender");
static_assert(offsetof(::NRadEngine::SEvalScale, minscale) == 16, "offsetof NRadEngine::SEvalScale::minscale");
static_assert(offsetof(::NRadEngine::SEvalScale, maxscale) == 20, "offsetof NRadEngine::SEvalScale::maxscale");
namespace NRadEngine {
struct SEvalDelay {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 delay;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalDelay) == 16, "sizeof NRadEngine::SEvalDelay");
static_assert(offsetof(::NRadEngine::SEvalDelay, name) == 0, "offsetof NRadEngine::SEvalDelay::name");
static_assert(offsetof(::NRadEngine::SEvalDelay, delay) == 8, "offsetof NRadEngine::SEvalDelay::delay");
namespace NRadEngine {
struct SEvalBlenderClock {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalBlenderClock) == 16, "sizeof NRadEngine::SEvalBlenderClock");
static_assert(offsetof(::NRadEngine::SEvalBlenderClock, name) == 0, "offsetof NRadEngine::SEvalBlenderClock::name");
static_assert(offsetof(::NRadEngine::SEvalBlenderClock, blender) == 8, "offsetof NRadEngine::SEvalBlenderClock::blender");
namespace NRadEngine {
struct SEval2WayBlend {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    ::NRadEngine::SEvalMask mask;
    unsigned int primchildidx;
    unsigned int padding;
    SEval2WayBlend();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEval2WayBlend) == 1784, "sizeof NRadEngine::SEval2WayBlend");
static_assert(offsetof(::NRadEngine::SEval2WayBlend, name) == 0, "offsetof NRadEngine::SEval2WayBlend::name");
static_assert(offsetof(::NRadEngine::SEval2WayBlend, blender) == 8, "offsetof NRadEngine::SEval2WayBlend::blender");
static_assert(offsetof(::NRadEngine::SEval2WayBlend, mask) == 16, "offsetof NRadEngine::SEval2WayBlend::mask");
static_assert(offsetof(::NRadEngine::SEval2WayBlend, primchildidx) == 1776, "offsetof NRadEngine::SEval2WayBlend::primchildidx");
static_assert(offsetof(::NRadEngine::SEval2WayBlend, padding) == 1780, "offsetof NRadEngine::SEval2WayBlend::padding");
namespace NRadEngine {
struct SEval3WayBlend {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    ::NRadEngine::SEvalMask mask;
    int interpmode;
    unsigned int primchildidx;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEval3WayBlend) == 1784, "sizeof NRadEngine::SEval3WayBlend");
static_assert(offsetof(::NRadEngine::SEval3WayBlend, name) == 0, "offsetof NRadEngine::SEval3WayBlend::name");
static_assert(offsetof(::NRadEngine::SEval3WayBlend, blender) == 8, "offsetof NRadEngine::SEval3WayBlend::blender");
static_assert(offsetof(::NRadEngine::SEval3WayBlend, mask) == 16, "offsetof NRadEngine::SEval3WayBlend::mask");
static_assert(offsetof(::NRadEngine::SEval3WayBlend, interpmode) == 1776, "offsetof NRadEngine::SEval3WayBlend::interpmode");
static_assert(offsetof(::NRadEngine::SEval3WayBlend, primchildidx) == 1780, "offsetof NRadEngine::SEval3WayBlend::primchildidx");
namespace NRadEngine {
struct SEval2WayAdd {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    ::NRadEngine::SEvalMask mask;
    unsigned int primchildidx;
    unsigned int padding;
    SEval2WayAdd();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEval2WayAdd) == 1784, "sizeof NRadEngine::SEval2WayAdd");
static_assert(offsetof(::NRadEngine::SEval2WayAdd, name) == 0, "offsetof NRadEngine::SEval2WayAdd::name");
static_assert(offsetof(::NRadEngine::SEval2WayAdd, blender) == 8, "offsetof NRadEngine::SEval2WayAdd::blender");
static_assert(offsetof(::NRadEngine::SEval2WayAdd, mask) == 16, "offsetof NRadEngine::SEval2WayAdd::mask");
static_assert(offsetof(::NRadEngine::SEval2WayAdd, primchildidx) == 1776, "offsetof NRadEngine::SEval2WayAdd::primchildidx");
static_assert(offsetof(::NRadEngine::SEval2WayAdd, padding) == 1780, "offsetof NRadEngine::SEval2WayAdd::padding");
namespace NRadEngine {
struct SEval3WayAdd {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    ::NRadEngine::SEvalMask mask;
    int interpmode;
    unsigned int primchildidx;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEval3WayAdd) == 1784, "sizeof NRadEngine::SEval3WayAdd");
static_assert(offsetof(::NRadEngine::SEval3WayAdd, name) == 0, "offsetof NRadEngine::SEval3WayAdd::name");
static_assert(offsetof(::NRadEngine::SEval3WayAdd, blender) == 8, "offsetof NRadEngine::SEval3WayAdd::blender");
static_assert(offsetof(::NRadEngine::SEval3WayAdd, mask) == 16, "offsetof NRadEngine::SEval3WayAdd::mask");
static_assert(offsetof(::NRadEngine::SEval3WayAdd, interpmode) == 1776, "offsetof NRadEngine::SEval3WayAdd::interpmode");
static_assert(offsetof(::NRadEngine::SEval3WayAdd, primchildidx) == 1780, "offsetof NRadEngine::SEval3WayAdd::primchildidx");
namespace NRadEngine {
struct SEvalMultiplex {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    unsigned int pickmode;
    unsigned int numpicks;
    unsigned int numchildren;
    unsigned int padding;
    static int RegisterConsts();
    SEvalMultiplex();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalMultiplex) == 32, "sizeof NRadEngine::SEvalMultiplex");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, name) == 0, "offsetof NRadEngine::SEvalMultiplex::name");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, blender) == 8, "offsetof NRadEngine::SEvalMultiplex::blender");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, pickmode) == 16, "offsetof NRadEngine::SEvalMultiplex::pickmode");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, numpicks) == 20, "offsetof NRadEngine::SEvalMultiplex::numpicks");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, numchildren) == 24, "offsetof NRadEngine::SEvalMultiplex::numchildren");
static_assert(offsetof(::NRadEngine::SEvalMultiplex, padding) == 28, "offsetof NRadEngine::SEvalMultiplex::padding");
namespace NRadEngine {
struct SMultiplexPick {
public:
    float blendermin;
    float blendermax;
    unsigned int pickflags;
    unsigned int childidx;
    SMultiplexPick();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SMultiplexPick) == 16, "sizeof NRadEngine::SMultiplexPick");
static_assert(offsetof(::NRadEngine::SMultiplexPick, blendermin) == 0, "offsetof NRadEngine::SMultiplexPick::blendermin");
static_assert(offsetof(::NRadEngine::SMultiplexPick, blendermax) == 4, "offsetof NRadEngine::SMultiplexPick::blendermax");
static_assert(offsetof(::NRadEngine::SMultiplexPick, pickflags) == 8, "offsetof NRadEngine::SMultiplexPick::pickflags");
static_assert(offsetof(::NRadEngine::SMultiplexPick, childidx) == 12, "offsetof NRadEngine::SMultiplexPick::childidx");
namespace NRadEngine {
struct SEvalAnimClock {
public:
    ::NRadEngine::CSymbol64 name;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalAnimClock) == 8, "sizeof NRadEngine::SEvalAnimClock");
static_assert(offsetof(::NRadEngine::SEvalAnimClock, name) == 0, "offsetof NRadEngine::SEvalAnimClock::name");
namespace NRadEngine {
struct SEvalAttachment {
public:
    ::NRadEngine::CSymbol64 name;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalAttachment) == 8, "sizeof NRadEngine::SEvalAttachment");
static_assert(offsetof(::NRadEngine::SEvalAttachment, name) == 0, "offsetof NRadEngine::SEvalAttachment::name");
namespace NRadEngine {
struct SEvalTwoBoneIKEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 joint1;
    ::NRadEngine::CSymbol64 joint2;
    ::NRadEngine::CSymbol64 endeffector;
    ::NRadEngine::CSymbol64 polevector;
    ::NRadEngine::CSymbol64 posblend;
    ::NRadEngine::CSymbol64 oriblend;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalTwoBoneIKEvaluator) == 56, "sizeof NRadEngine::SEvalTwoBoneIKEvaluator");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, name) == 0, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::name");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, joint1) == 8, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::joint1");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, joint2) == 16, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::joint2");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, endeffector) == 24, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::endeffector");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, polevector) == 32, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::polevector");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, posblend) == 40, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::posblend");
static_assert(offsetof(::NRadEngine::SEvalTwoBoneIKEvaluator, oriblend) == 48, "offsetof NRadEngine::SEvalTwoBoneIKEvaluator::oriblend");
namespace NRadEngine {
struct SEvalJointOffset {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 joint;
    ::NRadEngine::CSymbol64 offsetjoint;
    ::NRadEngine::CSymbol64 offseteffector;
    ::NRadEngine::CSymbol64 outblender;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalJointOffset) == 40, "sizeof NRadEngine::SEvalJointOffset");
static_assert(offsetof(::NRadEngine::SEvalJointOffset, name) == 0, "offsetof NRadEngine::SEvalJointOffset::name");
static_assert(offsetof(::NRadEngine::SEvalJointOffset, joint) == 8, "offsetof NRadEngine::SEvalJointOffset::joint");
static_assert(offsetof(::NRadEngine::SEvalJointOffset, offsetjoint) == 16, "offsetof NRadEngine::SEvalJointOffset::offsetjoint");
static_assert(offsetof(::NRadEngine::SEvalJointOffset, offseteffector) == 24, "offsetof NRadEngine::SEvalJointOffset::offseteffector");
static_assert(offsetof(::NRadEngine::SEvalJointOffset, outblender) == 32, "offsetof NRadEngine::SEvalJointOffset::outblender");
namespace NRadEngine {
struct SEvalTwistJoint {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 twistinjoint;
    ::NRadEngine::CSymbol64 twistoutjoint1;
    ::NRadEngine::CSymbol64 twistoutjoint2;
    ::NRadEngine::CSymbol64 twistblend;
    ::NRadEngine::C3Vector twistinaxis;
    ::NRadEngine::C3Vector twistoutaxis1;
    ::NRadEngine::C3Vector twistoutaxis2;
    float twistoutweight1;
    float twistoutweight2;
    unsigned int padding_;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalTwistJoint) == 88, "sizeof NRadEngine::SEvalTwistJoint");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, name) == 0, "offsetof NRadEngine::SEvalTwistJoint::name");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistinjoint) == 8, "offsetof NRadEngine::SEvalTwistJoint::twistinjoint");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutjoint1) == 16, "offsetof NRadEngine::SEvalTwistJoint::twistoutjoint1");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutjoint2) == 24, "offsetof NRadEngine::SEvalTwistJoint::twistoutjoint2");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistblend) == 32, "offsetof NRadEngine::SEvalTwistJoint::twistblend");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistinaxis) == 40, "offsetof NRadEngine::SEvalTwistJoint::twistinaxis");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutaxis1) == 52, "offsetof NRadEngine::SEvalTwistJoint::twistoutaxis1");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutaxis2) == 64, "offsetof NRadEngine::SEvalTwistJoint::twistoutaxis2");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutweight1) == 76, "offsetof NRadEngine::SEvalTwistJoint::twistoutweight1");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, twistoutweight2) == 80, "offsetof NRadEngine::SEvalTwistJoint::twistoutweight2");
static_assert(offsetof(::NRadEngine::SEvalTwistJoint, padding_) == 84, "offsetof NRadEngine::SEvalTwistJoint::padding_");
namespace NRadEngine {
struct SAimConstraintData {
public:
    unsigned int jointidx;
    unsigned int targetjointidx;
    unsigned int upjointidx;
    ::NRadEngine::C3Vector aimdir;
    ::NRadEngine::C3Vector updir;
    ::NRadEngine::SPad<4> pad_;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SAimConstraintData) == 40, "sizeof NRadEngine::SAimConstraintData");
static_assert(offsetof(::NRadEngine::SAimConstraintData, jointidx) == 0, "offsetof NRadEngine::SAimConstraintData::jointidx");
static_assert(offsetof(::NRadEngine::SAimConstraintData, targetjointidx) == 4, "offsetof NRadEngine::SAimConstraintData::targetjointidx");
static_assert(offsetof(::NRadEngine::SAimConstraintData, upjointidx) == 8, "offsetof NRadEngine::SAimConstraintData::upjointidx");
static_assert(offsetof(::NRadEngine::SAimConstraintData, aimdir) == 12, "offsetof NRadEngine::SAimConstraintData::aimdir");
static_assert(offsetof(::NRadEngine::SAimConstraintData, updir) == 24, "offsetof NRadEngine::SAimConstraintData::updir");
static_assert(offsetof(::NRadEngine::SAimConstraintData, pad_) == 36, "offsetof NRadEngine::SAimConstraintData::pad_");
namespace NRadEngine {
struct SEvalAimConstraint {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 constraintcount;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalAimConstraint) == 16, "sizeof NRadEngine::SEvalAimConstraint");
static_assert(offsetof(::NRadEngine::SEvalAimConstraint, name) == 0, "offsetof NRadEngine::SEvalAimConstraint::name");
static_assert(offsetof(::NRadEngine::SEvalAimConstraint, constraintcount) == 8, "offsetof NRadEngine::SEvalAimConstraint::constraintcount");
namespace NRadEngine {
struct SLayer {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 blender;
    ::NRadEngine::SEvalMask mask;
    unsigned int isadditive;
    unsigned int isinitdisabled;
    float blendouttimeinsec;
    float initblendoutputmax;
    SLayer();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SLayer) == 1792, "sizeof NRadEngine::SLayer");
static_assert(offsetof(::NRadEngine::SLayer, name) == 0, "offsetof NRadEngine::SLayer::name");
static_assert(offsetof(::NRadEngine::SLayer, blender) == 8, "offsetof NRadEngine::SLayer::blender");
static_assert(offsetof(::NRadEngine::SLayer, mask) == 16, "offsetof NRadEngine::SLayer::mask");
static_assert(offsetof(::NRadEngine::SLayer, isadditive) == 1776, "offsetof NRadEngine::SLayer::isadditive");
static_assert(offsetof(::NRadEngine::SLayer, isinitdisabled) == 1780, "offsetof NRadEngine::SLayer::isinitdisabled");
static_assert(offsetof(::NRadEngine::SLayer, blendouttimeinsec) == 1784, "offsetof NRadEngine::SLayer::blendouttimeinsec");
static_assert(offsetof(::NRadEngine::SLayer, initblendoutputmax) == 1788, "offsetof NRadEngine::SLayer::initblendoutputmax");
namespace NRadEngine {
struct SEvalLayer {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int layercount;
    unsigned int primarylayeridx;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalLayer) == 16, "sizeof NRadEngine::SEvalLayer");
static_assert(offsetof(::NRadEngine::SEvalLayer, name) == 0, "offsetof NRadEngine::SEvalLayer::name");
static_assert(offsetof(::NRadEngine::SEvalLayer, layercount) == 8, "offsetof NRadEngine::SEvalLayer::layercount");
static_assert(offsetof(::NRadEngine::SEvalLayer, primarylayeridx) == 12, "offsetof NRadEngine::SEvalLayer::primarylayeridx");
namespace NRadEngine {
struct SEvalAutoLayer {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int maxlayercount;
    unsigned int isadditive;
    float blendouttimeinsec;
    unsigned int padding;
    SEvalAutoLayer();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalAutoLayer) == 24, "sizeof NRadEngine::SEvalAutoLayer");
static_assert(offsetof(::NRadEngine::SEvalAutoLayer, name) == 0, "offsetof NRadEngine::SEvalAutoLayer::name");
static_assert(offsetof(::NRadEngine::SEvalAutoLayer, maxlayercount) == 8, "offsetof NRadEngine::SEvalAutoLayer::maxlayercount");
static_assert(offsetof(::NRadEngine::SEvalAutoLayer, isadditive) == 12, "offsetof NRadEngine::SEvalAutoLayer::isadditive");
static_assert(offsetof(::NRadEngine::SEvalAutoLayer, blendouttimeinsec) == 16, "offsetof NRadEngine::SEvalAutoLayer::blendouttimeinsec");
static_assert(offsetof(::NRadEngine::SEvalAutoLayer, padding) == 20, "offsetof NRadEngine::SEvalAutoLayer::padding");
namespace NRadEngine {
struct SEvalCurve {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 qtzr;
    ::NRadEngine::CSymbol64 blender;
    unsigned int keycount;
    float smoothtime;
    unsigned int lerpdeltatransmag;
    unsigned int padding;
    SEvalCurve();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalCurve) == 40, "sizeof NRadEngine::SEvalCurve");
static_assert(offsetof(::NRadEngine::SEvalCurve, name) == 0, "offsetof NRadEngine::SEvalCurve::name");
static_assert(offsetof(::NRadEngine::SEvalCurve, qtzr) == 8, "offsetof NRadEngine::SEvalCurve::qtzr");
static_assert(offsetof(::NRadEngine::SEvalCurve, blender) == 16, "offsetof NRadEngine::SEvalCurve::blender");
static_assert(offsetof(::NRadEngine::SEvalCurve, keycount) == 24, "offsetof NRadEngine::SEvalCurve::keycount");
static_assert(offsetof(::NRadEngine::SEvalCurve, smoothtime) == 28, "offsetof NRadEngine::SEvalCurve::smoothtime");
static_assert(offsetof(::NRadEngine::SEvalCurve, lerpdeltatransmag) == 32, "offsetof NRadEngine::SEvalCurve::lerpdeltatransmag");
static_assert(offsetof(::NRadEngine::SEvalCurve, padding) == 36, "offsetof NRadEngine::SEvalCurve::padding");
namespace NRadEngine {
struct SEvalDurationBlend {
public:
    ::NRadEngine::CSymbol64 name;
    __int64 udur;
    unsigned int primchildidx;
    unsigned int padding;
    SEvalDurationBlend();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SEvalDurationBlend) == 24, "sizeof NRadEngine::SEvalDurationBlend");
static_assert(offsetof(::NRadEngine::SEvalDurationBlend, name) == 0, "offsetof NRadEngine::SEvalDurationBlend::name");
static_assert(offsetof(::NRadEngine::SEvalDurationBlend, udur) == 8, "offsetof NRadEngine::SEvalDurationBlend::udur");
static_assert(offsetof(::NRadEngine::SEvalDurationBlend, primchildidx) == 16, "offsetof NRadEngine::SEvalDurationBlend::primchildidx");
static_assert(offsetof(::NRadEngine::SEvalDurationBlend, padding) == 20, "offsetof NRadEngine::SEvalDurationBlend::padding");
namespace NRadEngine {
struct SPhaseData {
public:
    unsigned int phasenum;
    unsigned short frameini;
    unsigned short framefin;
    unsigned int padding;
    float progini;
    float progfin;
    float progdiff;
    unsigned __int64 udur;
    SPhaseData();
};
}
static_assert(sizeof(::NRadEngine::SPhaseData) == 32, "sizeof NRadEngine::SPhaseData");
static_assert(offsetof(::NRadEngine::SPhaseData, phasenum) == 0, "offsetof NRadEngine::SPhaseData::phasenum");
static_assert(offsetof(::NRadEngine::SPhaseData, frameini) == 4, "offsetof NRadEngine::SPhaseData::frameini");
static_assert(offsetof(::NRadEngine::SPhaseData, framefin) == 6, "offsetof NRadEngine::SPhaseData::framefin");
static_assert(offsetof(::NRadEngine::SPhaseData, padding) == 8, "offsetof NRadEngine::SPhaseData::padding");
static_assert(offsetof(::NRadEngine::SPhaseData, progini) == 12, "offsetof NRadEngine::SPhaseData::progini");
static_assert(offsetof(::NRadEngine::SPhaseData, progfin) == 16, "offsetof NRadEngine::SPhaseData::progfin");
static_assert(offsetof(::NRadEngine::SPhaseData, progdiff) == 20, "offsetof NRadEngine::SPhaseData::progdiff");
static_assert(offsetof(::NRadEngine::SPhaseData, udur) == 24, "offsetof NRadEngine::SPhaseData::udur");
namespace NRadEngine {
struct SEvalPhaseAnim : public ::NRadEngine::SEvalAnim {
public:
    unsigned int phasecount;
    unsigned int padding;
    SEvalPhaseAnim();
};
}
static_assert(sizeof(::NRadEngine::SEvalPhaseAnim) == 32, "sizeof NRadEngine::SEvalPhaseAnim");
static_assert(offsetof(::NRadEngine::SEvalPhaseAnim, phasecount) == 24, "offsetof NRadEngine::SEvalPhaseAnim::phasecount");
static_assert(offsetof(::NRadEngine::SEvalPhaseAnim, padding) == 28, "offsetof NRadEngine::SEvalPhaseAnim::padding");
namespace NRadEngine {
struct SEvalPhaseAnimClock : public ::NRadEngine::SEvalAnimClock {
public:
};
}
static_assert(sizeof(::NRadEngine::SEvalPhaseAnimClock) == 8, "sizeof NRadEngine::SEvalPhaseAnimClock");
namespace NRadEngine {
struct SEvalSync {
public:
    ::NRadEngine::CSymbol64 synctoevalname;
    unsigned int synctoevaltype;
    unsigned int supportphasesync;
    SEvalSync();
};
}
static_assert(sizeof(::NRadEngine::SEvalSync) == 16, "sizeof NRadEngine::SEvalSync");
static_assert(offsetof(::NRadEngine::SEvalSync, synctoevalname) == 0, "offsetof NRadEngine::SEvalSync::synctoevalname");
static_assert(offsetof(::NRadEngine::SEvalSync, synctoevaltype) == 8, "offsetof NRadEngine::SEvalSync::synctoevaltype");
static_assert(offsetof(::NRadEngine::SEvalSync, supportphasesync) == 12, "offsetof NRadEngine::SEvalSync::supportphasesync");
namespace NRadEngine {
struct SAnimTreeSize {
public:
    unsigned int emptycount;
    unsigned int animcount;
    unsigned int physcount;
    unsigned int speedcount;
    unsigned int scalecount;
    unsigned int delaycount;
    unsigned int blenderclockcount;
    unsigned int twowaycount;
    unsigned int threewaycount;
    unsigned int multiplexcount;
    unsigned int multiplexpickcount;
    unsigned int triggercount;
    unsigned int animclockcount;
    unsigned int attachmentcount;
    unsigned int twoboneikcount;
    unsigned int jointoffsetcount;
    unsigned int twistcount;
    unsigned int aimconstraintevalcount;
    unsigned int constraintcount;
    unsigned int callbackcount;
    unsigned int layerevalcount;
    unsigned int layercount;
    unsigned int autolayercount;
    unsigned int curveevalcount;
    unsigned int durationblendevalcount;
    unsigned int phaseanimcount;
    unsigned int phasedatacount;
    unsigned int phaseanimclockcount;
    unsigned int synccount;
    unsigned int symcount;
    unsigned int realcount;
    unsigned int uint64count;
    unsigned int treesizecount;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SAnimTreeSize) == 132, "sizeof NRadEngine::SAnimTreeSize");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, emptycount) == 0, "offsetof NRadEngine::SAnimTreeSize::emptycount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, animcount) == 4, "offsetof NRadEngine::SAnimTreeSize::animcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, physcount) == 8, "offsetof NRadEngine::SAnimTreeSize::physcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, speedcount) == 12, "offsetof NRadEngine::SAnimTreeSize::speedcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, scalecount) == 16, "offsetof NRadEngine::SAnimTreeSize::scalecount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, delaycount) == 20, "offsetof NRadEngine::SAnimTreeSize::delaycount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, blenderclockcount) == 24, "offsetof NRadEngine::SAnimTreeSize::blenderclockcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, twowaycount) == 28, "offsetof NRadEngine::SAnimTreeSize::twowaycount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, threewaycount) == 32, "offsetof NRadEngine::SAnimTreeSize::threewaycount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, multiplexcount) == 36, "offsetof NRadEngine::SAnimTreeSize::multiplexcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, multiplexpickcount) == 40, "offsetof NRadEngine::SAnimTreeSize::multiplexpickcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, triggercount) == 44, "offsetof NRadEngine::SAnimTreeSize::triggercount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, animclockcount) == 48, "offsetof NRadEngine::SAnimTreeSize::animclockcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, attachmentcount) == 52, "offsetof NRadEngine::SAnimTreeSize::attachmentcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, twoboneikcount) == 56, "offsetof NRadEngine::SAnimTreeSize::twoboneikcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, jointoffsetcount) == 60, "offsetof NRadEngine::SAnimTreeSize::jointoffsetcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, twistcount) == 64, "offsetof NRadEngine::SAnimTreeSize::twistcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, aimconstraintevalcount) == 68, "offsetof NRadEngine::SAnimTreeSize::aimconstraintevalcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, constraintcount) == 72, "offsetof NRadEngine::SAnimTreeSize::constraintcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, callbackcount) == 76, "offsetof NRadEngine::SAnimTreeSize::callbackcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, layerevalcount) == 80, "offsetof NRadEngine::SAnimTreeSize::layerevalcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, layercount) == 84, "offsetof NRadEngine::SAnimTreeSize::layercount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, autolayercount) == 88, "offsetof NRadEngine::SAnimTreeSize::autolayercount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, curveevalcount) == 92, "offsetof NRadEngine::SAnimTreeSize::curveevalcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, durationblendevalcount) == 96, "offsetof NRadEngine::SAnimTreeSize::durationblendevalcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, phaseanimcount) == 100, "offsetof NRadEngine::SAnimTreeSize::phaseanimcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, phasedatacount) == 104, "offsetof NRadEngine::SAnimTreeSize::phasedatacount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, phaseanimclockcount) == 108, "offsetof NRadEngine::SAnimTreeSize::phaseanimclockcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, synccount) == 112, "offsetof NRadEngine::SAnimTreeSize::synccount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, symcount) == 116, "offsetof NRadEngine::SAnimTreeSize::symcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, realcount) == 120, "offsetof NRadEngine::SAnimTreeSize::realcount");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, uint64count) == 124, "offsetof NRadEngine::SAnimTreeSize::uint64count");
static_assert(offsetof(::NRadEngine::SAnimTreeSize, treesizecount) == 128, "offsetof NRadEngine::SAnimTreeSize::treesizecount");

namespace NRadEngine {
inline SEvalMaskUsage<256>::SEvalMaskUsage() : count(0) { for (unsigned __int64 i = 0; i < sizeof(weights); ++i) weights[i] = 0; }
inline SEvalMaskUsage<8>::SEvalMaskUsage() : count(0) { for (unsigned __int64 i = 0; i < sizeof(weights); ++i) weights[i] = 0; }
inline SEvalMaskUsage<1024>::SEvalMaskUsage() : count(0) { for (unsigned __int64 i = 0; i < sizeof(weights); ++i) weights[i] = 0; }
inline SEvalMaskUsage<128>::SEvalMaskUsage() : count(0) { for (unsigned __int64 i = 0; i < sizeof(weights); ++i) weights[i] = 0; }

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAnimTreeSize::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(emptycount);
    RAD_INSPECT(animcount);
    RAD_INSPECT(physcount);
    RAD_INSPECT(speedcount);
    RAD_INSPECT(scalecount);
    RAD_INSPECT(delaycount);
    RAD_INSPECT(blenderclockcount);
    RAD_INSPECT(twowaycount);
    RAD_INSPECT(threewaycount);
    RAD_INSPECT(multiplexcount);
    RAD_INSPECT(multiplexpickcount);
    RAD_INSPECT(triggercount);
    RAD_INSPECT(animclockcount);
    RAD_INSPECT(attachmentcount);
    RAD_INSPECT(twoboneikcount);
    RAD_INSPECT(jointoffsetcount);
    RAD_INSPECT(twistcount);
    RAD_INSPECT(aimconstraintevalcount);
    RAD_INSPECT(constraintcount);
    RAD_INSPECT(callbackcount);
    RAD_INSPECT(layerevalcount);
    RAD_INSPECT(layercount);
    RAD_INSPECT(autolayercount);
    RAD_INSPECT(curveevalcount);
    RAD_INSPECT(durationblendevalcount);
    RAD_INSPECT(phaseanimcount);
    RAD_INSPECT(phasedatacount);
    RAD_INSPECT(phaseanimclockcount);
    RAD_INSPECT(synccount);
    RAD_INSPECT(symcount);
    RAD_INSPECT(realcount);
    RAD_INSPECT(uint64count);
    RAD_INSPECT(treesizecount);
    return 0;
}
}
