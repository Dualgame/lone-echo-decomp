#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { struct SGStaticInstanceTypeData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SActorVisResult; }
namespace NRadEngine { class CGMesh; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { struct SGMeshRenderContext; }
namespace NRadEngine { struct SGMeshShadowRenderContext; }
namespace NRadEngine { struct SGMeshCascadeRenderContext; }
namespace NRadEngine {
class CGDynInstanceRenderer {
public:
    struct SMeshSlot {
    public:
        ::NRadEngine::CGMesh *mesh = nullptr;
        ::NRadEngine::C3Vector sortpos;
        unsigned int viewportmask = 0;
        unsigned int instslot = 0xffffffff;
        unsigned int visstridx = 0xffffffff;
    };
    struct SSlotData {
    public:
        unsigned int meshoffset = 0;
        unsigned int nummeshes = 0;
    };
    ::NRadEngine::CAllocator *gpualloc = nullptr;
    const ::NRadEngine::CGBuffer *instbuff = nullptr;
    const ::NRadEngine::CGBuffer *prevxformbuff = nullptr;
    const ::NRadEngine::CGBuffer *gibuff = nullptr;
    const ::NRadEngine::CGBuffer *visbuff = nullptr;
    ::NRadEngine::CGBuffer offsetsbuff;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGStaticInstanceTypeData> instslots;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDynInstanceRenderer::SSlotData> slotdata;
    ::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> sortpositions;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGBufferInput> slotoffsets;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDynInstanceRenderer::SMeshSlot> meshes;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > *cullingstrs = nullptr;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SActorVisResult> *visibility = nullptr;
    static const unsigned __int64 kInstanceDataDwords;
    static const unsigned __int64 kTransformDataDwords;
    static const unsigned __int64 kGIBufferDataDwords;
    ~CGDynInstanceRenderer()
    {
        Shutdown();
    }
    void Initialize(const ::NRadEngine::CGBuffer &, const ::NRadEngine::CGBuffer &, const ::NRadEngine::CGBuffer &, const ::NRadEngine::CGBuffer &, unsigned __int64, unsigned __int64, ::NRadEngine::CAllocator &);
    void Shutdown();
    void Reset();
    unsigned int AddInstanceSlot(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int AddInstanceMesh(::NRadEngine::CGMesh &, unsigned int, unsigned int, const ::NRadEngine::C3Vector &, const ::NRadEngine::SGIndirectArgs *, unsigned int, unsigned int, unsigned int, unsigned int);
    void RemoveMesh(const ::NRadEngine::CGMesh &);
    void UpdateFinished(unsigned int);
    void Render(::NRadEngine::SGMeshRenderContext &) const;
    void RenderShadow(::NRadEngine::SGMeshShadowRenderContext &) const;
    void RenderShadowCascade(::NRadEngine::SGMeshCascadeRenderContext &) const;
    unsigned int MeshOffset(unsigned int) const;
    unsigned int NumMeshes(unsigned int) const;
    void SetMeshSortPos(unsigned int, const ::NRadEngine::C3Vector &);
    void SetMeshViewportMask(unsigned int, unsigned int);
    void SetCullingStrings(const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > *);
    void SetVisibilityData(const ::NRadEngine::CSimpleTable<::NRadEngine::SActorVisResult> *);
};
}
static_assert(sizeof(::NRadEngine::CGDynInstanceRenderer) == 264, "sizeof NRadEngine::CGDynInstanceRenderer");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, gpualloc) == 0, "offsetof NRadEngine::CGDynInstanceRenderer::gpualloc");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, instbuff) == 8, "offsetof NRadEngine::CGDynInstanceRenderer::instbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, prevxformbuff) == 16, "offsetof NRadEngine::CGDynInstanceRenderer::prevxformbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, gibuff) == 24, "offsetof NRadEngine::CGDynInstanceRenderer::gibuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, visbuff) == 32, "offsetof NRadEngine::CGDynInstanceRenderer::visbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, offsetsbuff) == 40, "offsetof NRadEngine::CGDynInstanceRenderer::offsetsbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, instslots) == 88, "offsetof NRadEngine::CGDynInstanceRenderer::instslots");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, slotdata) == 120, "offsetof NRadEngine::CGDynInstanceRenderer::slotdata");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, sortpositions) == 152, "offsetof NRadEngine::CGDynInstanceRenderer::sortpositions");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, slotoffsets) == 184, "offsetof NRadEngine::CGDynInstanceRenderer::slotoffsets");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, meshes) == 216, "offsetof NRadEngine::CGDynInstanceRenderer::meshes");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, cullingstrs) == 248, "offsetof NRadEngine::CGDynInstanceRenderer::cullingstrs");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer, visibility) == 256, "offsetof NRadEngine::CGDynInstanceRenderer::visibility");
static_assert(sizeof(::NRadEngine::CGDynInstanceRenderer::SSlotData) == 8, "sizeof NRadEngine::CGDynInstanceRenderer::SSlotData");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SSlotData, meshoffset) == 0, "offsetof NRadEngine::CGDynInstanceRenderer::SSlotData::meshoffset");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SSlotData, nummeshes) == 4, "offsetof NRadEngine::CGDynInstanceRenderer::SSlotData::nummeshes");
static_assert(sizeof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot) == 32, "sizeof NRadEngine::CGDynInstanceRenderer::SMeshSlot");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot, mesh) == 0, "offsetof NRadEngine::CGDynInstanceRenderer::SMeshSlot::mesh");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot, sortpos) == 8, "offsetof NRadEngine::CGDynInstanceRenderer::SMeshSlot::sortpos");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot, viewportmask) == 20, "offsetof NRadEngine::CGDynInstanceRenderer::SMeshSlot::viewportmask");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot, instslot) == 24, "offsetof NRadEngine::CGDynInstanceRenderer::SMeshSlot::instslot");
static_assert(offsetof(::NRadEngine::CGDynInstanceRenderer::SMeshSlot, visstridx) == 28, "offsetof NRadEngine::CGDynInstanceRenderer::SMeshSlot::visstridx");

namespace NRadEngine {
inline unsigned int CGDynInstanceRenderer::MeshOffset(unsigned int slot) const { return slotdata[slot].meshoffset; }
inline unsigned int CGDynInstanceRenderer::NumMeshes(unsigned int slot) const { return slotdata[slot].nummeshes; }
inline void CGDynInstanceRenderer::SetMeshSortPos(unsigned int mesh, const C3Vector &pos) { meshes[mesh].sortpos = pos; }
}

namespace NRadEngine {
inline void CGDynInstanceRenderer::SetVisibilityData(const CSimpleTable<SActorVisResult> *visdata) { visibility = visdata; }
inline void CGDynInstanceRenderer::SetCullingStrings(const CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > *strs) { cullingstrs = strs; }
}

namespace NRadEngine {
}
