#pragma once

#include "engine/libs/containers/cboxtree.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
namespace NRadEngine { class CBoxTree; }
namespace NRadEngine { class CFrustumCuller; }
namespace NRadEngine {
class CFrustumCullBoxTree : public ::NRadEngine::CBoxTree {
public:
    CFrustumCullBoxTree();
    CFrustumCullBoxTree(const ::NRadEngine::CBoxTree &);
    virtual ~CFrustumCullBoxTree();
    void QueryVisibility(const ::NRadEngine::CFrustumCuller &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &) const;
    void QueryVisibilityIgnoreNearZ(const ::NRadEngine::CFrustumCuller &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &) const;
};
}
static_assert(sizeof(::NRadEngine::CFrustumCullBoxTree) == 64, "sizeof NRadEngine::CFrustumCullBoxTree");
