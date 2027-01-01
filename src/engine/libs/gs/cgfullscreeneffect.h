#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrendertargetstate.h"
#include "engine/libs/gs/gstypes.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGDrawData; }
namespace NRadEngine { struct SGRenderStateDesc; }
namespace NRadEngine { struct SGFSEffectInit; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGRenderTargetState; }
namespace NRadEngine {
struct SGFSEffectInit {
public:
    const char * name;
    ::NRadEngine::CSymbol64 assetid;
    unsigned char usequad;
    unsigned char creatertstate;
    ::NRadEngine::SPad<6> padding;
    ::NRadEngine::SGRenderStateDesc renderstate;
    ::NRadEngine::CGRenderTargetState::SGRTState rtstate;
    SGFSEffectInit()
        : name("")
        , assetid()
        , usequad(0)
        , creatertstate(1)
        , padding(0)
        , rtstate()
    {
        renderstate.rsstate = eRSNoCull;
        renderstate.dsstate = eDSNoDepthTest;
        renderstate.blendmode = eBlendOpaque;
    }
};
}
static_assert(sizeof(::NRadEngine::SGFSEffectInit) == 272, "sizeof NRadEngine::SGFSEffectInit");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, name) == 0, "offsetof NRadEngine::SGFSEffectInit::name");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, assetid) == 8, "offsetof NRadEngine::SGFSEffectInit::assetid");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, usequad) == 16, "offsetof NRadEngine::SGFSEffectInit::usequad");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, creatertstate) == 17, "offsetof NRadEngine::SGFSEffectInit::creatertstate");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, padding) == 18, "offsetof NRadEngine::SGFSEffectInit::padding");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, renderstate) == 24, "offsetof NRadEngine::SGFSEffectInit::renderstate");
static_assert(offsetof(::NRadEngine::SGFSEffectInit, rtstate) == 40, "offsetof NRadEngine::SGFSEffectInit::rtstate");
namespace NRadEngine {
class CGFullScreenEffect {
public:
    ::NRadEngine::CGRenderTargetState rtstate;
    ::NRadEngine::CGMaterial material;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> aliases;
    ::NRadEngine::CTable<unsigned int> permutations;
    ::NRadEngine::CTableXT<::NRadEngine::CGDrawData> draws;
    unsigned int initialized;
    unsigned short usequad;
    unsigned short creatertstate;
    ::NRadEngine::CFixedStringT<64> name_;
protected:
    int InitDrawData(::NRadEngine::CSymbol64, const ::NRadEngine::SGRenderStateDesc &);
    int ShutdownDrawData();
public:
    CGFullScreenEffect() : initialized(0), usequad(0), creatertstate(0) {}
    int Initialize(const ::NRadEngine::SGFSEffectInit &);
    int Shutdown();
    void SetMapAlias(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void AddPermutation(unsigned int permutation)
    {
        for (unsigned __int64 i = 0; i < permutations.Used(); ++i) {
            if (permutations[i] == permutation)
                return;
        }
        permutations.Grow(permutation);
    }
    void SetGenericTexture(unsigned __int64, ::NRadEngine::CSymbol64);
    void OverrideTexture(::NRadEngine::CSymbol64, const ::NRadEngine::SGTexture *);
    void OverrideBuffer(::NRadEngine::CSymbol64, const ::NRadEngine::SGBufferInput *);
    void Render(unsigned __int64, ::NRadEngine::SGThreadContext &, unsigned int);
    void OnResize();
    ::NRadEngine::CGRenderTargetState & RTState();
};
}
static_assert(sizeof(::NRadEngine::CGFullScreenEffect) == 1024, "sizeof NRadEngine::CGFullScreenEffect");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, rtstate) == 0, "offsetof NRadEngine::CGFullScreenEffect::rtstate");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, material) == 632, "offsetof NRadEngine::CGFullScreenEffect::material");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, aliases) == 776, "offsetof NRadEngine::CGFullScreenEffect::aliases");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, permutations) == 840, "offsetof NRadEngine::CGFullScreenEffect::permutations");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, draws) == 896, "offsetof NRadEngine::CGFullScreenEffect::draws");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, initialized) == 952, "offsetof NRadEngine::CGFullScreenEffect::initialized");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, usequad) == 956, "offsetof NRadEngine::CGFullScreenEffect::usequad");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, creatertstate) == 958, "offsetof NRadEngine::CGFullScreenEffect::creatertstate");
static_assert(offsetof(::NRadEngine::CGFullScreenEffect, name_) == 960, "offsetof NRadEngine::CGFullScreenEffect::name_");
namespace NRadEngine {
}

inline ::NRadEngine::CGRenderTargetState & NRadEngine::CGFullScreenEffect::RTState() { return rtstate; }

namespace NRadEngine {
}

#include "engine/libs/gs/cgdrawdata.h"
namespace NRadEngine {
}
