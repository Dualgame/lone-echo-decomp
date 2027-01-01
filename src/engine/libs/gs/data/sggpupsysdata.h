#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { class CSimpleRandom; }
namespace NRadEngine { class CQuantizerInstance; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct SGGPUPSysAngleVar; }
namespace NRadEngine { struct SGGPUPSysInitialVel; }
namespace NRadEngine { struct SGGPUPSysForce; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SGGPUPSystemData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGGPUParticleVisBox; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CGGPUPSysAnimCycle {
public:
    enum ELoopProc : int { eLoop = 0, eBounce = 1, eStop = 2 };
    struct SData {
    public:
        float animspeed;
        float animspeedvar;
        ::NRadEngine::CGGPUPSysAnimCycle::ELoopProc loopproc;
        unsigned int qtzidx;
        SData();
        int Serialize(::NRadEngine::CSerializer &);
    };
    const ::NRadEngine::CGGPUPSysAnimCycle::SData * data;
    const ::NRadEngine::CQuantizer * qtzr;
    float time;
    float duration;
    float curspeed;
    ::NRadEngine::SPad<4> _pad0;
private:
    void RandomizeSpeed(::NRadEngine::CSimpleRandom &);
public:
    CGGPUPSysAnimCycle();
    void Init(const ::NRadEngine::CGGPUPSysAnimCycle::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    float Evaluate();
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimCycle) == 32, "sizeof NRadEngine::CGGPUPSysAnimCycle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, data) == 0, "offsetof NRadEngine::CGGPUPSysAnimCycle::data");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, qtzr) == 8, "offsetof NRadEngine::CGGPUPSysAnimCycle::qtzr");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, time) == 16, "offsetof NRadEngine::CGGPUPSysAnimCycle::time");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, duration) == 20, "offsetof NRadEngine::CGGPUPSysAnimCycle::duration");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, curspeed) == 24, "offsetof NRadEngine::CGGPUPSysAnimCycle::curspeed");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle, _pad0) == 28, "offsetof NRadEngine::CGGPUPSysAnimCycle::_pad0");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimCycle::SData) == 16, "sizeof NRadEngine::CGGPUPSysAnimCycle::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle::SData, animspeed) == 0, "offsetof NRadEngine::CGGPUPSysAnimCycle::SData::animspeed");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle::SData, animspeedvar) == 4, "offsetof NRadEngine::CGGPUPSysAnimCycle::SData::animspeedvar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle::SData, loopproc) == 8, "offsetof NRadEngine::CGGPUPSysAnimCycle::SData::loopproc");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimCycle::SData, qtzidx) == 12, "offsetof NRadEngine::CGGPUPSysAnimCycle::SData::qtzidx");
namespace NRadEngine {
class CGGPUPSysAnimProperty {
public:
    struct SData {
    public:
        float baseval;
        float offsetval;
        ::NRadEngine::CGGPUPSysAnimCycle::SData cycledata;
        SData();
        int Serialize(::NRadEngine::CSerializer &);
    };
    const ::NRadEngine::CGGPUPSysAnimProperty::SData * data;
    ::NRadEngine::CGGPUPSysAnimCycle cycle;
    float cur;
    ::NRadEngine::SPad<4> _pad0;
private:
    void Evaluate();
public:
    CGGPUPSysAnimProperty();
    void Init(const ::NRadEngine::CGGPUPSysAnimProperty::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    float GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimProperty) == 48, "sizeof NRadEngine::CGGPUPSysAnimProperty");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty, data) == 0, "offsetof NRadEngine::CGGPUPSysAnimProperty::data");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty, cycle) == 8, "offsetof NRadEngine::CGGPUPSysAnimProperty::cycle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty, cur) == 40, "offsetof NRadEngine::CGGPUPSysAnimProperty::cur");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty, _pad0) == 44, "offsetof NRadEngine::CGGPUPSysAnimProperty::_pad0");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimProperty::SData) == 24, "sizeof NRadEngine::CGGPUPSysAnimProperty::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty::SData, baseval) == 0, "offsetof NRadEngine::CGGPUPSysAnimProperty::SData::baseval");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty::SData, offsetval) == 4, "offsetof NRadEngine::CGGPUPSysAnimProperty::SData::offsetval");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimProperty::SData, cycledata) == 8, "offsetof NRadEngine::CGGPUPSysAnimProperty::SData::cycledata");
namespace NRadEngine {
class CGGPUPSysAnimColor {
public:
    struct SData {
    public:
        ::NRadEngine::C3Vector baseval;
        float baseintensity;
        ::NRadEngine::C3Vector offsetval;
        float offsetintensity;
        ::NRadEngine::CGGPUPSysAnimCycle::SData cycledata;
        SData();
        int Serialize(::NRadEngine::CSerializer &);
    };
    const ::NRadEngine::CGGPUPSysAnimColor::SData * data;
    ::NRadEngine::CGGPUPSysAnimCycle cycle;
    ::NRadEngine::C3Vector cur;
    ::NRadEngine::SPad<4> _pad0;
private:
    void Evaluate();
public:
    CGGPUPSysAnimColor();
    void Init(const ::NRadEngine::CGGPUPSysAnimColor::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::C3Vector & GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimColor) == 56, "sizeof NRadEngine::CGGPUPSysAnimColor");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor, data) == 0, "offsetof NRadEngine::CGGPUPSysAnimColor::data");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor, cycle) == 8, "offsetof NRadEngine::CGGPUPSysAnimColor::cycle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor, cur) == 40, "offsetof NRadEngine::CGGPUPSysAnimColor::cur");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor, _pad0) == 52, "offsetof NRadEngine::CGGPUPSysAnimColor::_pad0");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimColor::SData) == 48, "sizeof NRadEngine::CGGPUPSysAnimColor::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor::SData, baseval) == 0, "offsetof NRadEngine::CGGPUPSysAnimColor::SData::baseval");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor::SData, baseintensity) == 12, "offsetof NRadEngine::CGGPUPSysAnimColor::SData::baseintensity");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor::SData, offsetval) == 16, "offsetof NRadEngine::CGGPUPSysAnimColor::SData::offsetval");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor::SData, offsetintensity) == 28, "offsetof NRadEngine::CGGPUPSysAnimColor::SData::offsetintensity");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimColor::SData, cycledata) == 32, "offsetof NRadEngine::CGGPUPSysAnimColor::SData::cycledata");
namespace NRadEngine {
class CGGPUPSys2AnimProperty {
public:
    struct SData {
    public:
        ::NRadEngine::CGGPUPSysAnimProperty::SData x;
        ::NRadEngine::CGGPUPSysAnimProperty::SData y;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CGGPUPSysAnimProperty x;
    ::NRadEngine::CGGPUPSysAnimProperty y;
    CGGPUPSys2AnimProperty();
    void Init(const ::NRadEngine::CGGPUPSys2AnimProperty::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::C2Vector GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSys2AnimProperty) == 96, "sizeof NRadEngine::CGGPUPSys2AnimProperty");
static_assert(offsetof(::NRadEngine::CGGPUPSys2AnimProperty, x) == 0, "offsetof NRadEngine::CGGPUPSys2AnimProperty::x");
static_assert(offsetof(::NRadEngine::CGGPUPSys2AnimProperty, y) == 48, "offsetof NRadEngine::CGGPUPSys2AnimProperty::y");
static_assert(sizeof(::NRadEngine::CGGPUPSys2AnimProperty::SData) == 48, "sizeof NRadEngine::CGGPUPSys2AnimProperty::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSys2AnimProperty::SData, x) == 0, "offsetof NRadEngine::CGGPUPSys2AnimProperty::SData::x");
static_assert(offsetof(::NRadEngine::CGGPUPSys2AnimProperty::SData, y) == 24, "offsetof NRadEngine::CGGPUPSys2AnimProperty::SData::y");
namespace NRadEngine {
class CGGPUPSys3AnimProperty {
public:
    struct SData {
    public:
        ::NRadEngine::CGGPUPSysAnimProperty::SData x;
        ::NRadEngine::CGGPUPSysAnimProperty::SData y;
        ::NRadEngine::CGGPUPSysAnimProperty::SData z;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CGGPUPSysAnimProperty x;
    ::NRadEngine::CGGPUPSysAnimProperty y;
    ::NRadEngine::CGGPUPSysAnimProperty z;
    CGGPUPSys3AnimProperty() {}
    void Init(const ::NRadEngine::CGGPUPSys3AnimProperty::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::C3Vector GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSys3AnimProperty) == 144, "sizeof NRadEngine::CGGPUPSys3AnimProperty");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty, x) == 0, "offsetof NRadEngine::CGGPUPSys3AnimProperty::x");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty, y) == 48, "offsetof NRadEngine::CGGPUPSys3AnimProperty::y");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty, z) == 96, "offsetof NRadEngine::CGGPUPSys3AnimProperty::z");
