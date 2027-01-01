#include "engine/libs/components/scriptnodes/cdialoguechoicenode.h"
#include "components/scriptnodes/cdialoguechoicenode.h"

namespace NRadEngine {
CDialogueChoiceNode::CDialogueChoiceNode()
    : choiceids()
    , dcs(nullptr)
{
}
}

#include "engine/libs/components/scriptnodes/cdialoguechoicenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/os/csysstring.h"
namespace NRadEngine {
void CDialogueChoiceNode::Enter(const SDialogueChoiceNodeData &data) {
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (dcs) {
        for (unsigned __int64 i = 0, count = data.choices.Used(); i < count; ++i) {
            SChoice choice;
            choice.index = (unsigned __int64)-1;
            if (data.choices[i].enabled) {
                choice.id = dcs->DeferredAddChoice(data.scenename, data.choices[i].choice, data.timer);
                choice.index = i;
            }
            choiceids.Grow(choice);
        }
    }
}
}

#include "engine/libs/components/scriptnodes/cdialoguechoicenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
namespace NRadEngine {
void CDialogueChoiceNode::Exit(const SDialogueChoiceNodeData &data) {
    if (dcs) {
        for (unsigned __int64 i = 0, n = choiceids.Used(); i < n; ++i) {
            if (choiceids[i].id.Ready() && choiceids[i].index != (unsigned __int64)-1)
                dcs->DeferredRemoveChoice(choiceids[i].id.Get());
        }
    }
}
}

#include "engine/libs/components/scriptnodes/cdialoguechoicenode.h"
#include "engine/libs/components/cdialoguescenecs.h"
namespace NRadEngine {
__int64 CDialogueChoiceNode::Update(const SDialogueChoiceNodeData &data) {
    for (unsigned __int64 i = 0, count = choiceids.Used(); i < count; ++i) {
        if (choiceids[i].index != (unsigned __int64)-1 && !choiceids[i].id.Ready())
            return -1;
    }
    if (dcs) {
        unsigned __int64 selected = dcs->SelectedChoice();
        if (selected == (unsigned __int64)-1) {
            for (unsigned __int64 i = 0, count = data.choices.Used(); i < count; ++i) {
                if (choiceids[i].index != (unsigned __int64)-1) {
                    float time = Time();
                    dcs->DeferredUpdateChoiceTime(choiceids[i].id.Get(), time);
                }
            }
            if (data.timer > 0.0f && Time() > data.timer) {
                for (unsigned __int64 i = 0, count = data.choices.Used(); i < count; ++i) {
                    if (choiceids[i].index != (unsigned __int64)-1 && CSysString::Equal(data.choices[i].choice, "...", 1, (unsigned __int64)-1)) {
                        dcs->DeferredAcceptChoice(choiceids[i].id.Get());
                        return choiceids[i].index;
                    }
                }
                return data.choices.Used();
            }
            dcs->DeferredCheckNextScene();
            return -1;
        }
        if (!dcs->IsSceneCurrent(data.scenename))
            return data.choices.Used();
        for (unsigned __int64 i = 0, count = choiceids.Used(); i < count; ++i) {
            if (choiceids[i].index != (unsigned __int64)-1 && choiceids[i].id.Get() == selected) {
                dcs->DeferredAcceptChoice(selected);
                return i;
            }
        }
    }
    return -1;
}
}
