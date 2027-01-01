#pragma once

#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadTools { class CSceneObjInspector; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EConnectionType : int; }
namespace NRadEngine { class CPropertyListInspectorRead; }
namespace NRadEngine {
class CncaConnection {
public:
    ::NRadEngine::CSymbol64 nodeid;
    unsigned int type;
    ::NRadEngine::SPad<4> pad_;
protected:
    int Resolve(::NRadEngine::NRadTools::CSceneObjInspector &, unsigned int, ::NRadEngine::CSymbol64);
public:
    static const unsigned __int64 kDataVersion;
    CncaConnection();
    CncaConnection(::NRadEngine::EConnectionType, ::NRadEngine::CSymbol64);
    unsigned int Valid() const;
    ::NRadEngine::EConnectionType Type() const;
    ::NRadEngine::CSymbol64 NodeID() const;
    void SetType(::NRadEngine::EConnectionType);
    void SetNodeID(::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CPropertyListInspectorRead &);
    static ::NRadEngine::EConnectionType ConnectionType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 PropertyType(::NRadEngine::EConnectionType);
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(nodeid);
        RAD_INSPECT(type);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CncaConnection) == 16, "sizeof NRadEngine::CncaConnection");
static_assert(offsetof(::NRadEngine::CncaConnection, nodeid) == 0, "offsetof NRadEngine::CncaConnection::nodeid");
static_assert(offsetof(::NRadEngine::CncaConnection, type) == 8, "offsetof NRadEngine::CncaConnection::type");
static_assert(offsetof(::NRadEngine::CncaConnection, pad_) == 12, "offsetof NRadEngine::CncaConnection::pad_");
namespace NRadEngine {
inline CncaConnection::CncaConnection() : nodeid(kEmptySymbol), type(0xff) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine { inline unsigned int CncaConnection::Valid() const { return type != 0xff; } }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CncaConnection::NodeID() const { return nodeid; }
inline ::NRadEngine::EConnectionType NRadEngine::CncaConnection::Type() const { return (::NRadEngine::EConnectionType)type; }
