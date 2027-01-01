#pragma once

#include "engine/libs/game/cncagameutils.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { namespace NRadGame {
class CR14Utils : public ::NRadEngine::CncaGameUtils {
public:
    enum ER14CollisionTypes : int { eCollDriver = 1, eCollProp = 2, eCollPlayerBody = 4, eCollNPCBody = 8, eCollContainer = 16, eCollSocketableItem = 32, eCollAnimated = 64, eCollScannable = 128, eCollScanningTool = 256, eCollSpore = 512, eCollFury = 1024, eCollTeamRed = 2048, eCollTeamBlue = 4096, eCollRagdoll = 8192 };
    static ::NRadEngine::CSymbol64 kActorIDPlayer;
    static ::NRadEngine::CSymbol64 kActorIDSandy;
    static const ::NRadEngine::C4Vector kBlack;
    static const ::NRadEngine::C4Vector kWhite;
    static const ::NRadEngine::C4Vector kGray;
    static const ::NRadEngine::C4Vector kRed;
    static const ::NRadEngine::C4Vector kGreen;
    static const ::NRadEngine::C4Vector kBlue;
    static const ::NRadEngine::C4Vector kYellow;
    static const ::NRadEngine::C4Vector kCyan;
    static const ::NRadEngine::C4Vector kMagenta;
    static const ::NRadEngine::C4Vector kOrange;
    static const ::NRadEngine::C4Vector kLime;
    static const ::NRadEngine::C4Vector kPink;
    static const ::NRadEngine::C4Vector kPurple;
    static const ::NRadEngine::C4Vector kTeal;
    static const ::NRadEngine::C4Vector kSkyBlue;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14Utils) == 1, "sizeof NRadEngine::NRadGame::CR14Utils");
