#include "engine/libs/components/scriptnodes/cphysicsboundingboxexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/numerics/cbox.h"
namespace NRadEngine {
void CPhysicsBoundingBoxExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CPhysicsCS> hp;
    SComponentNodeUtils::ComponentHandle(context, hp, actor, component);
    if (!hp.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "Physics", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    const CPhysicsCS::MT *pcs = hp.ComponentSystem<CPhysicsCS>();
    CBox boundingbox;
    const CTable<CPhTarget> *bodies = pcs->Bodies(hp.Component());
    if (bodies != nullptr) {
        for (unsigned __int64 i = 0, numbodies = bodies->Used(); i < numbodies; ++i) {
            const CPhBody *b = (*bodies)[i].ResolveBody();
            const CBox bb = b->ComputedBounds();
            boundingbox.Unite(bb);
        }
    }
    output.center = boundingbox.Center();
    output.width = boundingbox.Width();
    output.height = boundingbox.Height();
    output.depth = boundingbox.Depth();
    output.volume = boundingbox.Volume();
    output.surfacearea = boundingbox.SurfaceArea();
}
}
