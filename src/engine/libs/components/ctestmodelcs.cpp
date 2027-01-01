#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/components/ctestmodelcs.h"
#include "components/ctestmodelcs.h"
#include "game/cgamesavestream.h"
#include "components/cmodelcs.h"
#include "components/scomponentid.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"
#include "simulation/cclock.h"
#include "nodes/cmodel.h"

#include "engine/libs/components/ctestmodelcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
int STestModelCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(*this);
    return 0;
}
}

namespace NRadEngine {
inline int CTestModelCS::InitTestModelCI(STestModelCI &ci, const STestModelCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.scaleenabled = 1;
    ci.rotenabled = 1;
    ci.curscale = 0.0f;
    ci.currot = 0.0f;
    return 0;
}
}

namespace NRadEngine {
int CTestModelCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(CModelCS::SaveLoadInternal(s));
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, testcomponents));
    return 0;
}
}

namespace NRadEngine {
int CTestModelCS::SaveLoadComponentInternal(CGameSaveStream & s, SComponentID compid)
{
    int erval = CModelCS::SaveLoadComponentInternal(s, compid);
    if (erval == 0)
        erval = SaveLoadComponentInstance(s, testcomponents, compid);
    return erval;
}
}

namespace NRadEngine {
CTestModelCS::CTestModelCS(const CComponentSystemInit &init) : CModelCS(init), testdata(nullptr) {} CTestModelCS::~CTestModelCS() {}
}

namespace NRadEngine {
int CTestModelCS::Initialize() {
    RAD_CHECK_RETURN(CModelCS::Initialize());
    RAD_CHECK_RETURN(InitializeBufferFromData(testdata, components, testcomponents, &CTestModelCS::InitTestModelCI, 0));
    return 0;
}
}

namespace NRadEngine {
int CTestModelCS::Shutdown() {
    testcomponents.Shutdown();
    testdata = nullptr;
    data = nullptr;
    return CModelCS::Shutdown();
}
}

namespace NRadEngine {
static float NormalizeAngle(float radians, float center) {
    radians = fmodf(radians - center, 6.28318548f);
    if (radians < 0.0f)
        radians += 6.28318548f;
    return radians + center;
}

void CTestModelCS::Update() {
    const float timedelta = gamespace->Clock()->timedelta;
    for (unsigned __int64 i = 0; i < components.numenabled; i++) {
        SModelCI &modelci = components.entries[i];
        STestModelCI &testmodelci = testcomponents.entries[i];
        const STestModelCD::STestData &testmodeldata = testdata->testtable[modelci.dataidx];
        if (testmodelci.scaleenabled) {
            testmodelci.curscale = fmodf(timedelta * testmodeldata.scalefreq + testmodelci.curscale, 1.0f);
            const float scale = (CMath::Sin(testmodelci.curscale * 6.28318548f) + 1.0f) * 0.5f * (testmodeldata.scale - 1.0f) + 1.0f;
            modelci.model->SetS(C3Vector(scale));
        }
        if (testmodelci.rotenabled) {
            testmodelci.currot += testmodeldata.rotvel * 0.0174532924f * timedelta;
            testmodelci.currot = NormalizeAngle(testmodelci.currot, -3.14159274f);
            CQuaternion modelrot;
            modelrot.FromAngleAxis(testmodelci.currot, C3Vector::unity);
            modelci.model->SetQ(modelrot);
        }
    }
}
}
