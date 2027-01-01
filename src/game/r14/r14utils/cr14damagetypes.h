#pragma once

namespace NRadEngine { namespace NRadGame {
enum ER14DamageType : int { eDTCreep = 0, eDTSpore = 1, eDTRadiation = 2, eDTCyst = 3, eDTVelocity = 4, eDTCrushed = 5, eDTLaser = 6, eDTBoundaries = 7, eDTSuicide = 8, eDTFuryThruster = 9, eDTScripting = 10, eDTElectricity = 11, eDTEMP = 12, eR14DamageTypeCount = 13 };
}}
namespace NRadEngine { namespace NRadGame {
enum ER14DamageLimb : int { eDLNonSpecific = 0, eDLHead = 1, eDLLeftArm = 2, eDLRightArm = 3, eDLBody = 4, eR14DamageLimbCount = 5 };
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
static ::NRadEngine::CSymbol64 kR14DamageTypeNames[] = {
    RAD_SYM("creep"),
    RAD_SYM("spore"),
    RAD_SYM("radiation"),
    RAD_SYM("explosive radiation - cyst"),
    RAD_SYM("impact at high velocity"),
    RAD_SYM("crushing"),
    RAD_SYM("laser"),
    RAD_SYM("leaving safe boundaries"),
    RAD_SYM("suicide by cutter"),
    RAD_SYM("fury thruster"),
    RAD_SYM("scripting"),
    RAD_SYM("electrical"),
    RAD_SYM("emp"),
};
static ::NRadEngine::CSymbol64 kR14DamageLimbNames[] = {
    RAD_SYM("non-specific"),
    RAD_SYM("head"),
    RAD_SYM("left arm"),
    RAD_SYM("right arm"),
    RAD_SYM("entire body"),
};
}}
