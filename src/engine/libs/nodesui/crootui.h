#pragma once

#include "engine/libs/nodesui/cnodeui.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine {
class CRootUI : public ::NRadEngine::CNodeUI {
public:
    virtual void OnSimulationBefore(float);
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CRootUI(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CRootUI();
};
}
static_assert(sizeof(::NRadEngine::CRootUI) == 192, "sizeof NRadEngine::CRootUI");
