#include "animation/cattachment.h"
#include "presence/ctarget.h"
#include "presence/cpresence.h"
#include "animation/canimtree.h"
#include "animation/cevaluator.h"
#include "animation/cphaseblendutil.h"
#include "animation/canimsamplemask.h"
#include "numerics/ctransf.h"
#include "animation/crootevaluator.h"
#include "engine/libs/animation/ctransitionmanager.h"

namespace NRadEngine {
CAttachment::CAttachment() : childtree(0), hasresumecache(0), padding(0), changetag(0), onattachcb(0), onattachctxt(0)
{
    childtree = CTarget(0);
}
}

namespace NRadEngine {
CAttachment::~CAttachment()
{
    CPresenceTagged *p = childtree.Target_();
    if (p) {
        CAnimTree *t = prcast_<CAnimTree>(childtree.Target_());
        if (!t->flags.True(1) && !(t->mode == ePlayOnceAndKill && t->root && t->root->flags.True(1)))
            t->flags.Set(1);
    }
}
}

namespace NRadEngine {
void CAttachment::Set(CTarget tree)
{
    CAnimTree *t = prcast_<CAnimTree>(tree.Target_());
    CAnimTree *oldtree = prcast_<CAnimTree>(childtree.Target_());
    if (oldtree)
        oldtree->flags.Set(1);
    childtree = tree;
    if (t)
        t->root->AttachTo(this);
}
}

namespace NRadEngine {
void CAttachment::TransitionTo(CTarget target, const STransitionParms &parms, CAnimSampleMask *mask, CTarget synctarget) {
    CAnimTree *tree = prcast_<CAnimTree>(target.Target_());
    RAD_ASSERT(tree);
    CAnimTree *oldchild = GetTree();
    childtree = target;
    CAnimTree *transtree = prcast_<CAnimTree>(synctarget.Target_());
    tree->Root()->AttachTo(this);
    tree->Root()->TransitionFrom(oldchild, parms, mask, transtree);
    IncChangeTag();
    if (onattachcb)
        onattachcb(onattachctxt, tree);
}
}

namespace NRadEngine {
CTarget CAttachment::Detach()
{
    const CTarget detached = childtree;
    childtree = CTarget(0);
    return detached;
}
}

namespace NRadEngine {
CAnimTree *CAttachment::GetTree() const { return prcast_<CAnimTree>(childtree.Target_()); }
}
