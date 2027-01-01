#include "engine/libs/components/ccharacterblender.h"
#include "essentials/cmemorycontext.h"
#include "components/canimationcs.h"
#include "animation/clinearblend.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CCharacterBlender::CCharacterBlender() : name(::NRadEngine::kEmptySymbol), blender(nullptr), val(0.0f), manual(0), disabledcnt(0) {}

namespace NRadEngine {
void CCharacterBlender::Initialize(CSymbol64 blendername, CLocalComponentHandle<CAnimationCS> &anim)
{
    name = blendername;
    CAnimationCS *acs = anim.compsys;
    if (!blender)
        blender = RAD_NEW_IN_(acs->Allocator(), CLinearBlend)(&val);
    if (name != kEmptySymbol)
        acs->RegisterBlender(anim.comp, name, blender);
}
}

namespace NRadEngine {
void CCharacterBlender::CleanUp(CLocalComponentHandle<CAnimationCS> &anim)
{
    CAnimationCS *acs = anim.compsys;
    if (name != kEmptySymbol)
        acs->UnregisterBlender(anim.comp, name);
    RAD_DELETE_IN_(acs->Allocator(), blender);
    blender = nullptr;
}
}

namespace NRadEngine {
void CCharacterBlender::Reset(CLocalComponentHandle<CAnimationCS> &comp) {
    if (name != kEmptySymbol)
        comp.ComponentSystem<CAnimationCS>()->GetST()->UnregisterBlender(comp.Component(), name);
    val = 0.0f;
    name = kEmptySymbol;
    manual = 0;
    disabledcnt = 0;
}
}

namespace NRadEngine {
void CCharacterBlender::Update(float dt) {
    if (!manual && !Disabled()) {
        ramp.TimeStep(dt);
        val = ramp.Current();
    }
}
}

namespace NRadEngine {
void CCharacterBlender::StartBlend(float target, float time) {
    SetManual(0);
    ramp.SetGoal(target);
    ramp.SetInverseSpeed(time);
}
}
