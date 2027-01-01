#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "gs/data/sggpupsysdata.h"
#include "numerics/cmath.h"
#include "numerics/cquantizer.h"
#include "numerics/csimplerandom.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/io/serialize.h"

namespace NRadEngine {
inline void CGGPUPSysAnimCycle::Init(const SData &d, const CSimpleTable<CQuantizerInstance> &q, float duration_, CSimpleRandom &random)
{
    data = &d;
    qtzr = data->qtzidx == 0xffffffffu ? nullptr : &q[data->qtzidx].Quantizer();
    duration = duration_;
    Reset(random);
}
}

namespace NRadEngine {
void CGGPUPSysAnimCycle::Update(float dt, CSimpleRandom& random)
{
    if (qtzr && dt > 0.0f && duration > 0.0f) {
        time += dt * curspeed;
        switch (data->loopproc) {
        default:
            RAD_ASSERT(0);
        case eLoop:
            if (time >= duration) {
                time -= duration;
                RandomizeSpeed(random);
            }
            break;
        case eStop:
            time = CMath::Clamp(time, 0.0f, duration);
            break;
        case eBounce:
            if (time >= duration) {
                time = duration;
                RandomizeSpeed(random);
                curspeed = -curspeed;
            } else if (time <= 0.0f) {
                time = 0.0f;
                RandomizeSpeed(random);
            }
            break;
        }
    }
}
}

