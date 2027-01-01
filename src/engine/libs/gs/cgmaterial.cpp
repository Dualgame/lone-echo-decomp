#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgmaterial.h"
#include "gs/cgshadersetresource.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/cgmaterialresource.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/cerrmsg.h"

namespace NRadEngine {
int CGMaterial::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    int erval = LoadResource<CGMaterialResource>(assetid, nullptr);
    if (erval)
        return erval;
    if (recursiveload) {
        CGMaterialResource *matresource = Resource();
        const CMap<unsigned int, CSymbol64> &permutations = matresource->Permutations();
        const unsigned __int64 numshaders = permutations.Used();
        shaders.SetExpansion(1);
        shaders.Grow(nullptr, numshaders);
        for (unsigned __int64 i = 0; i < numshaders; ++i)
            RAD_RETURN_ON_ERROR(shaders[i].LoadAndInit(permutations.GetValue(i), 0));
    }
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CGMaterial::Unload(unsigned int recursive)
{
    if (recursive) {
        const auto count = shaders.Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            RAD_RETURN_ON_ERROR(shaders[i].UnloadAndShutdown());
        }
        shaders.RemoveAll();
    }
    return CResourceInstance::Unload(1);
}
}

namespace NRadEngine {
int CGMaterial::Initialize() {
    CGMaterialResource &matresource = *static_cast<CGMaterialResource *>(resource);
    blendmode = static_cast<EBlendMode>(matresource.Data().blendmode);
    materialprops = matresource.GetMaterialProperties();
    return CResourceInstance::Initialize();
}
}

namespace NRadEngine {
const CTable<CSymbol64> &CGMaterial::UVSets() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().uvsets;
}

const C4Vector &CGMaterial::BakeColor() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().bakecolor;
}

const C4Vector &CGMaterial::BakeEmissiveColor() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().bakeemissivecolor;
}

unsigned int CGMaterial::DoubleSided() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().flags.True(1);
}
}

namespace NRadEngine {
int CGMaterial::Shutdown() { return CResourceInstance::Shutdown(); }
}
namespace NRadEngine {
const SGMaterialData &CGMaterial::MaterialData() const
{
    return *static_cast<const CGMaterialResource *>(resource)->data;
}
}

namespace NRadEngine {
unsigned int CGMaterial::CastShadows() const
{
    const unsigned int castshadows = static_cast<const CGMaterialResource *>(resource)->Data().flags.True(2);
    return castshadows && IsShadowMaterialType((EMaterialType)static_cast<const CGMaterialResource *>(resource)->Data().mattype);
}
}

namespace NRadEngine {
unsigned int CGMaterial::GIOccluder() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().flags.True(4);
}

unsigned int CGMaterial::GIReceiver() const {
    RAD_ASSERT(resource != 0);
    return static_cast<const CGMaterialResource *>(resource)->Data().flags.True(8);
}
}

namespace NRadEngine {
float CGMaterial::ShadowFadeDistance() const
{
    return static_cast<const CGMaterialResource *>(resource)->Data().shadowfadedist;
}
}

namespace NRadEngine {
const void *CGMaterial::GetMaterialProperties(unsigned int permutation, unsigned __int64 &size) const
{
    size = materialprops.Size();
    return size ? materialprops.Get() : 0;
}
}

namespace NRadEngine {
void *CGMaterial::GetMaterialProperties(unsigned int permutation, unsigned __int64 &size)
{
    size = materialprops.Size();
    return size ? materialprops.Get() : 0;
}
const CMap<CSymbol64, unsigned int> &CGMaterial::GetMaterialPropertyOffsetMap(unsigned int permutation) const
{
    return static_cast<const CGMaterialResource *>(resource)->GetMaterialPropertyOffsetMap();
}
}

namespace NRadEngine {
CSymbol64 CGMaterial::LookUpShaderSetID(unsigned int permutationkey) const {
    RAD_ASSERT(resource != 0);
    const CGMaterialResource *materialresource = static_cast<const CGMaterialResource *>(resource);
    unsigned __int64 idx = ~0ULL;
    const CMap<unsigned int, CSymbol64> &permutations = materialresource->Permutations();
    if (permutations.FindKey(permutationkey, idx))
        return permutations.GetValue(idx);
    else
        return kEmptySymbol;
}
}

