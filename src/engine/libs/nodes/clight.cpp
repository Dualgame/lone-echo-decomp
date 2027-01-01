#include "nodes/clight.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "gs/cglightinstance.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/scene/cupdatelists.h"
#include "engine/libs/scene/c3dscenegraph.h"
#include "engine/libs/gui/gui.h"

namespace NRadEngine {
CLight::CLight(const CPresenceTaggedInit &init) : CNode3D(init), allocator(0)
{
}
}

namespace NRadEngine {
CLight::~CLight() { Shutdown(); }
}

namespace NRadEngine {
SUpdateIdx CLight::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
void CLight::UpdateTransform(const SCullContext &context) {
    const C44Matrix &world = C44Matrix(FlattenedWorldTransform());
    C33Matrix worldrot;
    world.ConvertTo33_(worldrot);
    lightinstance.UpdateBounds(world, worldrot, nullptr);
    lightinstance.Update(world, context.campos, 0);
}
}

namespace NRadEngine {
void CLight::Render(const SRenderContext &context)
{
    lightinstance.Render(*context.renderer, *context.collector, 0, 0, 0xff, 0);
}
}

namespace NRadEngine {
void CLight::Initialize()
{
    allocator = &CMemoryContext::Current();
    RAD_CHECK_NOBREAK(lightinstance.Initialize(*allocator, &light));
}
}

namespace NRadEngine {
void CLight::Shutdown()
{
    CAllocator &alloc = allocator ? *allocator : CMemoryContext::Current();
    RAD_CHECK_NOBREAK(lightinstance.Shutdown(alloc));
}
}
