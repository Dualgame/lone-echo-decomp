#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphscript.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { enum EDeferredPhysicsType : int; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresence; }
namespace NRadEngine { template <class T0> class CConsumerTask; }
namespace NRadEngine { class CPhDeferredDelete; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { template <class T0, class T1> class CCallback; }
namespace NRadEngine { struct SPhScriptEventRecord; }
namespace NRadEngine { struct SPhEventData; }
namespace NRadEngine { struct SPhEventShapeData; }
namespace NRadEngine { class CPhData; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine {
enum EDeferredPhysicsType : int { ePhDefField = 0, ePhDefEvent = 1, ePhDefScript = 2, ePhDefSkeleton = 3, ePhDefPin = 4, ePhDefCompound = 5, ePhDefBody = 6 };
}
namespace NRadEngine {
class CPhDeferredDelete {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhId id;
    ::NRadEngine::EDeferredPhysicsType type;
    CPhDeferredDelete();
    CPhDeferredDelete(::NRadEngine::CPhZone *, ::NRadEngine::CPhId, ::NRadEngine::EDeferredPhysicsType);
    void Consume();
};
}
static_assert(sizeof(::NRadEngine::CPhDeferredDelete) == 16, "sizeof NRadEngine::CPhDeferredDelete");
static_assert(offsetof(::NRadEngine::CPhDeferredDelete, zone) == 0, "offsetof NRadEngine::CPhDeferredDelete::zone");
static_assert(offsetof(::NRadEngine::CPhDeferredDelete, id) == 8, "offsetof NRadEngine::CPhDeferredDelete::id");
static_assert(offsetof(::NRadEngine::CPhDeferredDelete, type) == 12, "offsetof NRadEngine::CPhDeferredDelete::type");
namespace NRadEngine {
class CPhysicsResourceInstance : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CPhTarget zone;
    ::NRadEngine::CTransfQ toworld;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CFlagsT<unsigned int,1> pad;
    ::NRadEngine::CCallback<::NRadEngine::SPhScriptEventRecord const &,void> scriptcb;
    ::NRadEngine::TTaskGroup skingroup;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> bodies;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> events;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> scripts;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> skeletons;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> plugs;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> sockets;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> pins;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> compounds;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> fields;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CPhTarget> namedevents;
    ::NRadEngine::CPresence * context;
    unsigned __int64 icontext;
    unsigned __int64 usedbodies;
    unsigned __int64 usedfields;
protected:
    void SetupBodies();
    void SetupEvents();
    void SetupScripts();
    void SetupSkeletons();
    void SetupPinConstraints();
    void SetupCompounds();
    void SetupFields();
    void InitializeAssetPools();
    void ShutdownAssetPools();
    void SetLocallyActive(unsigned int, unsigned int, unsigned int, unsigned __int64 *);
    static ::NRadEngine::CConsumerTask<::NRadEngine::CPhDeferredDelete> deferredtask;
    static unsigned int AddDeferredDelete(::NRadEngine::CPhZone *, ::NRadEngine::CPhId, ::NRadEngine::EDeferredPhysicsType);
public:
    CPhysicsResourceInstance();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void SetContext(::NRadEngine::CPresence *);
    void SetIntContext(unsigned __int64);
    void SetZone(::NRadEngine::CPhTarget);
    void SetWorldTransform(const ::NRadEngine::CTransfQ &);
    void SetForceFrozen(unsigned int);
    void SetAssetCallback(const ::NRadEngine::CCallback<::NRadEngine::SPhScriptEventRecord const &,void> &);
    void SetEventsLocallyActive();
    void AddExternalEvent(const ::NRadEngine::SPhEventData &, const ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> &);
    void AddExternalBodies(::NRadEngine::CTable<::NRadEngine::CPhTarget>);
    void AddExternalFields(::NRadEngine::CTable<::NRadEngine::CPhTarget>);
    ::NRadEngine::CPhTarget Zone() const;
    const ::NRadEngine::CPhData & PhysicsData() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Bodies() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Events() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Scripts() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Skeletons() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Plugs() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Sockets() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & PinConstraints() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Compounds() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Fields() const;
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CPhTarget> & NamedEvents() const;
    ::NRadEngine::CPhTarget GetNamedEvent(::NRadEngine::CSymbol64) const;
    void Activate(unsigned int, unsigned int);
    void Deactivate(unsigned int, unsigned int);
    void SetActive(unsigned int, unsigned __int64 *, unsigned int);
    unsigned int IsActive() const;
    unsigned __int64 InternalBodyCount() const;
    unsigned __int64 InternalFieldCount() const;
    void MTLock();
    void MTUnlock();
    ::NRadEngine::CPhTarget Plug(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CPhTarget Socket(::NRadEngine::CSymbol64) const;
    static ::NRadEngine::CConsumerTask<::NRadEngine::CPhDeferredDelete> & DeferredDelete();
};
}
static_assert(sizeof(::NRadEngine::CPhysicsResourceInstance) == 712, "sizeof NRadEngine::CPhysicsResourceInstance");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, zone) == 24, "offsetof NRadEngine::CPhysicsResourceInstance::zone");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, toworld) == 48, "offsetof NRadEngine::CPhysicsResourceInstance::toworld");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, flags) == 80, "offsetof NRadEngine::CPhysicsResourceInstance::flags");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, pad) == 84, "offsetof NRadEngine::CPhysicsResourceInstance::pad");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, scriptcb) == 88, "offsetof NRadEngine::CPhysicsResourceInstance::scriptcb");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, skingroup) == 104, "offsetof NRadEngine::CPhysicsResourceInstance::skingroup");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, bodies) == 112, "offsetof NRadEngine::CPhysicsResourceInstance::bodies");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, events) == 168, "offsetof NRadEngine::CPhysicsResourceInstance::events");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, scripts) == 224, "offsetof NRadEngine::CPhysicsResourceInstance::scripts");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, skeletons) == 280, "offsetof NRadEngine::CPhysicsResourceInstance::skeletons");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, plugs) == 336, "offsetof NRadEngine::CPhysicsResourceInstance::plugs");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, sockets) == 392, "offsetof NRadEngine::CPhysicsResourceInstance::sockets");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, pins) == 448, "offsetof NRadEngine::CPhysicsResourceInstance::pins");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, compounds) == 504, "offsetof NRadEngine::CPhysicsResourceInstance::compounds");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, fields) == 560, "offsetof NRadEngine::CPhysicsResourceInstance::fields");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, namedevents) == 616, "offsetof NRadEngine::CPhysicsResourceInstance::namedevents");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, context) == 680, "offsetof NRadEngine::CPhysicsResourceInstance::context");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, icontext) == 688, "offsetof NRadEngine::CPhysicsResourceInstance::icontext");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, usedbodies) == 696, "offsetof NRadEngine::CPhysicsResourceInstance::usedbodies");
static_assert(offsetof(::NRadEngine::CPhysicsResourceInstance, usedfields) == 704, "offsetof NRadEngine::CPhysicsResourceInstance::usedfields");
typedef ::NRadEngine::CConsumerTask<::NRadEngine::CPhDeferredDelete> NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete;
namespace NRadEngine {
template <> class CConsumerTask<::NRadEngine::CPhDeferredDelete> {
public:
    volatile __int64 active;
    ::NRadEngine::TTaskGroup * taskgroup;
    ::NRadEngine::CLockFreeQueue<::NRadEngine::CPhDeferredDelete> entries;
    const char * name;
    unsigned __int64 threadid;
private:
    static void Task_Consumer(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
public:
    CConsumerTask();
    void Initialize(unsigned __int64, const char *);
    void Shutdown();
    void Start();
    void StopAndSync();
    unsigned int Append(const ::NRadEngine::CPhDeferredDelete &);
    unsigned int IsRunning() const;
};
}
static_assert(sizeof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete) == 376, "sizeof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete, active) == 0, "offsetof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete::active");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete, taskgroup) == 8, "offsetof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete::taskgroup");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete, entries) == 16, "offsetof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete::entries");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete, name) == 360, "offsetof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete::name");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete, threadid) == 368, "offsetof NRadEngine_CConsumerTask_NRadEngine_CPhDeferredDelete::threadid");

namespace NRadEngine {
inline const CTable<CPhTarget> &CPhysicsResourceInstance::Bodies() const { RAD_ASSERT(Initialized()); return bodies; }
inline const CTable<CPhTarget> &CPhysicsResourceInstance::Fields() const { return fields; }
inline CPhTarget CPhysicsResourceInstance::Zone() const { return zone; }
inline void CPhysicsResourceInstance::SetZone(CPhTarget z) { zone = z; }
inline void CPhysicsResourceInstance::SetWorldTransform(const CTransfQ &transf) { toworld = transf; }
}
namespace NRadEngine {
inline unsigned int CPhysicsResourceInstance::AddDeferredDelete(CPhZone *zone, CPhId id, EDeferredPhysicsType type)
{
    if (!deferredtask.IsRunning())
        return 0;
    return deferredtask.Append(CPhDeferredDelete(zone, id, type));
}
}
#include "engine/libs/physics/resource/cphysicsresource.h"
inline const NRadEngine::CPhData &NRadEngine::CPhysicsResourceInstance::PhysicsData() const { RAD_ASSERT(Loaded()); return prcast_<CPhysicsResource>(resource)->PhysicsData(); }

namespace NRadEngine {
inline void CPhysicsResourceInstance::SetContext(CPresence *c) { context = c; }
inline void CPhysicsResourceInstance::SetIntContext(unsigned __int64 c) { icontext = c; }
inline void CPhysicsResourceInstance::SetForceFrozen(unsigned int on) { flags.SetTo(1, on); }
inline void CPhysicsResourceInstance::SetAssetCallback(const CCallback<const SPhScriptEventRecord &, void> &cb) { scriptcb = cb; }
inline const CTable<CPhTarget> &CPhysicsResourceInstance::Events() const { return events; }
}

inline const NRadEngine::CTable<NRadEngine::CPhTarget> &NRadEngine::CPhysicsResourceInstance::Skeletons() const { RAD_ASSERT(Initialized()); return skeletons; }

inline NRadEngine::CConsumerTask<NRadEngine::CPhDeferredDelete> &NRadEngine::CPhysicsResourceInstance::DeferredDelete() { return deferredtask; }

#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/multicore/ctaskkernel.h"
namespace NRadEngine {
inline unsigned int CConsumerTask<CPhDeferredDelete>::IsRunning() const { return active == 1; }
inline unsigned int CConsumerTask<CPhDeferredDelete>::Append(const CPhDeferredDelete &entry)
{
    CThreadData<CTaskKernel, 0> kernel;
    return kernel.Valid() && kernel->CoreID() == threadid && active == 1 && entries.Enqueue(entry);
}
}

inline NRadEngine::CPhDeferredDelete::CPhDeferredDelete(CPhZone *zone_, CPhId id_, EDeferredPhysicsType type_) : zone(zone_), id(id_), type(type_) {}

namespace NRadEngine {
inline CPhysicsResourceInstance::CPhysicsResourceInstance()
    : CResourceInstance(), zone(), toworld(C3Vector(0.0f), CQuaternion(), 1.0f), flags(0), pad(0), scriptcb(0), skingroup(0),
      bodies(CMemParmsT<unsigned __int64>(0, 32)),
      events(CMemParmsT<unsigned __int64>(0, 32)),
      scripts(CMemParmsT<unsigned __int64>(0, 32)),
      skeletons(CMemParmsT<unsigned __int64>(0, 32)),
      plugs(CMemParmsT<unsigned __int64>(0, 32)),
      sockets(CMemParmsT<unsigned __int64>(0, 32)),
      pins(CMemParmsT<unsigned __int64>(0, 32)),
      compounds(CMemParmsT<unsigned __int64>(0, 32)),
      fields(CMemParmsT<unsigned __int64>(0, 32)),
      namedevents(CMemParmsT<unsigned __int64>(0, 32)),
      context(0), icontext((unsigned __int64)-1), usedbodies(0), usedfields(0)
{
}
}

namespace NRadEngine {
inline CConsumerTask<CPhDeferredDelete>::CConsumerTask() : active(0), taskgroup(0), name(0), threadid(static_cast<unsigned __int64>(-1)) {}
}

namespace NRadEngine {
}