static_assert(sizeof(::NRadEngine::CGGPUPSys3AnimProperty::SData) == 72, "sizeof NRadEngine::CGGPUPSys3AnimProperty::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty::SData, x) == 0, "offsetof NRadEngine::CGGPUPSys3AnimProperty::SData::x");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty::SData, y) == 24, "offsetof NRadEngine::CGGPUPSys3AnimProperty::SData::y");
static_assert(offsetof(::NRadEngine::CGGPUPSys3AnimProperty::SData, z) == 48, "offsetof NRadEngine::CGGPUPSys3AnimProperty::SData::z");
namespace NRadEngine {
struct SGGPUPSysInterpParam {
public:
    float beginpt;
    float endpt;
    float variance;
    SGGPUPSysInterpParam();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysInterpParam) == 12, "sizeof NRadEngine::SGGPUPSysInterpParam");
static_assert(offsetof(::NRadEngine::SGGPUPSysInterpParam, beginpt) == 0, "offsetof NRadEngine::SGGPUPSysInterpParam::beginpt");
static_assert(offsetof(::NRadEngine::SGGPUPSysInterpParam, endpt) == 4, "offsetof NRadEngine::SGGPUPSysInterpParam::endpt");
static_assert(offsetof(::NRadEngine::SGGPUPSysInterpParam, variance) == 8, "offsetof NRadEngine::SGGPUPSysInterpParam::variance");
namespace NRadEngine {
struct SGGPUPSys2InterpParam {
public:
    ::NRadEngine::SGGPUPSysInterpParam x;
    ::NRadEngine::SGGPUPSysInterpParam y;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSys2InterpParam) == 24, "sizeof NRadEngine::SGGPUPSys2InterpParam");
static_assert(offsetof(::NRadEngine::SGGPUPSys2InterpParam, x) == 0, "offsetof NRadEngine::SGGPUPSys2InterpParam::x");
static_assert(offsetof(::NRadEngine::SGGPUPSys2InterpParam, y) == 12, "offsetof NRadEngine::SGGPUPSys2InterpParam::y");
namespace NRadEngine {
struct SGGPUPSys3InterpParam {
public:
    ::NRadEngine::SGGPUPSysInterpParam x;
    ::NRadEngine::SGGPUPSysInterpParam y;
    ::NRadEngine::SGGPUPSysInterpParam z;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSys3InterpParam) == 36, "sizeof NRadEngine::SGGPUPSys3InterpParam");
static_assert(offsetof(::NRadEngine::SGGPUPSys3InterpParam, x) == 0, "offsetof NRadEngine::SGGPUPSys3InterpParam::x");
static_assert(offsetof(::NRadEngine::SGGPUPSys3InterpParam, y) == 12, "offsetof NRadEngine::SGGPUPSys3InterpParam::y");
static_assert(offsetof(::NRadEngine::SGGPUPSys3InterpParam, z) == 24, "offsetof NRadEngine::SGGPUPSys3InterpParam::z");
namespace NRadEngine {
struct SGGPUPSysInterpParamData {
public:
    ::NRadEngine::SGGPUPSysInterpParam param;
    unsigned int qtzidx;
    SGGPUPSysInterpParamData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysInterpParamData) == 16, "sizeof NRadEngine::SGGPUPSysInterpParamData");
static_assert(offsetof(::NRadEngine::SGGPUPSysInterpParamData, param) == 0, "offsetof NRadEngine::SGGPUPSysInterpParamData::param");
static_assert(offsetof(::NRadEngine::SGGPUPSysInterpParamData, qtzidx) == 12, "offsetof NRadEngine::SGGPUPSysInterpParamData::qtzidx");
namespace NRadEngine {
struct SGGPUPSys2InterpParamData {
public:
    ::NRadEngine::SGGPUPSys2InterpParam param;
    unsigned int qtzidx[2];
    SGGPUPSys2InterpParamData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSys2InterpParamData) == 32, "sizeof NRadEngine::SGGPUPSys2InterpParamData");
static_assert(offsetof(::NRadEngine::SGGPUPSys2InterpParamData, param) == 0, "offsetof NRadEngine::SGGPUPSys2InterpParamData::param");
static_assert(offsetof(::NRadEngine::SGGPUPSys2InterpParamData, qtzidx) == 24, "offsetof NRadEngine::SGGPUPSys2InterpParamData::qtzidx");
namespace NRadEngine {
struct SGGPUPSys3InterpParamData {
public:
    ::NRadEngine::SGGPUPSys3InterpParam param;
    unsigned int qtzidx[3];
    SGGPUPSys3InterpParamData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSys3InterpParamData) == 48, "sizeof NRadEngine::SGGPUPSys3InterpParamData");
static_assert(offsetof(::NRadEngine::SGGPUPSys3InterpParamData, param) == 0, "offsetof NRadEngine::SGGPUPSys3InterpParamData::param");
static_assert(offsetof(::NRadEngine::SGGPUPSys3InterpParamData, qtzidx) == 36, "offsetof NRadEngine::SGGPUPSys3InterpParamData::qtzidx");
namespace NRadEngine {
struct SGGPUPSysAngleVar {
public:
    float minangle;
    float maxangle;
    SGGPUPSysAngleVar();
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysAngleVar) == 8, "sizeof NRadEngine::SGGPUPSysAngleVar");
static_assert(offsetof(::NRadEngine::SGGPUPSysAngleVar, minangle) == 0, "offsetof NRadEngine::SGGPUPSysAngleVar::minangle");
static_assert(offsetof(::NRadEngine::SGGPUPSysAngleVar, maxangle) == 4, "offsetof NRadEngine::SGGPUPSysAngleVar::maxangle");
namespace NRadEngine {
class CGGPUPSysAnimAngleVar {
public:
    struct SData {
    public:
        ::NRadEngine::CGGPUPSysAnimProperty::SData minangle;
        ::NRadEngine::CGGPUPSysAnimProperty::SData maxangle;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CGGPUPSysAnimProperty minangle;
    ::NRadEngine::CGGPUPSysAnimProperty maxangle;
    void Init(const ::NRadEngine::CGGPUPSysAnimAngleVar::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::SGGPUPSysAngleVar GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimAngleVar) == 96, "sizeof NRadEngine::CGGPUPSysAnimAngleVar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimAngleVar, minangle) == 0, "offsetof NRadEngine::CGGPUPSysAnimAngleVar::minangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimAngleVar, maxangle) == 48, "offsetof NRadEngine::CGGPUPSysAnimAngleVar::maxangle");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimAngleVar::SData) == 48, "sizeof NRadEngine::CGGPUPSysAnimAngleVar::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimAngleVar::SData, minangle) == 0, "offsetof NRadEngine::CGGPUPSysAnimAngleVar::SData::minangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimAngleVar::SData, maxangle) == 24, "offsetof NRadEngine::CGGPUPSysAnimAngleVar::SData::maxangle");
