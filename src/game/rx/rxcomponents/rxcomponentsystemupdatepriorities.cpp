#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ctestmodelcs.h"
#include "engine/libs/components/cdialogueuics.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/cforcefieldcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ctransformautoscalecs.h"
#include "engine/libs/components/ccomponentlodcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/cplugincs.h"

namespace NRadEngine {
namespace NRadGame {
void RxRegisterComponentSystemUpdates(CncaGameSpace &gs) {
    gs.RegisterUpdate<CTestModelCS>(&CTestModelCS::Update, 0x0, 0x1ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CDialogueSceneCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CDialogueUICS>(&CDialogueUICS::Update, 0x0, 0x1ffe, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CTransformCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CRxRespawnCS>(&CRxRespawnCS::Update, 0x0, 0x1ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CInputCS>(&CInputCS::Update, 0x0, 0x0, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateEarly, 0x1, 0x1, 0, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateEarly, 0x1, 0x1, 0, 0);
    gs.RegisterUpdate<CScriptCS>(&CScriptCS::UpdateScripts, 0x2, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateAnimDelta, 0x2, 0x2, 0, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateAnimDelta, 0x2, 0x2, 0, 0);
    gs.RegisterUpdate<CSyncCS>(&CSyncCS::UpdatePrePhysics, 0x3, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CForceFieldCS>(&CForceFieldCS::Update, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateAnimationsGlobal, 0x2000, 0x2000, 1, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateAnimationsGlobal, 0x2000, 0x2000, 1, 0);
    gs.RegisterUpdate<CPhysicsCS>(&CPhysicsCS::UpdatePhysics, 0x2001, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CBillboardCS>(&CBillboardCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CTransformAutoScaleCS>(&CTransformAutoScaleCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CComponentLODCS>(&CComponentLODCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CDialogueSceneCS>(&CDialogueSceneCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CInstanceModelCS>(&CInstanceModelCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CCanvasUICS>(&CCanvasUICS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CParticleForceCS>(&CParticleForceCS::Update, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CSyncCS>(&CSyncCS::UpdatePostPhysics, 0x8000, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CIKCS>(&CIKCS::Update, 0x8000, 0x8000, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateIKGlobal, 0x8001, 0x8001, 1, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateIKGlobal, 0x8001, 0x8001, 1, 0);
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CPluginCS>(&CPluginCS::Update, 0x8002, 0x9ffe, 0, compsysaccess);
    }
}
}
}
