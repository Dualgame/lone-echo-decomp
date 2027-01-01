#include "game/r14/r14prencasystems/cmodelloader.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CModelLoader::CModelLoader() : root3d(nullptr) {}

namespace NRadEngine {
void CModelLoader::Initialize(CNode3D *root) { root3d = root; }
}

namespace NRadEngine {
int LoadObjectInternal(SModelEntry &, CSymbol64, const CModelLoadOptions &, CLevel *, const SGActorData *, CNode3D *, unsigned int, CArchive *);
int CModelLoader::LoadModel(CModel *&model, CSymbol64 modelname, SModelEntry &modelentry, unsigned int usephysics, CArchive *archive) {
    CModelLoadOptions opts;
    opts.SetHasPhysics(usephysics);
    SModelEntry entry;
    RAD_RETURN_ON_ERROR(LoadObjectInternal(entry, modelname, opts, 0, 0, root3d, usephysics, archive));
    modelentry = entry;
    model = entry.model;
    return 0;
}
}

namespace NRadEngine {
int UnloadObject(SModelEntry &);
void CModelLoader::UnloadModel(SModelEntry *model) {
    if (model)
        RAD_CHECK_NOBREAK(UnloadObject(*model));
}
}
