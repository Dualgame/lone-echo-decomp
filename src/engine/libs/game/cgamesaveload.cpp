#include "game/cgamesaveload.h"
#include "resource/cresourceinstance.h"
#include "engine/libs/os/utilities/csyssavedata.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/cncagame.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/resource/cassetcontext.h"
#include "engine/libs/runtime/cpassthroughresource.h"

namespace NRadEngine {
enum ESaveCommands : int { eCommandNone = 1, eCommandLoadAsync = 2, eCommandLoad = 4, eCommandCheckAutosave = 8, eCommandAutoSave = 16, eCommandCheckUsersave = 32, eCommandSave = 64, eCommandNewGame = 128, eCommandContinue = 256, eCommandLoadProfile = 512, eCommandSaveProfile = 1024 };
}
namespace NRadEngine {
void CGameSaveLoad::PushAction(int command, CFixedStringT<512> &filename) {
    SAction newaction;
    newaction.command = command;
    newaction.filename = filename;
    actions.Push(newaction);
}
}

namespace NRadEngine {
void CGameSaveLoad::PushAction(int command, const char *filename) {
    SAction newaction;
    newaction.command = command;
    if (filename)
        newaction.filename.Append(filename, (unsigned __int64)-1);
    actions.Push(newaction);
}
}

namespace NRadEngine {
void CGameSaveLoad::LoadSaveIcon(CSymbol64 name)
{
    if (!game || name == kEmptySymbol)
        return;
    CArchiveSelect _sel(game->AssetContext().Archive());
    OutputError(icon.LoadAndInit(name, 0), NWriteLog::eError);
    if (icon.LoadedAndInitialized())
        iconbuffer.Attach(icon->Data().Get(), icon->Data().Size(), 0);
}
}

namespace NRadEngine {
void CGameSaveLoad::UnloadIcon() {
    if (icon.flags.True(1 | 2)) {
        OutputError(icon.UnloadAndShutdown(), NWriteLog::eError);
        iconbuffer.Detach();
    }
}
}

namespace NRadEngine {
void CGameSaveLoad::GameSaveCallback(CGameSaveLoad *gamesaveload) {
    gamesaveload->flags.flags[0] &= ~0x4u;
    gamesaveload->flags.flags[0] |= 0x10;
}
}

