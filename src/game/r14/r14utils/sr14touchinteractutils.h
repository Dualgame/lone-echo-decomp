#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; } }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
struct SR14TouchInteractUtils {
public:
    static float AngleAroundAxis(const ::NRadEngine::CQuaternion &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &);
    static ::NRadEngine::CQuaternion CalcBillboardOrientation(unsigned __int64, const ::NRadEngine::CTransfQS &, const ::NRadEngine::CTransfQS &, const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, float);
    static void PlayerPosLookDirLevelSpace(const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &, ::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    static unsigned int IsPlayerLookingAtPos(::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    static unsigned int IsPlayerLookingAtTransform(const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    static unsigned int Input0Pressed(::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> &, unsigned __int64, const ::NRadEngine::CTransfQS &, const ::NRadEngine::C3Vector &);
    static unsigned __int64 BindSinglePressInput(::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    static void BindSinglePressFace3Input(::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractUtils) == 1, "sizeof NRadEngine::NRadGame::SR14TouchInteractUtils");
