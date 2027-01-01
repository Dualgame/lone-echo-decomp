#pragma once

#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14ObjectiveTrackerCS; }}
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
struct NRadEngine_CTransformCS_MT;
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame {
struct SR14ObjectiveTrackerCD {
public:
    struct SProperties;
    struct SArmJointData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD) == 1, "sizeof NRadEngine::NRadGame::SR14ObjectiveTrackerCD");
struct NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData {
    ::NRadEngine::CSymbol64 screenjoint;
    ::NRadEngine::CSymbol64 screenmodelcomp;
    ::NRadEngine::CSymbol64 modeljoint;
    ::NRadEngine::C3Vector screentranslation;
    ::NRadEngine::C3Vector screenrotation;
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData &, const ::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData &);
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData) == 48, "sizeof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData, screenjoint) == 0, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData::screenjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData, screenmodelcomp) == 8, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData::screenmodelcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData, modeljoint) == 16, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData::modeljoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData, screentranslation) == 24, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData::screentranslation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData, screenrotation) == 36, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData::screenrotation");
struct NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData leftarm;
    ::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SArmJointData rightarm;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties) == 128, "sizeof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties, leftarm) == 32, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties::leftarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties, rightarm) == 80, "offsetof NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties::rightarm");
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveTrackerUI {
public:
    struct SUIUpdateResults;
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS * tracker;
    ::NRadEngine::CncaGameSpace::MT * globalgamespace;
    unsigned __int64 eventcbhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CScriptCS::MT * scriptcs;
    ::NRadEngine::CTransformCS::MT * transformcs;
    struct SMarkerUIData {
    public:
        ::NRadEngine::CSymbol64 objname;
        ::NRadEngine::C3Vector worldpos;
        ::NRadEngine::C3Vector disttestpos;
        float mindist;
        float maxdist;
    };
    struct SMarkerActor {
    public:
        ::NRadEngine::SActorGUID actor;
        ::NRadEngine::SCompactPoolHandle markerscriptcomp;
        ::NRadEngine::SCompactPoolHandle attachtransformcomp;
        ::NRadEngine::C3Vector targetworldpos;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::CSymbol64 objname;
        unsigned __int64 scriptfunctionsentinel = 0;
        unsigned __int64 scriptfunctionmem[8];
    };
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor,16> markeractors;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData,16> markerstodraw;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned __int64> objectivenametomarkerindex;
    struct SCompUIData {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CSymbol64 uiparentname;
        const char * title;
        const char * description;
        unsigned int viewed;
        unsigned int computervalid;
    };
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData,64> compuidatabufs[2];
    unsigned __int64 compuidatafrontbufidx;
    ::NRadEngine::CFixedTable<unsigned int,64> sortedprimaryidxs;
    ::NRadEngine::CFixedTable<unsigned int,64> sortedallidxs;
    ::NRadEngine::CFixedTable<unsigned __int64,64> armuiids;
    unsigned __int64 nextarmuiid;
    unsigned __int64 currentlyviewedidx;
    ::NRadEngine::CSymbol64 markertoggled;
    unsigned __int64 primstyle;
    unsigned __int64 secstyle;
    ::NRadEngine::CFixedTable<::NRadEngine::CFuture<unsigned __int64>,8> huduiids;
protected:
    void PauseButtonPressed();
    void MarkerButtonPressed();
    void ToggleMarkerVisibility(unsigned __int64);
    void NotificationButtonPressed();
    void LeftCycleButtonPressed();
    void RightCycleButtonPressed();
    unsigned int AllObjectivesViewed();
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    unsigned int CalculateObjectiveMarkerInfo(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::C2Vector &, ::NRadEngine::C3Vector &, unsigned int &, unsigned int &);
public:
    CR14ObjectiveTrackerUI();
    int Initialize(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS *, ::NRadEngine::CncaGameSpace::MT *);
    int Shutdown();
    int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults Update();
    void AllocateMarkerActorsFromPool();
    void DrawObjectiveMarker(const ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData &);
    void DrawCompObjectives(::NRadEngine::CFixedTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData,64> &);
    ::NRadEngine::CSymbol64 CurrentlyViewedName() const;
    ::NRadEngine::CSymbol64 MarkerToggledObjective() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData) == 40, "sizeof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, name) == 0, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, uiparentname) == 8, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::uiparentname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, title) == 16, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, description) == 24, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, viewed) == 32, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::viewed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData, computervalid) == 36, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SCompUIData::computervalid");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor) == 120, "sizeof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, actor) == 0, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, markerscriptcomp) == 16, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::markerscriptcomp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, attachtransformcomp) == 20, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::attachtransformcomp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, targetworldpos) == 24, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::targetworldpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, flags) == 36, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, objname) == 40, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::objname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, scriptfunctionsentinel) == 48, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::scriptfunctionsentinel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor, scriptfunctionmem) == 56, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerActor::scriptfunctionmem");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData) == 40, "sizeof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData, objname) == 0, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData::objname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData, worldpos) == 8, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData::worldpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData, disttestpos) == 20, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData::disttestpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData, mindist) == 32, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData::mindist");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData, maxdist) == 36, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SMarkerUIData::maxdist");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI) == 9352, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerUI");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, tracker) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::tracker");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, globalgamespace) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::globalgamespace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, eventcbhandle) == 16, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::eventcbhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, playernav) == 24, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, scriptcs) == 72, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::scriptcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, transformcs) == 80, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::transformcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, markeractors) == 88, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::markeractors");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, markerstodraw) == 2016, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::markerstodraw");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, objectivenametomarkerindex) == 2664, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::objectivenametomarkerindex");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, compuidatabufs) == 2728, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::compuidatabufs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, compuidatafrontbufidx) == 7864, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::compuidatafrontbufidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, sortedprimaryidxs) == 7872, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::sortedprimaryidxs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, sortedallidxs) == 8136, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::sortedallidxs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, armuiids) == 8400, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::armuiids");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, nextarmuiid) == 8920, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::nextarmuiid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, currentlyviewedidx) == 8928, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::currentlyviewedidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, markertoggled) == 8936, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::markertoggled");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, primstyle) == 8944, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::primstyle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, secstyle) == 8952, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::secstyle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI, huduiids) == 8960, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::huduiids");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults {
