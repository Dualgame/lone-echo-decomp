#include "engine/libs/components/scriptnodes/capplylevelsettingsnode.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
static CGFullScreenEffectSettings currentfseffects;
}

NRadEngine::CApplyLevelSettingsNode::CApplyLevelSettingsNode() : nodedata(nullptr), runupdate(0), currenttime(0.0f), keepoutline(1), lockid(0), gamespacename(::NRadEngine::kEmptySymbol) {}

namespace NRadEngine {
void CApplyLevelSettingsNode::Enter(const SApplyLevelSettingsNodeData &data) {
    nodedata = &data;
    lockid = (__int64)this;
    gamespacename = GameSpaceMT(kEmptySymbol)->LevelName();
    CGlobal<CGFullScreenEffectSettings> fseffects(nullptr);
    if (!fseffects.Valid())
        return;
    if (kOutputLevelFSFXToConsole) {
        SActor sactor;
        CncaGameSpace::MT *gs = nullptr;
        CSymbol64 actorowningscript = kEmptySymbol;
        CSymbol64 levelfsfxnode = kEmptySymbol;
        if (Actor(kEmptySymbol, gs, sactor))
            actorowningscript = gs->ActorName(sactor);
        if (data.levelname != kEmptySymbol)
            levelfsfxnode = data.levelname;
        else
            levelfsfxnode = RAD_SYM("~Restoring Most Recent Level Settings~");
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[LEVELFSFX] LEVEL FSFX modified via scripting:\n\tScript:           %s\n\tNode UUID:        %08llx\n\tScript Level:     %s\n\tScript Actor:     %s\n\tLevel FSFX Node:  %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), actorowningscript.String(), levelfsfxnode.String());
        } while (0);
    }
    if (!data.restoremostrecentlevelsettings) {
        if (data.levelname == kEmptySymbol) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CApplyLevelSettingsNode has an empty level specified ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                    context->script->name.String(), context->currentnode, data.levelname.String());
            } while (0);
            return;
        }
        CncaGameSpace::MT *levelgamespace = GameSpaceMT(kEmptySymbol)->GameSpaceMT(data.levelname);
        if (levelgamespace == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CApplyLevelSettingsNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                    context->script->name.String(), context->currentnode, data.levelname.String());
            } while (0);
            return;
        }
        if (!levelgamespace->Initialized()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CApplyLevelSettingsNode level isn't loaded ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                    context->script->name.String(), context->currentnode, data.levelname.String());
            } while (0);
            return;
        }
        if (!levelgamespace->Enabled()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CApplyLevelSettingsNode level isn't enabled ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                    context->script->name.String(), context->currentnode, data.levelname.String());
            } while (0);
            return;
        }
        if (data.blendtime < 1.1920929e-07f) {
            levelgamespace->DeferredApplyLevelFullScreenEffects();
            return;
        }
        unsigned int locked = GameSpaceMT(kEmptySymbol)->GameMT()->LockFSFX(lockid, gamespacename, 1);
        if (!locked) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "~ CApplyLevelSettingsNode is already active, so this is ignored: ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tLockID:           %lu",
                                    context->script->name.String(), context->currentnode, data.levelname.String(), lockid);
            } while (0);
            return;
        }
        currentfseffects = *fseffects;
        const CGFullScreenEffectSettings &levelsfseffects = levelgamespace->LevelFSEffectsSettings();
        if (CMemory::Compare(&currentfseffects, &levelsfseffects, sizeof(CGFullScreenEffectSettings)) == 0)
            return;
    } else {
        const CGFullScreenEffectSettings &levelsfseffects = GameSpaceMT(kEmptySymbol)->GameMT()->MostRecentLevelFSSettings();
        if (data.blendtime < 1.1920929e-07f) {
            *fseffects = levelsfseffects;
            return;
        }
        unsigned int locked = GameSpaceMT(kEmptySymbol)->GameMT()->LockFSFX(lockid, gamespacename, 1);
        if (!locked) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "~ CApplyLevelSettingsNode is already active, so this is ignored: ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tLockID:           %lu",
                                    context->script->name.String(), context->currentnode, data.levelname.String(), lockid);
            } while (0);
            return;
        }
        currentfseffects = *fseffects;
        if (CMemory::Compare(&currentfseffects, &levelsfseffects, sizeof(CGFullScreenEffectSettings)) == 0)
            return;
    }
    if (!data.keepoutline)
        keepoutline = 0;
    runupdate = 1;
}
}

namespace NRadEngine {
void CApplyLevelSettingsNode::Exit(const SApplyLevelSettingsNodeData &data) {
    nodedata = 0;
    GameSpaceMT(kEmptySymbol)->GameMT()->LockFSFX(lockid, gamespacename, 0);
}
}
namespace NRadEngine {
unsigned int CApplyLevelSettingsNode::Update(const SApplyLevelSettingsNodeData &) {
    if (!GameSpaceMT(kEmptySymbol)->GameMT()->FSFXLockID()) {
        const unsigned int locked = GameSpaceMT(kEmptySymbol)->GameMT()->LockFSFX(lockid, gamespacename, 1);
        if (!locked)
            runupdate = 0;
    }
    if (GameSpaceMT(kEmptySymbol)->ShuttingDown())
        runupdate = 0;
    if (runupdate)
        RegisterExclusiveUpdate(&CApplyLevelSettingsNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
    return runupdate;
}
}

namespace NRadEngine {
void CApplyLevelSettingsNode::UpdateExclusive() {
    RAD_ASSERT(nodedata);
    CGFullScreenEffectSettings newfseffects;
    if (!nodedata->restoremostrecentlevelsettings) {
        CncaGameSpace::MT *gs = GameSpaceMT(nodedata->levelname);
        if (gs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CApplyLevelSettingsNode can't find gamespace ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n",
                                    context->script->name.String(), context->currentnode, nodedata->levelname.String());
            } while (0);
            runupdate = 0;
            return;
        }
        if (gs->Initializing())
            return;
        newfseffects = gs->LevelFSEffectsSettings();
    } else {
        newfseffects = GameSpaceMT(kEmptySymbol)->GameMT()->MostRecentLevelFSSettings();
    }
    currenttime += DeltaTime();
    const float t = CMath::Clamp(currenttime / nodedata->blendtime, 0.0f, 1.0f);
    CGlobal<CGFullScreenEffectSettings> fseffects(nullptr);
    if (keepoutline)
        newfseffects.outline = currentfseffects.outline;
    fseffects->Interpolate(t, currentfseffects, newfseffects);
    if (CMath::Abs(1.0f - t) < 1.1920929e-07f) {
        runupdate = 0;
        if (!nodedata->restoremostrecentlevelsettings)
            GameSpaceMT(kEmptySymbol)->GameMT()->DeferredSetMostRecentLevelFSSettings(fseffects.Instance_());
    }
}
}
