#pragma once

#include <stddef.h>
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine {
class CComponentDataFactory {
public:
    void *(* createfunc)();
    void (* destroyfunc)(void *);
    void *(* clonefunc)(void *);
    int (* saveloadfunc)(void *, ::NRadEngine::CGameSaveStream &);
    void SetCreateFunction(void *(*)());
    void SetDestroyFunction(void (*)(void *));
    void SetCloneFunction(void *(*)(void *));
    void SetSaveLoadFunction(int (*)(void *, ::NRadEngine::CGameSaveStream &));
    void *(* CreateFunction() const)();
    void (* DestroyFunction() const)(void *);
    void *(* CloneFunction() const)(void *);
    int (* SaveLoadFunction() const)(void *, ::NRadEngine::CGameSaveStream &);
    void *Create();
    void Destroy(void *);
    void *Clone(void *);
    int SaveLoad(void *, ::NRadEngine::CGameSaveStream &);
};
}
static_assert(sizeof(::NRadEngine::CComponentDataFactory) == 32, "sizeof NRadEngine::CComponentDataFactory");
static_assert(offsetof(::NRadEngine::CComponentDataFactory, createfunc) == 0, "offsetof NRadEngine::CComponentDataFactory::createfunc");
static_assert(offsetof(::NRadEngine::CComponentDataFactory, destroyfunc) == 8, "offsetof NRadEngine::CComponentDataFactory::destroyfunc");
static_assert(offsetof(::NRadEngine::CComponentDataFactory, clonefunc) == 16, "offsetof NRadEngine::CComponentDataFactory::clonefunc");
static_assert(offsetof(::NRadEngine::CComponentDataFactory, saveloadfunc) == 24, "offsetof NRadEngine::CComponentDataFactory::saveloadfunc");
namespace NRadEngine {
inline void CComponentDataFactory::SetCreateFunction(void *(*func)()) { createfunc = func; }
inline void CComponentDataFactory::SetDestroyFunction(void (*func)(void *)) { destroyfunc = func; }
inline void CComponentDataFactory::SetCloneFunction(void *(*func)(void *)) { clonefunc = func; }
inline void CComponentDataFactory::SetSaveLoadFunction(int (*func)(void *, CGameSaveStream &)) { saveloadfunc = func; }
inline void (*CComponentDataFactory::DestroyFunction() const)(void *) { return destroyfunc; }
inline void *(*CComponentDataFactory::CloneFunction() const)(void *) { return clonefunc; }
inline void *CComponentDataFactory::Create() { return createfunc(); }
inline int CComponentDataFactory::SaveLoad(void *data, CGameSaveStream &s) { return saveloadfunc(data, s); }
}
