#pragma once

namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { namespace NRadGame {
struct SR14DangerUtils {
public:
    enum ER14BioDanger : unsigned int { eBDNoDanger = 0, eBDInactiveCreep = 1024, eBDInactiveCyst = 2048, eBDActiveCreep = 1048576, eBDActiveCyst = 2097152, eBDInactive = 3072, eBDActive = 3145728 };
    static unsigned int ActiveDanger(::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger);
    static unsigned int InactiveDanger(::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger);
    static unsigned int AsDangerousAs(::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger, ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger);
    static ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger Max(::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger, ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger);
    static ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger QueryDanger(const ::NRadEngine::NRadGame::SMeshHit &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DangerUtils) == 1, "sizeof NRadEngine::NRadGame::SR14DangerUtils");

namespace NRadEngine { namespace NRadGame {
inline SR14DangerUtils::ER14BioDanger operator|(SR14DangerUtils::ER14BioDanger a, SR14DangerUtils::ER14BioDanger b) { return static_cast<SR14DangerUtils::ER14BioDanger>(static_cast<unsigned int>(a) | static_cast<unsigned int>(b)); }
inline SR14DangerUtils::ER14BioDanger operator^(SR14DangerUtils::ER14BioDanger a, SR14DangerUtils::ER14BioDanger b) { return static_cast<SR14DangerUtils::ER14BioDanger>(static_cast<unsigned int>(a) ^ static_cast<unsigned int>(b)); }
inline SR14DangerUtils::ER14BioDanger operator&(SR14DangerUtils::ER14BioDanger a, SR14DangerUtils::ER14BioDanger b) { return static_cast<SR14DangerUtils::ER14BioDanger>(static_cast<unsigned int>(a) & static_cast<unsigned int>(b)); }
inline unsigned int SR14DangerUtils::AsDangerousAs(ER14BioDanger a, ER14BioDanger b) { return a > eBDNoDanger && a * 3 >= b; }
inline unsigned int SR14DangerUtils::ActiveDanger(ER14BioDanger danger) { return danger & eBDActive; }
}}

namespace NRadEngine { namespace NRadGame {
inline SR14DangerUtils::ER14BioDanger SR14DangerUtils::Max(ER14BioDanger a, ER14BioDanger b) { return a < b ? b : a; }
}}
