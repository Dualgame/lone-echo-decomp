#include "gs/cgfullscreeneffect.h"
#include "gs/cgs.h"
#include "gs/gstypes_win7.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "essentials/csymbol64.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrendertargetmanager.h"

namespace NRadEngine {
int CGFullScreenEffect::InitDrawData(CSymbol64 assetid, const SGRenderStateDesc &renderstate)
{
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    RAD_RETURN_ON_ERROR(material.LoadAndInit(assetid, 0));

    const CFlagsT<unsigned int, 1> mattypes(0x20);
    const int err = CGMaterial::CheckMaterialType(material, mattypes);
    if (err != 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid material type in '%s' for material '%s'.", name_.Ascii(), assetid.String());
        } while (0);
        RAD_RETURN_ON_ERROR(material.UnloadAndShutdown());
        return err;
    } else {
        do { do { if (err != 0) ProxyHandleError(err); } while (0); } while (0);
    }

    CGlobal<CGEngineResources> resources(nullptr);
    SGDrawDataInit init;
    init.vb = usequad ? resources->FSQuadVB() : resources->FSTriangleVB();
    init.ib = usequad ? resources->FSQuadIB() : resources->FSTriangleIB();
    init.primtype = eTriangles;
    init.material = &material;
    init.gpuallocator = &CMemoryContext::GpuStack();
    init.renderstate = renderstate;

    const unsigned __int64 numpermutations = permutations.Used();
    draws.RemoveAll();
    draws.Grow(nullptr, numpermutations);
    for (unsigned __int64 i = 0; i < numpermutations; ++i) {
        const unsigned int permkey = permutations[i];
        init.SetPermutation(permkey);
        init.shaderset = material.GetShaderSet(permkey);
        if (init.shaderset == nullptr)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgfullscreeneffect.cpp", 73, RAD_SYM("RAD:CODE ERROR"),
                                              "Material %s being used for full screen effect %s does not have permutation %08X",
                                              assetid.String(), name_.Ascii(), permkey);
        CGDrawData &drawdata = draws[i];
        RAD_RETURN_ON_ERROR(drawdata.Initialize(init));
        const unsigned __int64 numaliases = aliases.Used();
        for (unsigned __int64 j = 0; j < numaliases; ++j) {
            const SGTexture *texture = rtmgr->FindTexture(aliases.GetValue(j));
            RAD_ASSERT(texture != nullptr);
            drawdata.OverrideTexture(texture, aliases.GetKeyID(j), ePixelShader);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CGFullScreenEffect::ShutdownDrawData()
{
    CAllocator &allocator = CMemoryContext::GpuStack();
    RAD_RETURN_ON_ERROR(material.UnloadAndShutdown());
    for (unsigned __int64 i = 0; i < draws.Used(); ++i)
        RAD_RETURN_ON_ERROR(draws[i].Shutdown(allocator));
    draws.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
int CGFullScreenEffect::Initialize(const SGFSEffectInit &init_)
{
    RAD_CHECK_RETURN(Shutdown());
    do { } while (0);
    SGFSEffectInit init(init_);
    if (init.creatertstate) {
        if (init.rtstate.clearflags == CFlagsT<unsigned int, 1>(0))
            init.rtstate.flags.Clear(0x200);
        RAD_CHECK_RETURN(rtstate.Initialize(init.rtstate));
        rtstate.FillOutRenderState(init.renderstate);
        rtstate.SetName(init.name);
    }
    name_ = CFixedStringT<64>(init.name);
    usequad = init.usequad;
    creatertstate = init.creatertstate;
    RAD_CHECK_RETURN(InitDrawData(init.assetid, init.renderstate));
    initialized = 1;
    return 0;
}
}

namespace NRadEngine {
int CGFullScreenEffect::Shutdown() {
    if (!initialized)
        return 0;
    RAD_RETURN_ON_ERROR(ShutdownDrawData());
    RAD_RETURN_ON_ERROR(rtstate.Shutdown());
    return 0;
}
}

namespace NRadEngine {
void CGFullScreenEffect::SetMapAlias(CSymbol64 map, CSymbol64 alias) {
    unsigned __int64 index;
    if (aliases.FindKey(map, index))
        aliases.GetValue(index) = alias;
    else
        aliases.AddKeyAtIndex(map, alias, index);
}
}

namespace NRadEngine {

void CGFullScreenEffect::Render(unsigned __int64 vpidx, SGThreadContext &context, unsigned int permutation)
{
    CGS::PushMarker(context, name_.Ascii());

    if (creatertstate)
        rtstate.Begin(context, vpidx);

    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < permutations.Used(); ++i)
    {
        if (permutations[i] == permutation)
        {
            idx = i;
            break;
        }
    }

    context.InvalidateCachedState();
    draws[idx].Render(context, 0, 0xffffffffu);

    if (creatertstate)
        rtstate.End(context);

    CGS::PopMarker(context);
}

}

namespace NRadEngine {
void CGFullScreenEffect::OverrideTexture(CSymbol64 inputname, const SGTexture *texture)
{
    const unsigned __int64 used = draws.Used();
    for (unsigned __int64 i = 0; i < used; i++)
        draws[i].OverrideTexture(texture, inputname, ePixelShader);
}
}

namespace NRadEngine {
void CGFullScreenEffect::SetGenericTexture(unsigned __int64 idx, CSymbol64 rtname) {
    static const CSymbol64 kGenericTextureNames[4] = {RAD_SYM("k_fsfx_texture_0"), RAD_SYM("k_fsfx_texture_1"), RAD_SYM("k_fsfx_texture_2"), RAD_SYM("k_fsfx_texture_3")};
    SetMapAlias(kGenericTextureNames[idx], rtname);
}
}

namespace NRadEngine {
void CGFullScreenEffect::OnResize() {
    if (initialized) rtstate.OnResize();
}
}
