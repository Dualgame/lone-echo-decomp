#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CCylinder; }
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { namespace NRadGame {
struct SR14PowerRuntimeData {
public:
    float dynamicpower;
    float staticpower;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::C3Vector closestpos;
    float closestdistsqd;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> closestdynobj;
    void SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CncaGame &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerRuntimeData) == 88, "sizeof NRadEngine::NRadGame::SR14PowerRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, dynamicpower) == 0, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::dynamicpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, staticpower) == 4, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::staticpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, position) == 8, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::position");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, closestpos) == 24, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::closestpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, closestdistsqd) == 36, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::closestdistsqd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerRuntimeData, closestdynobj) == 40, "offsetof NRadEngine::NRadGame::SR14PowerRuntimeData::closestdynobj");
namespace NRadEngine { namespace NRadGame {
struct SR14PowerUpdate {
public:
    ::NRadEngine::CTable<unsigned int> *staticupdatequeue = nullptr;
    ::NRadEngine::CTable<unsigned int> *dynamicupdatequeue = nullptr;
    ::NRadEngine::CTable<float> *powers = nullptr;
    ::NRadEngine::CTable<float> *activepowers = nullptr;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CSphere> > *worldspheres = nullptr;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::COBB> > *worldboxes = nullptr;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CCylinder> > *worldcylinders = nullptr;
    ::NRadEngine::CTableXT<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> > *handles = nullptr;
    ::NRadEngine::CBitMap *cantrigger = nullptr;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerUpdate) == 72, "sizeof NRadEngine::NRadGame::SR14PowerUpdate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, staticupdatequeue) == 0, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::staticupdatequeue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, dynamicupdatequeue) == 8, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::dynamicupdatequeue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, powers) == 16, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::powers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, activepowers) == 24, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::activepowers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, worldspheres) == 32, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::worldspheres");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, worldboxes) == 40, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::worldboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, worldcylinders) == 48, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::worldcylinders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, handles) == 56, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::handles");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerUpdate, cantrigger) == 64, "offsetof NRadEngine::NRadGame::SR14PowerUpdate::cantrigger");
