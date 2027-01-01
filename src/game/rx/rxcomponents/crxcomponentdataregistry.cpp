#include "game/rx/rxcomponents/crxcomponentdataregistry.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ccomponentdataregistry.h"
namespace NRadEngine { namespace NRadGame {
#define RX_INSTALL_FACTORY(CS)                          \
    do {                                                \
        CComponentDataFactory factory;                  \
        factory.SetCreateFunction(CS::CreateDataS);     \
        factory.SetDestroyFunction(CS::DestroyDataS);   \
        factory.SetCloneFunction(CS::CloneDataS);       \
        factory.SetSaveLoadFunction(CS::SaveLoadDataS); \
        reg.RegisterFactory(CS::Identity_(), factory);  \
    } while (0)
void CRxComponentDataRegistry::InstallFactories(CComponentDataRegistry &reg) {
    RX_INSTALL_FACTORY(CRxHealthCS);
    RX_INSTALL_FACTORY(CRxRespawnTargetCS);
    RX_INSTALL_FACTORY(CRxRespawnCS);
}
}}