public:
    unsigned int needsexclusiveupdate;
    unsigned int uidirty;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults) == 8, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults, needsexclusiveupdate) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults::needsexclusiveupdate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults, uidirty) == 4, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerUI::SUIUpdateResults::uidirty");
typedef ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,512> NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512;
namespace NRadEngine {
template <> class CFixedQueue<::NRadEngine::CSymbol64,512> {
public:
    ::NRadEngine::CSymbol64 data[512];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const ::NRadEngine::CSymbol64 &);
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::CSymbol64 &);
    void Reset();
    ::NRadEngine::CSymbol64 & GetFirst();
    const ::NRadEngine::CSymbol64 & GetFirst() const;
    ::NRadEngine::CSymbol64 & GetLast();
    const ::NRadEngine::CSymbol64 & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const ::NRadEngine::CSymbol64 & GetEntry(unsigned int) const;
    ::NRadEngine::CSymbol64 & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512) == 4112, "sizeof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512, data) == 0, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512, current) == 4096, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512, end) == 4100, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512, count) == 4104, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512, pad) == 4108, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_512::pad");
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveTrackerCS : public ::NRadEngine::CComponentSystem {
public:
    enum EObjectiveType : unsigned int { ePrimary = 0, eSecondary = 1, eCinematic = 2 };
    enum EMarkerType : int { eMarkerNone = 0, eMarkerActorTransform = 1, eMarkerPoint = 2 };
    struct SCinExpressionData;
    struct SExpressionData;
    struct MT;
    struct SObjectiveRuntimeData;
    struct SObjectiveFixedData;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties> * datatable;
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerUI objui;
    ::NRadEngine::CMapXT<::NRadEngine::CSymbol64,::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData> objectives;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> updateset;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,512> updatequeue;
    struct SObjectiveListEntry {
    public:
        ::NRadEngine::CSymbol64 name;
        unsigned __int64 next;
    };
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry,4096> objectivelists;
    unsigned __int64 firstfreeobjective;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> visiblemarkers;
    ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,64> activeobjectives;
protected:
    unsigned int GetOrCreateObjective(::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData * &);
    unsigned int Objective(::NRadEngine::CSymbol64, unsigned __int64, const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData * &) const;
    unsigned int Objective(::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData * &);
    void AddObjectiveToList(unsigned __int64 &, ::NRadEngine::CSymbol64);
    void AddDependant(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void AddInterruptibleCin(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void ScheduleUpdateList(unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS * GetST();
    const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ObjectiveTrackerCS *> &);
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ObjectiveTrackerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ObjectiveTrackerCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ObjectiveTrackerCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ObjectiveTrackerCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14ObjectiveTrackerCD>(*(CTableXT<SR14ObjectiveTrackerCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14ObjectiveTrackerCD>(*(CTableXT<SR14ObjectiveTrackerCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties> * p) { datatable = p; }
    CR14ObjectiveTrackerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    virtual ::NRadEngine::SComponentGUID ComponentGUID(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int IsComponentValid(::NRadEngine::SCompactPoolHandle) const;
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    unsigned int ListEmpty(unsigned __int64);
    unsigned int ListActive(unsigned __int64);
    unsigned int ListComplete(unsigned __int64);
    unsigned int ListAnyComplete(unsigned __int64);
    unsigned int CinPlaying(::NRadEngine::CSymbol64);
    unsigned int AnyCinsPlaying(unsigned __int64);
    void InterruptCins(unsigned __int64);
    unsigned int CompleteDependenciesComplete(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &);
    unsigned int ActiveDependenciesComplete(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &);
    void ScheduleUpdateObjective(::NRadEngine::CSymbol64);
    unsigned int UpdateCinematicObjective(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &, unsigned int);
    unsigned int UpdateGameplayObjective(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &, unsigned int);
    void UpdateObjective(::NRadEngine::CSymbol64, unsigned int);
    void RegisterCinematicObjective(::NRadEngine::CSymbol64, unsigned int, unsigned int, ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,10>, unsigned int, ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,10>);
    void RegisterObjective(const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData &, const char *, const char *, const ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,10> &, const ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,10> &, const ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,11> &);
    void UpdateObjectiveExpression(::NRadEngine::CSymbol64, unsigned int);
    void Update();
    void ExclusiveUpdateUI();
    void RegisterPause();
    void ExcluseSetPause();
    unsigned int ObjectiveComplete(::NRadEngine::CSymbol64, unsigned __int64) const;
    unsigned int ObjectiveActive(::NRadEngine::CSymbol64, unsigned __int64) const;
    unsigned int ObjectiveRetired(::NRadEngine::CSymbol64) const;
    float TimeActive(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumActiveArmComputerSecondariesForPrimary(const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &) const;
    ::NRadEngine::C3Vector MarkerPosition(const ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData &) const;
    unsigned int MarkerVisible(::NRadEngine::CSymbol64, unsigned __int64) const;
    ::NRadEngine::CSymbol64 ActiveArmComputerPrimaryObjectiveByIndex(unsigned __int64) const;
    ::NRadEngine::CSymbol64 ActiveArmComputerSecondaryObjectiveByIndex(unsigned __int64, unsigned __int64) const;
    void FillExpression(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData &, ::NRadEngine::CSymbol64) const;
    void FillArmComputerPrimaryByIndexExpression(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData &, unsigned __int64) const;
    void FillArmComputerSecondaryByIndexExpression(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData &, unsigned __int64, unsigned __int64) const;
    void FillCinExpression(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData &, ::NRadEngine::CSymbol64) const;
    unsigned __int64 TimesNagged(::NRadEngine::CSymbol64) const;
    float TimeSinceNag(::NRadEngine::CSymbol64) const;
    unsigned int CinObjectiveShouldPlay(::NRadEngine::CSymbol64) const;
    unsigned int CinObjectiveAllEntriesFinishedPlay(::NRadEngine::CSymbol64) const;
    unsigned int CinObjectiveShouldInterrupt(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumActivePrimaryObjectives(::NRadEngine::SCompactPoolHandle) const;
    void IncreaseTimesNagged(::NRadEngine::CSymbol64);
    void CompleteNode(::NRadEngine::CSymbol64, unsigned __int64);
    void UncompleteNode(::NRadEngine::CSymbol64, unsigned __int64);
    void SetActiveNode(::NRadEngine::CSymbol64, unsigned __int64);
    void SetInactiveNode(::NRadEngine::CSymbol64);
    void RetireNode(::NRadEngine::CSymbol64, unsigned int);
    void SetMarker(::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::EMarkerType, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>);
    void SetMarkerVisible(::NRadEngine::CSymbol64, unsigned __int64, unsigned int);
    void AllowInArmComputerNode(::NRadEngine::CSymbol64, unsigned int);
    void ReportCinObjectiveCompleteNode(::NRadEngine::CSymbol64);
    void PlayCinObjectiveNode(::NRadEngine::CSymbol64);
    void InterruptCinObjectiveNode(::NRadEngine::CSymbol64);
    void ResetCinObjectiveNode(::NRadEngine::CSymbol64);
    void SetTitleNode(::NRadEngine::CSymbol64, ::NRadEngine::CFixedStringT<64>);
    void SetDescriptionNode(::NRadEngine::CSymbol64, ::NRadEngine::CFixedStringT<64>);
    void AddCinObjectiveEntryNode(::NRadEngine::CSymbol64);
    void ReportCinPlayStartedNode(::NRadEngine::CSymbol64);
    void ReportCinPlayFinishedNode(::NRadEngine::CSymbol64);
    void ReportCinFinalizeFinishedNode(::NRadEngine::CSymbol64);
    void SetUIViewed(::NRadEngine::CSymbol64, unsigned int);
    static ::NRadEngine::CSymbol64 LegacyIDToSymbol(unsigned __int64);
    void DeferredUpdateObjectiveExpression(CSymbol64 name, unsigned int expressionresult) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::UpdateObjectiveExpression, name, expressionresult);
    }
    void DeferredIncreaseTimesNagged(CSymbol64 objectivename) { CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::IncreaseTimesNagged, objectivename); }
    void DeferredCompleteNode(CSymbol64 name, unsigned __int64 legacyid) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::CompleteNode, name, legacyid);
    }
    void DeferredUncompleteNode(CSymbol64 objective, unsigned __int64 index) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::UncompleteNode, objective, index);
    }
    void DeferredSetActiveNode(CSymbol64 name, unsigned __int64 legacyid) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetActiveNode, name, legacyid);
    }
    void DeferredSetInactiveNode(CSymbol64 name) {
        CDeferredMethodQueue::SFunctor1<void,CR14ObjectiveTrackerCS,CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetInactiveNode, name);
    }
    void DeferredRetireNode(CSymbol64 a1, unsigned int a2) { CDeferredMethodQueue::SFunctor2<void, CR14ObjectiveTrackerCS, CSymbol64, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::RetireNode, a1, a2); }
    void DeferredSetMarker(CSymbol64 name, unsigned __int64 legacyid, CR14ObjectiveTrackerCS::EMarkerType type, CComponentHandle<CTransformCS> targettransform) {
        CDeferredMethodQueue::SFunctor4<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned __int64,CR14ObjectiveTrackerCS::EMarkerType,CComponentHandle<CTransformCS>>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetMarker, name, legacyid, type, targettransform);
    }
    void DeferredSetMarkerVisible(CSymbol64 name, unsigned __int64 legacyid, unsigned int visible) {
        CDeferredMethodQueue::SFunctor3<void,CR14ObjectiveTrackerCS,CSymbol64,unsigned __int64,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetMarkerVisible, name, legacyid, visible);
    }
    void DeferredSetTitleNode(CSymbol64 name, CFixedStringT<64> newtitle) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,CFixedStringT<64>>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetTitleNode, name, newtitle);
    }
    void DeferredSetDescriptionNode(CSymbol64 name, CFixedStringT<64> newdescription) {
        CDeferredMethodQueue::SFunctor2<void,CR14ObjectiveTrackerCS,CSymbol64,CFixedStringT<64>>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetDescriptionNode, name, newdescription);
    }
    void DeferredAllowInArmComputerNode(CSymbol64 objectivename, unsigned int allow) {
        CDeferredMethodQueue::SFunctor2<void, CR14ObjectiveTrackerCS, CSymbol64, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::AllowInArmComputerNode, objectivename, allow);
    }
    void DeferredReportCinObjectiveCompleteNode(::NRadEngine::CSymbol64 name) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, ::NRadEngine::CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::ReportCinObjectiveCompleteNode, name);
    }
    void DeferredPlayCinObjectiveNode(::NRadEngine::CSymbol64 name) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, ::NRadEngine::CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::PlayCinObjectiveNode, name);
    }
    void DeferredInterruptCinObjectiveNode(CSymbol64 objectivename) {
        CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::InterruptCinObjectiveNode, objectivename);
    }
    void DeferredAddCinObjectiveEntryNode(::NRadEngine::CSymbol64 name) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, ::NRadEngine::CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::AddCinObjectiveEntryNode, name);
    }
    void DeferredResetCinObjectiveNode(::NRadEngine::CSymbol64 name) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, ::NRadEngine::CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::ResetCinObjectiveNode, name);
    }
    void DeferredReportCinPlayStartedNode(CSymbol64 a1) { CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::ReportCinPlayStartedNode, a1); }
    void DeferredReportCinPlayFinishedNode(CSymbol64 objectivename) {
        CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::ReportCinPlayFinishedNode, objectivename);
    }
    void DeferredReportCinFinalizeFinishedNode(CSymbol64 objectivename) {
        CDeferredMethodQueue::SFunctor1<void, CR14ObjectiveTrackerCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::ReportCinFinalizeFinishedNode, objectivename);
    }
    void DeferredSetUIViewed(CSymbol64 a1, unsigned int a2) { CDeferredMethodQueue::SFunctor2<void, CR14ObjectiveTrackerCS, CSymbol64, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ObjectiveTrackerCS::SetUIViewed, a1, a2); }
    void EmitCompleteFirstTime(::NRadEngine::CSymbol64);
    void EmitComplete(::NRadEngine::CSymbol64);
    void EmitUncomplete(::NRadEngine::CSymbol64);
    void EmitBecameActive(::NRadEngine::CSymbol64);
    void EmitCompleteWhileActiveFirstTime(::NRadEngine::CSymbol64);
    void EmitCompleteWhileActive(::NRadEngine::CSymbol64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry) == 16, "sizeof ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry, name) == 0, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry, next) == 8, "offsetof ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveListEntry::next");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS) == 79888, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, objui) == 176, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::objui");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, objectives) == 9528, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::objectives");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, updateset) == 9592, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::updateset");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, updatequeue) == 9648, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::updatequeue");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, objectivelists) == 13760, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::objectivelists");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, firstfreeobjective) == 79304, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::firstfreeobjective");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, visiblemarkers) == 79312, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::visiblemarkers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS, activeobjectives) == 79368, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::activeobjectives");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int legacyid;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::EObjectiveType type;
    float markerlodrange;
    ::NRadEngine::CSymbol64 parentprimary;
    unsigned int uipriority;
    ::NRadEngine::SPad<4> pad_;
    SObjectiveFixedData();
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData) == 40, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, name) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, legacyid) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::legacyid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, flags) == 12, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, type) == 16, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::type");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, markerlodrange) == 20, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::markerlodrange");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, parentprimary) == 24, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::parentprimary");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, uipriority) == 32, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::uipriority");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData, pad_) == 36, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::pad_");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData {
public:
    ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData fixed;
    ::NRadEngine::CFixedStringT<128> title;
    ::NRadEngine::CFixedStringT<128> description;
    unsigned __int64 interruptiblecinshead;
    unsigned __int64 completedependencieshead;
    unsigned __int64 activerequirescompletehead;
    unsigned __int64 activerequiresactivehead;
    unsigned __int64 dependantshead;
    unsigned __int64 secondarieshead;
    unsigned __int64 playdependencieshead;
    unsigned __int64 interruptobjectiveshead;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float becameactivetime;
    float lastlivetime;
    float lastnagtime;
    unsigned __int64 nagcount;
    unsigned __int64 numcinobjectivependingentries;
    unsigned __int64 numcinobjectiveactiveentries;
    unsigned __int64 numcinobjectiveplayfinished;
    unsigned __int64 numcinobjectivefinalizefinished;
    ::NRadEngine::C3Vector fixedmarkerworldpos;
    ::NRadEngine::SPad<4> padtothepone_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> markertargetxf;
    SObjectiveRuntimeData() : interruptiblecinshead(0xffffffffffffffff), completedependencieshead(0xffffffffffffffff), activerequirescompletehead(0xffffffffffffffff), activerequiresactivehead(0xffffffffffffffff), dependantshead(0xffffffffffffffff), secondarieshead(0xffffffffffffffff), playdependencieshead(0xffffffffffffffff), interruptobjectiveshead(0xffffffffffffffff), flags(0), becameactivetime(INFINITY), lastlivetime(0.0f), lastnagtime(0.0f), nagcount(0), numcinobjectivependingentries(0), numcinobjectiveactiveentries(0), numcinobjectiveplayfinished(0), numcinobjectivefinalizefinished(0), fixedmarkerworldpos(0.0f) {}
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData) == 480, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, fixed) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::fixed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, title) == 40, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, description) == 168, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, interruptiblecinshead) == 296, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::interruptiblecinshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, completedependencieshead) == 304, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::completedependencieshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, activerequirescompletehead) == 312, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::activerequirescompletehead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, activerequiresactivehead) == 320, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::activerequiresactivehead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, dependantshead) == 328, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::dependantshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, secondarieshead) == 336, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::secondarieshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, playdependencieshead) == 344, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::playdependencieshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, interruptobjectiveshead) == 352, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::interruptobjectiveshead");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, flags) == 360, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, becameactivetime) == 364, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::becameactivetime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, lastlivetime) == 368, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::lastlivetime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, lastnagtime) == 372, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::lastnagtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, nagcount) == 376, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::nagcount");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, numcinobjectivependingentries) == 384, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::numcinobjectivependingentries");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, numcinobjectiveactiveentries) == 392, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::numcinobjectiveactiveentries");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, numcinobjectiveplayfinished) == 400, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::numcinobjectiveplayfinished");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, numcinobjectivefinalizefinished) == 408, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::numcinobjectivefinalizefinished");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, fixedmarkerworldpos) == 416, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::fixedmarkerworldpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, padtothepone_) == 428, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::padtothepone_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData, markertargetxf) == 432, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveRuntimeData::markertargetxf");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData {
public:
    ::NRadEngine::CSymbol64 name;
    const char * title;
    const char * description;
    unsigned __int64 numsecondaries;
    unsigned int complete;
    unsigned int active;
    unsigned int markervisible;
    unsigned int completedependenciescomplete;
    unsigned int uiviewed;
    unsigned int uivisible;
    ::NRadEngine::C3Vector markerposition;
    ::NRadEngine::SPad<4> pad_;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData) == 72, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, name) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, title) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, description) == 16, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::description");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, numsecondaries) == 24, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::numsecondaries");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, complete) == 32, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, active) == 36, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::active");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, markervisible) == 40, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::markervisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, completedependenciescomplete) == 44, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::completedependenciescomplete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, uiviewed) == 48, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::uiviewed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, uivisible) == 52, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::uivisible");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, markerposition) == 56, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::markerposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData, pad_) == 68, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SExpressionData::pad_");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData {
