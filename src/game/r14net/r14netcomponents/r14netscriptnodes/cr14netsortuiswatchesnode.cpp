#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsortuiswatchesnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/json/json.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredSortUISwatches(CSymbol64 a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::SortUISwatches, a1); }
inline CDeferredMethodMarker CR14NetGame::DeferredMethodMarker() const { return methodqueue.GetMarker(); }

void CR14NetSortUISwatchesNode::Enter(const SR14NetSortUISwatchesNodeData &data) {
    if (CR14NetGameMT *net = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT()) {
        net->DeferredSortUISwatches(data.categoryname);
        marker = net->DeferredMethodMarker();
    }
}

void CR14NetSortUISwatchesNode::Exit(const SR14NetSortUISwatchesNodeData &data) {}

__int64 CR14NetSortUISwatchesNode::Update(const SR14NetSortUISwatchesNodeData &data) {
    if (!marker.Valid())
        return 0;

    if (marker.Ready())
        return 0;
    return -1;
}
}}
