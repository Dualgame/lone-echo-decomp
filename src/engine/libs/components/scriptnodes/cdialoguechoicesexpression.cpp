#include "engine/libs/components/scriptnodes/cdialoguechoicesexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
void CdialoguechoicesExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.reply1 = "";
    output.reply2 = "";
    output.reply3 = "";
    output.reply4 = "";
    output.reply5 = "";
    output.replytime1 = 0.0f;
    output.replytime2 = 0.0f;
    output.replytime3 = 0.0f;
    output.replytime4 = 0.0f;
    output.replytime5 = 0.0f;
    output.replytotaltime1 = 0.0f;
    output.replytotaltime2 = 0.0f;
    output.replytotaltime3 = 0.0f;
    output.replytotaltime4 = 0.0f;
    output.replytotaltime5 = 0.0f;
    CDialogueSceneCS::MT *dcs = 0;
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    while (gamespace && !dcs) {
        dcs = gamespace->FindComponentSystemMT<CDialogueSceneCS>();
        gamespace = gamespace->ParentMT();
    }
    if (!dcs)
        return;
    CFixedStringT<64> *reply = &output.reply1;
    CFixedStringT<64> *lastreply = &output.reply5;
    CSymbol64 *replyid = &output.replyid1;
    CSymbol64 *lastreplyid = &output.replyid5;
    float *replytime = &output.replytime1;
    float *lastreplytime = &output.replytime5;
    float *replytotaltime = &output.replytotaltime1;
    float *lastreplytotaltime = &output.replytotaltime5;
    const CFixedTable<SDialogueChannel, 10> &channels = dcs->UnsafeGetST()->Channels();
    for (const SDialogueChannel &channel : channels) {
        for (const SDialogueChoice &choice : channel.choices) {
            *reply = choice.text;
            *replyid = CSymbol64(choice.id);
            *replytime = choice.time;
            *replytotaltime = choice.totaltime;
            ++reply;
            ++replyid;
            ++replytime;
            ++replytotaltime;
            if (reply == lastreply || replyid == lastreplyid || replytime == lastreplytime || replytotaltime == lastreplytotaltime)
                return;
        }
    }
}
}