namespace NRadEngine {
struct SGGPUPSysInitialVel {
public:
    ::NRadEngine::C3Vector dir;
    ::NRadEngine::SGGPUPSysAngleVar anglevar;
    float speed;
    float speedvar;
    SGGPUPSysInitialVel();
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysInitialVel) == 28, "sizeof NRadEngine::SGGPUPSysInitialVel");
static_assert(offsetof(::NRadEngine::SGGPUPSysInitialVel, dir) == 0, "offsetof NRadEngine::SGGPUPSysInitialVel::dir");
static_assert(offsetof(::NRadEngine::SGGPUPSysInitialVel, anglevar) == 12, "offsetof NRadEngine::SGGPUPSysInitialVel::anglevar");
static_assert(offsetof(::NRadEngine::SGGPUPSysInitialVel, speed) == 20, "offsetof NRadEngine::SGGPUPSysInitialVel::speed");
static_assert(offsetof(::NRadEngine::SGGPUPSysInitialVel, speedvar) == 24, "offsetof NRadEngine::SGGPUPSysInitialVel::speedvar");
namespace NRadEngine {
class CGGPUPSysAnimInitialVel {
public:
    struct SData {
    public:
        ::NRadEngine::CGGPUPSys3AnimProperty::SData dir;
        ::NRadEngine::CGGPUPSysAnimAngleVar::SData anglevar;
        ::NRadEngine::CGGPUPSysAnimProperty::SData speed;
        ::NRadEngine::CGGPUPSysAnimProperty::SData speedvar;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CGGPUPSys3AnimProperty dir;
    ::NRadEngine::CGGPUPSysAnimAngleVar anglevar;
    ::NRadEngine::CGGPUPSysAnimProperty speed;
    ::NRadEngine::CGGPUPSysAnimProperty speedvar;
    void Init(const ::NRadEngine::CGGPUPSysAnimInitialVel::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::SGGPUPSysInitialVel GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimInitialVel) == 336, "sizeof NRadEngine::CGGPUPSysAnimInitialVel");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel, dir) == 0, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::dir");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel, anglevar) == 144, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::anglevar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel, speed) == 240, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::speed");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel, speedvar) == 288, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::speedvar");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimInitialVel::SData) == 168, "sizeof NRadEngine::CGGPUPSysAnimInitialVel::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel::SData, dir) == 0, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::SData::dir");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel::SData, anglevar) == 72, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::SData::anglevar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel::SData, speed) == 120, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::SData::speed");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimInitialVel::SData, speedvar) == 144, "offsetof NRadEngine::CGGPUPSysAnimInitialVel::SData::speedvar");
namespace NRadEngine {
struct SGGPUPSysForce {
public:
    enum EForceType : int { eDisabled = 0, eAttract = 1, eRepel = 2, eRandomNoise = 3, eNumForceTypes = 4 };
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector endpos;
    float radius;
    float killradius;
    float magnitude;
    ::NRadEngine::SGGPUPSysForce::EForceType forcetype;
    unsigned int filterid;
    SGGPUPSysForce();
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysForce) == 44, "sizeof NRadEngine::SGGPUPSysForce");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, pos) == 0, "offsetof NRadEngine::SGGPUPSysForce::pos");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, endpos) == 12, "offsetof NRadEngine::SGGPUPSysForce::endpos");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, radius) == 24, "offsetof NRadEngine::SGGPUPSysForce::radius");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, killradius) == 28, "offsetof NRadEngine::SGGPUPSysForce::killradius");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, magnitude) == 32, "offsetof NRadEngine::SGGPUPSysForce::magnitude");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, forcetype) == 36, "offsetof NRadEngine::SGGPUPSysForce::forcetype");
static_assert(offsetof(::NRadEngine::SGGPUPSysForce, filterid) == 40, "offsetof NRadEngine::SGGPUPSysForce::filterid");
namespace NRadEngine {
class CGGPUPSysAnimLocalForce {
public:
    struct SData {
    public:
        unsigned int forcetype;
        ::NRadEngine::C3Vector angle;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData offset;
        ::NRadEngine::CGGPUPSysAnimProperty::SData radius;
        ::NRadEngine::CGGPUPSysAnimProperty::SData killradius;
        ::NRadEngine::CGGPUPSysAnimProperty::SData height;
        ::NRadEngine::CGGPUPSysAnimProperty::SData magnitude;
        SData();
        int Serialize(::NRadEngine::CSerializer &);
    };
    const ::NRadEngine::CGGPUPSysAnimLocalForce::SData * data;
    ::NRadEngine::CGGPUPSys3AnimProperty offset;
    ::NRadEngine::CGGPUPSysAnimProperty radius;
    ::NRadEngine::CGGPUPSysAnimProperty killradius;
    ::NRadEngine::CGGPUPSysAnimProperty height;
    ::NRadEngine::CGGPUPSysAnimProperty magnitude;
    void Init(const ::NRadEngine::CGGPUPSysAnimLocalForce::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
    const ::NRadEngine::SGGPUPSysForce GetValue() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimLocalForce) == 344, "sizeof NRadEngine::CGGPUPSysAnimLocalForce");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, data) == 0, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::data");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, offset) == 8, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::offset");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, radius) == 152, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::radius");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, killradius) == 200, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::killradius");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, height) == 248, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::height");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce, magnitude) == 296, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::magnitude");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimLocalForce::SData) == 184, "sizeof NRadEngine::CGGPUPSysAnimLocalForce::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, forcetype) == 0, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::forcetype");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, angle) == 4, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::angle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, offset) == 16, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::offset");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, radius) == 88, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::radius");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, killradius) == 112, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::killradius");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, height) == 136, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::height");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimLocalForce::SData, magnitude) == 160, "offsetof NRadEngine::CGGPUPSysAnimLocalForce::SData::magnitude");
