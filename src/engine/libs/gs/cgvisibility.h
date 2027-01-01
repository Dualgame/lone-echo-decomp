#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include <stddef.h>
namespace NRadEngine { class CGVisibilityData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SActorVisResult; }
namespace NRadEngine {
struct SActorVisResult {
public:
    unsigned short vpmask;
    SActorVisResult();
};
}
static_assert(sizeof(::NRadEngine::SActorVisResult) == 2, "sizeof NRadEngine::SActorVisResult");
static_assert(offsetof(::NRadEngine::SActorVisResult, vpmask) == 0, "offsetof NRadEngine::SActorVisResult::vpmask");
namespace NRadEngine {
class CGVisibility {
public:
    const ::NRadEngine::CGVisibilityData * visdata;
    CGVisibility();
    ~CGVisibility();
    void Initialize(const ::NRadEngine::CGVisibilityData &);
    void Shutdown();
    void Query(const ::NRadEngine::C3Vector &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > *, unsigned int, const ::NRadEngine::C3Vector *) const;
    void Query(unsigned __int64, unsigned __int64, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > *) const;
    void QueryShadowLight(unsigned int, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &, const ::NRadEngine::CFlagsT<unsigned int,1> * &) const;
    void GetVisibleRegions(const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > &, ::NRadEngine::CSimpleTable<::NRadEngine::COBB> &, ::NRadEngine::CSimpleTable<unsigned short> &) const;
    ::NRadEngine::SActorVisResult ActorQuery(unsigned int, const ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > &) const;
    unsigned __int64 GetCascadeLightOffset(const ::NRadEngine::C3Vector &) const;
    unsigned int MeshOffset() const;
    unsigned int LightOffset() const;
    unsigned int VolumeOffset() const;
    unsigned int RegionOffset() const;
    unsigned int ParticleOffset() const;
    unsigned int GPUParticleOffset() const;
    unsigned int InstanceOffset() const;
    unsigned int DecalOffset() const;
    unsigned int Initialized() const;
    unsigned __int64 NumVisObjects() const;
    unsigned __int64 VisibilityStringSize() const;
    unsigned __int64 ShadowVisibilityStringSize() const;
    unsigned __int64 CascadeVisibilityStringSize() const;
    const ::NRadEngine::CGVisibilityData * VisData() const;
    unsigned __int64 NumSectors() const;
    unsigned __int64 NumRegions() const;
};
}
static_assert(sizeof(::NRadEngine::CGVisibility) == 8, "sizeof NRadEngine::CGVisibility");
static_assert(offsetof(::NRadEngine::CGVisibility, visdata) == 0, "offsetof NRadEngine::CGVisibility::visdata");

#include "engine/libs/gs/data/cgvisibilitydata.h"
namespace NRadEngine { inline unsigned __int64 CGVisibility::NumRegions() const { return visdata ? visdata->regionboxes.Used() : 0; } }

inline NRadEngine::CGVisibility::CGVisibility() : visdata(nullptr) {}
inline NRadEngine::CGVisibility::~CGVisibility() {}

namespace NRadEngine {
inline unsigned __int64 CGVisibility::NumSectors() const { return visdata ? visdata->sectorobbs.Used() : 0; }
inline unsigned int CGVisibility::InstanceOffset() const { return visdata ? visdata->offsets.instanceoffset : 0; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SActorVisResult::SActorVisResult() : vpmask(0) {}

inline const ::NRadEngine::CGVisibilityData * NRadEngine::CGVisibility::VisData() const { return visdata; }
