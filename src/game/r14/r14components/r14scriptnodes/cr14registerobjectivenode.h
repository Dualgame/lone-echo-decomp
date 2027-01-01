#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RegisterObjectiveNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RegisterObjectiveNodeData {
    struct SR14ObjectiveDependency {
    public:
        ::NRadEngine::CSymbol64 objectivename;
        SR14ObjectiveDependency();
    template <class T0> int Inspect(T0 &);
    };
public:
    ::NRadEngine::CSymbol64 objectivename;
    const char * title;
    const char * description;
    unsigned int showincomputer;
    unsigned int armcomputerrequiresnode;
    unsigned __int64 uipriority;
    unsigned __int64 objectivetype;
    unsigned __int64 markerlod;
    float markerlodrange;
    ::NRadEngine::SPad<4> pad3_;
    ::NRadEngine::CSymbol64 parent;
    unsigned int haslegacyid;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 legacyid;
    unsigned int reversible;
    unsigned int requirecompleteexpression;
    unsigned int requiredependencies;
    unsigned int requirecompletenode;
    unsigned int requireactive;
    ::NRadEngine::SPad<4> pad4_;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency,10> completedependencies;
    unsigned int showwhennode;
    unsigned int showwhendependencies;
    unsigned int showwhenparentshown;
    unsigned int showwhendependantshown;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency,10> showdependencies;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency,10> activerequiresactive;
    unsigned __int64 defaultmarkertarget;
    ::NRadEngine::CSymbol64 defaultmarkeractor;
    ::NRadEngine::CSymbol64 defaultmarkercompname;
    ::NRadEngine::CSymbol64 defaultmarkerpointname;
    unsigned int showmarkerbydefault;
    unsigned int onlyshowifincomputer;
    SR14RegisterObjectiveNodeData() : objectivename(::NRadEngine::kEmptySymbol), title(nullptr), description(nullptr), showincomputer(1), uipriority(100), objectivetype(1), markerlod(0), markerlodrange(INFINITY), parent(::NRadEngine::kEmptySymbol), haslegacyid(0), legacyid(0xffffffffffffffff), reversible(0), requirecompleteexpression(0), requiredependencies(0), requirecompletenode(0), requireactive(0), showwhennode(0), showwhendependencies(0), showwhenparentshown(0), showwhendependantshown(0), defaultmarkertarget(0), defaultmarkeractor(::NRadEngine::kEmptySymbol), defaultmarkercompname(::NRadEngine::kEmptySymbol), defaultmarkerpointname(::NRadEngine::kEmptySymbol), showmarkerbydefault(0), onlyshowifincomputer(0) {}
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency) == 8, "sizeof ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency, objectivename) == 0, "offsetof ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::SR14ObjectiveDependency::objectivename");
static_assert(sizeof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData) == 432, "sizeof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, title) == 8, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::title");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, description) == 16, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::description");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showincomputer) == 24, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showincomputer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, armcomputerrequiresnode) == 28, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::armcomputerrequiresnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, uipriority) == 32, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::uipriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, objectivetype) == 40, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::objectivetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, markerlod) == 48, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::markerlod");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, markerlodrange) == 56, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::markerlodrange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, pad3_) == 60, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::pad3_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, parent) == 64, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::parent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, haslegacyid) == 72, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::haslegacyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, pad_) == 76, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, legacyid) == 80, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::legacyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, reversible) == 88, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::reversible");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, requirecompleteexpression) == 92, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::requirecompleteexpression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, requiredependencies) == 96, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::requiredependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, requirecompletenode) == 100, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::requirecompletenode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, requireactive) == 104, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::requireactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, pad4_) == 108, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::pad4_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, completedependencies) == 112, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::completedependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showwhennode) == 200, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showwhennode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showwhendependencies) == 204, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showwhendependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showwhenparentshown) == 208, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showwhenparentshown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showwhendependantshown) == 212, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showwhendependantshown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showdependencies) == 216, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showdependencies");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, activerequiresactive) == 304, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::activerequiresactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, defaultmarkertarget) == 392, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::defaultmarkertarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, defaultmarkeractor) == 400, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::defaultmarkeractor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, defaultmarkercompname) == 408, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::defaultmarkercompname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, defaultmarkerpointname) == 416, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::defaultmarkerpointname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, showmarkerbydefault) == 424, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::showmarkerbydefault");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData, onlyshowifincomputer) == 428, "offsetof NRadEngine::NRadGame::SR14RegisterObjectiveNodeData::onlyshowifincomputer");
namespace NRadEngine { namespace NRadGame {
class CR14RegisterObjectiveNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14RegisterObjectiveNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RegisterObjectiveNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RegisterObjectiveNode) == 8, "sizeof NRadEngine::NRadGame::CR14RegisterObjectiveNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RegisterObjectiveNodeData::SR14ObjectiveDependency::SR14ObjectiveDependency() : objectivename(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RegisterObjectiveNodeData::SR14ObjectiveDependency::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RegisterObjectiveNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    RAD_INSPECT(title);
    RAD_INSPECT(description);
    RAD_INSPECT(showincomputer);
    RAD_INSPECT(armcomputerrequiresnode);
    RAD_INSPECT(uipriority);
    RAD_INSPECT(objectivetype);
    RAD_INSPECT(markerlod);
    RAD_INSPECT(markerlodrange);
    RAD_INSPECT(pad3_);
    RAD_INSPECT(parent);
    RAD_INSPECT(haslegacyid);
    RAD_INSPECT(pad_);
    RAD_INSPECT(legacyid);
    RAD_INSPECT(reversible);
    RAD_INSPECT(requirecompleteexpression);
    RAD_INSPECT(requiredependencies);
    RAD_INSPECT(requirecompletenode);
    RAD_INSPECT(requireactive);
    RAD_INSPECT(pad4_);
    RAD_INSPECT_TABLE(completedependencies, "completedependencies");
    RAD_INSPECT(showwhennode);
    RAD_INSPECT(showwhendependencies);
    RAD_INSPECT(showwhenparentshown);
    RAD_INSPECT(showwhendependantshown);
    RAD_INSPECT_TABLE(showdependencies, "showdependencies");
    RAD_INSPECT_TABLE(activerequiresactive, "activerequiresactive");
    RAD_INSPECT(defaultmarkertarget);
    RAD_INSPECT(defaultmarkeractor);
    RAD_INSPECT(defaultmarkercompname);
    RAD_INSPECT(defaultmarkerpointname);
    RAD_INSPECT(showmarkerbydefault);
    RAD_INSPECT(onlyshowifincomputer);
    return 0;
}
}}

#include <cmath>
#include "engine/libs/essentials/csymbol64.h"
