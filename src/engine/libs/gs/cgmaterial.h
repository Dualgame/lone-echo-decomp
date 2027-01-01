#pragma once
#include "gs/cgshadersetresource.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGMaterialData; }
namespace NRadEngine { enum EBlendMode : int; }
namespace NRadEngine { class CGMaterialResource; }
namespace NRadEngine { struct SGBlendStateDesc; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine {
class CGMaterial : public ::NRadEngine::CResourceInstance {
public:
    enum EMaterialType : int { eMTDeferredOpaque = 0, eMTForwardOpaque = 1, eMTForwardTransparent = 2, eMTLowResTransparent = 3, eMTSolidTransparent = 4, eMTFullScreenEffect = 5, eMTParticles = 6, eMT2D = 7, eMTDebug = 8, eMTAlphaTested = 9, eMTSkirt = 10, eMTRefraction = 11, eMTHair = 12, eMTSkydome = 13, eMTOutline = 14, eMTOutlineDepthFail = 15, eMTTransparentPostAA = 16, kNumMatTypes = 17 };
    static const unsigned int kMaterialConstantSlot;
    static const char * const kMaterialCBName;
    ::NRadEngine::EBlendMode blendmode;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CTable<unsigned int> materialprops;
    ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> shaders;
    CGMaterial()
        : blendmode(eBlendOpaque)
        , padding(0)
        , materialprops(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , shaders(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    {
    }
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    const ::NRadEngine::SGMaterialData & MaterialData() const;
    void SetBlendMode(::NRadEngine::EBlendMode);
    const ::NRadEngine::CGMaterialResource * Resource() const;
    ::NRadEngine::CGMaterialResource * Resource();
    ::NRadEngine::EBlendMode BlendMode() const;
    ::NRadEngine::CFlagsT<unsigned int,1> ColorWriteMask() const;
    ::NRadEngine::SGBlendStateDesc BlendState() const;
    ::NRadEngine::CGMaterial::EMaterialType MaterialType() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & UVSets() const;
    const ::NRadEngine::C4Vector & BakeColor() const;
    const ::NRadEngine::C4Vector & BakeEmissiveColor() const;
    unsigned int DoubleSided() const;
    unsigned int CastShadows() const;
    unsigned int GIOccluder() const;
    unsigned int GIReceiver() const;
    ::NRadEngine::CFlagsT<unsigned int,1> Flags() const;
    float ShadowFadeDistance() const;
    unsigned int OutputTransparentVelocity() const;
    const void * GetMaterialProperties(unsigned int, unsigned __int64 &) const;
    void *GetMaterialProperties(unsigned int, unsigned __int64 &);
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & GetMaterialPropertyOffsetMap(unsigned int) const;
    unsigned __int64 GetMaterialPropertyOffset(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 LookUpShaderSetID(unsigned int) const;
    const ::NRadEngine::CGShaderSetInstance * GetShaderSet(unsigned int) const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> & ShaderSets() const;
    static const char * GetMaterialTypeName(::NRadEngine::CGMaterial::EMaterialType);
    static int CheckMaterialType(const ::NRadEngine::CGMaterial &, ::NRadEngine::CFlagsT<unsigned int,1>);
    static int CheckObjectMaterialType(const ::NRadEngine::CGMaterial &);
    static ::NRadEngine::SGBlendStateDesc ConvertToBlendState(::NRadEngine::EBlendMode, unsigned int);
    static unsigned int IsMainPassMaterialType(::NRadEngine::CGMaterial::EMaterialType);
    static unsigned int IsShadowMaterialType(::NRadEngine::CGMaterial::EMaterialType);
    static unsigned int IsPrepassMaterialType(::NRadEngine::CGMaterial::EMaterialType);
    static unsigned int IsTransparentMaterialType(::NRadEngine::CGMaterial::EMaterialType);
    static unsigned int ShadowDrawMask(::NRadEngine::CGMaterial::EMaterialType);
    static unsigned int UseDepthOnlyPermutation(::NRadEngine::CGMaterial::EMaterialType, unsigned int, unsigned int, ::NRadEngine::CFlagsT<unsigned int,1>);
    static unsigned int MakeDepthOnlyPermutation(unsigned int);
    static unsigned int UsePrepassPermutation(::NRadEngine::CGMaterial::EMaterialType, unsigned int, ::NRadEngine::CFlagsT<unsigned int,1>);
    static unsigned int MakePrepassPermutation(unsigned int);
    template <class T0> unsigned int SetMaterialProperty(::NRadEngine::CSymbol64, const T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGMaterial) == 144, "sizeof NRadEngine::CGMaterial");
static_assert(offsetof(::NRadEngine::CGMaterial, blendmode) == 24, "offsetof NRadEngine::CGMaterial::blendmode");
static_assert(offsetof(::NRadEngine::CGMaterial, padding) == 28, "offsetof NRadEngine::CGMaterial::padding");
static_assert(offsetof(::NRadEngine::CGMaterial, materialprops) == 32, "offsetof NRadEngine::CGMaterial::materialprops");
static_assert(offsetof(::NRadEngine::CGMaterial, shaders) == 88, "offsetof NRadEngine::CGMaterial::shaders");
namespace NRadEngine { inline void CGMaterial::SetBlendMode(EBlendMode mode) { blendmode = mode; } }

namespace NRadEngine {
}

namespace NRadEngine {
template <class T0>
unsigned int CGMaterial::SetMaterialProperty(::NRadEngine::CSymbol64 name, const T0 &val)
{
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64, unsigned int> &offsetmap = GetMaterialPropertyOffsetMap(0);
    unsigned __int64 idx = (unsigned __int64)-1;
    unsigned int found = offsetmap.FindKey(name, idx);
    if (!found)
        return 0;
    unsigned __int64 offset = offsetmap.GetValue(idx);
    unsigned __int64 size = 0;
    char *props = (char *)GetMaterialProperties(0, size);
    *(T0 *)(props + offset) = val;
    return 1;
}
}

inline ::NRadEngine::EBlendMode NRadEngine::CGMaterial::BlendMode() const { return blendmode; }

#include "engine/libs/gs/cgmaterialresource.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
namespace NRadEngine {
inline CGMaterial::EMaterialType CGMaterial::MaterialType() const
{
    CGMaterialResource &matresource = *static_cast<CGMaterialResource *>(resource);
    const SGMaterialData &matdata = matresource.Data();
    return (EMaterialType)matdata.mattype;
}
inline CFlagsT<unsigned int, 1> CGMaterial::Flags() const
{
    CGMaterialResource &matresource = *static_cast<CGMaterialResource *>(resource);
    const SGMaterialData &matdata = matresource.Data();
    return matdata.flags;
}
inline unsigned int CGMaterial::OutputTransparentVelocity() const { return Flags().True(0x100); }
}

#include "engine/libs/gs/cgmaterialresource.h"
inline ::NRadEngine::CGMaterialResource *NRadEngine::CGMaterial::Resource() { return static_cast<CGMaterialResource *>(resource); }

namespace NRadEngine {
}
