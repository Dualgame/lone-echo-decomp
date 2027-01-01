#include "engine/libs/json/json.h"
#include "engine/libs/vr/cvr.h"
#include "game/r14net/r14netcommon/r14netprofile.h"
namespace NRadEngine { namespace NRadGame {
int NR14Net::SProfile::ToJson(CJson &json) const {
    json.SetInt("options|multiplayer|preferred_team", teamid);
    json.SetBoolean("options|multiplayer|is_captain", IsCaptain());
    return 0;
}
int NR14Net::SProfile::FromJson(const CJson &json) {
    teamid = 0xffff;
    SetIsCaptain(0);
    if (!CVR::Initialized())
        teamid = NoVRDev() ? 0 : 2;
    return 0;
}
}}
#include "game/r14net/r14netcommon/r14netconfig.h"
