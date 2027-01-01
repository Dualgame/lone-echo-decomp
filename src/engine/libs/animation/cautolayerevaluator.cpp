#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/cevaluator.h"
#include "animation/caimconstraintevaluator.h"
#include "animation/canimclockevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/cattachmentevaluator.h"
#include "animation/cblenderclockevaluator.h"
#include "animation/cdelayevaluator.h"
#include "animation/cdurationblendevaluator.h"
#include "animation/cemptyevaluator.h"
#include "animation/cjointoffsetevaluator.h"
#include "animation/cmultiplexevaluator.h"
#include "animation/cphaseanimclockevaluator.h"
#include "animation/cphaseanimevaluator.h"
#include "animation/cphysicsevaluator.h"
#include "animation/cscaleevaluator.h"
#include "animation/cspeedevaluator.h"
#include "animation/ctwistjointevaluator.h"
#include "animation/ctwoboneikevaluator.h"
#include "animation/cphaseblendutil.h"
#include "animation/cautolayerevaluator.h"
#include "animation/cautolayerevaluator.h"
#include "animation/data/skeletontypes.h"
#include "animation/data/animtreetypes.h"
#include "animation/clayerevaluator.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
}

namespace NRadEngine {
unsigned int CAutoLayerEvaluator::KillChildTree(unsigned __int64 idx, CAnimTree *tree)
{
    if (!CLayerEvaluator::KillChildTree(idx, tree))
        return 0;
    for (unsigned __int64 i = 0, used = active.Used(); i < used; ++i) {
        if (active[i] == idx) {
            active.Remove(i);
            inactive.Grow(idx);
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 CAutoLayerEvaluator::GetNextLayerIndexFromIter(unsigned __int64 &iter) {
    if (active.Used() != 0 && iter < active.Used()) {
        ++iter;
        return active[iter - 1];
    }
    iter = ~0ui64;
    return ~0ui64;
}
}

namespace NRadEngine {
CAutoLayerEvaluator::CAutoLayerEvaluator(const CEvaluatorInit &init_, unsigned int layercount) : CLayerEvaluator(init_, layercount), blendouttimeinsec(0.0f) {}
}

namespace NRadEngine {
CAutoLayerEvaluator::~CAutoLayerEvaluator() {}
}

namespace NRadEngine {
void CAutoLayerEvaluator::Initialize(CSymbol64 evalname, unsigned int maxlayercount, unsigned int additive, float blendouttime)
{
    CLayerEvaluator::Initialize(evalname, -1);
    isadditive = additive;
    blendouttimeinsec = blendouttime;
    active.Init(maxlayercount, 0, CMemoryContext::CurrentPtr());
    inactive.Init(maxlayercount, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < maxlayercount; i++)
        inactive.Grow(i);
    numlayers = maxlayercount;
}
}

namespace NRadEngine {
inline SLayer::SLayer()
    : name(kEmptySymbol), blender(kEmptySymbol), mask(), isadditive(0), isinitdisabled(0),
      blendouttimeinsec(0.0f), initblendoutputmax(1.0f) {}

void CAutoLayerEvaluator::AddAutoLayer(unsigned __int64 idx, CEvaluator *eval, const CSkeletonData &skeleton)
{
    SLayer layerdata;
    layerdata.isadditive = isadditive != 0;
    layerdata.blendouttimeinsec = blendouttimeinsec;
    AddLayer(layerdata, eval, 0, skeleton, 0, 0);
}
}

namespace NRadEngine {
CSymbol64 CAutoLayerEvaluator::GetLayerCandidate()
{
    unsigned __int64 idx = (unsigned __int64)-1;
    if (inactive.Used() > 0) {
        idx = inactive[0];
        inactive.Remove(0);
        active.Grow(idx);
    } else {
        idx = active[0];
        active.Remove(0);
        active.Grow(idx);
    }
    RAD_ASSERT(idx < numlayers);
    CAttachmentEvaluator *attacheval = layers[idx].AttachChildAsAttachEval();
    RAD_ASSERT(attacheval != 0);
    return attacheval->Name();
}
}

namespace NRadEngine {
CAnimEvaluator* CAutoLayerEvaluator::GetPrimary()
{
    if (active.Used() > 0)
        return layers[active.GetLast()].child->GetPrimary();
    return 0;
}
}