namespace NRadEngine {
const CGShaderSetInstance *CGMaterial::GetShaderSet(unsigned int permutationkey) const
{
    const CGMaterialResource *materialresource = static_cast<const CGMaterialResource *>(resource);
    unsigned __int64 idx = ~0ULL;
    const CMap<unsigned int, CSymbol64> &permutations = materialresource->data->permutations;

    if (permutations.FindKey(permutationkey, idx))
        return &shaders[idx];

    return 0;
}
}

namespace NRadEngine {
static const char *const kMaterialTypeNames[] = {
    "Deferred Opaque", "Forward Opaque", "Forward Transparent", "Low-Res Transparent", "Solid Transparent", "Full Screen Effect", "Particles", "2D",
    "Debug", "Alpha Tested", "Skirt", "Refraction", "Hair", "Skydome", "Outline", "Outline Depth Fail",
    "Transparent (Post AA)"};
inline const char *CGMaterial::GetMaterialTypeName(EMaterialType type) { return kMaterialTypeNames[type]; }

int CGMaterial::CheckMaterialType(const CGMaterial &material, CFlagsT<unsigned int, 1> validtypes)
{
    const EMaterialType type = material.MaterialType();
    if (!validtypes.True_(type)) {
        CFixedStringT<256> msg("Material type \"");
        msg += GetMaterialTypeName(type);
        msg += "\" is invalid";
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgmaterial.cpp", 0x15f, RAD_SYM("RAD:CODE ERROR"), "%s", msg.Ascii());
    }
    return 0;
}
}

namespace NRadEngine {
SGBlendStateDesc CGMaterial::ConvertToBlendState(EBlendMode blendmode, unsigned int writemask)
{
    SGBlendStateDesc desc;
    desc.alphatocoverage = 0;
    desc.seperateblend = 0;
    SGRTBlendStateDesc &blend = desc.rtblends[0];
    for (unsigned __int64 i = 0; i < 8; ++i)
        desc.rtblends[i].colorwritemask = writemask;
    switch (blendmode) {
    case eBlendOpaque:
        blend.enable = 0;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendAdditive:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendSubtractive:
        blend.enable = 1;
        blend.coloreq = eEqSub;
        blend.alphaeq = eEqSub;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendMultiply:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eDstColor;
        blend.colordestop = eBlendZero;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendDarken:
        blend.enable = 1;
        blend.coloreq = eEqMin;
        blend.alphaeq = eEqMin;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendLighten:
        blend.enable = 1;
        blend.coloreq = eEqMax;
        blend.alphaeq = eEqMax;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendScreen:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eBlendOne;
        blend.colordestop = eInvDstColor;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendTransparent:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eSrcAlpha;
        blend.colordestop = eInvSrcAlpha;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendLinearDodge:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eSrcAlpha;
        blend.colordestop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendLinearBurn:
        blend.enable = 1;
        blend.coloreq = eEqSub;
        blend.alphaeq = eEqSub;
        blend.colorsrcop = eSrcAlpha;
        blend.colordestop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendSkirt:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eSrcAlpha;
        blend.colordestop = eInvSrcAlpha;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        blend.colorwritemask = 7;
        break;
    case eBlendPremultipledAlpha:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eBlendOne;
        blend.colordestop = eInvSrcAlpha;
        blend.alphasrcop = eBlendOne;
        blend.alphadestop = eInvSrcAlpha;
        break;
    case eBlendTranslucent:
        blend.enable = 1;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colorsrcop = eBlendOne;
        blend.colordestop = eSrc1Color;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendMin:
        blend.enable = 1;
        blend.coloreq = eEqMin;
        blend.alphaeq = eEqMin;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendMax:
        blend.enable = 1;
        blend.coloreq = eEqMax;
        blend.alphaeq = eEqMax;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendAlphaToCoverage:
        desc.alphatocoverage = 1;
        blend.enable = 0;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    case eBlendNoColorWrites:
        blend.enable = 0;
        blend.coloreq = eEqAdd;
        blend.alphaeq = eEqAdd;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        for (unsigned __int64 i = 0; i < 8; ++i)
            desc.rtblends[i].colorwritemask = 0;
        break;
    case eBlendReverseSubtractive:
        blend.enable = 1;
        blend.coloreq = eEqRevSub;
        blend.alphaeq = eEqRevSub;
        blend.colordestop = eBlendOne;
        blend.colorsrcop = eBlendOne;
        blend.alphadestop = eBlendOne;
        blend.alphasrcop = eBlendOne;
        break;
    default:
        do { } while (0);
        break;
    }
    return desc;
}
}

