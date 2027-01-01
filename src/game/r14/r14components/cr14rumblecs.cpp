#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "game/r14/r14components/cr14rumblecs.h"
#include "containers/ccompactpool.h"
#include "engine/libs/input/cinputdevice.h"
#include "numerics/cmath.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "engine/libs/numerics/cmath.h"
#include "numerics/crandom.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/containers/ctable.h"
namespace NRadEngine {
extern const unsigned __int64 kDisableRumble;
}

namespace NRadEngine { namespace NRadGame {
int CR14RumbleCS::InitRumbleCI(SR14RumbleCI &ci, const SR14RumbleCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.shakes.Setup(CMemParmsT<unsigned __int64>(8, 0, mspace));
    ci.shakes.InitConstruct(8, 0, mspace);
    ci.shakes.RemoveAll();
    ci.vibrationdisabled = (unsigned int)kDisableRumble;
    ci.mc = 0;
    CSymbol64 actorname = gamespace->ActorName(compid.actor);
    unsigned __int64 kbidx = (unsigned __int64)-1;
    unsigned __int64 mouidx = (unsigned __int64)-1;
    unsigned __int64 gpidx = (unsigned __int64)-1;
    unsigned __int64 tpidx = (unsigned __int64)-1;
    unsigned __int64 motidx = (unsigned __int64)-1;
    unsigned __int64 mcidx = (unsigned __int64)-1;
    gamespace->GetST()->Game()->InputDevicesForActor(actorname, kbidx, mouidx, gpidx, tpidx, motidx, mcidx);
    SetMCInputDevice(comphandle, mcidx);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RumbleCS::AddShake(SR14RumbleCI &ci, const SRumble &shake) {
    if (shake.data.identifier != kEmptySymbol) {
        if (shake.data.insertiontype == 1) {
            for (unsigned __int64 idx = 0; idx < ci.shakes.Used(); ++idx) {
                if (ci.shakes[idx].data.identifier == shake.data.identifier) {
                    ci.shakes.Remove(idx);
                    --idx;
                }
            }
        } else if (shake.data.insertiontype == 2) {
            for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
                if (ci.shakes[i].data.identifier == shake.data.identifier)
                    return;
            }
        }
    }
    unsigned __int64 i = 0xffffffffffffffff;
    ci.shakes.BinarySearch<SRumble>(shake.data.priority, i);
    if (i != 0xffffffffffffffff) {
        if (!ci.shakes.Full())
            ci.shakes.Insert(i, shake);
        else
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "R14Rumble ran out of room in shakes table."); } while (0);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
float CR14RumbleCS::ApplyShakeValue(float current, float value, unsigned __int64 mixmode)
{
    switch (mixmode) {
    case 0:
        return current + value;
    case 1:
        return current - value;
    case 2:
        return CMath::Max(current, value);
    case 3:
        return CMath::Min(current, value);
    case 4:
        return value;
    }
    return current;
}

void CR14RumbleCS::UpdateRumble(SR14RumbleCI &ci)
{
    if (ci.shakes.Used() == 0 || ci.vibrationdisabled) {
        DisableMotor(ci);
        return;
    }
    CMemParmsT<unsigned __int64> mparms(3, 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<float> ltshakeamps(mparms);
    CTable<float> rtshakeamps(mparms);
    ltshakeamps.SetUsed(3);
    rtshakeamps.SetUsed(3);
    ltshakeamps.ZeroAllUsed();
    rtshakeamps.ZeroAllUsed();
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
        const SRumble &shake = ci.shakes[i];
        if (!shake.usebufferedvalues) {
            for (unsigned __int64 j = 0; j < ltshakeamps.Used(); ++j)
                ltshakeamps[j] = ApplyShakeValue(ltshakeamps[j], shake.data.lefttouchmotor.amplitude, shake.data.lefttouchmotor.application);
            for (unsigned __int64 j = 0; j < rtshakeamps.Used(); ++j)
                rtshakeamps[j] = ApplyShakeValue(rtshakeamps[j], shake.data.righttouchmotor.amplitude, shake.data.righttouchmotor.application);
        } else {
            for (unsigned __int64 j = 0; j < shake.ltbufferedvalues.Used(); ++j)
                ltshakeamps[j] = ApplyShakeValue(ltshakeamps[j], shake.ltbufferedvalues[j], shake.data.lefttouchmotor.application);
            for (unsigned __int64 j = 0; j < shake.rtbufferedvalues.Used(); ++j)
                rtshakeamps[j] = ApplyShakeValue(rtshakeamps[j], shake.rtbufferedvalues[j], shake.data.righttouchmotor.application);
        }
    }
    if (ci.mc)
        ci.mc->EnableMotor(ltshakeamps, rtshakeamps);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14RumbleCS::ProcessShakes(SR14RumbleCI &ci, float dt)
{
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
        SRumble &shake = ci.shakes[i];
        if (shake.data.seconds < -1.1920929e-07f)
            continue;
        shake.timeelapsed += dt;
        if (shake.timeelapsed > shake.data.seconds)
            ci.shakes.Remove(i--);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14RumbleCS::DisableMotor(SR14RumbleCI &ci)
{
    if (ci.mc)
        ci.mc->DisableMotor();
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14RumbleCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14RumbleCI &ci = components.Get(hcomp);
    ci.shakes.SetUsed(0);
    if (ci.mc)
        ci.mc->DisableMotor();
}

}}

namespace NRadEngine { namespace NRadGame {
int CR14RumbleCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14RumbleCS::InitRumbleCI, 0);
    if (erval != 0)
        return erval;
    nextshakeid = 0;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RumbleCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
        DisableMotor(components.entries[i]);
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14RumbleCS::Update()
{
    float dt = GameSpaceMT()->Clock()->realtimedelta;
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14RumbleCI &ci = components.entries[i];
        UpdateRumble(ci);
        ProcessShakes(ci, dt);
    }
}

}
}

