#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/cgrawvertexbuffer.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { struct SGDamageDecal; }
namespace NRadEngine { struct SGBloodDecal; }
namespace NRadEngine { struct SGScorchDecal; }
namespace NRadEngine { struct SGEmissiveDecal; }
namespace NRadEngine { class CGRenderTargetState; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
struct SGDecalDraw {
public:
    ::NRadEngine::CGDrawData draw;
    unsigned __int64 texslot0 = 0xffffffffffffffff;
    unsigned __int64 texslot1 = 0xffffffffffffffff;
    unsigned __int64 bufferslotvs = 0xffffffffffffffff;
    unsigned __int64 bufferslotps = 0xffffffffffffffff;
};
}
static_assert(sizeof(::NRadEngine::SGDecalDraw) == 680, "sizeof NRadEngine::SGDecalDraw");
static_assert(offsetof(::NRadEngine::SGDecalDraw, draw) == 0, "offsetof NRadEngine::SGDecalDraw::draw");
static_assert(offsetof(::NRadEngine::SGDecalDraw, texslot0) == 648, "offsetof NRadEngine::SGDecalDraw::texslot0");
static_assert(offsetof(::NRadEngine::SGDecalDraw, texslot1) == 656, "offsetof NRadEngine::SGDecalDraw::texslot1");
static_assert(offsetof(::NRadEngine::SGDecalDraw, bufferslotvs) == 664, "offsetof NRadEngine::SGDecalDraw::bufferslotvs");
static_assert(offsetof(::NRadEngine::SGDecalDraw, bufferslotps) == 672, "offsetof NRadEngine::SGDecalDraw::bufferslotps");
namespace NRadEngine {
class CGDecalRenderer {
public:
    ::NRadEngine::CTable<::NRadEngine::SGDamageDecal> damage;
    ::NRadEngine::CTable<::NRadEngine::SGBloodDecal> blood;
    ::NRadEngine::CTable<::NRadEngine::SGScorchDecal> scorches;
    ::NRadEngine::CTable<::NRadEngine::SGEmissiveDecal> emissive;
    ::NRadEngine::SGDecalDraw damagedraw;
    ::NRadEngine::SGDecalDraw blooddraw;
    ::NRadEngine::SGDecalDraw scorchdraw;
    ::NRadEngine::SGDecalDraw emissivedraw;
    ::NRadEngine::CGMaterial material;
    ::NRadEngine::CGRawVertexBuffer vb;
    ::NRadEngine::CGRawIndexBuffer ib;
    ::NRadEngine::SGBlendState bulletblendstate;
    ::NRadEngine::SGBlendState bloodblendstate;
    ::NRadEngine::SGBlendState scorchblendstate;
    ::NRadEngine::SGBlendState emissiveblendstate;
    ::NRadEngine::CGBuffer decalbuffer;
    ::NRadEngine::CGBuffer transparentbuffer;
    CGDecalRenderer() {}
    ~CGDecalRenderer() {}
    int Initialize(const ::NRadEngine::CGRenderTargetState &, const ::NRadEngine::CGRenderTargetState &);
    int Shutdown();
    void Render(::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderTransparents(::NRadEngine::SGThreadContext &, unsigned __int64);
    void AddDamage(const ::NRadEngine::SGDamageDecal &);
    void AddDamage(const ::NRadEngine::C44Matrix &, float, float, unsigned int, const ::NRadEngine::SGTexture *, const ::NRadEngine::SGTexture *, unsigned short);
    void AddDamage(const ::NRadEngine::CTransfQS &, float, float, unsigned int, const ::NRadEngine::SGTexture *, const ::NRadEngine::SGTexture *, unsigned short);
    void AddBlood(const ::NRadEngine::SGBloodDecal &);
    void AddBlood(const ::NRadEngine::C44Matrix &, float, unsigned int, const ::NRadEngine::SGTexture *, unsigned short);
    void AddBlood(const ::NRadEngine::CTransfQS &, float, unsigned int, const ::NRadEngine::SGTexture *, unsigned short);
    void AddScorch(const ::NRadEngine::SGScorchDecal &);
    void AddScorch(const ::NRadEngine::C44Matrix &, float, unsigned int, const ::NRadEngine::SGTexture *, unsigned short);
    void AddScorch(const ::NRadEngine::CTransfQS &, float, unsigned int, const ::NRadEngine::SGTexture *, unsigned short);
    void AddEmissive(const ::NRadEngine::SGEmissiveDecal &);
    void AddEmissive(const ::NRadEngine::C44Matrix &, float, float, const ::NRadEngine::SGTexture *, unsigned short);
    void AddEmissive(const ::NRadEngine::CTransfQS &, float, float, const ::NRadEngine::SGTexture *, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CGDecalRenderer) == 3312, "sizeof NRadEngine::CGDecalRenderer");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, damage) == 0, "offsetof NRadEngine::CGDecalRenderer::damage");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, blood) == 56, "offsetof NRadEngine::CGDecalRenderer::blood");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, scorches) == 112, "offsetof NRadEngine::CGDecalRenderer::scorches");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, emissive) == 168, "offsetof NRadEngine::CGDecalRenderer::emissive");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, damagedraw) == 224, "offsetof NRadEngine::CGDecalRenderer::damagedraw");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, blooddraw) == 904, "offsetof NRadEngine::CGDecalRenderer::blooddraw");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, scorchdraw) == 1584, "offsetof NRadEngine::CGDecalRenderer::scorchdraw");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, emissivedraw) == 2264, "offsetof NRadEngine::CGDecalRenderer::emissivedraw");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, material) == 2944, "offsetof NRadEngine::CGDecalRenderer::material");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, vb) == 3088, "offsetof NRadEngine::CGDecalRenderer::vb");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, ib) == 3136, "offsetof NRadEngine::CGDecalRenderer::ib");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, bulletblendstate) == 3184, "offsetof NRadEngine::CGDecalRenderer::bulletblendstate");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, bloodblendstate) == 3192, "offsetof NRadEngine::CGDecalRenderer::bloodblendstate");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, scorchblendstate) == 3200, "offsetof NRadEngine::CGDecalRenderer::scorchblendstate");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, emissiveblendstate) == 3208, "offsetof NRadEngine::CGDecalRenderer::emissiveblendstate");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, decalbuffer) == 3216, "offsetof NRadEngine::CGDecalRenderer::decalbuffer");
static_assert(offsetof(::NRadEngine::CGDecalRenderer, transparentbuffer) == 3264, "offsetof NRadEngine::CGDecalRenderer::transparentbuffer");

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/decaltypes.h"