namespace NRadEngine {
int CGMaterial::CheckObjectMaterialType(const CGMaterial &material) { return CheckMaterialType(material, CFlagsT<unsigned int, 1>(0x1fe1f)); }
}

namespace NRadEngine {
unsigned int CGMaterial::IsMainPassMaterialType(CGMaterial::EMaterialType type)
{
    return (type >= 1 && type <= 4) || (type >= 9 && type <= 16);
}
}

namespace NRadEngine {
unsigned int CGMaterial::IsShadowMaterialType(CGMaterial::EMaterialType type)
{
    return type == eMTDeferredOpaque || type == eMTForwardOpaque || type == eMTAlphaTested || type == eMTHair || type == eMTForwardTransparent || type == eMTSolidTransparent || type == eMTLowResTransparent;
}
}

namespace NRadEngine {
unsigned int CGMaterial::IsPrepassMaterialType(CGMaterial::EMaterialType type)
{
    switch (type) {
    case (CGMaterial::EMaterialType)0:
    case (CGMaterial::EMaterialType)1:
    case (CGMaterial::EMaterialType)4:
    case (CGMaterial::EMaterialType)9:
    case (CGMaterial::EMaterialType)12:
        return 1;
    default:
        return 0;
    }
}
}

namespace NRadEngine {
unsigned int CGMaterial::IsTransparentMaterialType(CGMaterial::EMaterialType type)
{
    switch (type) {
    case (CGMaterial::EMaterialType)2:
    case (CGMaterial::EMaterialType)3:
    case (CGMaterial::EMaterialType)4:
    case (CGMaterial::EMaterialType)10:
    case (CGMaterial::EMaterialType)11:
    case (CGMaterial::EMaterialType)16:
        return 1;
    default:
        return 0;
    }
}
}

namespace NRadEngine {
unsigned int CGMaterial::UseDepthOnlyPermutation(EMaterialType type, unsigned int force, unsigned int shadow, CFlagsT<unsigned int, 1> matflags) {
    if (type == eMTAlphaTested || force || matflags.True(64))
        return 1;
    if (IsTransparentMaterialType(type) && IsShadowMaterialType(type) && shadow)
        return 1;
    return 0;
}

unsigned int CGMaterial::MakeDepthOnlyPermutation(unsigned int permutationkey) {
    unsigned int key = permutationkey;
    key &= ~0x8u;
    key &= ~0xf80000u;
    key &= ~0x2000u;
    key &= ~0x80u;
    key &= ~0x400u;
    key &= ~0x800u;
    key |= 0x10;
    return key;
}

unsigned int CGMaterial::UsePrepassPermutation(EMaterialType type, unsigned int force, CFlagsT<unsigned int, 1> matflags) {
    if (type == eMTAlphaTested || type == eMTSolidTransparent || force || matflags.True(64))
        return 1;
    return 0;
}

unsigned int CGMaterial::MakePrepassPermutation(unsigned int permutationkey) {
    unsigned int key = permutationkey;
    key &= ~0x8u;
    key &= ~0xf80000u;
    key &= ~0x2000u;
    key &= ~0x80u;
    key &= ~0x400u;
    key &= ~0x800u;
    key |= 0x20;
    return key;
}

SGBlendStateDesc CGMaterial::BlendState() const { return ConvertToBlendState(blendmode, 15); }
}

namespace NRadEngine {
unsigned int CGMaterial::ShadowDrawMask(EMaterialType type)
{
    unsigned int mask = 1;
    if (type == eMTAlphaTested)
        mask = 2;
    if (IsTransparentMaterialType(type))
        mask = 4;
    return mask;
}
}

namespace NRadEngine {
const char *const CGMaterial::kMaterialCBName = "SGMaterialParams";
}

namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_cgmaterial(void *p) { new (p) CGShaderSetInstance; }
#pragma inline_depth()
}
