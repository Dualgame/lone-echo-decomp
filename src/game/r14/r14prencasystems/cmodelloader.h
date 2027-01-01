#pragma once

#include <stddef.h>
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { struct SModelEntry; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine {
class CModelLoader {
public:
    ::NRadEngine::CNode3D * root3d;
    CModelLoader();
    void Initialize(::NRadEngine::CNode3D *);
    int LoadModel(::NRadEngine::CModel * &, ::NRadEngine::CSymbol64, unsigned int, ::NRadEngine::CArchive *);
    int LoadModel(::NRadEngine::CModel * &, ::NRadEngine::CSymbol64, ::NRadEngine::SModelEntry &, unsigned int, ::NRadEngine::CArchive *);
    int LoadModel(::NRadEngine::CModel * &, ::NRadEngine::CSymbol64, ::NRadEngine::SModelEntry &, ::NRadEngine::CLevel *, unsigned int, ::NRadEngine::CArchive *);
    void UnloadModel(::NRadEngine::CModel *);
    void UnloadModel(::NRadEngine::SModelEntry *);
};
}
static_assert(sizeof(::NRadEngine::CModelLoader) == 8, "sizeof NRadEngine::CModelLoader");
static_assert(offsetof(::NRadEngine::CModelLoader, root3d) == 0, "offsetof NRadEngine::CModelLoader::root3d");
