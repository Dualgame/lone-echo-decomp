#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CReplicatedVariables {
public:
    enum EReplicationType : int { eServer = 0, eClient = 1, eNotInitialized = 2 };
    struct SValue {
    public:
        unsigned int frame[32];
        unsigned int ackedmask;
        float timesinceupdated;
        float updatefrequency;
        float lifetime;
        ::NRadEngine::CFlagsT<unsigned short,1> state;
        ::NRadEngine::SPad<6> pad;
        unsigned __int64 value;
    };
    ::NRadEngine::CReplicatedVariables::EReplicationType repltype;
    unsigned int frame[32];
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CReplicatedVariables::SValue> values;
    unsigned int allackedmask;
    ::NRadEngine::SPad<4> pad2;
    ::NRadEngine::CFixedTable<unsigned int,32> clients;
    unsigned int serverframe;
    unsigned int clientframe;
protected:
    void RecomputeMask();
    unsigned __int64 ClientBitNumber(unsigned int) const;
public:
    CReplicatedVariables()
        : repltype(eNotInitialized),
          pad(0),
          values(),
          pad2(0),
          clients()
    {
    }
    void InitializeAsServer();
    void InitializeAsClient();
    void Reset();
    void ConnectClient(unsigned int);
    void DisconnectClient(unsigned int);
    unsigned int ClientConnected(unsigned int) const;
    void Update(float);
    unsigned __int64 ComputeDeltaPacketSize();
    void GenerateDeltaPacket(void *, unsigned __int64);
    unsigned __int64 ComputeFullStateSize();
    void GenerateFullState(void *, unsigned __int64);
    unsigned int SerializeFromPacket(const void *, unsigned __int64);
    void AcknowledgePacket(unsigned int, unsigned int);
    void RemoveVariable(::NRadEngine::CSymbol64);
    unsigned int ClientFrame(unsigned int) const;
    unsigned int ServerFrame() const;
    void SetClientFrame(unsigned int, unsigned int);
    template <class T0> T0 GetValue(CSymbol64 name) const {
        unsigned __int64 idx = (unsigned __int64)-1;
        if (!values.FindKey(name, idx))
            return T0();
        T0 v;
        UnPackFromBuffer(values.GetValue(idx).value, v);
        return v;
    }
    template <class T0> void SetValue(CSymbol64 name, const T0 &val, float updatefrequency, float lifetime) {
        RAD_ASSERT(repltype == eServer);
        unsigned __int64 idx = (unsigned __int64)-1;
        unsigned int added = 0;
        if (!values.FindKey(name, idx)) {
            values.AddKeyAtIndex(name, idx);
            added = 1;
        }
        SValue &v = values.GetValue(idx);
        T0 oldval;
        UnPackFromBuffer(v.value, oldval);
        if (oldval != val || added) {
            PackToBuffer(val, v.value);
            v.state.SetTo(1, 1);
            v.state.SetTo(2, 1);
            for (unsigned __int64 i = 0; i < clients.Max(); ++i)
                v.frame[i] = serverframe;
            v.ackedmask = 0;
        }
        v.lifetime = lifetime;
        v.updatefrequency = updatefrequency;
        if (added)
            v.timesinceupdated = updatefrequency;
    }
};
}
static_assert(sizeof(::NRadEngine::CReplicatedVariables) == 352, "sizeof NRadEngine::CReplicatedVariables");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, repltype) == 0, "offsetof NRadEngine::CReplicatedVariables::repltype");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, frame) == 4, "offsetof NRadEngine::CReplicatedVariables::frame");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, pad) == 132, "offsetof NRadEngine::CReplicatedVariables::pad");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, values) == 136, "offsetof NRadEngine::CReplicatedVariables::values");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, allackedmask) == 200, "offsetof NRadEngine::CReplicatedVariables::allackedmask");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, pad2) == 204, "offsetof NRadEngine::CReplicatedVariables::pad2");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, clients) == 208, "offsetof NRadEngine::CReplicatedVariables::clients");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, serverframe) == 344, "offsetof NRadEngine::CReplicatedVariables::serverframe");
static_assert(offsetof(::NRadEngine::CReplicatedVariables, clientframe) == 348, "offsetof NRadEngine::CReplicatedVariables::clientframe");
static_assert(sizeof(::NRadEngine::CReplicatedVariables::SValue) == 160, "sizeof NRadEngine::CReplicatedVariables::SValue");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, frame) == 0, "offsetof NRadEngine::CReplicatedVariables::SValue::frame");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, ackedmask) == 128, "offsetof NRadEngine::CReplicatedVariables::SValue::ackedmask");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, timesinceupdated) == 132, "offsetof NRadEngine::CReplicatedVariables::SValue::timesinceupdated");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, updatefrequency) == 136, "offsetof NRadEngine::CReplicatedVariables::SValue::updatefrequency");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, lifetime) == 140, "offsetof NRadEngine::CReplicatedVariables::SValue::lifetime");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, state) == 144, "offsetof NRadEngine::CReplicatedVariables::SValue::state");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, pad) == 146, "offsetof NRadEngine::CReplicatedVariables::SValue::pad");
static_assert(offsetof(::NRadEngine::CReplicatedVariables::SValue, value) == 152, "offsetof NRadEngine::CReplicatedVariables::SValue::value");

namespace NRadEngine {
}

namespace NRadEngine {
template <class T1, class T2> inline void UnPackFromBuffer(T1 inval, T2 &out) {
    unsigned char *src = (unsigned char *)&inval;
    unsigned char *dst = (unsigned char *)&out;
    for (unsigned int i = 0; i < sizeof(out); ++i)
        dst[i] = src[i];
}
}

namespace NRadEngine {
template <class T1, class T2> inline void PackToBuffer(T1 inval, T2 &out) {
    unsigned char *src = (unsigned char *)&inval;
    unsigned char *dst = (unsigned char *)&out;
    for (unsigned int i = 0; i < sizeof(inval); ++i)
        dst[i] = src[i];
}
}

inline unsigned int NRadEngine::CReplicatedVariables::ServerFrame() const { return serverframe; }
