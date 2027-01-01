#pragma once

#include "engine/libs/game/cgamestats.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetMatchStats; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetMatchStats : public ::NRadEngine::CGameStats {
    ::NRadEngine::CGameStats::SRec Score_{*this, "Score", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ScoreKey();
    int Score() const;
    void SetScore(int);
    void ResetScore();
    void AccumulateScore(int v) { Score_.Accumulate(v); }
    unsigned int ScoreCount() const;
    void SetScoreCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Stuns_{*this, "Stuns", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 StunsKey();
    int Stuns() const;
    void SetStuns(int);
    void ResetStuns();
    void AccumulateStuns(int v) { Stuns_.Accumulate(v); }
    unsigned int StunsCount() const;
    void SetStunsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Blocks_{*this, "Blocks", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 BlocksKey();
    int Blocks() const;
    void SetBlocks(int);
    void ResetBlocks();
    void AccumulateBlocks(int);
    unsigned int BlocksCount() const;
    void SetBlocksCount(unsigned int);
    ::NRadEngine::CGameStats::SRec PunchesReceived_{*this, "PunchesReceived", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PunchesReceivedKey();
    int PunchesReceived() const;
    void SetPunchesReceived(int);
    void ResetPunchesReceived();
    void AccumulatePunchesReceived(int);
    unsigned int PunchesReceivedCount() const;
    void SetPunchesReceivedCount(unsigned int);
    ::NRadEngine::CGameStats::SRec OnePointGoals_{*this, "OnePointGoals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 OnePointGoalsKey();
    int OnePointGoals() const;
    void SetOnePointGoals(int);
    void ResetOnePointGoals();
    void AccumulateOnePointGoals(int);
    unsigned int OnePointGoalsCount() const;
    void SetOnePointGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec TwoPointGoals_{*this, "TwoPointGoals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 TwoPointGoalsKey();
    int TwoPointGoals() const;
    void SetTwoPointGoals(int);
    void ResetTwoPointGoals();
    void AccumulateTwoPointGoals(int);
    unsigned int TwoPointGoalsCount() const;
    void SetTwoPointGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ThreePointGoals_{*this, "ThreePointGoals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ThreePointGoalsKey();
    int ThreePointGoals() const;
    void SetThreePointGoals(int);
    void ResetThreePointGoals();
    void AccumulateThreePointGoals(int v) { ThreePointGoals_.Accumulate(v); }
    unsigned int ThreePointGoalsCount() const;
    void SetThreePointGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Points_{*this, "Points", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PointsKey();
    int Points() const;
    void SetPoints(int);
    void ResetPoints();
    void AccumulatePoints(int v) { Points_.Accumulate(v); }
    unsigned int PointsCount() const;
    void SetPointsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Goals_{*this, "Goals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 GoalsKey();
    int Goals() const;
    void SetGoals(int);
    void ResetGoals();
    void AccumulateGoals(int v) { Goals_.Accumulate(v); }
    unsigned int GoalsCount() const;
    void SetGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec BounceGoals_{*this, "BounceGoals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 BounceGoalsKey();
    int BounceGoals() const;
    void SetBounceGoals(int);
    void ResetBounceGoals();
    void AccumulateBounceGoals(int v) { BounceGoals_.Accumulate(v); }
    unsigned int BounceGoalsCount() const;
    void SetBounceGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Steals_{*this, "Steals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 StealsKey();
    int Steals() const;
    void SetSteals(int);
    void ResetSteals();
    void AccumulateSteals(int v) { Steals_.Accumulate(v); }
    unsigned int StealsCount() const;
    void SetStealsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Assists_{*this, "Assists", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 AssistsKey();
    int Assists() const;
    void SetAssists(int);
    void ResetAssists();
    void AccumulateAssists(int v) { Assists_.Accumulate(v); }
    unsigned int AssistsCount() const;
    void SetAssistsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Saves_{*this, "Saves", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 SavesKey();
    int Saves() const;
    void SetSaves(int);
    void ResetSaves();
    void AccumulateSaves(int v) { Saves_.Accumulate(v); }
    unsigned int SavesCount() const;
    void SetSavesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec JoustsWon_{*this, "JoustsWon", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 JoustsWonKey();
    int JoustsWon() const;
    void SetJoustsWon(int);
    void ResetJoustsWon();
    void AccumulateJoustsWon(int v) { JoustsWon_.Accumulate(v); }
    unsigned int JoustsWonCount() const;
    void SetJoustsWonCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ShotsOnGoal_{*this, "ShotsOnGoal", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ShotsOnGoalKey();
    int ShotsOnGoal() const;
    void SetShotsOnGoal(int);
    void ResetShotsOnGoal();
    void AccumulateShotsOnGoal(int v) { ShotsOnGoal_.Accumulate(v); }
    unsigned int ShotsOnGoalCount() const;
    void SetShotsOnGoalCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ShotsOnGoalAgainst_{*this, "ShotsOnGoalAgainst", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ShotsOnGoalAgainstKey();
    int ShotsOnGoalAgainst() const;
    void SetShotsOnGoalAgainst(int);
    void ResetShotsOnGoalAgainst();
    void AccumulateShotsOnGoalAgainst(int v) { ShotsOnGoalAgainst_.Accumulate(v); }
    unsigned int ShotsOnGoalAgainstCount() const;
    void SetShotsOnGoalAgainstCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Passes_{*this, "Passes", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PassesKey();
    int Passes() const;
    void SetPasses(int);
    void ResetPasses();
    void AccumulatePasses(int v) { Passes_.Accumulate(v); }
    unsigned int PassesCount() const;
    void SetPassesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Catches_{*this, "Catches", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 CatchesKey();
    int Catches() const;
    void SetCatches(int);
    void ResetCatches();
    void AccumulateCatches(int v) { Catches_.Accumulate(v); }
    unsigned int CatchesCount() const;
    void SetCatchesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Clears_{*this, "Clears", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ClearsKey();
    int Clears() const;
    void SetClears(int);
    void ResetClears();
    void AccumulateClears(int v) { Clears_.Accumulate(v); }
    unsigned int ClearsCount() const;
    void SetClearsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Interceptions_{*this, "Interceptions", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 InterceptionsKey();
    int Interceptions() const;
    void SetInterceptions(int);
    void ResetInterceptions();
    void AccumulateInterceptions(int v) { Interceptions_.Accumulate(v); }
    unsigned int InterceptionsCount() const;
    void SetInterceptionsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HatTricks_{*this, "HatTricks", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 HatTricksKey();
    int HatTricks() const;
    void SetHatTricks(int);
    void ResetHatTricks();
    void AccumulateHatTricks(int v) { HatTricks_.Accumulate(v); }
    unsigned int HatTricksCount() const;
    void SetHatTricksCount(unsigned int);
    ::NRadEngine::CGameStats::SRec PossessionTime_{*this, "PossessionTime", eReal, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PossessionTimeKey();
    float PossessionTime() const;
    void SetPossessionTime(float);
    void ResetPossessionTime();
    void AccumulatePossessionTime(float);
    unsigned int PossessionTimeCount() const;
    void SetPossessionTimeCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestSpeed_{*this, "HighestSpeed", eReal, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestSpeedKey();
    float HighestSpeed() const;
    void SetHighestSpeed(float);
    void ResetHighestSpeed();
    void AccumulateHighestSpeed(float);
    unsigned int HighestSpeedCount() const;
    void SetHighestSpeedCount(unsigned int);
    ::NRadEngine::CGameStats::SRec LongestPossession_{*this, "LongestPossession", eReal, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 LongestPossessionKey();
    float LongestPossession() const;
    void SetLongestPossession(float);
    void ResetLongestPossession();
    void AccumulateLongestPossession(float);
    unsigned int LongestPossessionCount() const;
    void SetLongestPossessionCount(unsigned int);
    ::NRadEngine::NRadGame::SR14NetMatchStats & operator=(const ::NRadEngine::NRadGame::SR14NetMatchStats &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetMatchStats) == 1136, "sizeof NRadEngine::NRadGame::SR14NetMatchStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Score_) == 176, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Score_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Stuns_) == 216, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Stuns_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Blocks_) == 256, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Blocks_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, PunchesReceived_) == 296, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::PunchesReceived_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, OnePointGoals_) == 336, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::OnePointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, TwoPointGoals_) == 376, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::TwoPointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, ThreePointGoals_) == 416, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::ThreePointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Points_) == 456, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Points_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Goals_) == 496, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Goals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, BounceGoals_) == 536, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::BounceGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Steals_) == 576, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Steals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Assists_) == 616, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Assists_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Saves_) == 656, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Saves_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, JoustsWon_) == 696, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::JoustsWon_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, ShotsOnGoal_) == 736, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::ShotsOnGoal_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, ShotsOnGoalAgainst_) == 776, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::ShotsOnGoalAgainst_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Passes_) == 816, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Passes_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Catches_) == 856, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Catches_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Clears_) == 896, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Clears_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, Interceptions_) == 936, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::Interceptions_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, HatTricks_) == 976, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::HatTricks_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, PossessionTime_) == 1016, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::PossessionTime_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, HighestSpeed_) == 1056, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::HighestSpeed_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchStats, LongestPossession_) == 1096, "offsetof NRadEngine::NRadGame::SR14NetMatchStats::LongestPossession_");

inline int NRadEngine::NRadGame::SR14NetMatchStats::Goals() const { return Goals_.Int(); }

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14NetMatchStats::AccumulateBlocks(int v) { Blocks_.Accumulate(v); }
inline void SR14NetMatchStats::AccumulateTwoPointGoals(int v) { TwoPointGoals_.Accumulate(v); }
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14NetMatchStats::AccumulateOnePointGoals(int v) { OnePointGoals_.Accumulate(v); }
inline void SR14NetMatchStats::AccumulatePunchesReceived(int v) { PunchesReceived_.Accumulate(v); }
}}

namespace NRadEngine { namespace NRadGame {
}}

inline void NRadEngine::NRadGame::SR14NetMatchStats::AccumulateHighestSpeed(float a0) { HighestSpeed_.Accumulate(a0); }
inline void NRadEngine::NRadGame::SR14NetMatchStats::AccumulateLongestPossession(float a0) { LongestPossession_.Accumulate(a0); }
inline void NRadEngine::NRadGame::SR14NetMatchStats::AccumulatePossessionTime(float a0) { PossessionTime_.Accumulate(a0); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Assists() const { return Assists_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Blocks() const { return Blocks_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::BounceGoals() const { return BounceGoals_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Catches() const { return Catches_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Clears() const { return Clears_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::HatTricks() const { return HatTricks_.Int(); }
inline float NRadEngine::NRadGame::SR14NetMatchStats::HighestSpeed() const { return HighestSpeed_.Real(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Interceptions() const { return Interceptions_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::JoustsWon() const { return JoustsWon_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::OnePointGoals() const { return OnePointGoals_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Passes() const { return Passes_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Points() const { return Points_.Int(); }
inline float NRadEngine::NRadGame::SR14NetMatchStats::PossessionTime() const { return PossessionTime_.Real(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::PunchesReceived() const { return PunchesReceived_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Saves() const { return Saves_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Score() const { return Score_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::ShotsOnGoal() const { return ShotsOnGoal_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::ShotsOnGoalAgainst() const { return ShotsOnGoalAgainst_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Steals() const { return Steals_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::Stuns() const { return Stuns_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::ThreePointGoals() const { return ThreePointGoals_.Int(); }
inline int NRadEngine::NRadGame::SR14NetMatchStats::TwoPointGoals() const { return TwoPointGoals_.Int(); }
