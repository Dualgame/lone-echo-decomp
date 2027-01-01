#include "game/r14/r14components/r14scriptnodes/cr14enablepoieventnode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14dialoguepoics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnablePOIEventNode::CR14EnablePOIEventNode() {}
void NRadEngine::NRadGame::CR14EnablePOIEventNode::Enter(const ::NRadEngine::NRadGame::SR14EnablePOIEventNodeData &) {}

void NRadEngine::NRadGame::CR14EnablePOIEventNode::Exit(const ::NRadEngine::NRadGame::SR14EnablePOIEventNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14EnablePOIEventNode::Update(const SR14EnablePOIEventNodeData &data)
{
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actorname, gs, actor)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnablePOIEventNode couldn't find actor %s", data.actorname.String()); } while (0);
        return 0;
    }
    CR14DialoguePOICS::MT *poics = gs->FindComponentSystemMT<CR14DialoguePOICS>();
    if (poics) {
        SCompactPoolHandle comp = poics->Component(actor, data.componentname);
        if (!poics->IsComponentValid(comp)) {
            if (data.componentname == SR14DialoguePOICD::SProperties::DefaultName())
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnablePOIEventNode couldn't find R14DialoguePOI on actor %s", data.actorname.String()); } while (0);
            else
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnablePOIEventNode couldn't find component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to find component system in level, no poi components found"); } while (0);
    }
    return 0;
}
}}
