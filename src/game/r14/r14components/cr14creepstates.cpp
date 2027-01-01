#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "game/r14/r14components/cr14creepstates.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CR14CreepStates::kCreepStatesName = RAD_SYM("k_creep_states");
}
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgdrawdataset.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/gs/cgscene.h"

namespace NRadEngine {
void CR14CreepStates::Initialize(const CGScene *scene, const CTable<C4Vector> &states)
{
    initialized = 1;
    SGStructuredBufferInit init;
    init.stride = sizeof(C4Vector);
    init.numelements = states.Used();
    init.data = states.Get();
    init.name = "creep state buffer";
    init.dynamic = 1;
    creepbuff.Initialize(init, CMemoryContext::Gpu());
    creepdata.creepstates = creepbuff.BufferInputUnsafe();
    unsigned __int64 nummeshes = scene->meshes.Used();
    for (unsigned __int64 i = 0; i < nummeshes; ++i) {
        CTableXT<CGDrawDataSet> &datasets = scene->meshes[i].DrawDataSets();
        for (unsigned __int64 j = 0; j < datasets.Used(); ++j) {
            datasets[j].OverrideInputBuffer(kCreepStatesName, (EShaderType)0, &creepdata.creepstates);
            datasets[j].OverrideInputBuffer(kCreepStatesName, (EShaderType)4, &creepdata.creepstates);
        }
    }
}
}

namespace NRadEngine {
namespace NRadGame {
}
void CR14CreepStates::UpdateCreepStates(const CTable<C4Vector> &states)
{
    unsigned __int64 numcreeps = states.Used();
    C4Vector *data = creepbuff.Map<C4Vector>();
    for (unsigned __int64 i = 0; i < numcreeps; ++i)
        data[i] = states[i];
    creepbuff.Unmap();
    creepdata.creepstates = creepbuff.BufferInput();
}
namespace NRadGame {
}
}

void NRadEngine::CR14CreepStates::Shutdown() { creepbuff.Shutdown(); }
