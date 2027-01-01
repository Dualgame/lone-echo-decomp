#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"
#include <stddef.h>
namespace NRadEngine { class CncaGame; class CGMaterialFX; class CPhTarget; class CPhBody; class CSoundSymbol; class C3Vector; struct SPhCollisionEventRecord; }
namespace NRadEngine { namespace NRadGame {
class CR14CollisionFXHandler {
public:
    ::NRadEngine::CncaGame * game;
    unsigned __int64 cbcont;
    unsigned __int64 cbcoll;
protected:
    static unsigned __int64 CollisionEffectIndex(const ::NRadEngine::CGMaterialFX *, const ::NRadEngine::CGMaterialFX *);
    static unsigned int CollisionEffect(const ::NRadEngine::CPhTarget &, unsigned __int64, ::NRadEngine::CPhBody * &, ::NRadEngine::CPhBody * &, const ::NRadEngine::CGMaterialFXData * &, const ::NRadEngine::CGMaterialFXData::SCollisionEffect * &);
    void PlayPhysEffect(const ::NRadEngine::CPhBody *, const ::NRadEngine::CGMaterialFXData &, unsigned int, const ::NRadEngine::C3Vector &, ::NRadEngine::CSoundSymbol, const ::NRadEngine::SPhCollisionEventRecord *);
    unsigned int HandleCollisionFX(const ::NRadEngine::SPhCollisionEventRecord &, ::NRadEngine::CSymbol64);
    unsigned int PhysicsBodyContactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
public:
    CR14CollisionFXHandler(::NRadEngine::CncaGame *);
    ~CR14CollisionFXHandler();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionFXHandler) == 24, "sizeof NRadEngine::NRadGame::CR14CollisionFXHandler");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionFXHandler, game) == 0, "offsetof NRadEngine::NRadGame::CR14CollisionFXHandler::game");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionFXHandler, cbcont) == 8, "offsetof NRadEngine::NRadGame::CR14CollisionFXHandler::cbcont");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionFXHandler, cbcoll) == 16, "offsetof NRadEngine::NRadGame::CR14CollisionFXHandler::cbcoll");
