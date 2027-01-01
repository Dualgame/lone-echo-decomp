#include "error/errormacros.h"
#include <new>
#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "containers/cstack.h"
#include "essentials/padding.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "error/cerrmsg.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/csphere.h"
#include "containers/cspheretree.h"
#include "containers/cspheretreebuilder.h"

namespace NRadEngine {

CSphereTree::CSphereTree()
{
}

CSphereTree::~CSphereTree()
{
    Reset();
}

void CSphereTree::Reset()
{
    nodes.Reset();
}

int CSphereTree::Build(const CTable<unsigned int> &uids, const CTable<CSphere> &spheres)
{
    if (spheres.Used() == 0)
        return 0;

    CSphereTreeBuilder builder;
    for (unsigned __int64 sphereidx = 0; sphereidx < spheres.Used(); ++sphereidx) {
        RAD_CHECK(builder.AddObject(uids[sphereidx], spheres[sphereidx]));
    }

    RAD_CHECK(builder.Finalize(nodes));

    return 0;
}

}
