#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netspectatorexpression.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gs)
        return;
    CComponentHandle<CR14NetSpectatorCameraCS> hcamera;
    SComponentNodeUtils::ComponentHandle<CR14NetSpectatorCameraCS>(context, hcamera, kEmptySymbol, kEmptySymbol);
    if (!hcamera.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Net Spectator Expression couldn't find R14NetSpectatorCamera component"); } while (0);
        return;
    }
    const CR14NetSpectatorCameraCS::MT *cameracs = gs->FindComponentSystemMT<CR14NetSpectatorCameraCS>();
    output.selectedteamid = cameracs->SelectedPlayerTeamId(hcamera.Component());
    output.selectedteamslot = cameracs->SelectedPlayerTeamSlot(hcamera.Component());
    output.povcam = cameracs->CameraMode(hcamera.Component()) == 0;
    output.followcammode = cameracs->CameraMode(hcamera.Component()) == 1;
    output.levelcam = cameracs->CameraMode(hcamera.Component()) == 2;
    output.uistate = static_cast<unsigned short>(cameracs->UIState(hcamera.Component()));
}
}}
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
