#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/clinearallocator.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/cgbuffer.h"
#include <stddef.h>
namespace NRadEngine { struct SGStaticInstancesData; }
namespace NRadEngine { class CGInstancedMesh; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CGStaticInstanceResource; }
namespace NRadEngine { struct CGStaticInstanceResourceInit; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGMeshRenderContext; }
namespace NRadEngine { struct SGMeshShadowRenderContext; }
namespace NRadEngine { struct SGMeshCascadeRenderContext; }
namespace NRadEngine {
class CGStaticInstances {
public:
    enum EInitializeState : int { eNone = 0, eInitPre = 1, eInitStaticMeshes = 2, eInitPost = 3, eDone = 4 };
    const ::NRadEngine::SGStaticInstancesData *instancedata = nullptr;
    ::NRadEngine::CTableXT<::NRadEngine::CGInstancedMesh> meshes;
    ::NRadEngine::CTable<unsigned short> lodfadeoffsetscpu;
    ::NRadEngine::CTable<unsigned int> instviscount;
    ::NRadEngine::CTable<unsigned int> instdithercount;
    ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > activemeshstr;
    unsigned int totalinstmeshes = 0;
    unsigned int totalinstances = 0;
    unsigned int totalnumlods = 0;
    unsigned int numvisentries = 0;
    ::NRadEngine::CGStaticInstances::EInitializeState initstate = (::NRadEngine::CGStaticInstances::EInitializeState)0;
    unsigned int currmeshinit = 0;
    unsigned short *mappedvisindices = nullptr;
    unsigned short *mappedlodfadeamts = nullptr;
    unsigned short *mappedlodfadeoffs = nullptr;
    ::NRadEngine::CGBuffer visbuffer;
    ::NRadEngine::CGBuffer lodfadeamtbuffer;
    ::NRadEngine::CGBuffer lodfadeoffsbuffer;
    ::NRadEngine::CLinearAllocator gpulinearallocator;
    ::NRadEngine::TTaskGroup * taskgroup = nullptr;
protected:
    int PrivInitialize(::NRadEngine::CGStaticInstanceResource *, ::NRadEngine::CGStaticInstanceResourceInit &);
public:
    int Initialize(::NRadEngine::CGStaticInstanceResource *, ::NRadEngine::CGStaticInstanceResourceInit &);
    int AsyncInitialize(::NRadEngine::CGStaticInstanceResource *, ::NRadEngine::CGStaticInstanceResourceInit &);
    int Shutdown();
    void CalcLODFadeAmounts(::NRadEngine::CSimpleTable<float> &, const ::NRadEngine::C3Vector &);
    void BeginUpdateBuffers();
    void UpdateLODFadeBuffer(unsigned __int64, const ::NRadEngine::CSimpleTable<float> &);
    void UpdateVisBuffer(unsigned __int64, unsigned __int64, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CSimpleTable<float> &, const unsigned int);
    void UpdateVisBufferShadow(unsigned __int64, const ::NRadEngine::CFlagsT<unsigned int,1> *, const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<float> > &, const unsigned int, const unsigned int);
    void UpdateVisBufferShadowDyn(unsigned __int64, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<float> > &, const unsigned int);
    void UpdateVisBufferCascade(unsigned __int64, unsigned __int64, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CSimpleTable<float> &, unsigned int, unsigned int, unsigned __int64);
    void UpdateVisBufferCascadeVis(unsigned __int64, unsigned __int64, const ::NRadEngine::CFlagsT<unsigned int,1> *, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CSimpleTable<float> &, unsigned int, unsigned int, unsigned __int64);
    void EndUpdateBuffers();
    unsigned int Render(::NRadEngine::SGMeshRenderContext &);
    unsigned int RenderShadow(::NRadEngine::SGMeshShadowRenderContext &);
    unsigned int RenderShadowCascade(::NRadEngine::SGMeshCascadeRenderContext &, unsigned int);
    unsigned int Initialized() const;
    unsigned __int64 NumTotalMeshes() const;
    unsigned __int64 NumTotalInstances() const;
    unsigned __int64 NumTotalLODs() const;
    unsigned __int64 NumVisEntries() const;
    unsigned __int64 LODFadeAmountSize() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGInstancedMesh> & Meshes() const;
};
}
static_assert(sizeof(::NRadEngine::CGStaticInstances) == 552, "sizeof NRadEngine::CGStaticInstances");
static_assert(offsetof(::NRadEngine::CGStaticInstances, instancedata) == 0, "offsetof NRadEngine::CGStaticInstances::instancedata");
static_assert(offsetof(::NRadEngine::CGStaticInstances, meshes) == 8, "offsetof NRadEngine::CGStaticInstances::meshes");
static_assert(offsetof(::NRadEngine::CGStaticInstances, lodfadeoffsetscpu) == 64, "offsetof NRadEngine::CGStaticInstances::lodfadeoffsetscpu");
static_assert(offsetof(::NRadEngine::CGStaticInstances, instviscount) == 120, "offsetof NRadEngine::CGStaticInstances::instviscount");
static_assert(offsetof(::NRadEngine::CGStaticInstances, instdithercount) == 176, "offsetof NRadEngine::CGStaticInstances::instdithercount");
static_assert(offsetof(::NRadEngine::CGStaticInstances, activemeshstr) == 232, "offsetof NRadEngine::CGStaticInstances::activemeshstr");
static_assert(offsetof(::NRadEngine::CGStaticInstances, totalinstmeshes) == 264, "offsetof NRadEngine::CGStaticInstances::totalinstmeshes");
static_assert(offsetof(::NRadEngine::CGStaticInstances, totalinstances) == 268, "offsetof NRadEngine::CGStaticInstances::totalinstances");
static_assert(offsetof(::NRadEngine::CGStaticInstances, totalnumlods) == 272, "offsetof NRadEngine::CGStaticInstances::totalnumlods");
static_assert(offsetof(::NRadEngine::CGStaticInstances, numvisentries) == 276, "offsetof NRadEngine::CGStaticInstances::numvisentries");
static_assert(offsetof(::NRadEngine::CGStaticInstances, initstate) == 280, "offsetof NRadEngine::CGStaticInstances::initstate");
static_assert(offsetof(::NRadEngine::CGStaticInstances, currmeshinit) == 284, "offsetof NRadEngine::CGStaticInstances::currmeshinit");
static_assert(offsetof(::NRadEngine::CGStaticInstances, mappedvisindices) == 288, "offsetof NRadEngine::CGStaticInstances::mappedvisindices");
static_assert(offsetof(::NRadEngine::CGStaticInstances, mappedlodfadeamts) == 296, "offsetof NRadEngine::CGStaticInstances::mappedlodfadeamts");
static_assert(offsetof(::NRadEngine::CGStaticInstances, mappedlodfadeoffs) == 304, "offsetof NRadEngine::CGStaticInstances::mappedlodfadeoffs");
static_assert(offsetof(::NRadEngine::CGStaticInstances, visbuffer) == 312, "offsetof NRadEngine::CGStaticInstances::visbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstances, lodfadeamtbuffer) == 360, "offsetof NRadEngine::CGStaticInstances::lodfadeamtbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstances, lodfadeoffsbuffer) == 408, "offsetof NRadEngine::CGStaticInstances::lodfadeoffsbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstances, gpulinearallocator) == 456, "offsetof NRadEngine::CGStaticInstances::gpulinearallocator");
static_assert(offsetof(::NRadEngine::CGStaticInstances, taskgroup) == 544, "offsetof NRadEngine::CGStaticInstances::taskgroup");

inline unsigned __int64 NRadEngine::CGStaticInstances::NumTotalLODs() const { return totalnumlods; }
inline unsigned __int64 NRadEngine::CGStaticInstances::LODFadeAmountSize() const { return (NumTotalLODs() + 3) / 4 * 4; }

inline unsigned __int64 NRadEngine::CGStaticInstances::NumTotalMeshes() const { return totalinstmeshes; }

inline unsigned int NRadEngine::CGStaticInstances::Initialized() const { return initstate == eDone ? 1 : 0; }

inline const ::NRadEngine::CTableXT<::NRadEngine::CGInstancedMesh> & NRadEngine::CGStaticInstances::Meshes() const { return meshes; }