public:
    unsigned int playing;
    unsigned int complete;
    unsigned int everplayed;
    unsigned int interrupting;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData) == 16, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData, playing) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData::playing");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData, complete) == 4, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData, everplayed) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData::everplayed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData, interrupting) == 12, "offsetof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SCinExpressionData::interrupting");
struct NRadEngine::NRadGame::CR14ObjectiveTrackerCS::MT : public ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveTrackerCS::MT) == 79888, "sizeof NRadEngine::NRadGame::CR14ObjectiveTrackerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ObjectiveTrackerCD::SArmJointData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(screenjoint);
    RAD_INSPECT(screenmodelcomp);
    RAD_INSPECT(modeljoint);
    RAD_INSPECT(screentranslation);
    RAD_INSPECT(screenrotation);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14ObjectiveTrackerCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ObjectiveTrackerCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(leftarm);
    RAD_INSPECT(rightarm);
    return 0;
}
}}

namespace NRadEngine {
inline CFixedQueue<CSymbol64,512>::CFixedQueue() : current(0), end(0), count(0), pad(0) {}
inline unsigned __int64 CFixedQueue<CSymbol64,512>::MaxSize() const { return 512; }
inline unsigned __int64 CFixedQueue<CSymbol64,512>::Used() const { return count; }
inline unsigned int CFixedQueue<CSymbol64,512>::Full() const { return count == 512; }
inline unsigned int CFixedQueue<CSymbol64,512>::IsEmpty() const { return count == 0; }
inline CSymbol64 &CFixedQueue<CSymbol64,512>::GetFirst() { return data[current]; }
inline void CFixedQueue<CSymbol64,512>::Reset() { current = 0; end = 0; count = 0; }
inline void CFixedQueue<CSymbol64,512>::Enqueue(const CSymbol64 &val) {
    RAD_ASSERT(Full() == false);
    data[end] = val;
    if (++end == 512)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<CSymbol64,512>::Dequeue(CSymbol64 &val) {
    if (IsEmpty())
        return 0;
    val = GetFirst();
    if (++current == 512)
        current = 0;
    --count;
    return 1;
}
}

inline ::NRadEngine::NRadGame::CR14ObjectiveTrackerCS *NRadEngine::NRadGame::CR14ObjectiveTrackerCS::GetST() { return GetSTInternal<CR14ObjectiveTrackerCS>(); }

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponenthandle.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14ObjectiveTrackerCS::EmitCompleteFirstTime(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CompleteFirstTime"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
inline void CR14ObjectiveTrackerCS::EmitComplete(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Complete"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
inline void CR14ObjectiveTrackerCS::EmitUncomplete(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Uncomplete"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
inline void CR14ObjectiveTrackerCS::EmitBecameActive(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_BecameActive"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
inline void CR14ObjectiveTrackerCS::EmitCompleteWhileActiveFirstTime(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CompleteWhileActiveFirstTime"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
inline void CR14ObjectiveTrackerCS::EmitCompleteWhileActive(CSymbol64 objectivename) {
    SActor actor;
    const unsigned int foundactor = gamespace->LocalActor((*datatable)[0].lookup.actornodeid, actor);
    if (foundactor)
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_CompleteWhileActive"), actor, objectivename);
    else
        RAD_ASSERT(false);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include <cmath>
#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14ObjectiveTrackerCS::SObjectiveFixedData::SObjectiveFixedData() : name(::NRadEngine::CSymbol64((__int64)-1)), flags(0), parentprimary(::NRadEngine::CSymbol64((__int64)-1)) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::NRadGame::CR14ObjectiveTrackerUI::CalculateObjectiveMarkerInfo(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::C2Vector &, ::NRadEngine::C3Vector &, unsigned int &, unsigned int &) { return 0; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ObjectiveTrackerUI::MarkerToggledObjective() const { return markertoggled; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ObjectiveTrackerCD::SProperties::ComponentType() { return RAD_SYM("R14ObjectiveTracker"); }
