#include "gs/compute/cgcomputeblendshape.h"
#include "essentials/callocator.h"
#include "archive/carchive.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "essentials/cglobal.h"
#include "engine/libs/gs/cgcomputebarrier.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgcachedbuffer.h"

namespace NRadEngine {
void SComputeBlendShapeEntry::Initialize(unsigned int numverts, unsigned int numtargets, const CGBuffer *blendshape, const CGBuffer *blendshapeindex) {
    CAllocator &allocator = CMemoryContext::Gpu();
    blendshapebuffer = blendshape;
    blendshapeindexbuffer = blendshapeindex;
    weightindexbuffer.Initialize(numtargets, SBlendShapeWeightIndex(0.0f, 0), allocator);
    SGStructuredBufferInit outputinit;
    outputinit = SGStructuredBufferInit(NULL, 0x34, numverts, 0, 1, 0, 0, 0, "Blend shape output buffer");
    outputbuffer.Initialize(outputinit, allocator);
    constants.numverts = numverts;
    constants.totaltargets = numtargets;
    constants.activetargets = 0;
    constants.flags = 0;
    SGConstantBufferInit cbinit;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 3;
    cbinit.size = sizeof(constants);
    cbinit.data = &constants;
    constantbuffer.Initialize(cbinit, allocator);
    tgcount = numverts / 64 + (numverts % 64 != 0);
}
}

namespace NRadEngine {
void SComputeBlendShapeEntry::Submit() {
    weightindexbuffer.SubmitBuffer();
    constantbuffer.MapAndSetData(constants);
}
}

namespace NRadEngine {
void SComputeBlendShapeEntry::Shutdown() {
    weightindexbuffer.Shutdown();
    outputbuffer.Shutdown();
    constantbuffer.Shutdown();
}
}

namespace NRadEngine {
int CGComputeBlendShape::Initialize()
{
    CAllocator& allocator = CMemoryContext::System();
    const int erval = blendshapeshader.Initialize(RAD_SYM("blendshape"), CGlobal<CArchive>::Instance(), allocator, 0);
    if (!erval)
        flags.Set(1);
    return erval;
}
}

namespace NRadEngine {
int CGComputeBlendShape::Shutdown()
{
    if (flags.True(1)) {
        blendshapeshader.Shutdown();
        computelist.RemoveAll();
        flags.Clear(1);
    }
    return 0;
}
}

namespace NRadEngine {
void CGComputeBlendShape::RunCompute(SGThreadContext &context)
{
    if (!flags.True(1))
        return;
    CTable<SGBufferOutput> outputbarrierlist;
    for (unsigned __int64 i = 0; i < computelist.Used(); ++i) {
        SComputeBlendShapeEntry &data = *computelist[i];
        if (data.visible)
            outputbarrierlist.Grow(data.outputbuffer.BufferOutput());
    }
    if (outputbarrierlist.Used() > 0) {
        CGComputeBarrierT<SGThreadContext> barrier(context, outputbarrierlist.Get(), (unsigned int)outputbarrierlist.Used());
        CGRawInterface::SetComputeShader(context, blendshapeshader.Shader());
        for (unsigned __int64 i = 0; i < computelist.Used(); ++i) {
            SComputeBlendShapeEntry &data = *computelist[i];
            if (data.visible) {
                data.visible = 0;
                CGRawInterface::SetCSInputBuffers(context, data.blendshapebuffer->BufferInput(), 0);
                CGRawInterface::SetCSInputBuffers(context, data.blendshapeindexbuffer->BufferInput(), 1);
                CGRawInterface::SetCSInputBuffers(context, data.weightindexbuffer.Buffer(), 2);
                CGRawInterface::SetCSOutputBuffers(context, data.outputbuffer.BufferOutput(), 0, 0);
                data.constantbuffer.ConstantBufferBind(context, 0x20);
                CGRawInterface::Dispatch(context, data.tgcount, 1, 1);
                CGRawInterface::UnbindCSInputs(context, 3);
                CGRawInterface::UnbindCSOutputs(context, 1);
            }
        }
    }
}
}

namespace NRadEngine {
unsigned int CGComputeBlendShape::Register(SComputeBlendShapeEntry *data)
{
    computelist.Grow(data);
    return 1;
}
}

namespace NRadEngine {
unsigned int CGComputeBlendShape::UnRegister(SComputeBlendShapeEntry *data) {
    for (unsigned __int64 i = 0; i < computelist.iused; i++)
    {
        if (data == computelist[i])
        {
            computelist.Remove(i, 1);
            break;
        }
    }
    return 1;
}
}
