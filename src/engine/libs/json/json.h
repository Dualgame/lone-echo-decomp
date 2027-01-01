#pragma once

namespace NRadEngine {

class CSymbol64;
struct CMatSym;
class CSoundSymbol;
class CAllocator;
class CFastAllocator;
class CString;
class CFileSp;
template <unsigned __int64 N0> class CFixedStringT;
template <class T0, class T1, unsigned short (*N2)(const T1 &)> class CHashTable;
template <class T0> unsigned short CastHashKey(const unsigned __int64 &);

class CJson {
protected:
    static CFastAllocator * mspace;
    static __int64 mmode;
public:
    void *root;
    CHashTable<void *,unsigned __int64,&CastHashKey<unsigned __int64> > * cache;
protected:
    static CAllocator * jsonheap;
    void PopulateCache(const char *, CHashTable<void *,unsigned __int64,&CastHashKey<unsigned __int64> > *);
public:
    enum EJsonType : int { eNull = 0, eString = 1, eInt = 2, eReal = 3, eBoolean = 4, eArray = 5, eObject = 6 };
    static const char * TypeToString(CJson::EJsonType);
    static void InitializeForTool();
    static void Initialize(__int64, unsigned __int64, unsigned __int64, const unsigned __int64 (&)[24], ::NRadEngine::CAllocator *, unsigned int);
    static void InitializeForGame(unsigned int, unsigned __int64, unsigned __int64, const unsigned __int64 (&)[24]);
    static void InitializeForPlugin(CFastAllocator *);
    static void Terminate();
    static unsigned int Initialized();
    static unsigned int ToolMode();
    static unsigned int GameMode();
    static CFastAllocator * Allocator();
    static CAllocator * GetAllocator();
    CJson();
    CJson(const CJson &);
    CJson(CJson &&);
    ~CJson();
    void Reset();
    CJson & operator=(const CJson &);
    CJson & operator=(CJson &&);
    unsigned int Valid(const char *) const;
    unsigned int Valid(CSymbol64) const;
    unsigned int InvalidOrNull(const char *) const;
    unsigned int InvalidOrNull(CSymbol64) const;
    unsigned int IsNull(const char *) const;
    unsigned int IsNull(CSymbol64) const;
    unsigned int IsString(const char *) const;
    unsigned int IsString(CSymbol64) const;
    unsigned int IsInt(const char *) const;
    unsigned int IsInt(CSymbol64) const;
    unsigned int IsBoolean(const char *) const;
    unsigned int IsBoolean(CSymbol64) const;
    unsigned int IsReal(const char *) const;
    unsigned int IsReal(CSymbol64) const;
    unsigned int IsSymbol(const char *) const;
    unsigned int IsSymbol(CSymbol64) const;
    unsigned int IsArray(const char *) const;
    const char * TString(const char *, const char * = "", unsigned int = 0) const;
    const char * TString(CSymbol64, const char *) const;
    const char * TString(void *, const char *) const;
    CSymbol64 Symbol(const char *, CSymbol64, unsigned int) const;
    CSymbol64 Symbol(CSymbol64, CSymbol64) const;
    CSymbol64 Symbol(void *, CSymbol64) const;
    CMatSym MatSym(const char *, CMatSym, unsigned int) const;
    CMatSym MatSym(CSymbol64, CMatSym) const;
    CMatSym MatSym(void *, CMatSym) const;
    CSoundSymbol SoundSymbol(const char *, CSoundSymbol, unsigned int) const;
    CSoundSymbol SoundSymbol(CSymbol64, CSoundSymbol) const;
    CSoundSymbol SoundSymbol(void *, CSoundSymbol) const;
    __int64 Int(const char *, __int64 = 0, unsigned int = 0) const;
    __int64 Int(CSymbol64, __int64) const;
    __int64 Int(void *, __int64) const;
    unsigned int Boolean(const char *, unsigned int = 0, unsigned int = 0) const;
    unsigned int Boolean(CSymbol64, unsigned int) const;
    unsigned int Boolean(void *, unsigned int) const;
    double LReal(const char *, double, unsigned int) const;
    double LReal(CSymbol64, double) const;
    double LReal(void *, double) const;
    float Real(const char *, float = 0.0f, unsigned int = 0) const;
    float Real(CSymbol64, float) const;
    float Real(void *, float) const;
    CJson::EJsonType TypeOf(const char *) const;
    CJson::EJsonType TypeOf(CSymbol64) const;
    unsigned __int64 Count(const char *) const;
    unsigned __int64 Count(CSymbol64) const;
    void *Next(const char *, void * = 0) const;
    void *Next(CSymbol64, void *) const;
    const char * NameAt(void *) const;
    CJson::EJsonType TypeAt(void *) const;
    CSymbol64 KeyAt(CSymbol64, void *) const;
    void SetString(const char *, const char *);
    void SetSymbol(const char *, CSymbol64);
    void SetMatSym(const char *, CMatSym);
    void SetSoundSymbol(const char *, CSoundSymbol);
    void SetInt(const char *, __int64);
    void SetBoolean(const char *, unsigned int);
    void SetLReal(const char *, double);
    void SetReal(const char *, float);
    void AccumulateInt(const char *, __int64);
    void AccumulateLReal(const char *, double);
    void AccumulateReal(const char *, float);
    void SetNull(const char *);
    void Set(const char *);
    void Clear(const char *, unsigned int = 0);
    void AppendString(const char *, const char *);
    void AppendSymbol(const char *, CSymbol64);
    void AppendSoundSymbol(const char *, CSoundSymbol);
    void AppendInt(const char *, __int64);
    void AppendBoolean(const char *, unsigned int);
    void AppendLReal(const char *, double);
    void AppendReal(const char *, float);
    void InsertString(const char *, unsigned __int64, const char *);
    void InsertSymbol(const char *, unsigned __int64, CSymbol64);
    void InsertSoundSymbol(const char *, unsigned __int64, CSoundSymbol);
    void InsertInt(const char *, unsigned __int64, __int64);
    void InsertBoolean(const char *, unsigned __int64, unsigned int);
    void InsertLReal(const char *, unsigned __int64, double);
    void InsertReal(const char *, unsigned __int64, float);
    void Remove(const char *, unsigned __int64, unsigned int);
    void AppendArray(const CJson &, const char *, const char *);
    void EncodeTo(CString &, unsigned int, unsigned int, unsigned int, const char *) const;
    void EncodeTo(CString &, unsigned int, unsigned int, unsigned int) const;
    int EncodeTo(char *, unsigned __int64 &, unsigned int, unsigned int, const char *) const;
    int EncodeTo(const CFileSp &, unsigned int, unsigned int, const char *) const;
    int EncodeTo(const CFileSp &, unsigned int, unsigned int) const;
    void EncodeToCompact(CString &, unsigned int, const char *) const;
    int EncodeToCompact(char *, unsigned __int64 &, unsigned int, const char *) const;
    int EncodeToCompact(const CFileSp &, unsigned int, const char *) const;
#if RAD_JSON_RESET_TSTRINGIT_BROADCAST
    void EncodeToBroadcast(CString &, unsigned int, const char *) const;
#endif
    int DecodeFrom(const char *, unsigned __int64);
    int DecodeFrom(const CString &);
    int DecodeFrom(const CJson &);
    int DecodeFrom(char *, unsigned __int64, unsigned int);
    int DecodeFrom(CString &, unsigned int);
    int DecodeFrom(const CFileSp &, unsigned int);
    unsigned int Cached() const;
    unsigned int IsEmpty() const;
    void EnableCache();
    void ResetCache();
    static int LoadFromSourceDb(CJson &, const CFixedStringT<512> &);
    static int LoadFromProjectSourceDb(CJson &, const CFixedStringT<512> &);
    __int64 UnixTime(const char *, __int64, __int64, const char *) const;
    __int64 UnixTime(CSymbol64, __int64, __int64, const char *) const;
};

}

namespace NRadEngine {
inline CJson &CJson::operator=(CJson &&rhs) {
    ResetCache();
    Clear("", 1);
    root = rhs.root;
    cache = rhs.cache;
    rhs.root = 0;
    rhs.cache = 0;
    return *this;
}
inline unsigned int CJson::GameMode() { return mmode == 1; }
}

namespace NRadEngine {
inline CFastAllocator *CJson::Allocator() { return mspace; }
}
