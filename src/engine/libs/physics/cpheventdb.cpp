#include "physics/cphconstraintevent.h"
#include "physics/cpheventdb.h"
#include "engine/libs/numerics/srbftypes.h"
#include "engine/libs/gs/cgresourcetracker.h"
namespace NRadEngine {
void CPhEventDB::RecordConstraintEventRecord(SPhConstraintEventRecord &cer) { consevents.Grow(&cer); }
}

#include "physics/cpheventdb.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
CPhEventDB::CPhEventDB()
    : constable(&CPhEventDB::RecordConstraintEventRecord),
      consevents(CMemParmsT<unsigned __int64>(0, 0x40, CMemoryContext::CurrentPtr())) {}
}

namespace NRadEngine {
void CPhEventDB::Destruct_() {
    constable.Destruct_();
    consevents.Reset();
}
}

namespace NRadEngine {
void CPhEventDB::RecordConstraintEvent(SPhConstraintEventRecord &cer) { RecordEvent(cer, constable); }
}
