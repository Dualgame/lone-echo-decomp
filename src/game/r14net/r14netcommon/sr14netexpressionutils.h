#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameInfo {
public:
    ::NRadEngine::CSymbol64 matchgametype = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 matchlevel = ::NRadEngine::kEmptySymbol;
    unsigned short lastscoreteam = 0;
    unsigned short lastscorepoints = 0;
    unsigned short lastgoaltype = 0;
    unsigned short blueteamcount = 0;
    unsigned short orangeteamcount = 0;
    unsigned short maxteamsize = 5;
    unsigned short maxspectators = 14;
    unsigned short numberofusers = 0;
    bool initialized = false;
    bool isserver = false;
    bool isdedicatedserver = false;
    bool ingame = false;
    bool loggedin = false;
    bool nonetwork = false;
    bool porterror = false;
    bool serviceunavailable = false;
    bool loginfailed = false;
    bool haslobby = false;
    bool serveravailable = true;
    bool matchisprivate = false;
    ::NRadEngine::CFixedStringT<64> servermsg = "";
    ::NRadEngine::CFixedStringT<64> uierrmsg = "";
    ::NRadEngine::CFixedStringT<64> lastpersontoscore = "";
    ::NRadEngine::CFixedStringT<64> assistplayername = "";
    float discspeed = 0.0f;
    float distancethrown = 0.0f;
    float goaltime = 0.0f;
    ::NRadEngine::CSymbol64 lastpersontoscoreuserid = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 assistplayernameuserid = ::NRadEngine::kEmptySymbol;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameInfo) == 328, "sizeof NRadEngine::NRadGame::SR14NetGameInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, matchgametype) == 0, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::matchgametype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, matchlevel) == 8, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::matchlevel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, lastscoreteam) == 16, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::lastscoreteam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, lastscorepoints) == 18, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::lastscorepoints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, lastgoaltype) == 20, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::lastgoaltype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, blueteamcount) == 22, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::blueteamcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, orangeteamcount) == 24, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::orangeteamcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, maxteamsize) == 26, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::maxteamsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, maxspectators) == 28, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::maxspectators");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, numberofusers) == 30, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::numberofusers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, initialized) == 32, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::initialized");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, isserver) == 33, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::isserver");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, isdedicatedserver) == 34, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::isdedicatedserver");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, ingame) == 35, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::ingame");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, loggedin) == 36, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::loggedin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, nonetwork) == 37, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::nonetwork");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, porterror) == 38, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::porterror");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, serviceunavailable) == 39, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::serviceunavailable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, loginfailed) == 40, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::loginfailed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, haslobby) == 41, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::haslobby");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, serveravailable) == 42, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::serveravailable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, matchisprivate) == 43, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::matchisprivate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, servermsg) == 44, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::servermsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, uierrmsg) == 108, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::uierrmsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, lastpersontoscore) == 172, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::lastpersontoscore");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, assistplayername) == 236, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::assistplayername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, discspeed) == 300, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::discspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, distancethrown) == 304, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::distancethrown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, goaltime) == 308, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::goaltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, lastpersontoscoreuserid) == 312, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::lastpersontoscoreuserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameInfo, assistplayernameuserid) == 320, "offsetof NRadEngine::NRadGame::SR14NetGameInfo::assistplayernameuserid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserInfo {
public:
    ::NRadEngine::CFixedStringT<64> username = "[INVALID]";
    ::NRadEngine::CSymbol64 loadout = ::NRadEngine::kEmptySymbol;
    unsigned short loadoutnumber = 0xffff;
    unsigned short userslot = 0xffff;
    unsigned short teamslot = 0xffff;
    unsigned short teamid = 0xffff;
    unsigned short ping = 999;
    unsigned short level = 1;
    bool valid = false;
    bool iscaptain = false;
    bool isghost = false;
    bool isplayer = false;
    bool islocal = false;
    bool isremote = false;
    bool isbot = false;
    bool voipenabled = false;
    bool isdev = false;
    bool dirty = false;
    ::NRadEngine::SPad<2> pad;
    ::NRadEngine::C3Vector headpos = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserInfo) == 112, "sizeof NRadEngine::NRadGame::SR14NetUserInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, username) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::username");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, loadout) == 64, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::loadout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, loadoutnumber) == 72, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::loadoutnumber");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, userslot) == 74, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::userslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, teamslot) == 76, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::teamslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, teamid) == 78, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, ping) == 80, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::ping");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, level) == 82, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, valid) == 84, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::valid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, iscaptain) == 85, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::iscaptain");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, isghost) == 86, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::isghost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, isplayer) == 87, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::isplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, islocal) == 88, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::islocal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, isremote) == 89, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::isremote");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, isbot) == 90, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::isbot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, voipenabled) == 91, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::voipenabled");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, isdev) == 92, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::isdev");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, dirty) == 93, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::dirty");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, pad) == 94, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, headpos) == 96, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::headpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInfo, pad_) == 108, "offsetof NRadEngine::NRadGame::SR14NetUserInfo::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerInfo {
public:
    ::NRadEngine::CSymbol64 userid = ::NRadEngine::kEmptySymbol;
    float distancetoplayer = 3.402823466e+38f;
    ::NRadEngine::C3Vector headori = ::NRadEngine::C3Vector::zero;
    bool hit = false;
    bool stunned = false;
    bool invulnerable = false;
    bool punchedfromlefthand = false;
    bool punchedfromrighthand = false;
    bool occluded = false;
    bool leftpunchheld = false;
    bool rightpunchheld = false;
    bool boosting = false;
    bool blocking = false;
    bool braking = false;
    bool blockcooldownactive = false;
    bool blockattemptfailed = false;
    bool handattachedstaticleft = false;
    bool handattachedstaticright = false;
    bool handattachedplayerleft = false;
    bool handattachedplayerright = false;
    bool leftthrusting = false;
    bool rightthrusting = false;
    ::NRadEngine::SPad<1> pad;
    float blockprogresspercent = 0.0f;
    float blockcooldownpercent = 1.0f;
    float timesincelastblockedpunch = 3.402823466e+38f;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerInfo) == 56, "sizeof NRadEngine::NRadGame::SR14NetPlayerInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, distancetoplayer) == 8, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::distancetoplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, headori) == 12, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::headori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, hit) == 24, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::hit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, stunned) == 25, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::stunned");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, invulnerable) == 26, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::invulnerable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, punchedfromlefthand) == 27, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::punchedfromlefthand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, punchedfromrighthand) == 28, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::punchedfromrighthand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, occluded) == 29, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::occluded");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, leftpunchheld) == 30, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::leftpunchheld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, rightpunchheld) == 31, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::rightpunchheld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, boosting) == 32, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::boosting");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, blocking) == 33, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::blocking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, braking) == 34, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::braking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, blockcooldownactive) == 35, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::blockcooldownactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, blockattemptfailed) == 36, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::blockattemptfailed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, handattachedstaticleft) == 37, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::handattachedstaticleft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, handattachedstaticright) == 38, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::handattachedstaticright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, handattachedplayerleft) == 39, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::handattachedplayerleft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, handattachedplayerright) == 40, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::handattachedplayerright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, leftthrusting) == 41, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::leftthrusting");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, rightthrusting) == 42, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::rightthrusting");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, pad) == 43, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, blockprogresspercent) == 44, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::blockprogresspercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, blockcooldownpercent) == 48, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::blockcooldownpercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerInfo, timesincelastblockedpunch) == 52, "offsetof NRadEngine::NRadGame::SR14NetPlayerInfo::timesincelastblockedpunch");
