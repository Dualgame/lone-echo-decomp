#include "animation/canimtrigger.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresence.h"
#include "animation/data/canimtriggerdata.h"
#include "animation/canimbindings.h"

namespace NRadEngine {

CAnimTrigger::CAnimTrigger(const CAnimTriggerInit & init)
    : CPresence(init)
    , ucur(0)
    , flags(0)
    , anim(0)
    , animtriggerdata(init.animtriggerdata)
    , animbindings(init.animbindings)
{
}
}

namespace NRadEngine {
CAnimTrigger::~CAnimTrigger()
{
    const CAnimTriggerData &data = *animtriggerdata;
    if (data.name != kEmptySymbol)
    {
        animbindings->UnregisterAnimTrigger(data.name, this);
    }
}
}

namespace NRadEngine {
void CAnimTrigger::Initialize(unsigned __int64 unow)
{
    const CAnimTriggerData &data = *animtriggerdata;
    if (data.name != kEmptySymbol)
    {
        animbindings->RegisterAnimTrigger(data.name, this);
    }
    ucur = unow;
    flags.Set(1);
    if (unow >= data.ustart && unow <= data.uend)
    {
        unsigned int active = 1;
        unsigned int entered = 1;
        unsigned int exited = 0;
        UpdateStatus(active, entered, exited);
        flags.SetTo(8, active);
        flags.SetTo(2, entered);
        flags.Clear(4);
        if (active || entered)
        {
            flags.Set(0x10);
        }
        if (entered)
        {
            Enter();
        }
    }
}
}
