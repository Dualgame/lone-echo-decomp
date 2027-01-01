#include "components/cdialogueuics.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/components/cdialoguescenecs.h"

namespace NRadEngine {
CDialogueUICS::CDialogueUICS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0), dcs(0) {
}
}

namespace NRadEngine {
CDialogueUICS::~CDialogueUICS() {}
}

namespace NRadEngine {
int CDialogueUICS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    for (CncaGameSpace *gs = gamespace; gs && !dcs; gs = gs->Parent())
        dcs = gs->FindComponentSystemMT<CDialogueSceneCS>();
    if (!dcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cdialogueuics.cpp", 59,
                                          RAD_SYM("RAD:CODE ERROR"), "CDialogueCS not found in game space during CDialogueUICS::Initialize");

    return InitializeComponentsFromData(datatable, components, &CDialogueUICS::InitDialogueCI, nullptr);
}
}

namespace NRadEngine {
int CDialogueUICS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CDialogueUICS::Update() {
    unsigned __int64 numchoices = 0;
    const CFixedTable<SDialogueChannel, 10> &channels = dcs->GetST()->Channels();
    for (unsigned __int64 c = 0, cused = channels.Used(); c < cused; ++c)
        numchoices += channels[c].choices.Used();
    if (numchoices > 0) {
        if (NRadGui::Begin("Dialogue Choice", nullptr, CFlagsT<unsigned int, 1>(0))) {
            for (unsigned __int64 c = 0, cused = channels.Used(); c < cused; ++c) {
                const SDialogueChannel &channel = channels[c];
                for (unsigned __int64 i = 0, iused = channel.choices.Used(); i < iused; ++i) {
                    if (NRadGui::Button(channel.choices[i].text, C2Vector(0.0f))) {
                        const SDialogueChoice &choice = channel.choices[i];
                        dcs->GetST()->SelectChoice(choice.id);
                    }
                }
            }
        }
        NRadGui::End();
    }
}
}
