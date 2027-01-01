#pragma once

#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine {
class CMsgKeyDB {
public:
    struct SMessageKey {
    public:
        unsigned __int64 id;
        unsigned __int64 prvkey;
        unsigned __int64 nxtkey;
        unsigned __int64 typ;
        unsigned __int64 dst;
    };
    unsigned __int64 nextkeyid = 0;
    unsigned __int64 firstkey = 0xffffffffffffffff;
    unsigned __int64 lastkey = 0xffffffffffffffff;
    ::NRadEngine::CHashTable<::NRadEngine::CMsgKeyDB::SMessageKey,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> keys;
    ::NRadEngine::CHashTable<unsigned __int64,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > reverse;
    unsigned __int64 NextKeyID() const;
    void RemoveID(unsigned __int64);
    void RemoveID(unsigned __int64, unsigned __int64);
    unsigned __int64 GetID(unsigned __int64, unsigned __int64);
    unsigned __int64 SetID(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned int Lookup(unsigned __int64, unsigned __int64 &, unsigned __int64 &) const;
    unsigned int Exists(unsigned __int64) const;
    unsigned int Exists(unsigned __int64, unsigned __int64) const;
    void ClearAll();
    CMsgKeyDB();
};
}
static_assert(sizeof(::NRadEngine::CMsgKeyDB) == 280, "sizeof NRadEngine::CMsgKeyDB");
static_assert(offsetof(::NRadEngine::CMsgKeyDB, nextkeyid) == 0, "offsetof NRadEngine::CMsgKeyDB::nextkeyid");
static_assert(offsetof(::NRadEngine::CMsgKeyDB, firstkey) == 8, "offsetof NRadEngine::CMsgKeyDB::firstkey");
static_assert(offsetof(::NRadEngine::CMsgKeyDB, lastkey) == 16, "offsetof NRadEngine::CMsgKeyDB::lastkey");
static_assert(offsetof(::NRadEngine::CMsgKeyDB, keys) == 24, "offsetof NRadEngine::CMsgKeyDB::keys");
static_assert(offsetof(::NRadEngine::CMsgKeyDB, reverse) == 152, "offsetof NRadEngine::CMsgKeyDB::reverse");
static_assert(sizeof(::NRadEngine::CMsgKeyDB::SMessageKey) == 40, "sizeof NRadEngine::CMsgKeyDB::SMessageKey");
static_assert(offsetof(::NRadEngine::CMsgKeyDB::SMessageKey, id) == 0, "offsetof NRadEngine::CMsgKeyDB::SMessageKey::id");
static_assert(offsetof(::NRadEngine::CMsgKeyDB::SMessageKey, prvkey) == 8, "offsetof NRadEngine::CMsgKeyDB::SMessageKey::prvkey");
static_assert(offsetof(::NRadEngine::CMsgKeyDB::SMessageKey, nxtkey) == 16, "offsetof NRadEngine::CMsgKeyDB::SMessageKey::nxtkey");
static_assert(offsetof(::NRadEngine::CMsgKeyDB::SMessageKey, typ) == 24, "offsetof NRadEngine::CMsgKeyDB::SMessageKey::typ");
static_assert(offsetof(::NRadEngine::CMsgKeyDB::SMessageKey, dst) == 32, "offsetof NRadEngine::CMsgKeyDB::SMessageKey::dst");
namespace NRadEngine {
class CMsgHistory {
public:
    struct SMessageData {
    public:
        unsigned __int64 id;
        unsigned int frame;
        unsigned int size;
        int *Blocks();
        const int * Blocks() const;
        unsigned int BlocksUsed() const;
        unsigned int BlocksAllocated() const;
    };
    struct SHeader {
    public:
        unsigned __int64 typ;
        unsigned __int64 dst;
        unsigned __int64 id;
        unsigned int encidx;
        unsigned int btcnt;
        unsigned int size;
        int smin;
        int smax;
        unsigned int newid : 1;
        unsigned int relative : 1;
        unsigned int partmode : 1;
        unsigned int smode : 1;
        unsigned int xmode : 1;
        unsigned int mmode : 1;
        unsigned int frame : 10;
        unsigned int unused : 16;
    };
    unsigned int defragcur;
    unsigned int defraghole;
    ::NRadEngine::CMsgKeyDB keydb;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > msgdb;
    ::NRadEngine::CTable<int> msgdata;
protected:
    unsigned int MsgIdx(unsigned __int64) const;
    ::NRadEngine::CMsgHistory::SMessageData & MsgAt(unsigned int);
    const ::NRadEngine::CMsgHistory::SMessageData & MsgAt(unsigned int) const;
    ::NRadEngine::CMsgHistory::SMessageData & MsgData(unsigned __int64);
    const ::NRadEngine::CMsgHistory::SMessageData & MsgData(unsigned __int64) const;
    ::NRadEngine::CMsgHistory::SMessageData & Alloc(unsigned __int64, unsigned __int64, unsigned int, unsigned int);
    void LogMsgOp(const ::NRadEngine::CMsgHistory::SHeader &, const char *) const;
    void FinalizeStats();
public:
    CMsgHistory(unsigned __int64);
    void Defragment();
};
}
static_assert(sizeof(::NRadEngine::CMsgHistory) == 472, "sizeof NRadEngine::CMsgHistory");
static_assert(offsetof(::NRadEngine::CMsgHistory, defragcur) == 0, "offsetof NRadEngine::CMsgHistory::defragcur");
static_assert(offsetof(::NRadEngine::CMsgHistory, defraghole) == 4, "offsetof NRadEngine::CMsgHistory::defraghole");
static_assert(offsetof(::NRadEngine::CMsgHistory, keydb) == 8, "offsetof NRadEngine::CMsgHistory::keydb");
static_assert(offsetof(::NRadEngine::CMsgHistory, msgdb) == 288, "offsetof NRadEngine::CMsgHistory::msgdb");
static_assert(offsetof(::NRadEngine::CMsgHistory, msgdata) == 416, "offsetof NRadEngine::CMsgHistory::msgdata");
static_assert(sizeof(::NRadEngine::CMsgHistory::SHeader) == 48, "sizeof NRadEngine::CMsgHistory::SHeader");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, typ) == 0, "offsetof NRadEngine::CMsgHistory::SHeader::typ");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, dst) == 8, "offsetof NRadEngine::CMsgHistory::SHeader::dst");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, id) == 16, "offsetof NRadEngine::CMsgHistory::SHeader::id");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, encidx) == 24, "offsetof NRadEngine::CMsgHistory::SHeader::encidx");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, btcnt) == 28, "offsetof NRadEngine::CMsgHistory::SHeader::btcnt");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, size) == 32, "offsetof NRadEngine::CMsgHistory::SHeader::size");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, smin) == 36, "offsetof NRadEngine::CMsgHistory::SHeader::smin");
static_assert(offsetof(::NRadEngine::CMsgHistory::SHeader, smax) == 40, "offsetof NRadEngine::CMsgHistory::SHeader::smax");
static_assert(sizeof(::NRadEngine::CMsgHistory::SMessageData) == 16, "sizeof NRadEngine::CMsgHistory::SMessageData");
static_assert(offsetof(::NRadEngine::CMsgHistory::SMessageData, id) == 0, "offsetof NRadEngine::CMsgHistory::SMessageData::id");
static_assert(offsetof(::NRadEngine::CMsgHistory::SMessageData, frame) == 8, "offsetof NRadEngine::CMsgHistory::SMessageData::frame");
static_assert(offsetof(::NRadEngine::CMsgHistory::SMessageData, size) == 12, "offsetof NRadEngine::CMsgHistory::SMessageData::size");
namespace NRadEngine {
class CMessageEncoder : public ::NRadEngine::CMsgHistory {
public:
    ::NRadEngine::CTable<::NRadEngine::CMsgHistory::SHeader> headers;
    ::NRadEngine::CTable<unsigned __int64> encoded;
    ::NRadEngine::CTable<unsigned __int64> working;
    ::NRadEngine::CHashTable<char,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > neverrel;
    unsigned __int64 idmin;
    unsigned __int64 idmax;
    unsigned int frmin;
    unsigned int frmax;
    unsigned int szmin;
    unsigned int szmax;
    unsigned int btmin;
    unsigned int btmax;
    int sminl;
    int sminh;
    unsigned int soffl;
    unsigned int soffh;
    ::NRadEngine::SPad<4> pad0;
    union {
        unsigned int bits;
        struct {
            unsigned int useenc : 1;
            unsigned int userel : 1;
            unsigned int useprt : 1;
            unsigned int usesub : 1;
            unsigned int usexor : 1;
            unsigned int usemix : 1;
            unsigned int useenc_ : 1;
            unsigned int userel_ : 1;
            unsigned int useprt_ : 1;
            unsigned int usesub_ : 1;
            unsigned int usexor_ : 1;
            unsigned int usemix_ : 1;
            unsigned int logging : 1;
            unsigned int verbose : 1;
            unsigned int transaction : 1;
            unsigned int rembits : 7;
            unsigned int : 10;
        };
    };
protected:
    unsigned int WriteBit(const char *, unsigned int);
    void WriteBits(const char *, unsigned __int64, unsigned int);
    void WriteVal(const char *, unsigned __int64, unsigned __int64, unsigned __int64);
    void WriteVal(const char *, unsigned __int64, unsigned __int64);
    void WriteVal32(const char *, int, int, int);
    void WriteMsg(::NRadEngine::CMsgHistory::SHeader &, int *, unsigned __int64, const int *, unsigned __int64, const int *, const unsigned char *, const unsigned char *);
public:
    CMessageEncoder(unsigned __int64 histmem) : CMsgHistory(histmem), neverrel(CMemParmsT<unsigned __int64>(0, 0x100))
    {
        bits = 0;
        userel_ = useprt_ = usesub_ = usexor_ = usemix_ = 1;
    }
    ~CMessageEncoder() {}
    void BeginFrame();
    unsigned int Encode(unsigned __int64, unsigned __int64, const char *, unsigned __int64);
    unsigned int EndFrame();
    void ClearAll();
    void Clear(unsigned __int64);
    void Clear(unsigned __int64, unsigned __int64);
    void SetNeverRelative(unsigned __int64, unsigned __int64);
    void ClearNeverRelative(unsigned __int64, unsigned __int64);
    void ClearNeverRelative();
    unsigned __int64 NextKeyID() const;
    const char * EncodedData() const;
    unsigned __int64 EncodedBits() const;
    unsigned __int64 EncodedBytes() const;
    unsigned __int64 EncodedBlocks() const;
    unsigned int WroteEncoded() const;
    unsigned int UseEnc() const;
    unsigned int UseRel() const;
    unsigned int UsePrt() const;
    unsigned int UseSub() const;
    unsigned int UseXor() const;
    unsigned int UseMix() const;
    unsigned int Logging() const;
    unsigned int Verbose() const;
    void SetUseEnc(unsigned int);
    void SetUseRel(unsigned int);
    void SetUsePrt(unsigned int);
    void SetUseSub(unsigned int);
    void SetUseXor(unsigned int);
    void SetUseMix(unsigned int);
    void SetLogging(unsigned int);
    void SetVerbose(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CMessageEncoder) == 832, "sizeof NRadEngine::CMessageEncoder");
static_assert(offsetof(::NRadEngine::CMessageEncoder, headers) == 472, "offsetof NRadEngine::CMessageEncoder::headers");
static_assert(offsetof(::NRadEngine::CMessageEncoder, encoded) == 528, "offsetof NRadEngine::CMessageEncoder::encoded");
static_assert(offsetof(::NRadEngine::CMessageEncoder, working) == 584, "offsetof NRadEngine::CMessageEncoder::working");
static_assert(offsetof(::NRadEngine::CMessageEncoder, neverrel) == 640, "offsetof NRadEngine::CMessageEncoder::neverrel");
static_assert(offsetof(::NRadEngine::CMessageEncoder, idmin) == 768, "offsetof NRadEngine::CMessageEncoder::idmin");
static_assert(offsetof(::NRadEngine::CMessageEncoder, idmax) == 776, "offsetof NRadEngine::CMessageEncoder::idmax");
static_assert(offsetof(::NRadEngine::CMessageEncoder, frmin) == 784, "offsetof NRadEngine::CMessageEncoder::frmin");
static_assert(offsetof(::NRadEngine::CMessageEncoder, frmax) == 788, "offsetof NRadEngine::CMessageEncoder::frmax");
static_assert(offsetof(::NRadEngine::CMessageEncoder, szmin) == 792, "offsetof NRadEngine::CMessageEncoder::szmin");
static_assert(offsetof(::NRadEngine::CMessageEncoder, szmax) == 796, "offsetof NRadEngine::CMessageEncoder::szmax");
static_assert(offsetof(::NRadEngine::CMessageEncoder, btmin) == 800, "offsetof NRadEngine::CMessageEncoder::btmin");
static_assert(offsetof(::NRadEngine::CMessageEncoder, btmax) == 804, "offsetof NRadEngine::CMessageEncoder::btmax");
static_assert(offsetof(::NRadEngine::CMessageEncoder, sminl) == 808, "offsetof NRadEngine::CMessageEncoder::sminl");
static_assert(offsetof(::NRadEngine::CMessageEncoder, sminh) == 812, "offsetof NRadEngine::CMessageEncoder::sminh");
static_assert(offsetof(::NRadEngine::CMessageEncoder, soffl) == 816, "offsetof NRadEngine::CMessageEncoder::soffl");
static_assert(offsetof(::NRadEngine::CMessageEncoder, soffh) == 820, "offsetof NRadEngine::CMessageEncoder::soffh");
static_assert(offsetof(::NRadEngine::CMessageEncoder, pad0) == 824, "offsetof NRadEngine::CMessageEncoder::pad0");
static_assert(offsetof(::NRadEngine::CMessageEncoder, bits) == 828, "offsetof NRadEngine::CMessageEncoder::bits");
namespace NRadEngine {
class CMessageDecoder : public ::NRadEngine::CMsgHistory {
public:
    struct SMessage {
    public:
        unsigned __int64 size;
        unsigned __int64 type;
        unsigned __int64 dst;
        const char * data;
    };
    ::NRadEngine::CTimer healthtimer;
    ::NRadEngine::CHashTable<char,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > missing;
    ::NRadEngine::CTable<char> input;
    const unsigned __int64 * cur;
    const unsigned __int64 * end;
    unsigned __int64 recovid;
    float failpct;
    float health;
    float health_;
    float recovtm;
    unsigned __int64 idmin;
    unsigned __int64 idmax;
    unsigned int frmin;
    unsigned int frmax;
    unsigned int szmin;
    unsigned int szmax;
    unsigned int btmin;
    unsigned int btmax;
    int sminl;
    int sminh;
    unsigned int soffl;
    unsigned int soffh;
    unsigned int msgcount;
    unsigned int msgindex;
    unsigned int endbits;
    union {
        unsigned int bits;
        struct {
            unsigned int useenc : 1;
            unsigned int failed : 1;
            unsigned int recovering : 1;
            unsigned int useenc_ : 1;
            unsigned int logging : 1;
            unsigned int verbose : 1;
            unsigned int rembits : 7;
            unsigned int : 19;
        };
    };
protected:
    unsigned int ReadBit(const char *);
    unsigned __int64 ReadBits(const char *, unsigned int);
    unsigned __int64 ReadVal64(const char *, unsigned __int64, unsigned __int64);
    unsigned __int64 ReadVal64(const char *, unsigned __int64);
    unsigned int ReadVal(const char *, unsigned int, unsigned int);
    unsigned int ReadVal(const char *, unsigned int);
    int ReadVal32(const char *, int, int);
public:
    CMessageDecoder(unsigned __int64 histmem)
        : CMsgHistory(histmem),
          missing(CMemParmsT<unsigned __int64>(0, 0x100)),
          input(CMemParmsT<unsigned __int64>(0, 32)),
          cur(0),
          end(0),
          recovid(0),
          failpct(0.0f),
          health(1.0f),
          health_(0.0f),
          recovtm(0.0f),
          msgcount(0),
          msgindex(0),
          endbits(0),
          bits(0)
    {
        healthtimer.RememberMilliSeconds();
    }
    ~CMessageDecoder();
    void BeginFrame();
    void PrepareData(const char *, unsigned __int64);
    void EndFrame();
    void UpdateHealth();
    __int64 Decode(unsigned int, ::NRadEngine::CMessageDecoder::SMessage &);
    unsigned int Done() const {
        if (cur) {
            unsigned int d;
            if (useenc)
                d = msgindex >= msgcount;
            else
                d = cur == end;
            if (d)
                return 1;
        }
        return 0;
    }
    const unsigned __int64 BitsRead() const
    {
        unsigned __int64 blocksread = cur - (const unsigned __int64 *)input.Get();
        if (blocksread > 0)
            return (blocksread - 1) * 64 + rembits;
        return rembits;
    }
    const ::NRadEngine::CHashTable<char,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > & Missing() const;
    void ClearMissing();
    float Health() const;
    float FailPercent() const;
    unsigned int Failed() const;
    unsigned int Recovering() const;
    float RecovWaiting() const;
    void SetRecovering();
    void Recover(unsigned __int64);
    unsigned int UseEnc() const;
    unsigned int Logging() const;
    unsigned int Verbose() const;
    void SetUseEnc(unsigned int);
    void SetLogging(unsigned int);
    void SetVerbose(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CMessageDecoder) == 800, "sizeof NRadEngine::CMessageDecoder");
static_assert(offsetof(::NRadEngine::CMessageDecoder, healthtimer) == 472, "offsetof NRadEngine::CMessageDecoder::healthtimer");
static_assert(offsetof(::NRadEngine::CMessageDecoder, missing) == 504, "offsetof NRadEngine::CMessageDecoder::missing");
static_assert(offsetof(::NRadEngine::CMessageDecoder, input) == 632, "offsetof NRadEngine::CMessageDecoder::input");
static_assert(offsetof(::NRadEngine::CMessageDecoder, cur) == 688, "offsetof NRadEngine::CMessageDecoder::cur");
static_assert(offsetof(::NRadEngine::CMessageDecoder, end) == 696, "offsetof NRadEngine::CMessageDecoder::end");
static_assert(offsetof(::NRadEngine::CMessageDecoder, recovid) == 704, "offsetof NRadEngine::CMessageDecoder::recovid");
static_assert(offsetof(::NRadEngine::CMessageDecoder, failpct) == 712, "offsetof NRadEngine::CMessageDecoder::failpct");
static_assert(offsetof(::NRadEngine::CMessageDecoder, health) == 716, "offsetof NRadEngine::CMessageDecoder::health");
static_assert(offsetof(::NRadEngine::CMessageDecoder, health_) == 720, "offsetof NRadEngine::CMessageDecoder::health_");
static_assert(offsetof(::NRadEngine::CMessageDecoder, recovtm) == 724, "offsetof NRadEngine::CMessageDecoder::recovtm");
static_assert(offsetof(::NRadEngine::CMessageDecoder, idmin) == 728, "offsetof NRadEngine::CMessageDecoder::idmin");
static_assert(offsetof(::NRadEngine::CMessageDecoder, idmax) == 736, "offsetof NRadEngine::CMessageDecoder::idmax");
static_assert(offsetof(::NRadEngine::CMessageDecoder, frmin) == 744, "offsetof NRadEngine::CMessageDecoder::frmin");
static_assert(offsetof(::NRadEngine::CMessageDecoder, frmax) == 748, "offsetof NRadEngine::CMessageDecoder::frmax");
static_assert(offsetof(::NRadEngine::CMessageDecoder, szmin) == 752, "offsetof NRadEngine::CMessageDecoder::szmin");
static_assert(offsetof(::NRadEngine::CMessageDecoder, szmax) == 756, "offsetof NRadEngine::CMessageDecoder::szmax");
static_assert(offsetof(::NRadEngine::CMessageDecoder, btmin) == 760, "offsetof NRadEngine::CMessageDecoder::btmin");
static_assert(offsetof(::NRadEngine::CMessageDecoder, btmax) == 764, "offsetof NRadEngine::CMessageDecoder::btmax");
static_assert(offsetof(::NRadEngine::CMessageDecoder, sminl) == 768, "offsetof NRadEngine::CMessageDecoder::sminl");
static_assert(offsetof(::NRadEngine::CMessageDecoder, sminh) == 772, "offsetof NRadEngine::CMessageDecoder::sminh");
static_assert(offsetof(::NRadEngine::CMessageDecoder, soffl) == 776, "offsetof NRadEngine::CMessageDecoder::soffl");
static_assert(offsetof(::NRadEngine::CMessageDecoder, soffh) == 780, "offsetof NRadEngine::CMessageDecoder::soffh");
static_assert(offsetof(::NRadEngine::CMessageDecoder, msgcount) == 784, "offsetof NRadEngine::CMessageDecoder::msgcount");
static_assert(offsetof(::NRadEngine::CMessageDecoder, msgindex) == 788, "offsetof NRadEngine::CMessageDecoder::msgindex");
static_assert(offsetof(::NRadEngine::CMessageDecoder, endbits) == 792, "offsetof NRadEngine::CMessageDecoder::endbits");
static_assert(offsetof(::NRadEngine::CMessageDecoder, bits) == 796, "offsetof NRadEngine::CMessageDecoder::bits");
static_assert(sizeof(::NRadEngine::CMessageDecoder::SMessage) == 32, "sizeof NRadEngine::CMessageDecoder::SMessage");
static_assert(offsetof(::NRadEngine::CMessageDecoder::SMessage, size) == 0, "offsetof NRadEngine::CMessageDecoder::SMessage::size");
static_assert(offsetof(::NRadEngine::CMessageDecoder::SMessage, type) == 8, "offsetof NRadEngine::CMessageDecoder::SMessage::type");
static_assert(offsetof(::NRadEngine::CMessageDecoder::SMessage, dst) == 16, "offsetof NRadEngine::CMessageDecoder::SMessage::dst");
static_assert(offsetof(::NRadEngine::CMessageDecoder::SMessage, data) == 24, "offsetof NRadEngine::CMessageDecoder::SMessage::data");

namespace NRadEngine {
inline CMsgKeyDB::CMsgKeyDB()
    : keys(CMemParmsT<unsigned __int64>(0, 0x100)), reverse(CMemParmsT<unsigned __int64>(0, 0x100))
{
}
inline unsigned int CMsgKeyDB::Lookup(unsigned __int64 id, unsigned __int64 &typ, unsigned __int64 &dst) const
{
    if (const unsigned __int64 *key = reverse.Resolve(id)) {
        if (const SMessageKey *mk = keys.Resolve(*key)) {
            typ = mk->typ;
            dst = mk->dst;
            return 1;
        }
    }
    typ = dst = (unsigned __int64)-1;
    return 0;
}
inline unsigned int CMsgHistory::MsgIdx(unsigned __int64 id) const
{
    const unsigned int *idx = msgdb.Resolve(id);
    return idx ? *idx : (unsigned int)-1;
}
inline unsigned int CMsgKeyDB::Exists(unsigned __int64 typ, unsigned __int64 dst) const { return keys.Resolve(typ + dst) ? 1 : 0; }
inline unsigned int CMsgKeyDB::Exists(unsigned __int64 id) const { return reverse.Resolve(id) ? 1 : 0; }
inline int *CMsgHistory::SMessageData::Blocks() { return (int *)(this + 1); }
inline const int *CMsgHistory::SMessageData::Blocks() const { return (const int *)(this + 1); }
inline unsigned int CMsgHistory::SMessageData::BlocksUsed() const { return (size + 3) / 4; }
inline unsigned int CMsgHistory::SMessageData::BlocksAllocated() const { return (unsigned int)(size + sizeof(SMessageData) + 3) / 4; }
inline void CMsgHistory::FinalizeStats() {}
}

inline unsigned __int64 NRadEngine::CMsgKeyDB::NextKeyID() const { return nextkeyid; }
inline unsigned __int64 NRadEngine::CMessageEncoder::NextKeyID() const { return keydb.NextKeyID(); }
inline const char *NRadEngine::CMessageEncoder::EncodedData() const { return (const char *)encoded.Get(); }
inline unsigned __int64 NRadEngine::CMessageEncoder::EncodedBits() const {
    const unsigned __int64 total = encoded.Used() * 64;
    return useenc ? total + rembits - 64 : total;
}
inline unsigned __int64 NRadEngine::CMessageEncoder::EncodedBytes() const { return (EncodedBits() + 7) / 8; }
inline unsigned int NRadEngine::CMessageEncoder::WroteEncoded() const { return useenc; }
inline unsigned int NRadEngine::CMessageEncoder::UseEnc() const { return useenc_; }
inline void NRadEngine::CMessageEncoder::SetUseEnc(unsigned int v) { useenc_ = v; }
inline unsigned int NRadEngine::CMessageDecoder::UseEnc() const { return useenc_; }
inline void NRadEngine::CMessageDecoder::SetUseEnc(unsigned int v) { useenc_ = v; }
inline const NRadEngine::CHashTable<char, unsigned __int64, &NRadEngine::CastHashKey<unsigned __int64>> &NRadEngine::CMessageDecoder::Missing() const { return missing; }
inline void NRadEngine::CMessageDecoder::ClearMissing() { missing.DiscardAll(); }
inline unsigned int NRadEngine::CMessageDecoder::Failed() const { return failed; }
inline unsigned int NRadEngine::CMessageDecoder::Recovering() const { return recovering; }
inline void NRadEngine::CMessageDecoder::SetRecovering() { recovering = 1; }
inline float NRadEngine::CMessageDecoder::RecovWaiting() const { return recovtm; }
inline void NRadEngine::CMessageDecoder::Recover(unsigned __int64 id) {
    recovid = id;
    recovering = 0;
    failed = 0;
    failpct = 0.0f;
    health = 1.0f;
    health_ = 0.0f;
    recovtm = 0.0f;
    healthtimer.RememberMilliSeconds();
}
inline void NRadEngine::CMessageEncoder::Clear(unsigned __int64 id) { keydb.RemoveID(id); }
inline NRadEngine::CMessageDecoder::~CMessageDecoder() {}

inline void NRadEngine::CMessageEncoder::SetUseRel(unsigned int v) { userel_ = v; }
inline void NRadEngine::CMessageEncoder::SetUsePrt(unsigned int v) { useprt_ = v; }
inline void NRadEngine::CMessageEncoder::SetUseSub(unsigned int v) { usesub_ = v; }
inline void NRadEngine::CMessageEncoder::SetUseXor(unsigned int v) { usexor_ = v; }
inline void NRadEngine::CMessageEncoder::SetUseMix(unsigned int v) { usemix_ = v; }
inline void NRadEngine::CMessageEncoder::SetNeverRelative(unsigned __int64 dst, unsigned __int64 id) { neverrel.FindOrCreate(dst + id); }

namespace NRadEngine {
inline void CMsgKeyDB::ClearAll()
{
    firstkey = 0xffffffffffffffff;
    lastkey = 0xffffffffffffffff;
    keys.DiscardAll();
    reverse.DiscardAll();
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CMessageEncoder::ClearAll() { keydb.ClearAll(); }
}

namespace NRadEngine {
}
