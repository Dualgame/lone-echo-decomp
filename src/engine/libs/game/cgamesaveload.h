#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cqueue.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/runtime/cpassthroughresource.h"
#include <stddef.h>
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveLoad; }
namespace NRadEngine {
class CGameSaveLoad {
public:
    struct SAction;
    struct SSaveFileLabel;
    struct SSaveFileLabel {
    public:
        ::NRadEngine::CFixedStringT<128> title;
        ::NRadEngine::CFixedStringT<128> subtitle;
        ::NRadEngine::CFixedStringT<1024> detail;
        ::NRadEngine::CFixedStringT<128> newsavetitle;
    };
    struct SAction {
    public:
        int command;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CFixedStringT<512> filename;
    };
    ::NRadEngine::CncaGame * game;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CPassthroughResource> icon;
    ::NRadEngine::CSymbol64 profilesaveiconasset;
    ::NRadEngine::CSymbol64 gamesaveiconasset;
    ::NRadEngine::CQueue<::NRadEngine::CGameSaveLoad::SAction> actions;
    ::NRadEngine::CMemBlock savebuffer;
    ::NRadEngine::CMemBlock iconbuffer;
    ::NRadEngine::CGameSaveLoad::SAction action;
    ::NRadEngine::CGameSaveLoad::SSaveFileLabel label;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
protected:
    void PushAction(int);
    void PushAction(int, ::NRadEngine::CFixedStringT<512> &);
    void PushAction(int, const char *);
    void ShowSaveIcon(unsigned int);
    void LoadSaveIcon(::NRadEngine::CSymbol64);
    void UnloadIcon();
    static void GameSaveCallback(::NRadEngine::CGameSaveLoad *);
    static void GameLoadCallback(::NRadEngine::CGameSaveLoad *);
public:
    CGameSaveLoad();
    virtual ~CGameSaveLoad();
    void SetGame(::NRadEngine::CncaGame *);
    void SetProfileSaveIcon(::NRadEngine::CSymbol64);
    void SetGameSaveIcon(::NRadEngine::CSymbol64);
    void Update();
    void LoadAsync(const char *);
    void Load(const char *);
    void CheckAutosave(unsigned int);
    void CheckUsersave(unsigned int);
    void AutoSave(const char *);
    void Save(const char *);
    void NewGame(const char *);
    void Continue(const char *);
    void LoadProfile(const char *);
    void SaveProfile(const char *);
    unsigned int Active() const;
    unsigned int Cancelled() const;
    unsigned int HasAutosaves() const;
    unsigned int HasUsersaves() const;
    unsigned int Loading() const;
    unsigned int Saving() const;
};
}
static_assert(sizeof(::NRadEngine::CGameSaveLoad) == 2096, "sizeof NRadEngine::CGameSaveLoad");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, game) == 8, "offsetof NRadEngine::CGameSaveLoad::game");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, icon) == 16, "offsetof NRadEngine::CGameSaveLoad::icon");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, profilesaveiconasset) == 40, "offsetof NRadEngine::CGameSaveLoad::profilesaveiconasset");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, gamesaveiconasset) == 48, "offsetof NRadEngine::CGameSaveLoad::gamesaveiconasset");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, actions) == 56, "offsetof NRadEngine::CGameSaveLoad::actions");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, savebuffer) == 112, "offsetof NRadEngine::CGameSaveLoad::savebuffer");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, iconbuffer) == 136, "offsetof NRadEngine::CGameSaveLoad::iconbuffer");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, action) == 160, "offsetof NRadEngine::CGameSaveLoad::action");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, label) == 680, "offsetof NRadEngine::CGameSaveLoad::label");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, flags) == 2088, "offsetof NRadEngine::CGameSaveLoad::flags");
static_assert(offsetof(::NRadEngine::CGameSaveLoad, pad_) == 2092, "offsetof NRadEngine::CGameSaveLoad::pad_");
static_assert(sizeof(::NRadEngine::CGameSaveLoad::SAction) == 520, "sizeof NRadEngine::CGameSaveLoad::SAction");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SAction, command) == 0, "offsetof NRadEngine::CGameSaveLoad::SAction::command");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SAction, pad_) == 4, "offsetof NRadEngine::CGameSaveLoad::SAction::pad_");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SAction, filename) == 8, "offsetof NRadEngine::CGameSaveLoad::SAction::filename");
static_assert(sizeof(::NRadEngine::CGameSaveLoad::SSaveFileLabel) == 1408, "sizeof NRadEngine::CGameSaveLoad::SSaveFileLabel");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SSaveFileLabel, title) == 0, "offsetof NRadEngine::CGameSaveLoad::SSaveFileLabel::title");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SSaveFileLabel, subtitle) == 128, "offsetof NRadEngine::CGameSaveLoad::SSaveFileLabel::subtitle");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SSaveFileLabel, detail) == 256, "offsetof NRadEngine::CGameSaveLoad::SSaveFileLabel::detail");
static_assert(offsetof(::NRadEngine::CGameSaveLoad::SSaveFileLabel, newsavetitle) == 1280, "offsetof NRadEngine::CGameSaveLoad::SSaveFileLabel::newsavetitle");

namespace NRadEngine {
inline void CGameSaveLoad::PushAction(int command) {
    CFixedStringT<512> filename;
    PushAction(command, filename);
}
}

inline void NRadEngine::CGameSaveLoad::SetGame(::NRadEngine::CncaGame *a0) { game = a0; }
inline void NRadEngine::CGameSaveLoad::ShowSaveIcon(unsigned int) {}