namespace NRadEngine {
struct SGGPUPSysEmitData {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector lastpos;
    ::NRadEngine::C3Vector sortpos;
    ::NRadEngine::C3Vector basisx;
    ::NRadEngine::C3Vector lastbasisx;
    ::NRadEngine::C3Vector basisz;
    ::NRadEngine::C3Vector lastbasisz;
    ::NRadEngine::C3Vector emitoffs;
    ::NRadEngine::C3Vector lastemitoffs;
    ::NRadEngine::C3Vector emitouterrad;
    ::NRadEngine::C3Vector emitinnerrad;
    ::NRadEngine::C3Vector emittervel;
    ::NRadEngine::C3Vector irradsampleoffs;
    ::NRadEngine::SGGPUPSysInitialVel ivelocity;
    float emissionaccum;
    unsigned int numparticles;
    unsigned int warmupstepsize;
    unsigned int warmuptotal;
    float warmupdelta;
    float particlescale;
    SGGPUPSysEmitData();
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysEmitData) == 208, "sizeof NRadEngine::SGGPUPSysEmitData");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, pos) == 0, "offsetof NRadEngine::SGGPUPSysEmitData::pos");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, lastpos) == 12, "offsetof NRadEngine::SGGPUPSysEmitData::lastpos");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, sortpos) == 24, "offsetof NRadEngine::SGGPUPSysEmitData::sortpos");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, basisx) == 36, "offsetof NRadEngine::SGGPUPSysEmitData::basisx");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, lastbasisx) == 48, "offsetof NRadEngine::SGGPUPSysEmitData::lastbasisx");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, basisz) == 60, "offsetof NRadEngine::SGGPUPSysEmitData::basisz");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, lastbasisz) == 72, "offsetof NRadEngine::SGGPUPSysEmitData::lastbasisz");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, emitoffs) == 84, "offsetof NRadEngine::SGGPUPSysEmitData::emitoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, lastemitoffs) == 96, "offsetof NRadEngine::SGGPUPSysEmitData::lastemitoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, emitouterrad) == 108, "offsetof NRadEngine::SGGPUPSysEmitData::emitouterrad");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, emitinnerrad) == 120, "offsetof NRadEngine::SGGPUPSysEmitData::emitinnerrad");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, emittervel) == 132, "offsetof NRadEngine::SGGPUPSysEmitData::emittervel");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, irradsampleoffs) == 144, "offsetof NRadEngine::SGGPUPSysEmitData::irradsampleoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, ivelocity) == 156, "offsetof NRadEngine::SGGPUPSysEmitData::ivelocity");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, emissionaccum) == 184, "offsetof NRadEngine::SGGPUPSysEmitData::emissionaccum");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, numparticles) == 188, "offsetof NRadEngine::SGGPUPSysEmitData::numparticles");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, warmupstepsize) == 192, "offsetof NRadEngine::SGGPUPSysEmitData::warmupstepsize");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, warmuptotal) == 196, "offsetof NRadEngine::SGGPUPSysEmitData::warmuptotal");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, warmupdelta) == 200, "offsetof NRadEngine::SGGPUPSysEmitData::warmupdelta");
static_assert(offsetof(::NRadEngine::SGGPUPSysEmitData, particlescale) == 204, "offsetof NRadEngine::SGGPUPSysEmitData::particlescale");
namespace NRadEngine {
class CGGPUPSysAnimation {
public:
    struct SData {
    public:
        ::NRadEngine::CGGPUPSysAnimProperty::SData dirforcescale;
        ::NRadEngine::CGGPUPSysAnimProperty::SData dragscale;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData noiseamp;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData noisefreq;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData noiseoffs;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData emitouterrad;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData emitinnerrad;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData emitoffs;
        ::NRadEngine::CGGPUPSysAnimProperty::SData particlespersec;
        ::NRadEngine::CGGPUPSysAnimProperty::SData particlelife;
        ::NRadEngine::CGGPUPSysAnimProperty::SData expsphereint;
        ::NRadEngine::CGGPUPSysAnimProperty::SData expsphererad;
        ::NRadEngine::CGGPUPSysAnimInitialVel::SData initvel;
        ::NRadEngine::CGGPUPSysAnimColor::SData colortint;
        ::NRadEngine::CGGPUPSysAnimProperty::SData alphatint;
        ::NRadEngine::CGGPUPSys2AnimProperty::SData bspritesysscale;
        ::NRadEngine::CGGPUPSysAnimAngleVar::SData spriteangle;
        ::NRadEngine::CGGPUPSysAnimProperty::SData flowmapintensity;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData meshinitscale;
        ::NRadEngine::CGGPUPSys3AnimProperty::SData meshrotaxis;
        ::NRadEngine::CGGPUPSysAnimProperty::SData meshaxisvar;
        ::NRadEngine::CGGPUPSysAnimAngleVar::SData meshangle;
        ::NRadEngine::CGGPUPSysAnimLocalForce::SData localforces[5];
        ::NRadEngine::CGGPUPSysAnimProperty::SData ribbonsysscale;
        ::NRadEngine::CGGPUPSys2AnimProperty::SData ribbontexscale;
        ::NRadEngine::CGGPUPSys2AnimProperty::SData ribbontexoffs;
        int Serialize(::NRadEngine::CSerializer &);
    };
    static const unsigned __int64 kMaxLocalForces;
    ::NRadEngine::CGGPUPSysAnimProperty dirforcescale;
    ::NRadEngine::CGGPUPSysAnimProperty dragscale;
    ::NRadEngine::CGGPUPSys3AnimProperty noiseamp;
    ::NRadEngine::CGGPUPSys3AnimProperty noisefreq;
    ::NRadEngine::CGGPUPSys3AnimProperty noiseoffs;
    ::NRadEngine::CGGPUPSys3AnimProperty emitouterrad;
    ::NRadEngine::CGGPUPSys3AnimProperty emitinnerrad;
    ::NRadEngine::CGGPUPSys3AnimProperty emitoffs;
    ::NRadEngine::CGGPUPSysAnimProperty particlespersec;
    ::NRadEngine::CGGPUPSysAnimProperty particlelife;
    ::NRadEngine::CGGPUPSysAnimProperty expsphereint;
    ::NRadEngine::CGGPUPSysAnimProperty expsphererad;
    ::NRadEngine::CGGPUPSysAnimInitialVel initvel;
    ::NRadEngine::CGGPUPSysAnimColor colortint;
    ::NRadEngine::CGGPUPSysAnimProperty alphatint;
    ::NRadEngine::CGGPUPSys2AnimProperty bspritesysscale;
    ::NRadEngine::CGGPUPSysAnimAngleVar spriteangle;
    ::NRadEngine::CGGPUPSysAnimProperty flowmapintensity;
    ::NRadEngine::CGGPUPSys3AnimProperty meshsysscale;
    ::NRadEngine::CGGPUPSys3AnimProperty meshrotaxis;
    ::NRadEngine::CGGPUPSysAnimProperty meshaxisvar;
    ::NRadEngine::CGGPUPSysAnimAngleVar meshangle;
    ::NRadEngine::CGGPUPSysAnimLocalForce localforces[5];
    ::NRadEngine::CGGPUPSysAnimProperty ribbonsysscale;
    ::NRadEngine::CGGPUPSys2AnimProperty ribbontexscale;
    ::NRadEngine::CGGPUPSys2AnimProperty ribbontexoffs;
    CGGPUPSysAnimation() {}
    void Init(const ::NRadEngine::CGGPUPSysAnimation::SData &, const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerInstance> &, float, ::NRadEngine::CSimpleRandom &);
    unsigned int Initialized() const;
    void Reset(::NRadEngine::CSimpleRandom &);
    void Update(float, ::NRadEngine::CSimpleRandom &);
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimation) == 4224, "sizeof NRadEngine::CGGPUPSysAnimation");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, dirforcescale) == 0, "offsetof NRadEngine::CGGPUPSysAnimation::dirforcescale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, dragscale) == 48, "offsetof NRadEngine::CGGPUPSysAnimation::dragscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, noiseamp) == 96, "offsetof NRadEngine::CGGPUPSysAnimation::noiseamp");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, noisefreq) == 240, "offsetof NRadEngine::CGGPUPSysAnimation::noisefreq");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, noiseoffs) == 384, "offsetof NRadEngine::CGGPUPSysAnimation::noiseoffs");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, emitouterrad) == 528, "offsetof NRadEngine::CGGPUPSysAnimation::emitouterrad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, emitinnerrad) == 672, "offsetof NRadEngine::CGGPUPSysAnimation::emitinnerrad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, emitoffs) == 816, "offsetof NRadEngine::CGGPUPSysAnimation::emitoffs");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, particlespersec) == 960, "offsetof NRadEngine::CGGPUPSysAnimation::particlespersec");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, particlelife) == 1008, "offsetof NRadEngine::CGGPUPSysAnimation::particlelife");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, expsphereint) == 1056, "offsetof NRadEngine::CGGPUPSysAnimation::expsphereint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, expsphererad) == 1104, "offsetof NRadEngine::CGGPUPSysAnimation::expsphererad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, initvel) == 1152, "offsetof NRadEngine::CGGPUPSysAnimation::initvel");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, colortint) == 1488, "offsetof NRadEngine::CGGPUPSysAnimation::colortint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, alphatint) == 1544, "offsetof NRadEngine::CGGPUPSysAnimation::alphatint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, bspritesysscale) == 1592, "offsetof NRadEngine::CGGPUPSysAnimation::bspritesysscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, spriteangle) == 1688, "offsetof NRadEngine::CGGPUPSysAnimation::spriteangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, flowmapintensity) == 1784, "offsetof NRadEngine::CGGPUPSysAnimation::flowmapintensity");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, meshsysscale) == 1832, "offsetof NRadEngine::CGGPUPSysAnimation::meshsysscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, meshrotaxis) == 1976, "offsetof NRadEngine::CGGPUPSysAnimation::meshrotaxis");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, meshaxisvar) == 2120, "offsetof NRadEngine::CGGPUPSysAnimation::meshaxisvar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, meshangle) == 2168, "offsetof NRadEngine::CGGPUPSysAnimation::meshangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, localforces) == 2264, "offsetof NRadEngine::CGGPUPSysAnimation::localforces");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, ribbonsysscale) == 3984, "offsetof NRadEngine::CGGPUPSysAnimation::ribbonsysscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, ribbontexscale) == 4032, "offsetof NRadEngine::CGGPUPSysAnimation::ribbontexscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation, ribbontexoffs) == 4128, "offsetof NRadEngine::CGGPUPSysAnimation::ribbontexoffs");
static_assert(sizeof(::NRadEngine::CGGPUPSysAnimation::SData) == 2192, "sizeof NRadEngine::CGGPUPSysAnimation::SData");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, dirforcescale) == 0, "offsetof NRadEngine::CGGPUPSysAnimation::SData::dirforcescale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, dragscale) == 24, "offsetof NRadEngine::CGGPUPSysAnimation::SData::dragscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, noiseamp) == 48, "offsetof NRadEngine::CGGPUPSysAnimation::SData::noiseamp");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, noisefreq) == 120, "offsetof NRadEngine::CGGPUPSysAnimation::SData::noisefreq");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, noiseoffs) == 192, "offsetof NRadEngine::CGGPUPSysAnimation::SData::noiseoffs");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, emitouterrad) == 264, "offsetof NRadEngine::CGGPUPSysAnimation::SData::emitouterrad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, emitinnerrad) == 336, "offsetof NRadEngine::CGGPUPSysAnimation::SData::emitinnerrad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, emitoffs) == 408, "offsetof NRadEngine::CGGPUPSysAnimation::SData::emitoffs");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, particlespersec) == 480, "offsetof NRadEngine::CGGPUPSysAnimation::SData::particlespersec");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, particlelife) == 504, "offsetof NRadEngine::CGGPUPSysAnimation::SData::particlelife");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, expsphereint) == 528, "offsetof NRadEngine::CGGPUPSysAnimation::SData::expsphereint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, expsphererad) == 552, "offsetof NRadEngine::CGGPUPSysAnimation::SData::expsphererad");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, initvel) == 576, "offsetof NRadEngine::CGGPUPSysAnimation::SData::initvel");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, colortint) == 744, "offsetof NRadEngine::CGGPUPSysAnimation::SData::colortint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, alphatint) == 792, "offsetof NRadEngine::CGGPUPSysAnimation::SData::alphatint");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, bspritesysscale) == 816, "offsetof NRadEngine::CGGPUPSysAnimation::SData::bspritesysscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, spriteangle) == 864, "offsetof NRadEngine::CGGPUPSysAnimation::SData::spriteangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, flowmapintensity) == 912, "offsetof NRadEngine::CGGPUPSysAnimation::SData::flowmapintensity");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, meshinitscale) == 936, "offsetof NRadEngine::CGGPUPSysAnimation::SData::meshinitscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, meshrotaxis) == 1008, "offsetof NRadEngine::CGGPUPSysAnimation::SData::meshrotaxis");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, meshaxisvar) == 1080, "offsetof NRadEngine::CGGPUPSysAnimation::SData::meshaxisvar");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, meshangle) == 1104, "offsetof NRadEngine::CGGPUPSysAnimation::SData::meshangle");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, localforces) == 1152, "offsetof NRadEngine::CGGPUPSysAnimation::SData::localforces");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, ribbonsysscale) == 2072, "offsetof NRadEngine::CGGPUPSysAnimation::SData::ribbonsysscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, ribbontexscale) == 2096, "offsetof NRadEngine::CGGPUPSysAnimation::SData::ribbontexscale");
static_assert(offsetof(::NRadEngine::CGGPUPSysAnimation::SData, ribbontexoffs) == 2144, "offsetof NRadEngine::CGGPUPSysAnimation::SData::ribbontexoffs");
namespace NRadEngine {
struct SGGPUPSystemData {
    enum EEmitterShape : int { eSphereEmitter = 0, eBoxEmitter = 1, eCylinderEmitter = 2, eTextureEmitter = 3 };
    enum ERenderMode : int { eDisabled = 0, ePointSprites = 1, eBillboardSprites = 2, eInstancedMesh = 3, eRibbon = 4 };
    enum EBillboardMode : int { eCameraAligned = 0, eLocalXY = 1, eLocalXZ = 2, eLocalY = 3, eAlignVel = 4, eAlignVelTall = 5, eAlignVelFlat = 6, eRadial = 7, eCameraAlignedVertical = 8, eCameraFacing = 9 };
    enum ERotationAxis : int { eXAxis = 0, eYAxis = 1, eZAxis = 2 };
    enum EFlipbookDuration : int { ePLifeFlipbook = 0, eFixedRateFlipbook = 1 };
    enum ESortOrder : int { eSpawnOrder = 0, eReverseSpawnOrder = 1 };
    enum EMeshFacing : int { eNone = 0, eCamera = 1, eVelocity = 2 };
    enum ERibbonFacing : int { eRibbonFaceCamera = 0, eRibbonFaceWorldX = 1, eRibbonFaceWorldY = 2, eRibbonFaceWorldZ = 3, eRibbonFaceLocalX = 4, eRibbonFaceLocalY = 5, eRibbonFaceLocalZ = 6 };
    struct SPointSpriteOpts {
    public:
        float maxworldsize;
        float velstretchscale;
        float minpixelsize;
        float filterconst;
        SPointSpriteOpts();
        int Serialize(::NRadEngine::CSerializer &);
    };
    struct SBillboardOpts {
    public:
        ::NRadEngine::SGGPUPSystemData::EBillboardMode billboardmode;
        ::NRadEngine::SGGPUPSystemData::ERotationAxis axis;
        float velstretchscale;
        float distfadestart;
        float distfadeend;
        float distfadeamount;
        float nearfadestart;
        float nearfadeend;
        float nearfadeamount;
        float edgefadestart;
        float edgefadeend;
        ::NRadEngine::SGGPUPSystemData::ESortOrder sortorder;
        ::NRadEngine::SGGPUPSys2InterpParamData size;
        ::NRadEngine::SGGPUPSysInterpParamData scale;
        float minpixelsize;
        ::NRadEngine::C2Vector pivotpt;
        float spin;
        float spinvar;
        ::NRadEngine::SGGPUPSysInterpParamData spindamp;
        unsigned int diffusetexidx;
        ::NRadEngine::C4Vector diffusemul;
        ::NRadEngine::C4Vector diffuseadd;
        unsigned int normaltexidx;
        ::NRadEngine::C4Vector normalmul;
        ::NRadEngine::C4Vector normaladd;
        unsigned int spectexidx;
        ::NRadEngine::C4Vector specmul;
        ::NRadEngine::C4Vector specadd;
        unsigned int emissivetexidx;
        ::NRadEngine::C4Vector emissivemul;
        ::NRadEngine::C4Vector emissiveadd;
        unsigned int flowmaptexidx;
        ::NRadEngine::C4Vector flowmapmul;
        ::NRadEngine::C4Vector flowmapadd;
        float normalcurvature;
        ::NRadEngine::SGGPUPSysInterpParamData normalintensity;
        ::NRadEngine::C4Vector spectint;
        ::NRadEngine::SGGPUPSysInterpParamData specintensity;
        float glossiness;
        float roughness;
        ::NRadEngine::C4Vector emissivecolor;
        ::NRadEngine::SGGPUPSysInterpParamData emissiveintensity;
        float targettessres;
        float maxtessf;
        float tesscutoff;
        float texleft;
        float texright;
        float textop;
        float texbtm;
        ::NRadEngine::SGGPUPSys2InterpParamData texscale;
        ::NRadEngine::SGGPUPSys2InterpParamData texoffs;
        ::NRadEngine::SGGPUPSysInterpParamData texrot;
        unsigned int fbrows;
        unsigned int fbcols;
        unsigned int numfbs;
        unsigned int initfbpagemin;
        unsigned int initfbpagemax;
        ::NRadEngine::SGGPUPSystemData::EFlipbookDuration fbduration;
        unsigned int fbplaybkqtzidx;
        float fbspeed;
        float fbspeedvar;
        float softscale;
        ::NRadEngine::SGGPUPSysInterpParamData flowmapintensity;
        ::NRadEngine::SGGPUPSys2InterpParamData flowmapscale;
        ::NRadEngine::SGGPUPSys2InterpParamData flowmapoffs;
        ::NRadEngine::SGGPUPSysInterpParamData flowmaprot;
        unsigned int numshapeverts;
        unsigned int shapeoffsets[64];
        SBillboardOpts();
        int Serialize(::NRadEngine::CSerializer &);
    };
    struct SMeshOpts {
    public:
        unsigned int nummeshes;
        unsigned int meshindices[10];
        unsigned int initmeshmin;
        unsigned int initmeshmax;
        unsigned int seqplaybackqtzidx;
        ::NRadEngine::SGGPUPSystemData::EFlipbookDuration seqduration;
        float sequencespeed;
        float sequencespeedvar;
        ::NRadEngine::SGGPUPSystemData::ESortOrder sortorder;
        ::NRadEngine::SGGPUPSystemData::EMeshFacing meshfacing;
        ::NRadEngine::SGGPUPSysInterpParamData scale;
        float spinamt;
        float spinvar;
        ::NRadEngine::SGGPUPSysInterpParamData spindamp;
        SMeshOpts();
        int Serialize(::NRadEngine::CSerializer &);
    };
    struct SRibbonOpts;
    struct SMeshOpts;
    struct SBillboardOpts;
    struct SPointSpriteOpts;
    struct SRibbonOpts {
    public:
        ::NRadEngine::SGGPUPSystemData::ERibbonFacing facingmode;
        float curvature;
        float edgefadestart;
        float edgefadeend;
        float farfadestart;
        float farfadeend;
        float farfadeamt;
        float nearfadestart;
        float nearfadeend;
        float nearfadeamt;
        ::NRadEngine::SGGPUPSysInterpParamData width;
        unsigned int diffusetexidx;
        ::NRadEngine::C4Vector diffusemul;
        ::NRadEngine::C4Vector diffuseadd;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int supersystem;
    ::NRadEngine::CGGPUPSysAnimation::SData animdata;
    float animdelay;
    float animlength;
    int animloopcount;
    ::NRadEngine::SGGPUPSystemData::EEmitterShape emittershape;
    unsigned int emittertexidx;
    ::NRadEngine::C4Vector emittertexmul;
    ::NRadEngine::C4Vector emittertexadd;
    float emissionuniformity;
    float emitdelay;
    float burstamount;
    float burstamountvar;
    int burstcount;
    float timebetweenburst;
    float timebetweenburstvar;
    float particlespersecvar;
    float warmuptime;
    float particlelifevar;
    unsigned int maxparticles;
    ::NRadEngine::C2Vector disabledistance;
    float velocityinherit;
    float velocityinheritvar;
    ::NRadEngine::SGGPUPSys3InterpParamData force;
    ::NRadEngine::SGGPUPSysInterpParamData drag;
    float gforcemagscale;
    unsigned int gforcefilter;
    ::NRadEngine::SGGPUPSysInterpParamData noisespeed;
    ::NRadEngine::SGGPUPSysInterpParamData noiseamt;
    ::NRadEngine::C3Vector noiseoffsvar;
    ::NRadEngine::SGGPUPSystemData::ERenderMode rendermode;
    unsigned int lightgroup;
    ::NRadEngine::C3Vector irradsampleoffs;
    ::NRadEngine::C4Vector begincolor;
    ::NRadEngine::C4Vector endcolor;
    float begincolintensity;
    float endcolintensity;
    unsigned int colorqtzidx;
    unsigned int alphaqtzidx;
    ::NRadEngine::C4Vector colorvar;
    float sortdepthbias;
    float bounciness;
    float bouncinessvar;
    float collisiondeathpct;
    float collisiondepththresh;
    ::NRadEngine::SGGPUPSystemData::SPointSpriteOpts psprite;
    ::NRadEngine::SGGPUPSystemData::SBillboardOpts billboard;
    ::NRadEngine::SGGPUPSystemData::SMeshOpts mesh;
    ::NRadEngine::SGGPUPSystemData::SRibbonOpts ribbon;
    SGGPUPSystemData();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSystemData) == 3672, "sizeof NRadEngine::SGGPUPSystemData");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, name) == 0, "offsetof NRadEngine::SGGPUPSystemData::name");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, flags) == 8, "offsetof NRadEngine::SGGPUPSystemData::flags");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, supersystem) == 12, "offsetof NRadEngine::SGGPUPSystemData::supersystem");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, animdata) == 16, "offsetof NRadEngine::SGGPUPSystemData::animdata");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, animdelay) == 2208, "offsetof NRadEngine::SGGPUPSystemData::animdelay");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, animlength) == 2212, "offsetof NRadEngine::SGGPUPSystemData::animlength");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, animloopcount) == 2216, "offsetof NRadEngine::SGGPUPSystemData::animloopcount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emittershape) == 2220, "offsetof NRadEngine::SGGPUPSystemData::emittershape");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emittertexidx) == 2224, "offsetof NRadEngine::SGGPUPSystemData::emittertexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emittertexmul) == 2228, "offsetof NRadEngine::SGGPUPSystemData::emittertexmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emittertexadd) == 2244, "offsetof NRadEngine::SGGPUPSystemData::emittertexadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emissionuniformity) == 2260, "offsetof NRadEngine::SGGPUPSystemData::emissionuniformity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, emitdelay) == 2264, "offsetof NRadEngine::SGGPUPSystemData::emitdelay");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, burstamount) == 2268, "offsetof NRadEngine::SGGPUPSystemData::burstamount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, burstamountvar) == 2272, "offsetof NRadEngine::SGGPUPSystemData::burstamountvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, burstcount) == 2276, "offsetof NRadEngine::SGGPUPSystemData::burstcount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, timebetweenburst) == 2280, "offsetof NRadEngine::SGGPUPSystemData::timebetweenburst");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, timebetweenburstvar) == 2284, "offsetof NRadEngine::SGGPUPSystemData::timebetweenburstvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, particlespersecvar) == 2288, "offsetof NRadEngine::SGGPUPSystemData::particlespersecvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, warmuptime) == 2292, "offsetof NRadEngine::SGGPUPSystemData::warmuptime");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, particlelifevar) == 2296, "offsetof NRadEngine::SGGPUPSystemData::particlelifevar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, maxparticles) == 2300, "offsetof NRadEngine::SGGPUPSystemData::maxparticles");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, disabledistance) == 2304, "offsetof NRadEngine::SGGPUPSystemData::disabledistance");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, velocityinherit) == 2312, "offsetof NRadEngine::SGGPUPSystemData::velocityinherit");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, velocityinheritvar) == 2316, "offsetof NRadEngine::SGGPUPSystemData::velocityinheritvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, force) == 2320, "offsetof NRadEngine::SGGPUPSystemData::force");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, drag) == 2368, "offsetof NRadEngine::SGGPUPSystemData::drag");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, gforcemagscale) == 2384, "offsetof NRadEngine::SGGPUPSystemData::gforcemagscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, gforcefilter) == 2388, "offsetof NRadEngine::SGGPUPSystemData::gforcefilter");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, noisespeed) == 2392, "offsetof NRadEngine::SGGPUPSystemData::noisespeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, noiseamt) == 2408, "offsetof NRadEngine::SGGPUPSystemData::noiseamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, noiseoffsvar) == 2424, "offsetof NRadEngine::SGGPUPSystemData::noiseoffsvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, rendermode) == 2436, "offsetof NRadEngine::SGGPUPSystemData::rendermode");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, lightgroup) == 2440, "offsetof NRadEngine::SGGPUPSystemData::lightgroup");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, irradsampleoffs) == 2444, "offsetof NRadEngine::SGGPUPSystemData::irradsampleoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, begincolor) == 2456, "offsetof NRadEngine::SGGPUPSystemData::begincolor");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, endcolor) == 2472, "offsetof NRadEngine::SGGPUPSystemData::endcolor");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, begincolintensity) == 2488, "offsetof NRadEngine::SGGPUPSystemData::begincolintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, endcolintensity) == 2492, "offsetof NRadEngine::SGGPUPSystemData::endcolintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, colorqtzidx) == 2496, "offsetof NRadEngine::SGGPUPSystemData::colorqtzidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, alphaqtzidx) == 2500, "offsetof NRadEngine::SGGPUPSystemData::alphaqtzidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, colorvar) == 2504, "offsetof NRadEngine::SGGPUPSystemData::colorvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, sortdepthbias) == 2520, "offsetof NRadEngine::SGGPUPSystemData::sortdepthbias");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, bounciness) == 2524, "offsetof NRadEngine::SGGPUPSystemData::bounciness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, bouncinessvar) == 2528, "offsetof NRadEngine::SGGPUPSystemData::bouncinessvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, collisiondeathpct) == 2532, "offsetof NRadEngine::SGGPUPSystemData::collisiondeathpct");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, collisiondepththresh) == 2536, "offsetof NRadEngine::SGGPUPSystemData::collisiondepththresh");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, psprite) == 2540, "offsetof NRadEngine::SGGPUPSystemData::psprite");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, billboard) == 2556, "offsetof NRadEngine::SGGPUPSystemData::billboard");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, mesh) == 3464, "offsetof NRadEngine::SGGPUPSystemData::mesh");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData, ribbon) == 3580, "offsetof NRadEngine::SGGPUPSystemData::ribbon");