namespace NRadEngine {
inline NRadEngine::NRadGame::SRumble::SRumble(const NRadEngine::NRadGame::SR14RumbleData &d)
{
    data = d;
    timeelapsed = 0.0f;
    id = 0;
    usebufferedvalues = 0;
}

unsigned __int64 NRadEngine::NRadGame::CR14RumbleCS::Shake(NRadEngine::SCompactPoolHandle component, NRadEngine::NRadGame::SR14RumbleData shake)
{
    if (NRadEngine::CMath::FuzzyCmpEQ(shake.seconds, 0.0f, 1.1920929e-07f))
        return -1;

    NRadEngine::NRadGame::SRumble sshake(shake);
    sshake.id = nextshakeid++;

    AddShake(components.Get(component), sshake);

    return sshake.id;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14RumbleCS::RemoveShake(SCompactPoolHandle component, unsigned __int64 id)
{
    SR14RumbleCI &ci = components.Get(component);
    if (!ci.shakes.Used())
        return;
    unsigned int removed = 0;
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
        if (ci.shakes[i].id == id) {
            ci.shakes.Remove(i--);
            removed = 1;
            break;
        }
    }
    if (removed && !ci.shakes.Used())
        UpdateRumble(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RumbleCS::RemoveFutureShake(::NRadEngine::SCompactPoolHandle component, ::NRadEngine::CFuture<unsigned __int64> shakeid)
{
    RemoveShake(component, shakeid.data);
}
}}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14RumbleCS::IsShakeActive(SCompactPoolHandle component, unsigned __int64 id)
{
    SR14RumbleCI &ci = components.Get(component);
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); i++)
    {
        if (ci.shakes[i].id == id)
            return 1;
    }
    return 0;
}

}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14RumbleCS::UpdateShake(NRadEngine::SCompactPoolHandle component, unsigned __int64 id, float leftamp, float rightamp)
{
    NRadEngine::NRadGame::SR14RumbleCI &ci = components.Get(component);
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i)
    {
        NRadEngine::NRadGame::SRumble &sshake = ci.shakes[i];
        if (sshake.id == id)
        {
            sshake.data.lefttouchmotor.amplitude = leftamp;
            sshake.data.righttouchmotor.amplitude = rightamp;
            sshake.usebufferedvalues = 0;
            break;
        }
    }
}
}

namespace NRadEngine {
namespace NRadGame {

void CR14RumbleCS::UpdateShake(SCompactPoolHandle component, unsigned __int64 id, CFixedTable<float, 3> * leftamps, CFixedTable<float, 3> * rightamps)
{
    SR14RumbleCI& ci = components.Get(component);
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); i++) {
        SRumble& sshake = ci.shakes[i];
        if (sshake.id == id) {
            sshake.ltbufferedvalues.RemoveAll();
            sshake.rtbufferedvalues.RemoveAll();
            if (leftamps) {
                unsigned __int64 used = CMath::Min(leftamps->Used(), (unsigned __int64)3);
                for (unsigned __int64 j = 0; j < used; j++)
                    sshake.ltbufferedvalues.Grow((*leftamps)[j]);
            }
            if (rightamps) {
                unsigned __int64 used = CMath::Min(rightamps->Used(), (unsigned __int64)3);
                for (unsigned __int64 j = 0; j < used; j++)
                    sshake.rtbufferedvalues.Grow((*rightamps)[j]);
            }
            sshake.usebufferedvalues = 1;
            return;
        }
    }
}

}
}

namespace NRadEngine { namespace NRadGame {
void CR14RumbleCS::SetMCInputDevice(SCompactPoolHandle component, unsigned __int64 idx)
{
    RAD_ASSERT(dset.Valid());
    if (idx != (unsigned __int64)-1 && idx < 8)
        components.Get(component).mc = &CGlobal<CInputDeviceSet>::Instance()->MotionController(idx);
}
}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14RumbleCS::Noise(float input, float ampscalar, float noise1freq, float noise2freq, float noise3freq, NRadEngine::CFixedTable<float, 3> &outvalues)
{
    if (outvalues.Used() != 0)
    {
        return;
    }

    NRadEngine::CThreadData<NRadEngine::CRandom, 0> random;

    outvalues.Grow(random->noise_(input * 0.333f * noise1freq) * ampscalar);
    outvalues.Grow(random->noise_((input * 0.666f + 100.0f) * noise2freq) * ampscalar);
    outvalues.Grow(random->noise_((input + 200.0f) * noise3freq) * ampscalar);
}
}
