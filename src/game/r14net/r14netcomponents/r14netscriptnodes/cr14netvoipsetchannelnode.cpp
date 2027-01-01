#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipsetchannelnode.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetVoipSetChannelNode::CR14NetVoipSetChannelNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetVoipSetChannelNode::Enter(const SR14NetVoipSetChannelNodeData &data) {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14NetVoipSetChannelNode unimplemented currently\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                        context->script->name.String(), context->currentnode, data.mode); } while (0);
}
}}

void NRadEngine::NRadGame::CR14NetVoipSetChannelNode::Exit(const ::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetVoipSetChannelNode::Update(const ::NRadEngine::NRadGame::SR14NetVoipSetChannelNodeData &) { return 0; }
