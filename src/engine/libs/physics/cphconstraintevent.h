#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/physics/cpheventbase.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { struct SPhConstraintEventRecord; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhConstraintEvent; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
struct SPhConstraintEventRecord {
public:
    enum EType : int { eInvalidEvent = 0, eConstraintParentBreak = 1, eConstraintChildBreak = 2, ePinConstraintParentBreak = 3, ePinConstraintChildBreak = 4 };
    ::NRadEngine::SPhConstraintEventRecord::EType type;
    unsigned int jointidx;
    ::NRadEngine::CPhTarget eventrg;
    ::NRadEngine::CPhTarget body;
    ::NRadEngine::CPhTarget skeleton;
    ::NRadEngine::CSymbol64 jointname;
    SPhConstraintEventRecord();
};
}
static_assert(sizeof(::NRadEngine::SPhConstraintEventRecord) == 88, "sizeof NRadEngine::SPhConstraintEventRecord");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, type) == 0, "offsetof NRadEngine::SPhConstraintEventRecord::type");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, jointidx) == 4, "offsetof NRadEngine::SPhConstraintEventRecord::jointidx");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, eventrg) == 8, "offsetof NRadEngine::SPhConstraintEventRecord::eventrg");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, body) == 32, "offsetof NRadEngine::SPhConstraintEventRecord::body");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, skeleton) == 56, "offsetof NRadEngine::SPhConstraintEventRecord::skeleton");
static_assert(offsetof(::NRadEngine::SPhConstraintEventRecord, jointname) == 80, "offsetof NRadEngine::SPhConstraintEventRecord::jointname");
namespace NRadEngine {
class CPhConstraintEvent : public ::NRadEngine::CPhEventBase {
public:
    void (* proc)(const ::NRadEngine::SPhConstraintEventRecord &);
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int remaining;
    unsigned int pad;
    static ::NRadEngine::CSymbol64 Type_();
    CPhConstraintEvent(::NRadEngine::CSymbol64);
    void Destruct_();
    void (* EventResponse() const)(const ::NRadEngine::SPhConstraintEventRecord &);
    void SetEventResponse(void (*)(const ::NRadEngine::SPhConstraintEventRecord &));
    void ExecuteEventResponse(const ::NRadEngine::SPhConstraintEventRecord &);
    void SetNameFilter(::NRadEngine::CSymbol64);
    void SetRemainingFilter(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhConstraintEvent) == 112, "sizeof NRadEngine::CPhConstraintEvent");
static_assert(offsetof(::NRadEngine::CPhConstraintEvent, proc) == 88, "offsetof NRadEngine::CPhConstraintEvent::proc");
static_assert(offsetof(::NRadEngine::CPhConstraintEvent, name) == 96, "offsetof NRadEngine::CPhConstraintEvent::name");
static_assert(offsetof(::NRadEngine::CPhConstraintEvent, remaining) == 104, "offsetof NRadEngine::CPhConstraintEvent::remaining");
static_assert(offsetof(::NRadEngine::CPhConstraintEvent, pad) == 108, "offsetof NRadEngine::CPhConstraintEvent::pad");
namespace NRadEngine { inline CSymbol64 CPhConstraintEvent::Type_() { return type_; } }

inline NRadEngine::SPhConstraintEventRecord::SPhConstraintEventRecord() : type((::NRadEngine::SPhConstraintEventRecord::EType)0), jointidx(0xffffffff), jointname(::NRadEngine::kEmptySymbol) {}