static_assert(sizeof(::NRadEngine::SGGPUPSystemData::SRibbonOpts) == 92, "sizeof NRadEngine::SGGPUPSystemData::SRibbonOpts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, facingmode) == 0, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::facingmode");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, curvature) == 4, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::curvature");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, edgefadestart) == 8, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::edgefadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, edgefadeend) == 12, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::edgefadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, farfadestart) == 16, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::farfadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, farfadeend) == 20, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::farfadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, farfadeamt) == 24, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::farfadeamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, nearfadestart) == 28, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::nearfadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, nearfadeend) == 32, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::nearfadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, nearfadeamt) == 36, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::nearfadeamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, width) == 40, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::width");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, diffusetexidx) == 56, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::diffusetexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, diffusemul) == 60, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::diffusemul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SRibbonOpts, diffuseadd) == 76, "offsetof NRadEngine::SGGPUPSystemData::SRibbonOpts::diffuseadd");
static_assert(sizeof(::NRadEngine::SGGPUPSystemData::SMeshOpts) == 116, "sizeof NRadEngine::SGGPUPSystemData::SMeshOpts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, nummeshes) == 0, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::nummeshes");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, meshindices) == 4, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::meshindices");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, initmeshmin) == 44, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::initmeshmin");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, initmeshmax) == 48, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::initmeshmax");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, seqplaybackqtzidx) == 52, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::seqplaybackqtzidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, seqduration) == 56, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::seqduration");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, sequencespeed) == 60, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::sequencespeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, sequencespeedvar) == 64, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::sequencespeedvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, sortorder) == 68, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::sortorder");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, meshfacing) == 72, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::meshfacing");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, scale) == 76, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::scale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, spinamt) == 92, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::spinamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, spinvar) == 96, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::spinvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SMeshOpts, spindamp) == 100, "offsetof NRadEngine::SGGPUPSystemData::SMeshOpts::spindamp");
static_assert(sizeof(::NRadEngine::SGGPUPSystemData::SBillboardOpts) == 908, "sizeof NRadEngine::SGGPUPSystemData::SBillboardOpts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, billboardmode) == 0, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::billboardmode");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, axis) == 4, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::axis");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, velstretchscale) == 8, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::velstretchscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, distfadestart) == 12, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::distfadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, distfadeend) == 16, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::distfadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, distfadeamount) == 20, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::distfadeamount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, nearfadestart) == 24, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::nearfadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, nearfadeend) == 28, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::nearfadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, nearfadeamount) == 32, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::nearfadeamount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, edgefadestart) == 36, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::edgefadestart");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, edgefadeend) == 40, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::edgefadeend");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, sortorder) == 44, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::sortorder");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, size) == 48, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::size");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, scale) == 80, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::scale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, minpixelsize) == 96, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::minpixelsize");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, pivotpt) == 100, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::pivotpt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, spin) == 108, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::spin");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, spinvar) == 112, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::spinvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, spindamp) == 116, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::spindamp");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, diffusetexidx) == 132, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::diffusetexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, diffusemul) == 136, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::diffusemul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, diffuseadd) == 152, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::diffuseadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, normaltexidx) == 168, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::normaltexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, normalmul) == 172, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::normalmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, normaladd) == 188, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::normaladd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, spectexidx) == 204, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::spectexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, specmul) == 208, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::specmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, specadd) == 224, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::specadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, emissivetexidx) == 240, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::emissivetexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, emissivemul) == 244, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::emissivemul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, emissiveadd) == 260, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::emissiveadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmaptexidx) == 276, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmaptexidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmapmul) == 280, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmapadd) == 296, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmapadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, normalcurvature) == 312, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::normalcurvature");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, normalintensity) == 316, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::normalintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, spectint) == 332, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::spectint");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, specintensity) == 348, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::specintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, glossiness) == 364, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::glossiness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, roughness) == 368, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::roughness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, emissivecolor) == 372, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::emissivecolor");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, emissiveintensity) == 388, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::emissiveintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, targettessres) == 404, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::targettessres");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, maxtessf) == 408, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::maxtessf");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, tesscutoff) == 412, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::tesscutoff");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texleft) == 416, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texleft");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texright) == 420, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texright");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, textop) == 424, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::textop");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texbtm) == 428, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texbtm");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texscale) == 432, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texoffs) == 464, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, texrot) == 496, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::texrot");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbrows) == 512, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbrows");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbcols) == 516, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbcols");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, numfbs) == 520, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::numfbs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, initfbpagemin) == 524, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::initfbpagemin");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, initfbpagemax) == 528, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::initfbpagemax");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbduration) == 532, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbduration");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbplaybkqtzidx) == 536, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbplaybkqtzidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbspeed) == 540, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbspeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, fbspeedvar) == 544, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::fbspeedvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, softscale) == 548, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::softscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmapintensity) == 552, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmapintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmapscale) == 568, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmapscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmapoffs) == 600, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmapoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, flowmaprot) == 632, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::flowmaprot");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, numshapeverts) == 648, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::numshapeverts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SBillboardOpts, shapeoffsets) == 652, "offsetof NRadEngine::SGGPUPSystemData::SBillboardOpts::shapeoffsets");
static_assert(sizeof(::NRadEngine::SGGPUPSystemData::SPointSpriteOpts) == 16, "sizeof NRadEngine::SGGPUPSystemData::SPointSpriteOpts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SPointSpriteOpts, maxworldsize) == 0, "offsetof NRadEngine::SGGPUPSystemData::SPointSpriteOpts::maxworldsize");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SPointSpriteOpts, velstretchscale) == 4, "offsetof NRadEngine::SGGPUPSystemData::SPointSpriteOpts::velstretchscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SPointSpriteOpts, minpixelsize) == 8, "offsetof NRadEngine::SGGPUPSystemData::SPointSpriteOpts::minpixelsize");
static_assert(offsetof(::NRadEngine::SGGPUPSystemData::SPointSpriteOpts, filterconst) == 12, "offsetof NRadEngine::SGGPUPSystemData::SPointSpriteOpts::filterconst");
namespace NRadEngine {
struct SGGPUParticleVisBox {
public:
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::C3Vector size;
    int Serialize(::NRadEngine::CSerializer &);
    ::NRadEngine::CBox ToBox() const;
};
}
static_assert(sizeof(::NRadEngine::SGGPUParticleVisBox) == 24, "sizeof NRadEngine::SGGPUParticleVisBox");
static_assert(offsetof(::NRadEngine::SGGPUParticleVisBox, offset) == 0, "offsetof NRadEngine::SGGPUParticleVisBox::offset");
static_assert(offsetof(::NRadEngine::SGGPUParticleVisBox, size) == 12, "offsetof NRadEngine::SGGPUParticleVisBox::size");
namespace NRadEngine {
class CGGPUParticleEffectData {
public:
    ::NRadEngine::CTable<::NRadEngine::SGGPUPSystemData> systems;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> quantizerassetids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> textureassetids;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> instanceassetids;
    ::NRadEngine::SGGPUParticleVisBox * visbox;
    unsigned int attached;
    ::NRadEngine::SPad<4> _pad0;
    CGGPUParticleEffectData() : visbox(nullptr), attached(0) {}
    ~CGGPUParticleEffectData()
    {
        Shutdown();
    }
    void Initialize();
    int AttachToStream(::NRadEngine::CStream &);
    void Shutdown();
    unsigned int AddSystem(const ::NRadEngine::SGGPUPSystemData &);
    unsigned int AddQuantizerRef(::NRadEngine::CSymbol64);
    unsigned int AddTextureRef(::NRadEngine::CSymbol64);
    unsigned int AddInstanceRef(::NRadEngine::CSymbol64);
    void SetVisibilityBox(const ::NRadEngine::SGGPUParticleVisBox &);
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int Initialized() const;
    unsigned int Attached() const;
    const ::NRadEngine::CTable<::NRadEngine::SGGPUPSystemData> & Systems() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & QuantizerIDs() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & TextureIDs() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & InstanceIDs() const;
    const ::NRadEngine::SGGPUParticleVisBox & VisibilityBox() const;
    ::NRadEngine::SGGPUParticleVisBox & VisibilityBox();
};
}
static_assert(sizeof(::NRadEngine::CGGPUParticleEffectData) == 240, "sizeof NRadEngine::CGGPUParticleEffectData");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, systems) == 0, "offsetof NRadEngine::CGGPUParticleEffectData::systems");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, quantizerassetids) == 56, "offsetof NRadEngine::CGGPUParticleEffectData::quantizerassetids");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, textureassetids) == 112, "offsetof NRadEngine::CGGPUParticleEffectData::textureassetids");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, instanceassetids) == 168, "offsetof NRadEngine::CGGPUParticleEffectData::instanceassetids");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, visbox) == 224, "offsetof NRadEngine::CGGPUParticleEffectData::visbox");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, attached) == 232, "offsetof NRadEngine::CGGPUParticleEffectData::attached");
static_assert(offsetof(::NRadEngine::CGGPUParticleEffectData, _pad0) == 236, "offsetof NRadEngine::CGGPUParticleEffectData::_pad0");
namespace NRadEngine {
inline CGGPUPSysAnimCycle::CGGPUPSysAnimCycle() : data(0), qtzr(0), time(0.0f), duration(0.0f), curspeed(1.0f) {}
}

