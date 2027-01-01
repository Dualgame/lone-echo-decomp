#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame {
enum EArm : unsigned int { eLeftArm = 0, eRightArm = 1, eArmCount = 2, eInvalidArm = 4294967295u };
}}
namespace NRadEngine { namespace NRadGame {
enum EGrabTarget : unsigned int { eGTDynamic = 1, eGTStatic = 2, eGTLevel = 4, eGTTouch = 8, eGTDanger = 16, eGTImmovable = 32, eGTCollision = 7, eGTStaticImmovable = 34, eGTAll = 15 };
}}
namespace NRadEngine { namespace NRadGame {
struct SPlayerState {
public:
    ::NRadEngine::C3Vector headpos;
    ::NRadEngine::C3Vector left;
    ::NRadEngine::C3Vector at;
    ::NRadEngine::CTransfQS handtransf[2];
    float grabdigital[2];
    ::NRadEngine::CQuaternion bodyrot;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SPlayerState) == 160, "sizeof NRadEngine::NRadGame::SPlayerState");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, headpos) == 0, "offsetof NRadEngine::NRadGame::SPlayerState::headpos");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, left) == 12, "offsetof NRadEngine::NRadGame::SPlayerState::left");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, at) == 24, "offsetof NRadEngine::NRadGame::SPlayerState::at");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, handtransf) == 36, "offsetof NRadEngine::NRadGame::SPlayerState::handtransf");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, grabdigital) == 132, "offsetof NRadEngine::NRadGame::SPlayerState::grabdigital");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, bodyrot) == 140, "offsetof NRadEngine::NRadGame::SPlayerState::bodyrot");
static_assert(offsetof(::NRadEngine::NRadGame::SPlayerState, pad) == 156, "offsetof NRadEngine::NRadGame::SPlayerState::pad");
namespace NRadEngine { namespace NRadGame {
struct SGrabAttachInfo {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> ti;
    ::NRadEngine::CSymbol64 gamespace = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CPhTarget bodytgt;
    ::NRadEngine::CPhSamplePoint samplept;
    ::NRadEngine::C3Vector attachpt;
    ::NRadEngine::C3Vector attachnml;
    unsigned int overrideattachobjecttohand = 0;
    ::NRadEngine::CTransfQ attachobjecttohand;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SGrabAttachInfo) == 160, "sizeof NRadEngine::NRadGame::SGrabAttachInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, ti) == 0, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::ti");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, gamespace) == 48, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, bodytgt) == 56, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::bodytgt");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, samplept) == 80, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::samplept");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, attachpt) == 100, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::attachpt");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, attachnml) == 112, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::attachnml");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, overrideattachobjecttohand) == 124, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::overrideattachobjecttohand");
static_assert(offsetof(::NRadEngine::NRadGame::SGrabAttachInfo, attachobjecttohand) == 128, "offsetof NRadEngine::NRadGame::SGrabAttachInfo::attachobjecttohand");
