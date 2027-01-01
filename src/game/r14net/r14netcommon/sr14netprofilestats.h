#pragma once

#include "engine/libs/game/cgamestats.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetProfileStats; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetProfileStats : public ::NRadEngine::CGameStats {
    ::NRadEngine::CGameStats::SRec Level_{*this, "Level", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 LevelKey();
    int Level() const
    {
        return Level_.Int();
    }
    void SetLevel(int);
    void ResetLevel();
    void AccumulateLevel(int v) { Level_.Accumulate(v); }
    unsigned int LevelCount() const;
    void SetLevelCount(unsigned int);
    ::NRadEngine::CGameStats::SRec XP_{*this, "XP", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 XPKey();
    int XP() const
    {
        return XP_.Int();
    }
    void SetXP(int);
    void ResetXP();
    void AccumulateXP(int v) { XP_.Accumulate(v); }
    unsigned int XPCount() const;
    void SetXPCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaGamesPlayed_{*this, "ArenaGamesPlayed", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ArenaGamesPlayedKey();
    int ArenaGamesPlayed() const;
    void SetArenaGamesPlayed(int);
    void ResetArenaGamesPlayed();
    void AccumulateArenaGamesPlayed(int v) { ArenaGamesPlayed_.Accumulate(v); }
    unsigned int ArenaGamesPlayedCount() const;
    void SetArenaGamesPlayedCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaWins_{*this, "ArenaWins", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ArenaWinsKey();
    int ArenaWins() const;
    void SetArenaWins(int);
    void ResetArenaWins();
    void AccumulateArenaWins(int v) { ArenaWins_.Accumulate(v); }
    unsigned int ArenaWinsCount() const;
    void SetArenaWinsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaLosses_{*this, "ArenaLosses", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ArenaLossesKey();
    int ArenaLosses() const;
    void SetArenaLosses(int);
    void ResetArenaLosses();
    void AccumulateArenaLosses(int v) { ArenaLosses_.Accumulate(v); }
    unsigned int ArenaLossesCount() const;
    void SetArenaLossesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaTies_{*this, "ArenaTies", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ArenaTiesKey();
    int ArenaTies() const;
    void SetArenaTies(int);
    void ResetArenaTies();
    void AccumulateArenaTies(int v) { ArenaTies_.Accumulate(v); }
    unsigned int ArenaTiesCount() const;
    void SetArenaTiesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaWinPercentage_{*this, "ArenaWinPercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 ArenaWinPercentageKey();
    float ArenaWinPercentage() const;
    void SetArenaWinPercentage(float);
    void ResetArenaWinPercentage();
    void AccumulateArenaWinPercentage(float);
    unsigned int ArenaWinPercentageCount() const;
    void SetArenaWinPercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec GoalsPerGame_{*this, "GoalsPerGame", eInt, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 GoalsPerGameKey();
    int GoalsPerGame() const;
    void SetGoalsPerGame(int);
    void ResetGoalsPerGame();
    void AccumulateGoalsPerGame(int);
    unsigned int GoalsPerGameCount() const;
    void SetGoalsPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec SavesPerGame_{*this, "SavesPerGame", eInt, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 SavesPerGameKey();
    int SavesPerGame() const;
    void SetSavesPerGame(int);
    void ResetSavesPerGame();
    void AccumulateSavesPerGame(int);
    unsigned int SavesPerGameCount() const;
    void SetSavesPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec AssistsPerGame_{*this, "AssistsPerGame", eInt, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 AssistsPerGameKey();
    int AssistsPerGame() const;
    void SetAssistsPerGame(int);
    void ResetAssistsPerGame();
    void AccumulateAssistsPerGame(int);
    unsigned int AssistsPerGameCount() const;
    void SetAssistsPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec StunsPerGame_{*this, "StunsPerGame", eInt, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 StunsPerGameKey();
    int StunsPerGame() const;
    void SetStunsPerGame(int);
    void ResetStunsPerGame();
    void AccumulateStunsPerGame(int);
    unsigned int StunsPerGameCount() const;
    void SetStunsPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Points_{*this, "Points", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PointsKey();
    int Points() const;
    void SetPoints(int);
    void ResetPoints();
    void AccumulatePoints(int);
    unsigned int PointsCount() const;
    void SetPointsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Goals_{*this, "Goals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 GoalsKey();
    int Goals() const;
    void SetGoals(int);
    void ResetGoals();
    void AccumulateGoals(int);
    unsigned int GoalsCount() const;
    void SetGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Stuns_{*this, "Stuns", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 StunsKey();
    int Stuns() const;
    void SetStuns(int);
    void ResetStuns();
    void AccumulateStuns(int);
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
    ::NRadEngine::CGameStats::SRec Assists_{*this, "Assists", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 AssistsKey();
    int Assists() const;
    void SetAssists(int);
    void ResetAssists();
    void AccumulateAssists(int);
    unsigned int AssistsCount() const;
    void SetAssistsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Saves_{*this, "Saves", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 SavesKey();
    int Saves() const;
    void SetSaves(int);
    void ResetSaves();
    void AccumulateSaves(int);
    unsigned int SavesCount() const;
    void SetSavesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Interceptions_{*this, "Interceptions", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 InterceptionsKey();
    int Interceptions() const;
    void SetInterceptions(int);
    void ResetInterceptions();
    void AccumulateInterceptions(int);
    unsigned int InterceptionsCount() const;
    void SetInterceptionsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Steals_{*this, "Steals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 StealsKey();
    int Steals() const;
    void SetSteals(int);
    void ResetSteals();
    void AccumulateSteals(int);
    unsigned int StealsCount() const;
    void SetStealsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec JoustsWon_{*this, "JoustsWon", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 JoustsWonKey();
    int JoustsWon() const;
    void SetJoustsWon(int);
    void ResetJoustsWon();
    void AccumulateJoustsWon(int);
    unsigned int JoustsWonCount() const;
    void SetJoustsWonCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Catches_{*this, "Catches", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 CatchesKey();
    int Catches() const;
    void SetCatches(int);
    void ResetCatches();
    void AccumulateCatches(int);
    unsigned int CatchesCount() const;
    void SetCatchesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Passes_{*this, "Passes", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PassesKey();
    int Passes() const;
    void SetPasses(int);
    void ResetPasses();
    void AccumulatePasses(int);
    unsigned int PassesCount() const;
    void SetPassesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec Clears_{*this, "Clears", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ClearsKey();
    int Clears() const;
    void SetClears(int);
    void ResetClears();
    void AccumulateClears(int);
    unsigned int ClearsCount() const;
    void SetClearsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec BounceGoals_{*this, "BounceGoals", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 BounceGoalsKey();
    int BounceGoals() const;
    void SetBounceGoals(int);
    void ResetBounceGoals();
    void AccumulateBounceGoals(int);
    unsigned int BounceGoalsCount() const;
    void SetBounceGoalsCount(unsigned int);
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
    void AccumulateThreePointGoals(int);
    unsigned int ThreePointGoalsCount() const;
    void SetThreePointGoalsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ShotsOnGoal_{*this, "ShotsOnGoal", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ShotsOnGoalKey();
    int ShotsOnGoal() const;
    void SetShotsOnGoal(int);
    void ResetShotsOnGoal();
    void AccumulateShotsOnGoal(int);
    unsigned int ShotsOnGoalCount() const;
    void SetShotsOnGoalCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ShotsOnGoalAgainst_{*this, "ShotsOnGoalAgainst", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ShotsOnGoalAgainstKey();
    int ShotsOnGoalAgainst() const;
    void SetShotsOnGoalAgainst(int);
    void ResetShotsOnGoalAgainst();
    void AccumulateShotsOnGoalAgainst(int);
    unsigned int ShotsOnGoalAgainstCount() const;
    void SetShotsOnGoalAgainstCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestPoints_{*this, "HighestPoints", eInt, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestPointsKey();
    int HighestPoints() const;
    void SetHighestPoints(int);
    void ResetHighestPoints();
    void AccumulateHighestPoints(int);
    unsigned int HighestPointsCount() const;
    void SetHighestPointsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestSaves_{*this, "HighestSaves", eInt, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestSavesKey();
    int HighestSaves() const;
    void SetHighestSaves(int);
    void ResetHighestSaves();
    void AccumulateHighestSaves(int);
    unsigned int HighestSavesCount() const;
    void SetHighestSavesCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestStuns_{*this, "HighestStuns", eInt, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestStunsKey();
    int HighestStuns() const;
    void SetHighestStuns(int);
    void ResetHighestStuns();
    void AccumulateHighestStuns(int);
    unsigned int HighestStunsCount() const;
    void SetHighestStunsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec GoalScorePercentage_{*this, "GoalScorePercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 GoalScorePercentageKey();
    float GoalScorePercentage() const;
    void SetGoalScorePercentage(float);
    void ResetGoalScorePercentage();
    void AccumulateGoalScorePercentage(float);
    unsigned int GoalScorePercentageCount() const;
    void SetGoalScorePercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec GoalSavePercentage_{*this, "GoalSavePercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 GoalSavePercentageKey();
    float GoalSavePercentage() const;
    void SetGoalSavePercentage(float);
    void ResetGoalSavePercentage();
    void AccumulateGoalSavePercentage(float);
    unsigned int GoalSavePercentageCount() const;
    void SetGoalSavePercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec StunPercentage_{*this, "StunPercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 StunPercentageKey();
    float StunPercentage() const;
    void SetStunPercentage(float);
    void ResetStunPercentage();
    void AccumulateStunPercentage(float);
    unsigned int StunPercentageCount() const;
    void SetStunPercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec BlockPercentage_{*this, "BlockPercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 BlockPercentageKey();
    float BlockPercentage() const;
    void SetBlockPercentage(float);
    void ResetBlockPercentage();
    void AccumulateBlockPercentage(float);
    unsigned int BlockPercentageCount() const;
    void SetBlockPercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec PossessionTime_{*this, "PossessionTime", eReal, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 PossessionTimeKey();
    float PossessionTime() const;
    void SetPossessionTime(float);
    void ResetPossessionTime();
    void AccumulatePossessionTime(float);
    unsigned int PossessionTimeCount() const;
    void SetPossessionTimeCount(unsigned int);
    ::NRadEngine::CGameStats::SRec AveragePossessionTimePerGame_{*this, "AveragePossessionTimePerGame", eReal, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 AveragePossessionTimePerGameKey();
    float AveragePossessionTimePerGame() const;
    void SetAveragePossessionTimePerGame(float);
    void ResetAveragePossessionTimePerGame();
    void AccumulateAveragePossessionTimePerGame(float);
    unsigned int AveragePossessionTimePerGameCount() const;
    void SetAveragePossessionTimePerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec AverageTopSpeedPerGame_{*this, "AverageTopSpeedPerGame", eReal, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 AverageTopSpeedPerGameKey();
    float AverageTopSpeedPerGame() const;
    void SetAverageTopSpeedPerGame(float);
    void ResetAverageTopSpeedPerGame();
    void AccumulateAverageTopSpeedPerGame(float);
    unsigned int AverageTopSpeedPerGameCount() const;
    void SetAverageTopSpeedPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec AveragePointsPerGame_{*this, "AveragePointsPerGame", eInt, ::NRadEngine::CGameStats::SRec::eAvg};
    ::NRadEngine::CSymbol64 AveragePointsPerGameKey();
    int AveragePointsPerGame() const;
    void SetAveragePointsPerGame(int);
    void ResetAveragePointsPerGame();
    void AccumulateAveragePointsPerGame(int);
    unsigned int AveragePointsPerGameCount() const;
    void SetAveragePointsPerGameCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HatTricks_{*this, "HatTricks", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 HatTricksKey();
    int HatTricks() const;
    void SetHatTricks(int);
    void ResetHatTricks();
    void AccumulateHatTricks(int);
    unsigned int HatTricksCount() const;
    void SetHatTricksCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaMVPs_{*this, "ArenaMVPs", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 ArenaMVPsKey();
    int ArenaMVPs() const;
    void SetArenaMVPs(int);
    void ResetArenaMVPs();
    void AccumulateArenaMVPs(int v) { ArenaMVPs_.Accumulate(v); }
    unsigned int ArenaMVPsCount() const;
    void SetArenaMVPsCount(unsigned int);
    ::NRadEngine::CGameStats::SRec ArenaMVPPercentage_{*this, "ArenaMVPPercentage", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 ArenaMVPPercentageKey();
    float ArenaMVPPercentage() const;
    void SetArenaMVPPercentage(float);
    void ResetArenaMVPPercentage();
    void AccumulateArenaMVPPercentage(float);
    unsigned int ArenaMVPPercentageCount() const;
    void SetArenaMVPPercentageCount(unsigned int);
    ::NRadEngine::CGameStats::SRec CurrentArenaWinStreak_{*this, "CurrentArenaWinStreak", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 CurrentArenaWinStreakKey();
    int CurrentArenaWinStreak() const;
    void SetCurrentArenaWinStreak(int);
    void ResetCurrentArenaWinStreak();
    void AccumulateCurrentArenaWinStreak(int);
    unsigned int CurrentArenaWinStreakCount() const;
    void SetCurrentArenaWinStreakCount(unsigned int);
    ::NRadEngine::CGameStats::SRec CurrentArenaMVPStreak_{*this, "CurrentArenaMVPStreak", eInt, ::NRadEngine::CGameStats::SRec::eAdd};
    ::NRadEngine::CSymbol64 CurrentArenaMVPStreakKey();
    int CurrentArenaMVPStreak() const;
    void SetCurrentArenaMVPStreak(int);
    void ResetCurrentArenaMVPStreak();
    void AccumulateCurrentArenaMVPStreak(int);
    unsigned int CurrentArenaMVPStreakCount() const;
    void SetCurrentArenaMVPStreakCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestArenaWinStreak_{*this, "HighestArenaWinStreak", eInt, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestArenaWinStreakKey();
    int HighestArenaWinStreak() const;
    void SetHighestArenaWinStreak(int);
    void ResetHighestArenaWinStreak();
    void AccumulateHighestArenaWinStreak(int);
    unsigned int HighestArenaWinStreakCount() const;
    void SetHighestArenaWinStreakCount(unsigned int);
    ::NRadEngine::CGameStats::SRec HighestArenaMVPStreak_{*this, "HighestArenaMVPStreak", eInt, ::NRadEngine::CGameStats::SRec::eMax};
    ::NRadEngine::CSymbol64 HighestArenaMVPStreakKey();
    int HighestArenaMVPStreak() const;
    void SetHighestArenaMVPStreak(int);
    void ResetHighestArenaMVPStreak();
    void AccumulateHighestArenaMVPStreak(int);
    unsigned int HighestArenaMVPStreakCount() const;
    void SetHighestArenaMVPStreakCount(unsigned int);
    ::NRadEngine::CGameStats::SRec SkillRating_{*this, "SkillRating", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 SkillRatingKey();
    float SkillRating() const;
    void SetSkillRating(float);
    void ResetSkillRating();
    void AccumulateSkillRating(float);
    unsigned int SkillRatingCount() const;
    void SetSkillRatingCount(unsigned int);
    ::NRadEngine::CGameStats::SRec SkillDeviation_{*this, "SkillDeviation", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 SkillDeviationKey();
    float SkillDeviation() const;
    void SetSkillDeviation(float);
    void ResetSkillDeviation();
    void AccumulateSkillDeviation(float);
    unsigned int SkillDeviationCount() const;
    void SetSkillDeviationCount(unsigned int);
    ::NRadEngine::CGameStats::SRec SkillVolatility_{*this, "SkillVolatility", eReal, ::NRadEngine::CGameStats::SRec::eRep};
    ::NRadEngine::CSymbol64 SkillVolatilityKey();
    float SkillVolatility() const;
    void SetSkillVolatility(float);
    void ResetSkillVolatility();
    void AccumulateSkillVolatility(float);
    unsigned int SkillVolatilityCount() const;
    void SetSkillVolatilityCount(unsigned int);
    ::NRadEngine::NRadGame::SR14NetProfileStats & operator=(const ::NRadEngine::NRadGame::SR14NetProfileStats &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetProfileStats) == 2216, "sizeof NRadEngine::NRadGame::SR14NetProfileStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Level_) == 176, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Level_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, XP_) == 216, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::XP_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaGamesPlayed_) == 256, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaGamesPlayed_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaWins_) == 296, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaWins_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaLosses_) == 336, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaLosses_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaTies_) == 376, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaTies_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaWinPercentage_) == 416, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaWinPercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, GoalsPerGame_) == 456, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::GoalsPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, SavesPerGame_) == 496, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::SavesPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, AssistsPerGame_) == 536, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::AssistsPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, StunsPerGame_) == 576, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::StunsPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Points_) == 616, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Points_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Goals_) == 656, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Goals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Stuns_) == 696, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Stuns_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Blocks_) == 736, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Blocks_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, PunchesReceived_) == 776, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::PunchesReceived_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Assists_) == 816, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Assists_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Saves_) == 856, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Saves_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Interceptions_) == 896, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Interceptions_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Steals_) == 936, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Steals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, JoustsWon_) == 976, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::JoustsWon_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Catches_) == 1016, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Catches_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Passes_) == 1056, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Passes_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, Clears_) == 1096, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::Clears_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, BounceGoals_) == 1136, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::BounceGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, OnePointGoals_) == 1176, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::OnePointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, TwoPointGoals_) == 1216, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::TwoPointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ThreePointGoals_) == 1256, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ThreePointGoals_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ShotsOnGoal_) == 1296, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ShotsOnGoal_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ShotsOnGoalAgainst_) == 1336, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ShotsOnGoalAgainst_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HighestPoints_) == 1376, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HighestPoints_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HighestSaves_) == 1416, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HighestSaves_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HighestStuns_) == 1456, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HighestStuns_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, GoalScorePercentage_) == 1496, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::GoalScorePercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, GoalSavePercentage_) == 1536, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::GoalSavePercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, StunPercentage_) == 1576, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::StunPercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, BlockPercentage_) == 1616, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::BlockPercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, PossessionTime_) == 1656, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::PossessionTime_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, AveragePossessionTimePerGame_) == 1696, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::AveragePossessionTimePerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, AverageTopSpeedPerGame_) == 1736, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::AverageTopSpeedPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, AveragePointsPerGame_) == 1776, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::AveragePointsPerGame_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HatTricks_) == 1816, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HatTricks_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaMVPs_) == 1856, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaMVPs_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, ArenaMVPPercentage_) == 1896, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::ArenaMVPPercentage_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, CurrentArenaWinStreak_) == 1936, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::CurrentArenaWinStreak_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, CurrentArenaMVPStreak_) == 1976, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::CurrentArenaMVPStreak_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HighestArenaWinStreak_) == 2016, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HighestArenaWinStreak_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, HighestArenaMVPStreak_) == 2056, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::HighestArenaMVPStreak_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, SkillRating_) == 2096, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::SkillRating_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, SkillDeviation_) == 2136, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::SkillDeviation_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProfileStats, SkillVolatility_) == 2176, "offsetof NRadEngine::NRadGame::SR14NetProfileStats::SkillVolatility_");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetProfileStats &SR14NetProfileStats::operator=(const SR14NetProfileStats &other) {
    CGameStats::operator=(other);
    return *this;
}
}}

inline int NRadEngine::NRadGame::SR14NetProfileStats::ArenaGamesPlayed() const { return ArenaGamesPlayed_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::ArenaMVPs() const { return ArenaMVPs_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::ArenaWins() const { return ArenaWins_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::Blocks() const { return Blocks_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::CurrentArenaMVPStreak() const { return CurrentArenaMVPStreak_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::CurrentArenaWinStreak() const { return CurrentArenaWinStreak_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::Goals() const { return Goals_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::PunchesReceived() const { return PunchesReceived_.Int(); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::ResetCurrentArenaMVPStreak() { CurrentArenaMVPStreak_.Reset(); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::ResetCurrentArenaWinStreak() { CurrentArenaWinStreak_.Reset(); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::ResetXP() { XP_.Reset(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::Saves() const { return Saves_.Int(); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetArenaMVPPercentage(float a0) { ArenaMVPPercentage_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetArenaWinPercentage(float a0) { ArenaWinPercentage_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetAssists(int a0) { Assists_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetAssistsPerGame(int a0) { AssistsPerGame_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetAveragePointsPerGame(int a0) { AveragePointsPerGame_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetAveragePossessionTimePerGame(float a0) { AveragePossessionTimePerGame_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetAverageTopSpeedPerGame(float a0) { AverageTopSpeedPerGame_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetBlockPercentage(float a0) { BlockPercentage_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetBlocks(int a0) { Blocks_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetBounceGoals(int a0) { BounceGoals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetCatches(int a0) { Catches_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetClears(int a0) { Clears_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetCurrentArenaMVPStreak(int a0) { CurrentArenaMVPStreak_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetCurrentArenaWinStreak(int a0) { CurrentArenaWinStreak_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetGoalSavePercentage(float a0) { GoalSavePercentage_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetGoalScorePercentage(float a0) { GoalScorePercentage_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetGoals(int a0) { Goals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetGoalsPerGame(int a0) { GoalsPerGame_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHatTricks(int a0) { HatTricks_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHighestArenaMVPStreak(int a0) { HighestArenaMVPStreak_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHighestArenaWinStreak(int a0) { HighestArenaWinStreak_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHighestPoints(int a0) { HighestPoints_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHighestSaves(int a0) { HighestSaves_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetHighestStuns(int a0) { HighestStuns_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetInterceptions(int a0) { Interceptions_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetJoustsWon(int a0) { JoustsWon_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetOnePointGoals(int a0) { OnePointGoals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetPasses(int a0) { Passes_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetPoints(int a0) { Points_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetPossessionTime(float a0) { PossessionTime_.SetReal(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetPunchesReceived(int a0) { PunchesReceived_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetSaves(int a0) { Saves_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetSavesPerGame(int a0) { SavesPerGame_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetShotsOnGoal(int a0) { ShotsOnGoal_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetShotsOnGoalAgainst(int a0) { ShotsOnGoalAgainst_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetSteals(int a0) { Steals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetStuns(int a0) { Stuns_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetStunsPerGame(int a0) { StunsPerGame_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetThreePointGoals(int a0) { ThreePointGoals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetTwoPointGoals(int a0) { TwoPointGoals_.SetInt(a0); }
inline void NRadEngine::NRadGame::SR14NetProfileStats::SetXP(int a0) { XP_.SetInt(a0); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::ShotsOnGoal() const { return ShotsOnGoal_.Int(); }
inline int NRadEngine::NRadGame::SR14NetProfileStats::ShotsOnGoalAgainst() const { return ShotsOnGoalAgainst_.Int(); }
