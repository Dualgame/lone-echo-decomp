#pragma once
#include "containers/cbitmap.h"
#include "containers/cflags.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "essentials/csymbol64.h"
#include "essentials/padding.h"

namespace NRadEngine {

struct SncaComponentData {
    struct SLookupData {
        static const unsigned __int64 kDataVersion;
        CSymbol64 name;
        CSymbol64 actornodeid;
        unsigned short actorid;
        unsigned short numpooled;
        SPad<4> pad_;
        SLookupData();
    template <class T0> int Inspect(T0 &);
    };
    struct SProperties {
        enum { eDisableOnInit = 1 };
        static CSymbol64 ComponentType();
        static const unsigned __int64 kDataVersion;
        SLookupData lookup;
        CFlagsT<unsigned int, 1> flags;
        SPad<4> pad_;
        SProperties();
        unsigned int DisableOnInit() const;
        void Detach();
        template <class I> int Inspect(I &);
    };
    struct SBuilt {
        static const unsigned __int64 kDataVersion;
        SLookupData lookup;
        CFlagsT<unsigned int, 1> flags;
        SPad<4> pad_;
        enum { eDisableOnInit = 1 };
        SBuilt();
        unsigned int DisableOnInit() const { return flags.True(eDisableOnInit); }
    template <class T0> int Inspect(T0 &);
    };
    struct SResource {
        static const unsigned __int64 kDataVersion;
        CTable<SLookupData> lookuptable;
        CBitMap disableoninit;
        SResource();
        void Setup(const CMemParmsT<unsigned __int64> &);
        void Reset();
        void Detach();
        void Optimize();
        int Grow(const SProperties &);
        int Finalize() { return 0; }
    template <class T0> int Inspect(T0 &);
    };
    template <class CD> struct SCombinedData {
        typename CD::SResource resource;
        CTableXT<typename CD::SProperties> properties;
        void Setup(const CMemParmsT<unsigned __int64> &parms) {
            resource.Setup(parms);
            properties.Setup(parms, 0);
        }
        void Reset() {
            resource.Reset();
            properties.Reset();
        }
        void Detach() {
            resource.Detach();
            properties.Detach();
        }
        void Optimize();
        template <class I> int Inspect(I &);
    };
};

}
static_assert(sizeof(::NRadEngine::SncaComponentData::SLookupData) == 24, "sizeof SncaComponentData::SLookupData");
static_assert(sizeof(::NRadEngine::SncaComponentData::SProperties) == 32, "sizeof SncaComponentData::SProperties");
static_assert(sizeof(::NRadEngine::SncaComponentData::SBuilt) == 32, "sizeof SncaComponentData::SBuilt");
static_assert(sizeof(::NRadEngine::SncaComponentData::SResource) == 96, "sizeof SncaComponentData::SResource");
static_assert(offsetof(::NRadEngine::SncaComponentData::SResource, disableoninit) == 0x38, "SResource::disableoninit");

namespace NRadEngine {
inline SncaComponentData::SLookupData::SLookupData() : actorid(0xffff), numpooled(0xffff) {}
inline SncaComponentData::SProperties::SProperties() : flags(0) {}
}
namespace NRadEngine {
enum EComponentDataLayout : int { eProperties = 0, eBuilt = 1, eResource = 2 };
}
namespace NRadEngine {
inline unsigned int SncaComponentData::SProperties::DisableOnInit() const { return flags.True(1); }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SncaComponentData::SLookupData::Inspect(I &inspector) {
    RAD_INSPECT(name);
    RAD_INSPECT(actornodeid);
    RAD_INSPECT(actorid);
    RAD_INSPECT(numpooled);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SncaComponentData::SResource::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(lookuptable, "lookuptable");
    RAD_INSPECT(disableoninit);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SncaComponentData::SBuilt::Inspect(I &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, lookup, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_INSPECT(flags);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
inline int SncaComponentData::SResource::Grow(const SProperties &properties) {
    lookuptable.Grow(properties.lookup);
    disableoninit.Grow(1);
    properties.DisableOnInit() ? disableoninit.Set(lookuptable.Last()) : disableoninit.Clear(lookuptable.Last());
    return 0;
}
}
namespace NRadEngine {
template <class I> inline int SncaComponentData::SProperties::Inspect(I &inspector) {
    RAD_INSPECT(lookup);
    RAD_INSPECT(flags);
    RAD_CHECK_RETURN(InspectFlagBit(inspector, flags, eDisableOnInit, RAD_INSPECT_NAME("DisableComponentOnInit")));
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
template <class CD> template <class I> int SncaComponentData::SCombinedData<CD>::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(resource);
    RAD_INSPECT_TABLE(properties, "properties");
    return 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SncaComponentData::SBuilt::SBuilt() : flags(0) {}
inline NRadEngine::SncaComponentData::SResource::SResource() {}
