#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CMessage; }
namespace NRadEngine {
class CMessage {
public:
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::CSymbol64 identity;
    ::NRadEngine::CSymbol64 message;
    union {
    public:
        int s32[14];
        float r32[14];
    } data;
    int syst[2];
    void *hit;
    CMessage(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, int, int);
    CMessage(const ::NRadEngine::CMessage &, ::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 Category() const;
    ::NRadEngine::CSymbol64 Identity() const;
    ::NRadEngine::CSymbol64 Message() const;
    void *Hit() const;
    int Data0() const;
    int Data1() const;
    int Data2() const;
    int Data3() const;
    int Data4() const;
    int Data5() const;
    int Data6() const;
    int Data7() const;
    int Data8() const;
    int Data9() const;
    int Data10() const;
    int Data11() const;
    int Data12() const;
    int Data13() const;
    int System0() const;
    int System1() const;
    int Data(unsigned int) const;
    int System(unsigned int) const;
    void SetMessage(::NRadEngine::CSymbol64);
    void SetHit(void *);
    void SetData0(int);
    void SetData1(int);
    void SetData2(int);
    void SetData3(int);
    void SetData4(int);
    void SetData5(int);
    void SetData6(int);
    void SetData7(int);
    void SetData8(int);
    void SetData9(int);
    void SetData10(int);
    void SetData11(int);
    void SetData12(int);
    void SetData13(int);
    void SetSystem0(int);
    void SetSystem1(int);
    void SetData(unsigned int, int);
    void SetSystem(unsigned int, int);
    float Real0() const;
    void SetReal0(float);
    float Real1() const;
    void SetReal1(float);
    float Real2() const;
    void SetReal2(float);
    float Real3() const;
    void SetReal3(float);
};
}
static_assert(sizeof(::NRadEngine::CMessage) == 96, "sizeof NRadEngine::CMessage");
static_assert(offsetof(::NRadEngine::CMessage, category) == 0, "offsetof NRadEngine::CMessage::category");
static_assert(offsetof(::NRadEngine::CMessage, identity) == 8, "offsetof NRadEngine::CMessage::identity");
static_assert(offsetof(::NRadEngine::CMessage, message) == 16, "offsetof NRadEngine::CMessage::message");
static_assert(offsetof(::NRadEngine::CMessage, data) == 24, "offsetof NRadEngine::CMessage::data");
static_assert(offsetof(::NRadEngine::CMessage, syst) == 80, "offsetof NRadEngine::CMessage::syst");
static_assert(offsetof(::NRadEngine::CMessage, hit) == 88, "offsetof NRadEngine::CMessage::hit");
