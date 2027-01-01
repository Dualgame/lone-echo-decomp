#include "engine/libs/components/scriptnodes/scomponentaccessorexpression.h"
#include "engine/libs/script/bindings.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/rx/rxcomponents/scriptnodes/crxhealnode.h"
#include "game/rx/rxcomponents/scriptnodes/crxrespawnnode.h"
#include "game/rx/rxcomponents/scriptnodes/crxsetneverdienode.h"
#include "game/rx/rxcomponents/scriptnodes/crxsetminimumhealthnode.h"
#include "game/rx/rxcomponents/scriptnodes/crxsetinvulnerablenode.h"
#include "game/rx/rxcomponents/scriptnodes/crxsetdeatheventnode.h"
namespace NRadEngine {
typedef void (*LookupFn)(__int64, const char *, int, int *, void (**)(void *, int, void *));
namespace NRadGame {
void InstallRxComponentScriptNodeBindings() {
    CScriptResource::BindFunction(RAD_SYM("RxHealNode"), BindNode<SRxHealNodeData, CRxHealNode>, (LookupFn)LookupDataBinding<SRxHealNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RxRespawnNode"), BindNode<SRxRespawnNodeData, CRxRespawnNode>, (LookupFn)LookupDataBinding<SRxRespawnNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RxSetNeverDieNode"), BindNode<SRxSetNeverDieNodeData, CRxSetNeverDieNode>, (LookupFn)LookupDataBinding<SRxSetNeverDieNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RxSetMinimumHealthNode"), BindNode<SRxSetMinimumHealthNodeData, CRxSetMinimumHealthNode>, (LookupFn)LookupDataBinding<SRxSetMinimumHealthNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RxSetInvulnerableNode"), BindNode<SRxSetInvulnerableNodeData, CRxSetInvulnerableNode>, (LookupFn)LookupDataBinding<SRxSetInvulnerableNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RxSetDeathEventNode"), BindNode<SRxSetDeathEventNodeData, CRxSetDeathEventNode>, (LookupFn)LookupDataBinding<SRxSetDeathEventNodeData>);
}
}
}
