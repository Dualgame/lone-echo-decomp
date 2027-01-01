#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14StaticArtTouchInteractCS::EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int) {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StaticArtTouchInteractCS::InitR14TouchInteractCI(SR14TouchInteractCI &ci, const SR14StaticArtTouchInteractCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci = SR14TouchInteractCI();
    ci.dataidx = dataidx;
    ci.flags.Set(0x100);
    SR14TouchInteractCI &comp = components.Get(comphandle);
    comp.flags.Set(4);
    comp.flags.Clear(0x40);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14StaticArtTouchInteractCS::CR14StaticArtTouchInteractCS(const CComponentSystemInit &init) : CR14TouchInteractCS(init) {}
}}

namespace NRadEngine {
int NRadGame::CR14StaticArtTouchInteractCS::Initialize()
{
    return InitializeComponentsFromData(datatable, components, &CR14StaticArtTouchInteractCS::InitR14TouchInteractCI, 0);
}
}

namespace NRadEngine { namespace NRadGame {
int CR14StaticArtTouchInteractCS::Shutdown() {
    components.Shutdown();
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14StaticArtTouchInteractCS::CanPlayerMoveObject(::NRadEngine::SCompactPoolHandle) const { return 0; }
}}

namespace NRadEngine { namespace NRadGame {
CPhTarget CR14StaticArtTouchInteractCS::PhTarget(SCompactPoolHandle) const { return CPhTarget(kEmptySymbol, 0xffffffff, 0xffffffff, 0); }
}}
namespace NRadEngine { namespace NRadGame {
CTransfQ CR14StaticArtTouchInteractCS::ComputeParentToWorldTransfQ(SCompactPoolHandle cmpt) const { return ComputeLevelToWorldTransfQ(cmpt); }
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14StaticArtTouchInteractCS::ComputeLocalToWorldTransfQ(SCompactPoolHandle component) const {
    return CTransfQ::Combine(LocalTransform(component), ComputeParentToWorldTransfQ(component));
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14StaticArtTouchInteractCS::ComputeLevelToWorldTransfQ(SCompactPoolHandle component) const {
    const SR14TouchInteractCI &comp = components.Get(component);
    const CncaGameSpace::MT *staticgs = GameSpaceMT();
    if (!staticgs)
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    RAD_ASSERT(comp.objdata.gamespace != kEmptySymbol);
    const CncaGameSpace::MT *gs = staticgs->GameMT()->GameSpaceMT(comp.objdata.gamespace);
    if (!gs)
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    CTransfQ transform(C3Vector(0.0f), CQuaternion(), 1.0f);
    gs->ComputeLevelToWorld(transform);
    return transform;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14StaticArtTouchInteractCS::LocalTransform(SCompactPoolHandle component) const {
    NRadGame::SR14TouchInteractCI &comp = components.Get(component);
    C3Vector attachpt(0.0f);
    if (comp.heldbyarm[0] && comp.heldbyarm[1])
        attachpt = 0.5f * (comp.staticartattachpt[0] + comp.staticartattachpt[1]);
    else if (comp.heldbyarm[0])
        attachpt = comp.staticartattachpt[0];
    else if (comp.heldbyarm[1])
        attachpt = comp.staticartattachpt[1];
    return CTransfQ(attachpt, CQuaternion::identity, 1.0f);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14StaticArtTouchInteractCS::TransformWorldImmediate(SCompactPoolHandle component) const {
    return ComputeLocalToWorldTransfQ(component);
}
}}

namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14StaticArtTouchInteractCS::GetFreeHoldable() const {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        if (!components.entries[i].Held())
            return components.HandleFromCompactIndex(i);
    }
    return SCompactPoolHandle();
}
}}

void NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::NRadGame::CR14TouchInteractCS::Category_(); a1 = ::NRadEngine::NRadGame::CR14TouchInteractCS::Identity_(); } else ::NRadEngine::NRadGame::CR14TouchInteractCS::StaticParentInfo(a0, a1, a2 - 1); }
