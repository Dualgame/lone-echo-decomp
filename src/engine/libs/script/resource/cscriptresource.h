#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/script/scriptutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SScriptContext; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
class CScriptResource : public ::NRadEngine::CResource {
protected:
    static ::NRadEngine::CMap<::NRadEngine::CSymbol64,__int64(__cdecl *)(::NRadEngine::SScriptThread &)> * bindings;
    static ::NRadEngine::CMap<::NRadEngine::CSymbol64,void(__cdecl *)(__int64,char const *,int,int *,void(__cdecl **)(void *,int,void *))> * setdatabindings;
    static ::NRadEngine::CMap<::NRadEngine::CSymbol64,void(__cdecl *)(::NRadEngine::SScriptThread &,void *,void(__cdecl *)(void *,__int64,int,void *),void(__cdecl *)(void *,__int64,int,void *))> * expbindings;
public:
    unsigned __int64 handle;
    ::NRadEngine::SScriptBindings scriptbindings;
    ::NRadEngine::SScriptContext context;
protected:
    int Count(::NRadEngine::CSymbol64) const;
    const char * Name(::NRadEngine::CSymbol64, int) const;
    static void LookupDataBinding(::NRadEngine::CSymbol64, const char *, int, int *, void (* *)(void *, int, void *));
public:
    static const unsigned __int64 kDataVersion;
protected:
    static __int64 (* LookupBinding(::NRadEngine::CSymbol64))(::NRadEngine::SScriptThread &);
    static void (* LookupExpression(::NRadEngine::CSymbol64))(::NRadEngine::SScriptThread &, void *, void (*)(void *, __int64, int, void *), void (*)(void *, __int64, int, void *));
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType;
        static unsigned int computed = 0;
        static CSymbol64 assettypes[kNumAssetSubTypes];
        if (!computed) {
            for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
                if (subtypes & (1 << i))
                    assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
            }
            computed = 1;
        }
        RAD_ASSERT(subtype < kNumAssetSubTypes);
        return assettypes[subtype];
    }
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return 0xb2b09cd5; }
    CScriptResource(const CPresenceInit& init) : CResource(init) { handle=0; }
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    unsigned __int64 Module() const;
    unsigned int Allocate(::NRadEngine::SScriptContext &);
    unsigned int Initialize(::NRadEngine::SScriptContext &);
    unsigned int Checkpoint(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64);
    unsigned int AutoRun(::NRadEngine::SScriptContext &);
    unsigned int Run(::NRadEngine::SScriptContext &);
    unsigned int Stop(::NRadEngine::SScriptContext &);
    unsigned int Update(::NRadEngine::SScriptContext &);
    unsigned int Shutdown(::NRadEngine::SScriptContext &);
    void SaveScript(::NRadEngine::SScriptContext &, void *, int &);
    void LoadScript(::NRadEngine::SScriptContext &, void *, int &);
    void RebindFunctionCalls(::NRadEngine::SScriptContext &);
    int ThreadCount() const;
    int ThreadDataCount() const;
    unsigned __int64 GlobalDataLen() const;
    unsigned __int64 ThreadDataLen() const;
    unsigned __int64 ActiveThreads(const ::NRadEngine::SScriptContext &) const;
    void SetReal(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, float);
    void SetReal2(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, const ::NRadEngine::C2Vector &);
    void SetReal3(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, const ::NRadEngine::C3Vector &);
    void SetReal4(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, const ::NRadEngine::C4Vector &);
    void SetInteger(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, int);
    void SetSymbol(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetFlag(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, bool);
    void SetString(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, const char *);
    void SendEvent(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned short, ::NRadEngine::CSymbol64, unsigned __int64);
    unsigned int FunctionExists(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64);
    void FunctionSetParam(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, void *);
    void FunctionCall(::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void FunctionRebind(::NRadEngine::SScriptContext &, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    float Real(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C2Vector Real2(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C3Vector Real3(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C4Vector Real4(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    int Integer(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Symbol(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    bool Flag(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    const char * String(const ::NRadEngine::SScriptContext &, ::NRadEngine::CSymbol64) const;
    int StaticMetadataInteger(::NRadEngine::CSymbol64) const;
    int NumEvents() const;
    int NumReals() const;
    int NumReal2s() const;
    int NumReal3s() const;
    int NumReal4s() const;
    int NumIntegers() const;
    int NumFlags() const;
    int NumSymbols() const;
    int NumStrings() const;
    int NumParticipants() const;
    const char * EventName(int) const;
    const char * RealName(int) const;
    const char * Real2Name(int) const;
    const char * Real3Name(int) const;
    const char * Real4Name(int) const;
    const char * IntegerName(int) const;
    const char * FlagName(int) const;
    const char * SymbolName(int) const;
    const char * StringName(int) const;
    const char * ParticipantName(int) const;
    static void InitializeBindings();
    static void ShutdownBindings();
    static void BindFunction(::NRadEngine::CSymbol64, __int64 (*)(::NRadEngine::SScriptThread &), void (*)(__int64, const char *, int, int *, void (* *)(void *, int, void *)));
    static void BindExpression(::NRadEngine::CSymbol64, void (*)(::NRadEngine::SScriptThread &, void *, void (*)(void *, __int64, int, void *), void (*)(void *, __int64, int, void *)));
};
}
static_assert(sizeof(::NRadEngine::CScriptResource) == 472, "sizeof NRadEngine::CScriptResource");
static_assert(offsetof(::NRadEngine::CScriptResource, handle) == 88, "offsetof NRadEngine::CScriptResource::handle");
static_assert(offsetof(::NRadEngine::CScriptResource, scriptbindings) == 96, "offsetof NRadEngine::CScriptResource::scriptbindings");
static_assert(offsetof(::NRadEngine::CScriptResource, context) == 352, "offsetof NRadEngine::CScriptResource::context");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CScriptResource::Identity_() { return RAD_SYM("CScriptResource"); }
}

#include "engine/libs/essentials/csymbol64.h"
inline int NRadEngine::CScriptResource::NumEvents() const { return Count(RAD_SYM("events")); }
inline const char *NRadEngine::CScriptResource::EventName(int index) const { return Name(RAD_SYM("events"), index); }

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline int CScriptResource::NumParticipants() const { return Count(RAD_SYM("participants")); }
inline const char *CScriptResource::ParticipantName(int i) const { return Name(RAD_SYM("participants"), i); }
}

namespace NRadEngine {
inline unsigned int CScriptResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CScriptResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CScriptResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 assettype = AssetType_((EAssetSubType)i);
        if (assettype != kEmptySymbol)
            RegisterAssetType(Identity_(), assettype, 0xb2b09cd5, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CScriptResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CScriptResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CScriptResource::Category_() && a1 == ::NRadEngine::CScriptResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CScriptResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CScriptResource::Version_() { return 2997918933; }

namespace NRadEngine {
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
