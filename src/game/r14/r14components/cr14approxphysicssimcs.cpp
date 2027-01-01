#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include <stddef.h>
#include "numerics/c3vector.h"
#include "components/cphysicscs.h"
#include "game/r14/r14components/cr14approxphysicssimcs.h"
#include "essentials/csymbol64.h"
#include "components/ctransformcs.h"
#include "game/cncagamespace.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include "essentials/callocator.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
struct SApproxPhysicsUpdateContext {
public:
    float dt;
    ::NRadEngine::C3Vector playerlevelpos;
    ::NRadEngine::NRadGame::CR14PlayerNavCS::MT * playernavcs;
    ::NRadEngine::SCompactPoolHandle hplayernavpool;
    ::NRadEngine::CTransfQ worldtolevel;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTransformCS::MT * transformcs;
    ::NRadEngine::CPhysicsCS::MT * physicscs;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext) == 80, "sizeof NRadEngine::NRadGame::SApproxPhysicsUpdateContext");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, dt) == 0, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::dt");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, playerlevelpos) == 4, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::playerlevelpos");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, playernavcs) == 16, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::playernavcs");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, hplayernavpool) == 24, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::hplayernavpool");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, worldtolevel) == 28, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::worldtolevel");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, pad_) == 60, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, transformcs) == 64, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::transformcs");
static_assert(offsetof(::NRadEngine::NRadGame::SApproxPhysicsUpdateContext, physicscs) == 72, "offsetof NRadEngine::NRadGame::SApproxPhysicsUpdateContext::physicscs");
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14ApproxPhysicsSimCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(usesimplemovement);
    s.Copy(timetodest);
    s.Copy(velocity);
    s.Copy(angularvelocity);
    s.Copy(destpos);
    s.Copy(destvel);
    return 0;
}
}}

namespace NRadEngine {

template <class T>
void FindCompSystemAndPoolHandle(T *& compsys, SCompactPoolHandle & comp, CncaGameSpace::MT * gamespace, SActor actor, CSymbol64 name);

namespace NRadGame {

int CR14ApproxPhysicsSimCS::InitApproxPhysicsSimCI(SR14ApproxPhysicsSimCI & ci, const SR14ApproxPhysicsSimCD::SProperties & cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void * context)
{
    ci.dataidx = dataidx;
    ci.hphysics.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hxf.Find(gamespace, compid.actor, kEmptySymbol);
    ci.usesimplemovement = 0;
    ci.timetodest = 0.0f;
    ci.velocity = C3Vector::zero;
    ci.angularvelocity = C3Vector::zero;
    ci.destpos = C3Vector::zero;
    ci.destvel = C3Vector::zero;
    return 0;
}

}}

namespace NRadEngine { namespace NRadGame {
int CR14ApproxPhysicsSimCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14ApproxPhysicsSimCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14ApproxPhysicsSimCS::OnComponentEnabled(::NRadEngine::SCompactPoolHandle) {}
}}

namespace NRadEngine {
void NRadGame::CR14ApproxPhysicsSimCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    NRadGame::SR14ApproxPhysicsSimCI & ci = components.Get(hcomp);
    ci.velocity = ci.hphysics.compsys->LocalVelocity(ci.hphysics.comp);
    ci.angularvelocity = ci.hphysics.compsys->LocalAngularVelocity(ci.hphysics.comp);
}
}

namespace NRadEngine {
template <>
NRadEngine::CComponentHandle<NRadEngine::NRadGame::CR14PlayerNavCS>::CComponentHandle()
    : game(nullptr), gamespace(NRadEngine::CSymbol64(-1LL)), compsys(NRadEngine::CSymbol64(-1LL)), actor(), comp(), compname(NRadEngine::CSymbol64(-1LL)) {}

NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::CR14ApproxPhysicsSimCS(const NRadEngine::CComponentSystemInit & init)
    : NRadEngine::CComponentSystem(init),
      datatable(nullptr),
      components(),
      simpleupdates(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr())),
      hplayernav() {}
}

namespace NRadEngine { namespace NRadGame {
CR14ApproxPhysicsSimCS::~CR14ApproxPhysicsSimCS()
{
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ApproxPhysicsSimCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14ApproxPhysicsSimCS::InitApproxPhysicsSimCI, 0));
    context = RAD_NEW(SApproxPhysicsUpdateContext)();
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14approxphysicssimcs.cpp", 0x17b, RAD_SYM("RAD:DATA ERROR"), "Failed to find the player navigation");
    simpleupdates.Setup(CMemParmsT<unsigned __int64>(components.numitems, 0));
    return 0;
}
}
}

namespace NRadEngine {
int NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::Shutdown()
{
    components.Shutdown();
    datatable = nullptr;
    simpleupdates.RemoveAll();
    if (context)
    {
        NRadEngine::CAllocator *allocator = NRadEngine::CMemoryContext::CurrentPtr();
        NRadEngine::CMemoryContext::SetCurrent(NRadEngine::CMemoryContext::CurrentPtr());
        NRadEngine::CMemoryContext::CurrentPtr()->Free(context);
        NRadEngine::CMemoryContext::SetCurrent(allocator);
        context = nullptr;
    }
    return NRadEngine::CComponentSystem::Shutdown();
}
}

namespace NRadEngine { namespace NRadGame {
void CR14ApproxPhysicsSimCS::Teleport(SCompactPoolHandle component, const CTransfQ &xf) {
    SR14ApproxPhysicsSimCI &ci = components.Get(component);
    if (ci.usesimplemovement) {
        ci.timetodest = HUGE_VALF;
        ci.velocity = C3Vector::zero;
        ci.angularvelocity = C3Vector::zero;
        ci.destpos = C3Vector::zero;
        ci.destvel = C3Vector::zero;
        ci.usesimplemovement = 0;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ApproxPhysicsSimCS::SetTimeUntilCanUseSimpleMovement(SCompactPoolHandle hcomp, float t) { components.Get(hcomp).timeuntilcanusesimplemovement = t; }
}}
