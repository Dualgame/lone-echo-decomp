#include "game/r14/r14components/r14scriptnodes/cr14playerdeathexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/sr14deathrecord.h"
namespace NRadEngine { namespace NRadGame {
void CR14PlayerDeathExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PlayerNavCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14PlayerNavCS::MT *cs = comphandle.ComponentSystem<CR14PlayerNavCS>();
        const SCompactPoolHandle hpool = comphandle.Component();
        const SR14DeathRecord &record = cs->DeathRecord(hpool);
        output.husknodeid = record.husknodeid;
        output.reason = record.reason;
        output.limb = record.limb;
        output.headpos = record.headworldtf.T();
        output.lhandpos = record.handworldtf[0].T();
        output.rhandpos = record.handworldtf[1].T();
        output.creepradius = record.creepsize;
        C3Vector rot(0.0f);
        record.headworldtf.R().ToEulerAngles(rot.x, rot.y, rot.z);
        output.headrot = rot;
        record.handworldtf[0].R().ToEulerAngles(rot.x, rot.y, rot.z);
        output.lhandrot = rot;
        record.handworldtf[1].R().ToEulerAngles(rot.x, rot.y, rot.z);
        output.rhandrot = rot;
        output.creeppos = record.hit.phhitresult.colpt;
        output.creepnorm = record.hit.phhitresult.colnml;
        output.velocity = record.worldvelocity;
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14PlayerDeathExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
}
}}