namespace NRadEngine {
inline CGGPUPSysAnimProperty::CGGPUPSysAnimProperty() : data(0), cur(0.0f) {}
}

namespace NRadEngine {
inline const SGGPUParticleVisBox &CGGPUParticleEffectData::VisibilityBox() const { RAD_ASSERT(visbox != 0); return *visbox; }
}

namespace NRadEngine {
inline float CGGPUPSysAnimProperty::GetValue() const { return cur; }
inline const C3Vector CGGPUPSys3AnimProperty::GetValue() const { return C3Vector(x.GetValue(), y.GetValue(), z.GetValue()); }
inline const CTable<SGGPUPSystemData> &CGGPUParticleEffectData::Systems() const { return systems; }
}

#include "engine/libs/numerics/c2vector.h"
namespace NRadEngine {
inline const C3Vector &CGGPUPSysAnimColor::GetValue() const { return cur; }
inline const C2Vector CGGPUPSys2AnimProperty::GetValue() const { return C2Vector(x.GetValue(), y.GetValue()); }
}

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquantizer.h"
namespace NRadEngine {
inline unsigned int CGGPUPSysAnimProperty::Initialized() const { return data != 0; }
inline float CGGPUPSysAnimCycle::Evaluate()
{
    RAD_ASSERT(Initialized());
    if (!qtzr)
        return 0.0f;
    float t = duration <= 0.0f ? 0.0f : CMath::Saturate(time / duration);
    return (*qtzr)[t];
}
}

