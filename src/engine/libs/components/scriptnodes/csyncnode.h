#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSyncCS; }
namespace NRadEngine { struct SSyncNodeData; }
namespace NRadEngine {
struct SSyncNodeData {
public:
    ::NRadEngine::CSymbol64 groupname;
    ::NRadEngine::CSymbol64 self;
    ::NRadEngine::CSymbol64 selfjoint;
    ::NRadEngine::CSymbol64 selfrefpoint;
    ::NRadEngine::CSymbol64 target;
    ::NRadEngine::CSymbol64 targetjoint;
    ::NRadEngine::CSymbol64 targetrefpoint;
    ::NRadEngine::CSymbol64 targettransform;
    unsigned int usetargettransform;
    float selfpercent;
    float targetpercent;
    unsigned int primary;
    unsigned int synctranslation;
    unsigned int syncrotation;
    unsigned int reversesynconcomplete;
    float synctime;
    float rotationfirstblendtime;
    unsigned int usepushout;
    float xrangemin;
    float xrangemax;
    float zrangemin;
    float zrangemax;
    ::NRadEngine::CSymbol64 orijoint;
    SSyncNodeData()
    {
        groupname = RAD_SYM("Group");
        self = kEmptySymbol;
        selfjoint = kEmptySymbol;
        selfrefpoint = kEmptySymbol;
        target = kEmptySymbol;
        targetjoint = kEmptySymbol;
        targetrefpoint = kEmptySymbol;
        targettransform = kEmptySymbol;
        selfpercent = 1.0f;
        targetpercent = 0.0f;
        primary = 1;
        synctranslation = 1;
        syncrotation = 1;
        reversesynconcomplete = 0;
        synctime = 0.0f;
        rotationfirstblendtime = 0.0f;
        xrangemin = 0.0f;
        xrangemax = 0.0f;
        zrangemin = 0.0f;
        zrangemax = 0.0f;
        orijoint = kEmptySymbol;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(groupname);
        RAD_INSPECT(self);
        RAD_INSPECT(selfjoint);
        RAD_INSPECT(selfrefpoint);
        RAD_INSPECT(target);
        RAD_INSPECT(targetjoint);
        RAD_INSPECT(targetrefpoint);
        RAD_INSPECT(targettransform);
        RAD_INSPECT(usetargettransform);
        RAD_INSPECT(selfpercent);
        RAD_INSPECT(targetpercent);
        RAD_INSPECT(primary);
        RAD_INSPECT(synctranslation);
        RAD_INSPECT(syncrotation);
        RAD_INSPECT(reversesynconcomplete);
        RAD_INSPECT(synctime);
        RAD_INSPECT(rotationfirstblendtime);
        RAD_INSPECT(usepushout);
        RAD_INSPECT(xrangemin);
        RAD_INSPECT(xrangemax);
        RAD_INSPECT(zrangemin);
        RAD_INSPECT(zrangemax);
        RAD_INSPECT(orijoint);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSyncNodeData) == 128, "sizeof NRadEngine::SSyncNodeData");
static_assert(offsetof(::NRadEngine::SSyncNodeData, groupname) == 0, "offsetof NRadEngine::SSyncNodeData::groupname");
static_assert(offsetof(::NRadEngine::SSyncNodeData, self) == 8, "offsetof NRadEngine::SSyncNodeData::self");
static_assert(offsetof(::NRadEngine::SSyncNodeData, selfjoint) == 16, "offsetof NRadEngine::SSyncNodeData::selfjoint");
static_assert(offsetof(::NRadEngine::SSyncNodeData, selfrefpoint) == 24, "offsetof NRadEngine::SSyncNodeData::selfrefpoint");
static_assert(offsetof(::NRadEngine::SSyncNodeData, target) == 32, "offsetof NRadEngine::SSyncNodeData::target");
static_assert(offsetof(::NRadEngine::SSyncNodeData, targetjoint) == 40, "offsetof NRadEngine::SSyncNodeData::targetjoint");
static_assert(offsetof(::NRadEngine::SSyncNodeData, targetrefpoint) == 48, "offsetof NRadEngine::SSyncNodeData::targetrefpoint");
static_assert(offsetof(::NRadEngine::SSyncNodeData, targettransform) == 56, "offsetof NRadEngine::SSyncNodeData::targettransform");
static_assert(offsetof(::NRadEngine::SSyncNodeData, usetargettransform) == 64, "offsetof NRadEngine::SSyncNodeData::usetargettransform");
static_assert(offsetof(::NRadEngine::SSyncNodeData, selfpercent) == 68, "offsetof NRadEngine::SSyncNodeData::selfpercent");
static_assert(offsetof(::NRadEngine::SSyncNodeData, targetpercent) == 72, "offsetof NRadEngine::SSyncNodeData::targetpercent");
static_assert(offsetof(::NRadEngine::SSyncNodeData, primary) == 76, "offsetof NRadEngine::SSyncNodeData::primary");
static_assert(offsetof(::NRadEngine::SSyncNodeData, synctranslation) == 80, "offsetof NRadEngine::SSyncNodeData::synctranslation");
static_assert(offsetof(::NRadEngine::SSyncNodeData, syncrotation) == 84, "offsetof NRadEngine::SSyncNodeData::syncrotation");
static_assert(offsetof(::NRadEngine::SSyncNodeData, reversesynconcomplete) == 88, "offsetof NRadEngine::SSyncNodeData::reversesynconcomplete");
static_assert(offsetof(::NRadEngine::SSyncNodeData, synctime) == 92, "offsetof NRadEngine::SSyncNodeData::synctime");
static_assert(offsetof(::NRadEngine::SSyncNodeData, rotationfirstblendtime) == 96, "offsetof NRadEngine::SSyncNodeData::rotationfirstblendtime");
static_assert(offsetof(::NRadEngine::SSyncNodeData, usepushout) == 100, "offsetof NRadEngine::SSyncNodeData::usepushout");
static_assert(offsetof(::NRadEngine::SSyncNodeData, xrangemin) == 104, "offsetof NRadEngine::SSyncNodeData::xrangemin");
static_assert(offsetof(::NRadEngine::SSyncNodeData, xrangemax) == 108, "offsetof NRadEngine::SSyncNodeData::xrangemax");
static_assert(offsetof(::NRadEngine::SSyncNodeData, zrangemin) == 112, "offsetof NRadEngine::SSyncNodeData::zrangemin");
static_assert(offsetof(::NRadEngine::SSyncNodeData, zrangemax) == 116, "offsetof NRadEngine::SSyncNodeData::zrangemax");
static_assert(offsetof(::NRadEngine::SSyncNodeData, orijoint) == 120, "offsetof NRadEngine::SSyncNodeData::orijoint");
namespace NRadEngine {
class CSyncNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CSyncCS> sync;
    ::NRadEngine::CDeferredMethodMarker marker;
    CSyncNode();
    void Enter(const ::NRadEngine::SSyncNodeData &);
    void Exit(const ::NRadEngine::SSyncNodeData &);
    unsigned int Update(const ::NRadEngine::SSyncNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSyncNode) == 72, "sizeof NRadEngine::CSyncNode");
static_assert(offsetof(::NRadEngine::CSyncNode, sync) == 8, "offsetof NRadEngine::CSyncNode::sync");
static_assert(offsetof(::NRadEngine::CSyncNode, marker) == 56, "offsetof NRadEngine::CSyncNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