namespace NRadEngine {
void CGGPUPSysAnimProperty::Evaluate()
{
    RAD_ASSERT(Initialized());
    if (CMath::FuzzyCmpEQ(data->offsetval, data->baseval, 4.76837158e-07f)) {
        cur = data->baseval;
    } else {
        float t = CMath::Saturate(cycle.Evaluate());
        cur = CMath::Lerp(t, data->baseval, data->offsetval);
    }
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimProperty::Init(const SData& d, const CSimpleTable<CQuantizerInstance>& q, float duration, CSimpleRandom& random)
{
    data = &d;
    cycle.Init(data->cycledata, q, duration, random);
    Evaluate();
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimProperty::Reset(CSimpleRandom& random)
{
    RAD_ASSERT(Initialized());
    cycle.Reset(random);
    Evaluate();
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimProperty::Update(float dt, CSimpleRandom& random)
{
    cycle.Update(dt, random);
    Evaluate();
}
}

namespace NRadEngine {
void CGGPUPSysAnimColor::Evaluate()
{
    float t = cycle.Evaluate();
    const C3Vector base = data->baseval * data->baseintensity;
    const C3Vector offset = data->offsetval * data->offsetintensity;
    cur = C3Vector::Lerp(t, base, offset);
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimColor::Init(const SData &d, const CSimpleTable<CQuantizerInstance> &q, float duration, CSimpleRandom &random)
{
    data = &d;
    cycle.Init(data->cycledata, q, duration, random);
    Evaluate();
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimColor::Reset(CSimpleRandom &random)
{
    cycle.Reset(random);
    Evaluate();
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimColor::Update(float dt, CSimpleRandom& random)
{
    cycle.Update(dt, random);
    Evaluate();
}
}
namespace NRadEngine {
inline void CGGPUPSys2AnimProperty::Init(const SData &d, const CSimpleTable<CQuantizerInstance> &q, float duration, CSimpleRandom &random)
{
    x.Init(d.x, q, duration, random);
    y.Init(d.y, q, duration, random);
}
}
namespace NRadEngine {
void CGGPUPSys2AnimProperty::Reset(CSimpleRandom& random)
{
    x.Reset(random);
    y.Reset(random);
}
}
namespace NRadEngine {
void CGGPUPSys3AnimProperty::Init(const SData& data, const CSimpleTable<CQuantizerInstance>& qtzrs, float duration, CSimpleRandom& ran)
{
    x.Init(data.x, qtzrs, duration, ran);
    y.Init(data.y, qtzrs, duration, ran);
    z.Init(data.z, qtzrs, duration, ran);
}
}

namespace NRadEngine {
void CGGPUPSys3AnimProperty::Reset(CSimpleRandom &random) {
    x.Reset(random);
    y.Reset(random);
    z.Reset(random);
}
}

namespace NRadEngine {
void CGGPUPSys3AnimProperty::Update(float dt, CSimpleRandom& random)
{
    x.Update(dt, random);
    y.Update(dt, random);
    z.Update(dt, random);
}
}
namespace NRadEngine {
inline void CGGPUPSysAnimAngleVar::Init(const SData &d, const CSimpleTable<CQuantizerInstance> &q, float duration, CSimpleRandom &random)
{
    minangle.Init(d.minangle, q, duration, random);
    maxangle.Init(d.maxangle, q, duration, random);
}
}
namespace NRadEngine {
inline void CGGPUPSysAnimAngleVar::Reset(CSimpleRandom &random)
{
    minangle.Reset(random);
    maxangle.Reset(random);
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimAngleVar::Update(float dt, CSimpleRandom &random)
{
    minangle.Update(dt, random);
    maxangle.Update(dt, random);
}
}

namespace NRadEngine {
const SGGPUPSysAngleVar CGGPUPSysAnimAngleVar::GetValue() const
{
    SGGPUPSysAngleVar value;
    value.minangle = minangle.cur;
    value.maxangle = maxangle.cur;
    return value;
}
}

namespace NRadEngine {
void CGGPUPSysAnimInitialVel::Init(const SData& d, const CSimpleTable<CQuantizerInstance>& q, float duration, CSimpleRandom& random)
{
    dir.Init(d.dir, q, duration, random);
    anglevar.Init(d.anglevar, q, duration, random);
    speed.Init(d.speed, q, duration, random);
    speedvar.Init(d.speedvar, q, duration, random);
}
}

namespace NRadEngine {
void CGGPUPSysAnimInitialVel::Reset(CSimpleRandom& random)
{
    dir.Reset(random);
    anglevar.Reset(random);
    speed.Reset(random);
    speedvar.Reset(random);
}
}

namespace NRadEngine {
void CGGPUPSysAnimInitialVel::Update(float dt, CSimpleRandom &random)
{
    dir.Update(dt, random);
    anglevar.Update(dt, random);
    speed.Update(dt, random);
    speedvar.Update(dt, random);
}
}

namespace NRadEngine {
const SGGPUPSysInitialVel CGGPUPSysAnimInitialVel::GetValue() const {
    SGGPUPSysInitialVel vel;
    vel.dir = dir.GetValue();
    vel.anglevar = anglevar.GetValue();
    vel.speed = speed.GetValue();
    vel.speedvar = speedvar.GetValue();
    return vel;
}
}

namespace NRadEngine {
void CGGPUPSysAnimLocalForce::Init(const SData& d, const CSimpleTable<CQuantizerInstance>& q, float duration, CSimpleRandom& random)
{
    data = &d;
    offset.Init(data->offset, q, duration, random);
    radius.Init(data->radius, q, duration, random);
    killradius.Init(data->killradius, q, duration, random);
    height.Init(data->height, q, duration, random);
    magnitude.Init(data->magnitude, q, duration, random);
}
}

namespace NRadEngine {
void CGGPUPSysAnimLocalForce::Reset(CSimpleRandom& ran)
{
    offset.Reset(ran);
    radius.Reset(ran);
    killradius.Reset(ran);
    height.Reset(ran);
    magnitude.Reset(ran);
}
}

namespace NRadEngine {
void CGGPUPSysAnimLocalForce::Update(float dt, CSimpleRandom& random)
{
    offset.Update(dt, random);
    radius.Update(dt, random);
    killradius.Update(dt, random);
    height.Update(dt, random);
    magnitude.Update(dt, random);
}
}

namespace NRadEngine {
const SGGPUPSysForce CGGPUPSysAnimLocalForce::GetValue() const
{
    SGGPUPSysForce force;
    force.forcetype = (SGGPUPSysForce::EForceType)data->forcetype;
    force.radius = radius.cur;
    force.killradius = killradius.cur;
    force.magnitude = magnitude.cur;
    C3Vector ctr(offset.x.cur, offset.y.cur, offset.z.cur);
    CQuaternion rot;
    rot.FromEulerAngles(data->angle.y * 0.017453292f,
                        data->angle.x * 0.017453292f,
                        data->angle.z * 0.017453292f);
    C3Vector ext = C3Vector(0.0f, height.cur * 0.5f, 0.0f) * rot;
    force.pos = ctr - ext;
    force.endpos = ctr + ext;
    return force;
}
}

namespace NRadEngine {
inline void CGGPUPSysAnimCycle::RandomizeSpeed(CSimpleRandom &random)
{
    curspeed = CMath::Abs(data->animspeed + data->animspeedvar * random.reals_());
}
inline void CGGPUPSysAnimCycle::Reset(CSimpleRandom &random)
{
    time = 0.0f;
    RandomizeSpeed(random);
}

void CGGPUPSysAnimation::Init(const SData &data, const CSimpleTable<CQuantizerInstance> &quantizers, float duration, CSimpleRandom &ran)
{
    dirforcescale.Init(data.dirforcescale, quantizers, duration, ran);
    dragscale.Init(data.dragscale, quantizers, duration, ran);
    noiseamp.Init(data.noiseamp, quantizers, duration, ran);
    noisefreq.Init(data.noisefreq, quantizers, duration, ran);
    noiseoffs.Init(data.noiseoffs, quantizers, duration, ran);
    emitouterrad.Init(data.emitouterrad, quantizers, duration, ran);
    emitinnerrad.Init(data.emitinnerrad, quantizers, duration, ran);
    emitoffs.Init(data.emitoffs, quantizers, duration, ran);
    particlespersec.Init(data.particlespersec, quantizers, duration, ran);
    particlelife.Init(data.particlelife, quantizers, duration, ran);
    expsphereint.Init(data.expsphereint, quantizers, duration, ran);
    expsphererad.Init(data.expsphererad, quantizers, duration, ran);
    initvel.Init(data.initvel, quantizers, duration, ran);
    colortint.Init(data.colortint, quantizers, duration, ran);
    alphatint.Init(data.alphatint, quantizers, duration, ran);
    bspritesysscale.Init(data.bspritesysscale, quantizers, duration, ran);
    spriteangle.Init(data.spriteangle, quantizers, duration, ran);
    flowmapintensity.Init(data.flowmapintensity, quantizers, duration, ran);
    meshsysscale.Init(data.meshinitscale, quantizers, duration, ran);
    meshrotaxis.Init(data.meshrotaxis, quantizers, duration, ran);
    meshaxisvar.Init(data.meshaxisvar, quantizers, duration, ran);
    meshangle.Init(data.meshangle, quantizers, duration, ran);
    for (unsigned __int64 i = 0; i < 5; ++i)
        localforces[i].Init(data.localforces[i], quantizers, duration, ran);
    ribbonsysscale.Init(data.ribbonsysscale, quantizers, duration, ran);
    ribbontexscale.Init(data.ribbontexscale, quantizers, duration, ran);
    ribbontexoffs.Init(data.ribbontexoffs, quantizers, duration, ran);
}
}

namespace NRadEngine {

void CGGPUPSysAnimation::Reset(CSimpleRandom &ran)
{
    dirforcescale.Reset(ran);
    dragscale.Reset(ran);
    noiseamp.Reset(ran);
    noisefreq.Reset(ran);
    noiseoffs.Reset(ran);
    emitouterrad.Reset(ran);
    emitinnerrad.Reset(ran);
    emitoffs.Reset(ran);
    particlespersec.Reset(ran);
    particlelife.Reset(ran);
    expsphereint.Reset(ran);
    expsphererad.Reset(ran);
    initvel.Reset(ran);
    colortint.Reset(ran);
    alphatint.Reset(ran);
    bspritesysscale.Reset(ran);
    spriteangle.Reset(ran);
    flowmapintensity.Reset(ran);
    meshsysscale.Reset(ran);
    meshrotaxis.Reset(ran);
    meshaxisvar.Reset(ran);
    meshangle.Reset(ran);
    for (unsigned __int64 i = 0; i < 5; ++i)
        localforces[i].Reset(ran);
    ribbonsysscale.Reset(ran);
    ribbontexscale.Reset(ran);
    ribbontexoffs.Reset(ran);
}
}

namespace NRadEngine {

void CGGPUPSysAnimation::Update(float elapsed, CSimpleRandom& ran)
{
    dirforcescale.Update(elapsed, ran);
    dragscale.Update(elapsed, ran);
    noiseamp.Update(elapsed, ran);
    noisefreq.Update(elapsed, ran);
    noiseoffs.Update(elapsed, ran);
    emitouterrad.Update(elapsed, ran);
    emitinnerrad.Update(elapsed, ran);
    emitoffs.Update(elapsed, ran);
    particlespersec.Update(elapsed, ran);
    particlelife.Update(elapsed, ran);
    expsphereint.Update(elapsed, ran);
    expsphererad.Update(elapsed, ran);
    initvel.Update(elapsed, ran);
    colortint.Update(elapsed, ran);
    alphatint.Update(elapsed, ran);
    bspritesysscale.x.Update(elapsed, ran);
    bspritesysscale.y.Update(elapsed, ran);
    spriteangle.minangle.Update(elapsed, ran);
    spriteangle.maxangle.Update(elapsed, ran);
    flowmapintensity.Update(elapsed, ran);
    meshsysscale.Update(elapsed, ran);
    meshrotaxis.Update(elapsed, ran);
    meshaxisvar.Update(elapsed, ran);
    meshangle.minangle.Update(elapsed, ran);
    meshangle.maxangle.Update(elapsed, ran);
    for (unsigned __int64 i = 0; i < 5; ++i)
    {
        localforces[i].Update(elapsed, ran);
    }
    ribbonsysscale.Update(elapsed, ran);
    ribbontexscale.x.Update(elapsed, ran);
    ribbontexscale.y.Update(elapsed, ran);
    ribbontexoffs.x.Update(elapsed, ran);
    ribbontexoffs.y.Update(elapsed, ran);
}
}

namespace NRadEngine {
int CGGPUParticleEffectData::AttachToStream(CStream& stream)
{
    RAD_ASSERT(!Initialized());
    attached = 1;
    RAD_RETURN_ON_ERROR(systems.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(quantizerassetids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(textureassetids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(instanceassetids.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Attach((char *&)visbox, sizeof(CBox)));
    return 0;
}
}

namespace NRadEngine {

void CGGPUParticleEffectData::Shutdown()
{
    if (!visbox)
        return;
    systems.Reset();
    quantizerassetids.Reset();
    textureassetids.Reset();
    instanceassetids.Reset();
    if (!attached)
    {
        CAllocator *allocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(visbox);
        CMemoryContext::SetCurrent(allocator);
    }
    visbox = 0;
    attached = 0;
}
}

namespace NRadEngine {
int CGGPUPSysAnimCycle::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, animspeed, RAD_SYM("animspeed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, animspeedvar, RAD_SYM("animspeedvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<int &>(loopproc), RAD_SYM("recast_<int32&>(loopproc)")));
    return 0;
}
int CGGPUPSysAnimProperty::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, baseval, RAD_SYM("baseval")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsetval, RAD_SYM("offsetval")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, cycledata, RAD_SYM("cycledata")));
    return 0;
}
int CGGPUPSysAnimColor::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, baseval, RAD_SYM("baseval")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, baseintensity, RAD_SYM("baseintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsetval, RAD_SYM("offsetval")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsetintensity, RAD_SYM("offsetintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, cycledata, RAD_SYM("cycledata")));
    return 0;
}
int CGGPUPSys2AnimProperty::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, x, RAD_SYM("x")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, y, RAD_SYM("y")));
    return 0;
}
int CGGPUPSys3AnimProperty::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, x, RAD_SYM("x")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, y, RAD_SYM("y")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, z, RAD_SYM("z")));
    return 0;
}
int SGGPUPSysInterpParam::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, beginpt, RAD_SYM("beginpt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, endpt, RAD_SYM("endpt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, variance, RAD_SYM("variance")));
    return 0;
}
int SGGPUPSys2InterpParam::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, x, RAD_SYM("x")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, y, RAD_SYM("y")));
    return 0;
}
int SGGPUPSys3InterpParam::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, x, RAD_SYM("x")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, y, RAD_SYM("y")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, z, RAD_SYM("z")));
    return 0;
}
int SGGPUPSysInterpParamData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, param, RAD_SYM("param")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx, RAD_SYM("qtzidx")));
    return 0;
}
int SGGPUPSys2InterpParamData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, param, RAD_SYM("param")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx[0], RAD_SYM("qtzidx[0]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx[1], RAD_SYM("qtzidx[1]")));
    return 0;
}
int SGGPUPSys3InterpParamData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, param, RAD_SYM("param")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx[0], RAD_SYM("qtzidx[0]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx[1], RAD_SYM("qtzidx[1]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qtzidx[2], RAD_SYM("qtzidx[2]")));
    return 0;
}
int CGGPUPSysAnimAngleVar::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, minangle, RAD_SYM("minangle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxangle, RAD_SYM("maxangle")));
    return 0;
}
int CGGPUPSysAnimInitialVel::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, dir, RAD_SYM("dir")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, anglevar, RAD_SYM("anglevar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, speed, RAD_SYM("speed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, speedvar, RAD_SYM("speedvar")));
    return 0;
}
int CGGPUPSysAnimLocalForce::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, forcetype, RAD_SYM("forcetype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angle, RAD_SYM("angle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offset, RAD_SYM("offset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, radius, RAD_SYM("radius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, killradius, RAD_SYM("killradius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, height, RAD_SYM("height")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, magnitude, RAD_SYM("magnitude")));
    return 0;
}
int CGGPUPSysAnimation::SData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, noiseamp, RAD_SYM("noiseamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, noisefreq, RAD_SYM("noisefreq")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, noiseoffs, RAD_SYM("noiseoffs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particlespersec, RAD_SYM("particlespersec")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particlelife, RAD_SYM("particlelife")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, expsphereint, RAD_SYM("expsphereint")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, expsphererad, RAD_SYM("expsphererad")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, initvel, RAD_SYM("initvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, colortint, RAD_SYM("colortint")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, alphatint, RAD_SYM("alphatint")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bspritesysscale, RAD_SYM("bspritesysscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spriteangle, RAD_SYM("spriteangle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapintensity, RAD_SYM("flowmapintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, meshangle, RAD_SYM("meshangle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, meshrotaxis, RAD_SYM("meshrotaxis")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, meshaxisvar, RAD_SYM("meshaxisvar")));
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 5, localforces, RAD_SYM("localforces")));
    return 0;
}
int SGGPUPSystemData::SPointSpriteOpts::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxworldsize, RAD_SYM("maxworldsize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velstretchscale, RAD_SYM("velstretchscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, minpixelsize, RAD_SYM("minpixelsize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, filterconst, RAD_SYM("filterconst")));
    return 0;
}
int SGGPUPSystemData::SBillboardOpts::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(billboardmode), RAD_SYM("recast_<uint32&>(billboardmode)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(axis), RAD_SYM("recast_<uint32&>(axis)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velstretchscale, RAD_SYM("velstretchscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, distfadestart, RAD_SYM("distfadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, distfadeend, RAD_SYM("distfadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, distfadeamount, RAD_SYM("distfadeamount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadestart, RAD_SYM("nearfadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadeend, RAD_SYM("nearfadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadeamount, RAD_SYM("nearfadeamount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edgefadestart, RAD_SYM("edgefadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edgefadeend, RAD_SYM("edgefadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(sortorder), RAD_SYM("recast_<uint32&>(sortorder)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, size, RAD_SYM("size")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, scale, RAD_SYM("scale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pivotpt, RAD_SYM("pivotpt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spin, RAD_SYM("spin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spinvar, RAD_SYM("spinvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spindamp, RAD_SYM("spindamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffusetexidx, RAD_SYM("diffusetexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffusemul, RAD_SYM("diffusemul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffuseadd, RAD_SYM("diffuseadd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, normaltexidx, RAD_SYM("normaltexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, normalmul, RAD_SYM("normalmul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, normaladd, RAD_SYM("normaladd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spectexidx, RAD_SYM("spectexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, specmul, RAD_SYM("specmul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, specadd, RAD_SYM("specadd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissivetexidx, RAD_SYM("emissivetexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissivemul, RAD_SYM("emissivemul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissiveadd, RAD_SYM("emissiveadd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmaptexidx, RAD_SYM("flowmaptexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapmul, RAD_SYM("flowmapmul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapadd, RAD_SYM("flowmapadd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, normalcurvature, RAD_SYM("normalcurvature")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, normalintensity, RAD_SYM("normalintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spectint, RAD_SYM("spectint")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, specintensity, RAD_SYM("specintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, glossiness, RAD_SYM("glossiness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, roughness, RAD_SYM("roughness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissivecolor, RAD_SYM("emissivecolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissiveintensity, RAD_SYM("emissiveintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, targettessres, RAD_SYM("targettessres")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxtessf, RAD_SYM("maxtessf")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tesscutoff, RAD_SYM("tesscutoff")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texleft, RAD_SYM("texleft")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texright, RAD_SYM("texright")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, textop, RAD_SYM("textop")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texbtm, RAD_SYM("texbtm")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texscale, RAD_SYM("texscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texoffs, RAD_SYM("texoffs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, texrot, RAD_SYM("texrot")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fbrows, RAD_SYM("fbrows")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fbcols, RAD_SYM("fbcols")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, numfbs, RAD_SYM("numfbs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, initfbpagemin, RAD_SYM("initfbpagemin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, initfbpagemax, RAD_SYM("initfbpagemax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(fbduration), RAD_SYM("recast_<uint32&>(fbduration)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fbplaybkqtzidx, RAD_SYM("fbplaybkqtzidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fbspeed, RAD_SYM("fbspeed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fbspeedvar, RAD_SYM("fbspeedvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, softscale, RAD_SYM("softscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapintensity, RAD_SYM("flowmapintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapscale, RAD_SYM("flowmapscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmapoffs, RAD_SYM("flowmapoffs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flowmaprot, RAD_SYM("flowmaprot")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, numshapeverts, RAD_SYM("numshapeverts")));
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 64, shapeoffsets, RAD_SYM("shapeoffsets")));
    return 0;
}
int SGGPUPSystemData::SMeshOpts::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, nummeshes, RAD_SYM("nummeshes")));
    for (unsigned int i = 0; i < sizeof(meshindices) / sizeof(meshindices[0]); ++i)
        RAD_RETURN_ON_ERROR(SerializeItem(s, meshindices[i], RAD_SYM("meshindices[i]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, initmeshmin, RAD_SYM("initmeshmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, initmeshmax, RAD_SYM("initmeshmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, seqplaybackqtzidx, RAD_SYM("seqplaybackqtzidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(seqduration), RAD_SYM("recast_<uint32&>(seqduration)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sequencespeed, RAD_SYM("sequencespeed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sequencespeedvar, RAD_SYM("sequencespeedvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(sortorder), RAD_SYM("recast_<uint32&>(sortorder)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(meshfacing), RAD_SYM("recast_<uint32&>(meshfacing)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, scale, RAD_SYM("scale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spinamt, RAD_SYM("spinamt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spinvar, RAD_SYM("spinvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spindamp, RAD_SYM("spindamp")));
    return 0;
}
int SGGPUPSystemData::SRibbonOpts::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<unsigned int &>(facingmode), RAD_SYM("recast_<uint32&>(facingmode)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, curvature, RAD_SYM("curvature")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edgefadestart, RAD_SYM("edgefadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, edgefadeend, RAD_SYM("edgefadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, farfadestart, RAD_SYM("farfadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, farfadeend, RAD_SYM("farfadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, farfadeamt, RAD_SYM("farfadeamt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadestart, RAD_SYM("nearfadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadeend, RAD_SYM("nearfadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nearfadeamt, RAD_SYM("nearfadeamt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, width, RAD_SYM("width")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffusetexidx, RAD_SYM("diffusetexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffusemul, RAD_SYM("diffusemul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, diffuseadd, RAD_SYM("diffuseadd")));
    return 0;
}
int SGGPUPSystemData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, supersystem, RAD_SYM("supersystem")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, animdata, RAD_SYM("animdata")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, animdelay, RAD_SYM("animdelay")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, animlength, RAD_SYM("animlength")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, animloopcount, RAD_SYM("animloopcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<int &>(emittershape), RAD_SYM("recast_<int32&>(emittershape)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emittertexidx, RAD_SYM("emittertexidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emittertexmul, RAD_SYM("emittertexmul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emittertexadd, RAD_SYM("emittertexadd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emissionuniformity, RAD_SYM("emissionuniformity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, emitdelay, RAD_SYM("emitdelay")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, burstamount, RAD_SYM("burstamount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, burstamountvar, RAD_SYM("burstamountvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, burstcount, RAD_SYM("burstcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, timebetweenburst, RAD_SYM("timebetweenburst")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, timebetweenburstvar, RAD_SYM("timebetweenburstvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particlespersecvar, RAD_SYM("particlespersecvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, warmuptime, RAD_SYM("warmuptime")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, particlelifevar, RAD_SYM("particlelifevar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxparticles, RAD_SYM("maxparticles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, disabledistance, RAD_SYM("disabledistance")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velocityinherit, RAD_SYM("velocityinherit")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velocityinheritvar, RAD_SYM("velocityinheritvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, force, RAD_SYM("force")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, drag, RAD_SYM("drag")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, gforcemagscale, RAD_SYM("gforcemagscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, gforcefilter, RAD_SYM("gforcefilter")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, noisespeed, RAD_SYM("noisespeed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, noiseamt, RAD_SYM("noiseamt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, noiseoffsvar, RAD_SYM("noiseoffsvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, reinterpret_cast<int &>(rendermode), RAD_SYM("recast_<int32&>(rendermode)")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lightgroup, RAD_SYM("lightgroup")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, irradsampleoffs, RAD_SYM("irradsampleoffs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, begincolor, RAD_SYM("begincolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, endcolor, RAD_SYM("endcolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, begincolintensity, RAD_SYM("begincolintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, endcolintensity, RAD_SYM("endcolintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, colorqtzidx, RAD_SYM("colorqtzidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, alphaqtzidx, RAD_SYM("alphaqtzidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, colorvar, RAD_SYM("colorvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sortdepthbias, RAD_SYM("sortdepthbias")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bounciness, RAD_SYM("bounciness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bouncinessvar, RAD_SYM("bouncinessvar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, collisiondeathpct, RAD_SYM("collisiondeathpct")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, collisiondepththresh, RAD_SYM("collisiondepththresh")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, psprite, RAD_SYM("psprite")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, billboard, RAD_SYM("billboard")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, mesh, RAD_SYM("mesh")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ribbon, RAD_SYM("ribbon")));
    return 0;
}
int SGGPUParticleVisBox::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, offset, RAD_SYM("offset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, size, RAD_SYM("size")));
    return 0;
}
}