namespace NRadEngine {
inline SGGPUPSysForce::SGGPUPSysForce()
    : pos(0.0f), endpos(0.0f), radius(0.0f), killradius(0.0f), magnitude(0.0f),
      forcetype(SGGPUPSysForce::eDisabled), filterid(0)
{
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGGPUPSys2AnimProperty::CGGPUPSys2AnimProperty() {}
inline NRadEngine::CGGPUPSysAnimColor::CGGPUPSysAnimColor() : data(nullptr), cur(0.0f) {}
inline NRadEngine::SGGPUPSysAngleVar::SGGPUPSysAngleVar() : minangle(0.0f), maxangle(0.0f) {}
inline NRadEngine::SGGPUPSysEmitData::SGGPUPSysEmitData() : pos(0.0f), lastpos(0.0f), sortpos(0.0f), basisx(0.0f), lastbasisx(0.0f), basisz(0.0f), lastbasisz(0.0f), emitoffs(0.0f), lastemitoffs(0.0f), emitouterrad(0.0f), emitinnerrad(0.0f), emittervel(0.0f), irradsampleoffs(0.0f), emissionaccum(0.0f), numparticles(0), warmupstepsize(0), warmuptotal(0), warmupdelta(0.0f), particlescale(1.0f) {}
inline NRadEngine::SGGPUPSysInitialVel::SGGPUPSysInitialVel() : dir(0.0f), speed(0.0f), speedvar(0.0f) {}
inline NRadEngine::SGGPUPSysInterpParam::SGGPUPSysInterpParam() : beginpt(0.0f), endpt(0.0f), variance(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CGGPUParticleEffectData::Attached() const { return attached; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGGPUParticleEffectData::InstanceIDs() const { return instanceassetids; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGGPUParticleEffectData::QuantizerIDs() const { return quantizerassetids; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGGPUParticleEffectData::TextureIDs() const { return textureassetids; }
