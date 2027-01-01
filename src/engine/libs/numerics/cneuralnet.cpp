#include <new>
#include "essentials/padding.h"
#include "essentials/callocator.h"
#include "containers/cstackallocator.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "os/thread/csysthread.h"
#include "threading/cthreaddata.h"
#include "essentials/cmemory.h"
#include "numerics/cneuralnet.h"

namespace NRadEngine {

CNeuralNet::CNeuralNet() {
    numinputs = 0;
    numhiddenlayers = 0;
    numhiddennodes = NULL;
    weights = NULL;
    biases = NULL;
    logitweights = NULL;
    logitbias = 0.0f;
    SetAllocator(CMemoryContext::Current());
}

}

namespace NRadEngine {
CNeuralNet::~CNeuralNet() {
    Shutdown();
}
}

namespace NRadEngine {
void CNeuralNet::Initialize(unsigned __int64 numinputs_, unsigned __int64 numhiddenlayers_, const unsigned __int64 *numhiddennodes_,
                            const float *params) {
    CAllocatorSelect as_(allocator);
    numinputs = numinputs_;
    numhiddenlayers = numhiddenlayers_;
    const float *curparam = params;
    if (numhiddenlayers_) {
        numhiddennodes = RAD_NEW_ARRAY(unsigned __int64, numhiddenlayers);
        CMemory::Copy(numhiddennodes, numhiddennodes_, numhiddenlayers * sizeof(unsigned __int64));
        weights = RAD_NEW_ARRAY(float **, numhiddenlayers);
        biases = RAD_NEW_ARRAY(float *, numhiddenlayers);
    }
    unsigned __int64 numlayerinputnodes = numinputs;
    for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx) {
        const unsigned __int64 numlayeroutputnodes = numhiddennodes[layeridx];
        weights[layeridx] = RAD_NEW_ARRAY(float *, numlayerinputnodes);
        float **layerweights = weights[layeridx];
        for (unsigned __int64 inputidx = 0; inputidx < numlayerinputnodes; ++inputidx) {
            layerweights[inputidx] = RAD_NEW_ARRAY(float, numlayeroutputnodes);
            CMemory::Copy(layerweights[inputidx], curparam, numlayeroutputnodes * sizeof(float));
            curparam += numlayeroutputnodes;
        }
        biases[layeridx] = RAD_NEW_ARRAY(float, numlayeroutputnodes);
        float *layerbiases = biases[layeridx];
        CMemory::Copy(layerbiases, curparam, numlayeroutputnodes * sizeof(float));
        curparam += numlayeroutputnodes;
        numlayerinputnodes = numlayeroutputnodes;
    }
    logitweights = RAD_NEW_ARRAY(float, numlayerinputnodes);
    CMemory::Copy(logitweights, curparam, numlayerinputnodes * sizeof(float));
    curparam += numlayerinputnodes;
    logitbias = *curparam;
}
}

namespace NRadEngine {
void CNeuralNet::Shutdown() {
    CAllocatorSelect as_(allocator);
    if (weights) {
        unsigned __int64 numlayerinputnodes = numinputs;
        for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx) {
            const unsigned __int64 numlayeroutputnodes = numhiddennodes[layeridx];
            for (unsigned __int64 inputidx = 0; inputidx < numlayerinputnodes; ++inputidx)
                RAD_DELETE_ARRAY(weights[layeridx][inputidx]);
            RAD_DELETE_ARRAY(weights[layeridx]);
            numlayerinputnodes = numlayeroutputnodes;
        }
        RAD_DELETE_ARRAY(weights);
        weights = NULL;
    }
    if (biases) {
        for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx)
            RAD_DELETE_ARRAY(biases[layeridx]);
        RAD_DELETE_ARRAY(biases);
        biases = NULL;
    }
    if (logitweights) {
        RAD_DELETE_ARRAY(logitweights);
        logitweights = NULL;
    }
    logitbias = 0.0f;
    if (numhiddennodes) {
        RAD_DELETE_ARRAY(numhiddennodes);
        numhiddennodes = NULL;
    }
    numinputs = 0;
    numhiddenlayers = 0;
}
}

namespace NRadEngine {
float CNeuralNet::Evaluate(const float *inputs) const {
    CStackAllocator &stackalloc = CThreadData<CStackAllocator, 0>::Instance_();
    CAllocatorSelect as_(&stackalloc);
    float **layeroutputs = RAD_NEW_ARRAY_IN_(stackalloc, float *, numhiddenlayers);
    for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx)
        layeroutputs[layeridx] = RAD_NEW_ARRAY_IN_(stackalloc, float, numhiddennodes[layeridx]);
    const float *inputnodes = inputs;
    unsigned __int64 numlayerinputnodes = numinputs;
    for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx) {
        const unsigned __int64 numlayeroutputnodes = numhiddennodes[layeridx];
        float *layeroutput = layeroutputs[layeridx];
        const float *layerbiases = biases[layeridx];
        CMemory::Copy(layeroutput, layerbiases, numlayeroutputnodes * sizeof(float));
        float **layerweights = weights[layeridx];
        for (unsigned __int64 inputidx = 0; inputidx < numlayerinputnodes; ++inputidx, ++inputnodes) {
            float *inputweights = layerweights[inputidx];
            for (unsigned __int64 outputidx = 0; outputidx < numlayeroutputnodes; ++outputidx)
                layeroutput[outputidx] += inputweights[outputidx] * *inputnodes;
        }
        for (unsigned __int64 outputidx = 0; outputidx < numlayeroutputnodes; ++outputidx) {
            if (layeroutput[outputidx] < 0.0f)
                layeroutput[outputidx] = 0.0f;
        }
        numlayerinputnodes = numlayeroutputnodes;
        inputnodes = layeroutput;
    }
    float eval = logitbias;
    for (unsigned __int64 inputidx = 0; inputidx < numlayerinputnodes; ++inputidx)
        eval += logitweights[inputidx] * inputnodes[inputidx];
    for (unsigned __int64 layeridx = 0; layeridx < numhiddenlayers; ++layeridx)
        RAD_DELETE_ARRAY_IN_(stackalloc, layeroutputs[layeridx]);
    RAD_DELETE_ARRAY_IN_(stackalloc, layeroutputs);
    return eval;
}
}
