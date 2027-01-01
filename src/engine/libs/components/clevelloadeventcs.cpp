#include "engine/libs/components/clevelloadeventcs.h"
#include "game/cncagamespace.h"
#include "components/ccomponentsystem.h"
#include "components/ceventcs.h"
#include "components/clevelloadeventcs.h"

namespace NRadEngine {
CLevelLoadEventCS::CLevelLoadEventCS(const CComponentSystemInit &init) : CEventCS(init), pad_(0) {
}
}

namespace NRadEngine {
void CLevelLoadEventCS::OnEnter(SCompactPoolHandle component, const SPhRegionEventRecord &record)
{
    CEventCS::OnEnter(component, record);
    if (!pendingload.Valid()) {
        gamespace->RegisterExclusiveUpdate(this, static_cast<void (CComponentSystem::*)()>(&CLevelLoadEventCS::ProcessPendingLoad), eExclusiveUpdatePriorityLevelLoad);
    }
    pendingload = component;
}
}

namespace NRadEngine {
void CLevelLoadEventCS::ProcessPendingLoad()
{
    SEventCI &event = components.Get(pendingload);
    const CLevelLoadSet &levels = levelloaddata->levels[event.dataidx];
    gamespace->GetST()->LoadLevelSet(levels);
    pendingload.index = 0xffff;
    pendingload.generation = 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
void NRadEngine::CLevelLoadEventCS::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CEventCS::Category_(); a1 = ::NRadEngine::CEventCS::Identity_(); } else ::NRadEngine::CEventCS::StaticParentInfo(a0, a1, a2 - 1); }