namespace NRadEngine {
void CGameSaveLoad::GameLoadCallback(CGameSaveLoad *gamesaveload) {
    gamesaveload->flags.flags[0] &= ~0x8u;
    gamesaveload->flags.flags[0] |= 0x20;
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnableGameSaves_;

CGameSaveLoad::CGameSaveLoad() {
    game = 0;
    profilesaveiconasset = kEmptySymbol;
    gamesaveiconasset = kEmptySymbol;
    actions.Reset(0, 20);
    action.command = eCommandNone;
    action.filename.Reset();
    if (kEnableGameSaves_) {
        CSysSaveData::Initialize();
        CSysSaveData::AutosaveCheck();
        CSysSaveData::UsersaveCheck();
    }
}
}
namespace NRadEngine {
extern const unsigned __int64 kEnableGameSaves_;
}

namespace NRadEngine {
CGameSaveLoad::~CGameSaveLoad()
{
    if (kEnableGameSaves_)
        CSysSaveData::Shutdown();
    UnloadIcon();
}
}

namespace NRadEngine {

void CGameSaveLoad::Update()
{
    if (!kEnableGameSaves_ || game == 0)
        return;
    if (flags.True(4 | 8))
        return;
    if (flags.True(0x10)) {
        if (action.command == eCommandAutoSave || action.command == eCommandSave) {
            const unsigned int autosave = action.command == eCommandAutoSave;
            LoadSaveIcon(gamesaveiconasset);
            CSysSaveData::SaveGameData(action.filename, savebuffer, label.title, label.subtitle, label.detail, autosave, iconbuffer);
        } else if (action.command == eCommandNewGame) {
            LoadSaveIcon(gamesaveiconasset);
            CSysSaveData::StartNewGame(action.filename, savebuffer, label.title, label.subtitle, label.detail, label.newsavetitle, iconbuffer);
        }
        flags.Clear(0x10);
        return;
    }
    if (flags.True(0x20)) {
        RAD_ASSERT(action.command == eCommandLoadAsync || action.command == eCommandLoad || action.command == eCommandContinue);
        savebuffer.Detach();
        flags.Clear(0x20);
        action.command = eCommandNone;
        return;
    }
    CSysSaveData::Update();
    const CSysSaveData::Status status = CSysSaveData::GetStatus();
    if (status == CSysSaveData::eStatusSaveError || status == CSysSaveData::eStatusLoadError || status == CSysSaveData::eStatusCheckError ||
        status == CSysSaveData::eStatusSaveCancelled || status == CSysSaveData::eStatusLoadCancelled) {
        UnloadIcon();
        action.command = eCommandNone;
        flags.Set(2);
        return;
    }
    if (status == CSysSaveData::eStatusResumed) {
        const unsigned __int64 curused = actions.Used();
        actions.Push(action);
        for (unsigned __int64 i = curused; i > 0; --i)
            *actions.GetEntry(i) = *actions.GetEntry(i - 1);
        *actions.GetEntry(0) = action;
        return;
    }
    if (status == CSysSaveData::eStatusIdle) {
        flags.Clear(2);
        if (action.command != eCommandNone) {
            switch (action.command) {
            case eCommandAutoSave:
            case eCommandSave:
            case eCommandNewGame:
                savebuffer.Resize(0, 0);
                break;
            case eCommandLoadAsync:
            case eCommandLoad:
            case eCommandContinue:
                flags.Set(8);
                game->LoadGame(savebuffer, GameLoadCallback);
                return;
            case eCommandLoadProfile:
                game->LoadProfile(savebuffer);
                savebuffer.Resize(0, 0);
                break;
            }
            UnloadIcon();
        }
        action.command = eCommandNone;
        if (actions.Pop(action)) {
            const unsigned int showicon = (action.command & 0x1d6) ? 1 : 0;
            ShowSaveIcon(showicon);
            flags.Set(1);
            switch (action.command) {
            case eCommandLoadAsync:
                CSysSaveData::ResumeGame(action.filename, savebuffer);
                break;
            case eCommandLoad:
                CSysSaveData::LoadGameData(action.filename, savebuffer, 0);
                break;
            case eCommandCheckAutosave:
                CSysSaveData::AutosaveCheck();
                break;
            case eCommandCheckUsersave:
                CSysSaveData::UsersaveCheck();
                break;
            case eCommandAutoSave:
                flags.Set(4);
                game->CurrentGameSaveLabel(label);
                game->SaveGame(savebuffer, GameSaveCallback);
                break;
            case eCommandSave:
                flags.Set(4);
                game->CurrentGameSaveLabel(label);
                game->SaveGame(savebuffer, GameSaveCallback);
                break;
            case eCommandNewGame:
                flags.Set(4);
                game->NewGameSaveLabel(label);
                game->SaveGame(savebuffer, GameSaveCallback);
                break;
            case eCommandContinue:
                CSysSaveData::ResumeGame(action.filename, savebuffer);
                break;
            case eCommandLoadProfile:
                CSysSaveData::LoadProfileData(action.filename, savebuffer);
                break;
            case eCommandSaveProfile:
                savebuffer.Resize(0, 0);
                game->ProfileSaveLabel(label);
                game->SaveProfile(savebuffer);
                LoadSaveIcon(profilesaveiconasset);
                CSysSaveData::SaveProfileData(action.filename, savebuffer, label.title, label.subtitle, label.detail, iconbuffer);
                break;
            }
        } else if (flags.True(1)) {
            ShowSaveIcon(0);
            flags.Clear(1);
        }
    }
}
}

namespace NRadEngine {
void CGameSaveLoad::Load(const char *filename) {
    if (kEnableGameSaves_)
        PushAction(4, filename);
}
}

namespace NRadEngine {
void CGameSaveLoad::CheckAutosave(unsigned int queued) {
    if (kEnableGameSaves_) {
        if (queued)
            PushAction(8);
        else
            CSysSaveData::AutosaveCheck();
    }
}
}

namespace NRadEngine {
void CGameSaveLoad::CheckUsersave(unsigned int queued) {
    if (kEnableGameSaves_) {
        if (queued)
            PushAction(0x20);
        else
            CSysSaveData::UsersaveCheck();
    }
}
}

namespace NRadEngine {
void CGameSaveLoad::Save(const char *filename) {
    if (kEnableGameSaves_)
        PushAction(0x40, filename);
}
}
