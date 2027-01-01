#pragma once

namespace NRadEngine {

class CEntity {
public:
    CEntity() {}
    virtual ~CEntity() {}
};
static_assert(sizeof(::NRadEngine::CEntity) == 8, "sizeof NRadEngine::CEntity");

}
