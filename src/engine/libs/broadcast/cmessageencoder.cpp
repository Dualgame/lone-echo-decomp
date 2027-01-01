#include "engine/libs/broadcast/cmessageencoder.h"
#include "broadcast/cmessageencoder.h"
#include "essentials/cmemorycontext.h"
#include <intrin.h>
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/os/csystime.h"

namespace NRadEngine {
static unsigned int ComputeCostXOR(unsigned int m)
{
    if (m == 0)
        return 7;
    unsigned int cost = 0;
    unsigned int bitreq = 5;
    unsigned int readone = 0;
    do {
        cost += bitreq;
        unsigned int b = LeastSignificantBit(m);
        m ^= 1 << b;
        if (b == 31 && readone)
            break;
        ++cost;
        if (b != 31) {
            readone = 1;
            ++b;
        }
        bitreq = BitsRequired(b, 31u);
    } while (m);
    return cost;
}
}

namespace NRadEngine {
void CMsgKeyDB::RemoveID(unsigned __int64 id)
{
    const unsigned __int64 *key = reverse.Resolve(id);
    if (key) {
        SMessageKey *exp = keys.Resolve(*key);
        if (exp) {
            const unsigned __int64 pk = exp->prvkey;
            const unsigned __int64 nk = exp->nxtkey;
            (nk == -1 ? lastkey : keys.Resolve(nk)->prvkey) = pk;
            (pk == -1 ? firstkey : keys.Resolve(pk)->nxtkey) = nk;
            keys.Destroy(exp->typ + exp->dst);
        }
        reverse.Destroy(id);
    }
}
}

namespace NRadEngine {
unsigned __int64 CMsgKeyDB::GetID(unsigned __int64 typ, unsigned __int64 dst)
{
    SMessageKey *mk = keys.Resolve(typ + dst);
    if (mk)
        return mk->id;
    SetID(nextkeyid, typ, dst);
    return nextkeyid++;
}
}

namespace NRadEngine {
unsigned __int64 CMsgKeyDB::SetID(unsigned __int64 id, unsigned __int64 typ, unsigned __int64 dst)
{
    const unsigned __int64 key = typ + dst;
    if (SMessageKey *mk = keys.Resolve(key)) {
        RAD_ASSERT(mk->typ == typ);
        RAD_ASSERT(mk->dst == dst);
        if (mk->id != id)
            RemoveID(mk->id);
    }

    unsigned int existed;
    SMessageKey &mk = keys.FindOrCreate(key, &existed);
    if (existed) {
        (mk.prvkey == -1 ? firstkey : keys.Resolve(mk.prvkey)->nxtkey) = mk.nxtkey;
        (mk.nxtkey == -1 ? lastkey : keys.Resolve(mk.nxtkey)->prvkey) = mk.prvkey;
    } else {
        mk.typ = typ;
        mk.dst = dst;
        mk.id = id;
        unsigned int existrev;
        reverse.FindOrCreate(id, &existrev) = key;
        RAD_ASSERT(existrev == false);
    }

    (firstkey == -1 ? lastkey : keys.Resolve(firstkey)->prvkey) = key;
    mk.prvkey = (unsigned __int64)-1;
    mk.nxtkey = firstkey;
    firstkey = key;
    while (keys.LiveCount() > 1023)
        RemoveID(keys.Resolve(lastkey)->id);
    return mk.id;
}
}

namespace NRadEngine {
CMsgHistory::SMessageData &CMsgHistory::MsgAt(unsigned int idx)
{
    RAD_ASSERT(idx < msgdata.Used());
    return *(SMessageData *)(msgdata.Get() + idx);
}

CMsgHistory::SMessageData &CMsgHistory::Alloc(unsigned __int64 typ, unsigned __int64 dst, unsigned int size, unsigned int frame)
{
    SMessageData msg;
    msg.id = keydb.GetID(typ, dst);
    msg.size = size;
    if (frame == -1) {
        const unsigned int prv = MsgIdx(msg.id);
        msg.frame = prv == -1 ? 0 : MsgAt(prv).frame + 1;
    } else
        msg.frame = frame;
    msg.frame &= (1LL << 6) - 1;

    unsigned int idx = (unsigned int)-1;
    const unsigned int blockalloc = msg.BlocksAllocated();
    if (defragcur - defraghole < blockalloc) {
        idx = (unsigned int)msgdata.Used();
        const unsigned __int64 buflimit = msgdata.Allocated();
        if (buflimit && msgdata.Used() + msg.BlocksAllocated() > buflimit) {
            const unsigned __int64 newlimit = buflimit * 2;
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Message history buffer insufficient, growing from %llu KB to %llu KB",
                                buflimit * sizeof(int) / 1024, newlimit * sizeof(int) / 1024); } while (0);
            msgdata.Reserve(newlimit - msgdata.Used());
        }
        msgdata.Grow((const int *)0, msg.BlocksAllocated());
    } else {
        idx = defraghole;
        defraghole += blockalloc;
    }
    msgdata[idx + blockalloc - 1] = 0;
    msgdb.FindOrCreate(msg.id) = idx;
    return MsgAt(idx) = msg;
}
}

namespace NRadEngine {
CMsgHistory::CMsgHistory(unsigned __int64 histmem)
    : defragcur(0), defraghole(0), msgdb(CMemParmsT<unsigned __int64>(0, 0x100)), msgdata(CMemParmsT<unsigned __int64>(0, histmem))
{
}
}

namespace NRadEngine {
void CMsgHistory::Defragment()
{
    const unsigned __int64 starttime = CSysTime::GetTickUs();
    const unsigned __int64 endtime = starttime + 1000;
    for (unsigned __int64 curtime = starttime; defragcur < msgdata.Used(); curtime = CSysTime::GetTickUs()) {
        if (curtime < starttime || curtime > endtime)
            return;

        SMessageData &msg = MsgAt(defragcur);
        const unsigned int blkcnt = msg.BlocksAllocated();
        const unsigned int msgidx = MsgIdx(msg.id);
        if (msgidx == defragcur && keydb.Exists(msg.id)) {
            if (defragcur > defraghole) {
                msgdb.FindOrCreate(msg.id) = defraghole;
                CMemory::Move(msgdata.Get() + defraghole, &msg, blkcnt * (unsigned int)sizeof(int));
            }
            defraghole += blkcnt;
        } else if (msgidx == defragcur || msgidx == -1)
            msgdb.Destroy(msg.id);
        defragcur += blkcnt;
    }
    RAD_ASSERT(defragcur == msgdata.Used());
    msgdata.SetUsed(defraghole);
    defraghole = 0;
    defragcur = 0;
}
}

namespace NRadEngine {
void CMsgHistory::LogMsgOp(const SHeader &h, const char *op) const
{
    const char *channel = h.dst == -1 ? "RELIABLE" : "MAILBOX";
    const char *mode = h.mmode ? "mix" : h.xmode ? "xor" : "sub";
    const char *flags = h.partmode ? (h.relative ? " [relative, partial]" : " [partial]") : (h.relative ? " [relative]" : "");
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s %s MESSAGE [%s%s]", op, channel, mode, flags); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "ID: %llu, TYPE: 0x%llx, DEST: 0x%llx, FRAME: %u, SIZE: %u", h.id, h.typ, h.dst, h.frame, h.size); } while (0);
}
}

namespace NRadEngine {
unsigned int CMessageEncoder::WriteBit(const char *name, unsigned int val)
{
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [1 Bit]: %c", name, val ? '1' : '0'); } while (0);
    encoded.GetLast() |= (val ? 1ull : 0ull) << rembits;
    if (++rembits == 64) {
        rembits = 0;
        encoded.Grow(0ull);
    }
    return val;
}
}

namespace NRadEngine {
void CMessageEncoder::WriteBits(const char *name, unsigned __int64 val, unsigned int bitcount)
{
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [%u Bit%s]: %llu", name, bitcount, bitcount != 1 ? "s" : "", val); } while (0);
    if (bitcount)
    {
        encoded.GetLast() |= val << rembits;
        rembits += bitcount;
        if (rembits >= 64)
        {
            rembits -= 64;
            unsigned __int64 zero = 0;
            encoded.Grow(zero);
            if (bitcount - rembits != 64)
            {
                encoded.GetLast() |= val >> (bitcount - rembits);
                encoded.GetLast() &= (1ull << rembits) - 1;
            }
        }
    }
}
}

namespace NRadEngine {
void CMessageEncoder::WriteVal(const char *name, unsigned __int64 val, unsigned __int64 minval, unsigned __int64 maxval)
{
    RAD_ASSERT(minval <= val && val <= maxval);
    const unsigned __int64 del = val - minval;
    const unsigned int brq = (unsigned int)BitsRequired(minval, maxval);
    if (brq < 6)
        WriteBits(".", del, brq);
    else {
        WriteBits(".", BitsRequired(del), BitsRequired(brq));
        WriteBits(".", del, (unsigned int)BitsRequired(del));
    }
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [%llu..%llu]: %llu", name, minval, maxval, val); } while (0);
}
void CMessageEncoder::WriteVal(const char *name, unsigned __int64 val, unsigned __int64 maxval) { WriteVal(name, val, 0, maxval); }
void CMessageEncoder::WriteVal32(const char *name, int val, int minval, int maxval)
{
    WriteVal(name, (unsigned int)((__int64)val - minval), (unsigned int)((__int64)maxval - minval));
}
}

namespace NRadEngine {
void CMessageEncoder::WriteMsg(SHeader &h, int *blocks, unsigned __int64 nblcur, const int *prvblk, unsigned __int64 nblprv,
                               const int *sdel, const unsigned char *msu, const unsigned char *msp)
{
    const unsigned __int64 encbitstart = EncodedBits();
    h.encidx = (unsigned int)(encoded.Used() - 1);
    if (logging)
        LogMsgOp(h, "ENCODE");

    unsigned int allzero = 1;
    unsigned __int64 skipcnt = 0;
    unsigned __int64 skipmax = 0;
    for (unsigned __int64 blockidx = 0; blockidx < nblcur; ++blockidx) {
        const int curval = blocks[blockidx];
        const int prvval = blockidx < nblprv ? prvblk[blockidx] : 0;
        if (curval)
            allzero = 0;
        if (logging && verbose)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "BLOCK %llu PREV: 0x%x", blockidx, prvval); } while (0);

        if (h.partmode) {
            if (curval == prvval) {
                if (++skipcnt == 1) {
                    skipmax = nblcur - blockidx;
                    WriteBit("?", 0);
                }
            }
            if (curval != prvval || (skipcnt && blockidx + 1 == nblcur)) {
                if (skipcnt) {
                    const unsigned int breq = (unsigned int)BitsRequired(--skipcnt);
                    WriteBits("*", breq, (unsigned int)BitsRequired(BitsRequired(--skipmax)));
                    WriteBits("#", skipcnt, breq);
                    skipcnt = 0;
                }
                if (curval != prvval)
                    WriteBit("?", curval != prvval);
            }
        }

        if (!h.partmode || curval != prvval) {
            if (h.smode || (h.mmode && WriteBit("mode", h.partmode ? msp[blockidx] : msu[blockidx])))
                WriteVal32("sub", sdel[blockidx], h.smin, h.smax);
            else {
                unsigned int m = curval ^ prvval;
                if (m == 0) {
                    WriteBits("xor index", 31, 5);
                    WriteBit("?", 1);
                    WriteBit("?", 0);
                } else {
                    unsigned int bitreq = 5;
                    unsigned int bp = 0;
                    unsigned int readone = 0;
                    do {
                        unsigned int b = LeastSignificantBit(m);
                        m ^= 1 << b;
                        WriteBits("xor index", b - bp, bitreq);
                        if (b == 31 && readone) {
                            WriteBits("!", 0, 0);
                            break;
                        }
                        WriteBit("?", m != 0);
                        if (b != 31) {
                            readone = 1;
                            ++b;
                        }
                        bp = b;
                        bitreq = BitsRequired(b, 31u);
                    } while (m);
                }
            }
        }

        if (logging && verbose)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "BLOCK %llu CUR: 0x%x", blockidx, curval); } while (0);
    }

    h.btcnt = (unsigned int)(EncodedBits() - encbitstart);
    btmin = CMath::Min(btmin, h.btcnt);
    btmax = CMath::Max(btmax, h.btcnt);
    if (allzero || neverrel.Resolve(h.typ + h.dst))
        msgdb.Destroy(h.id);
}
}

namespace NRadEngine {
void CMessageEncoder::BeginFrame()
{
    useenc = useenc_;
    userel = userel_;
    useprt = useprt_;
    usesub = usesub_;
    usexor = usexor_;
    usemix = usemix_;
    idmin = (unsigned __int64)-1;
    idmax = 0;
    frmin = (unsigned int)-1;
    frmax = 0;
    szmin = (unsigned int)-1;
    szmax = 0;
    btmin = (unsigned int)-1;
    btmax = 0;
    sminl = 0x7fffffff;
    sminh = 0x80000000;
    soffl = (unsigned int)-1;
    soffh = 0;
    rembits = 0;
    headers.RemoveAll();
    encoded.RemoveAll();
    working.RemoveAll();
    if (useenc) {
        unsigned __int64 zero = 0;
        encoded.Grow(zero);
        working.Grow(zero);
    }
}
}

namespace NRadEngine {

unsigned int CMessageEncoder::Encode(unsigned __int64 typ, unsigned __int64 dst, const char *msgdata, unsigned __int64 msgsize)
{
    RAD_ASSERT(msgsize <= ((1 * (1LL << 20)) - 1));
    if (!useenc) {
        encoded.Grow(typ);
        if (dst != -1)
            encoded.Grow(dst);
        encoded.Grow(msgsize);
        const unsigned __int64 begin = encoded.Used();
        if (msgsize > 0) {
            const unsigned __int64 nblocks = (msgsize + 7) / 8;
            encoded.Grow((const unsigned __int64 *)0, nblocks);
            encoded.GetLast() = 0;
            CMemory::Copy(encoded.Get() + begin, msgdata, msgsize);
        }
        return 1;
    }
    if (headers.Used() == 256)
        return 0;

    headers.Grow();
    SHeader &h = headers.GetLast();
    h.typ = typ;
    h.dst = dst;
    h.newid = !keydb.Exists(typ, dst);
    h.id = keydb.GetID(typ, dst);
    idmin = CMath::Min(idmin, h.id);
    idmax = CMath::Max(idmax, h.id);
    const unsigned int previdx = MsgIdx(h.id);

    h.size = (unsigned int)msgsize;
    szmin = CMath::Min(szmin, h.size);
    szmax = CMath::Max(szmax, h.size);

    SMessageData &msg = Alloc(h.typ, h.dst, h.size, (unsigned int)-1);
    SMessageData *prv = userel && previdx != -1 ? &MsgAt(previdx) : 0;
    h.frame = msg.frame;
    frmin = CMath::Min<unsigned int>(frmin, h.frame);
    frmax = CMath::Max<unsigned int>(frmax, h.frame);

    int *blocks = msg.Blocks();
    CMemory::Copy(blocks, msgdata, msgsize);

    const int *prvblk = prv ? prv->Blocks() : 0;
    const unsigned int nblcur = msg.BlocksUsed();
    const unsigned __int64 nblprv = prv ? prv->BlocksUsed() : 0;
    h.relative = nblprv > 0;
    RAD_ASSERT(h.relative == false || neverrel.Resolve(typ + dst) == nullptr);

    unsigned __int64 sheader = 0;
    if (sminl <= sminh)
        sheader += BitsRequired(sminl, sminh);
    if (soffl <= soffh)
        sheader += BitsRequired(soffl, soffh);

    unsigned __int64 sutotal = sheader;
    unsigned __int64 sptotal = sheader + nblcur;
    unsigned __int64 xutotal = 0;
    unsigned __int64 xptotal = nblcur;
    unsigned __int64 mutotal = sheader;
    unsigned __int64 mptotal = sheader + nblcur;
    int sumax = 0x80000000, sumin = 0x7fffffff;
    const int sucnt = nblcur;
    int spmax = 0x80000000, spmin = 0x7fffffff, spcnt = 0;
    int mumax = 0x80000000, mumin = 0x7fffffff, mucnt = 0;
    int mpmax = 0x80000000, mpmin = 0x7fffffff, mpcnt = 0;
    CTempArray<int, 0> sdel(nblcur);
    CTempArray<unsigned __int64, 0> xbtc(nblcur);
    CTempArray<unsigned char, 0> msu(nblcur);
    CTempArray<unsigned char, 0> msp(nblcur);
    for (unsigned __int64 i = 0; i < nblcur; ++i) {
        const int curval = blocks[i];
        const int prvval = i < nblprv ? prvblk[i] : 0;
        const int sub = curval - prvval;
        const unsigned int xbits = curval ^ prvval;
        const unsigned int xrb = ComputeCostXOR(xbits);
        xbtc[i] = xrb;
        xutotal += xrb;
        sdel[i] = sub;
        sumin = CMath::Min(sumin, sub);
        sumax = CMath::Max(sumax, sub);
        const int mumin_ = CMath::Min(mumin, sub);
        const int mumax_ = CMath::Max(mumax, sub);
        msu[i] = BitsRequired(mumin_, mumax_) < xbtc[i];
        if (msu[i]) {
            ++mucnt;
            mumin = mumin_;
            mumax = mumax_;
        } else
            mutotal += xrb;
        if (curval != prvval) {
            ++spcnt;
            xptotal += xrb;
            spmin = CMath::Min(spmin, sub);
            spmax = CMath::Max(spmax, sub);
            const int mpmin_ = CMath::Min(mpmin, sub);
            const int mpmax_ = CMath::Max(mpmax, sub);
            msp[i] = BitsRequired(mpmin_, mpmax_) < xbtc[i];
            if (msp[i]) {
                ++mpcnt;
                mpmin = mpmin_;
                mpmax = mpmax_;
            } else
                mptotal += xrb;
        }
    }

    if (sumin <= sumax)
        sutotal += BitsRequired(sumin, sumax) * sucnt;
    if (spmin <= spmax)
        sptotal += BitsRequired(spmin, spmax) * spcnt;
    if (mumin <= mumax)
        mutotal += BitsRequired(mumin, mumax) * mucnt;
    if (mpmin <= mpmax)
        mptotal += BitsRequired(mpmin, mpmax) * mpcnt;

    if (!useprt)
        sptotal = xptotal = mptotal = (unsigned __int64)-1;
    if (!usesub)
        sptotal = sutotal = (unsigned __int64)-1;
    if (!usexor)
        xptotal = xutotal = (unsigned __int64)-1;
    if (!usemix)
        mptotal = mutotal = (unsigned __int64)-1;

    const unsigned __int64 total = CMath::Min(sutotal, xutotal, mutotal, sptotal, xptotal, mptotal);
    const unsigned __int64 mode = total == sutotal ? 0 : total == xutotal ? 1 : total == mutotal ? 2 : total == sptotal ? 3 : total == xptotal ? 4 : 5;
    h.smode = mode == 0 || mode == 3;
    h.xmode = mode == 1 || mode == 4;
    h.mmode = mode == 2 || mode == 5;
    h.partmode = mode > 2;

    int svmin = mode == 0 ? sumin : mode == 2 ? mumin : mode == 3 ? spmin : mpmin;
    int svmax = mode == 0 ? sumax : mode == 2 ? mumax : mode == 3 ? spmax : mpmax;
    if (svmin > svmax)
        svmin = svmax;
    h.smin = svmin;
    h.smax = svmax;
    sminl = CMath::Min(sminl, h.smin);
    sminh = CMath::Max(sminh, h.smin);
    soffl = CMath::Min(soffl, (unsigned int)((__int64)h.smax - h.smin));
    soffh = CMath::Max(soffh, (unsigned int)((__int64)h.smax - h.smin));

    if (rembits) {
        encoded.Grow(0ull);
        rembits = 0;
    }
    WriteMsg(h, blocks, nblcur, prvblk, nblprv, sdel.Get(), msu.Get(), msp.Get());
    return 1;
}
}

namespace NRadEngine {
unsigned int CMessageEncoder::EndFrame()
{
    if (headers.Used() == 0)
        return !useenc;

    encoded.Swap(working);
    rembits = 0;
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "ENCODE PACKET"); } while (0);

    WriteVal("messages", headers.Used(), 1, 256);
    WriteVal("id min", idmin, (unsigned __int64)-1);
    WriteVal("id max", idmax, idmin, (unsigned __int64)-1);
    WriteVal("frame min", frmin, 63);
    WriteVal("frame max", frmax, frmin, 63);
    WriteVal("size min", szmin, 0xfffff);
    WriteVal("size max", szmax, szmin, 0xfffff);
    WriteVal("bits min", btmin, 0x7ffff8);
    WriteVal("bits max", btmax, btmin, 0x7ffff8);
    WriteVal32("sub min low", sminl, 0x80000000, 0x7fffffff);
    WriteVal32("sub min high", sminh, sminl, 0x7fffffff);
    WriteVal("sub offset low", soffl, 0x7fffffffLL - sminl);
    WriteVal("sub offset high", soffh, soffl, 0x7fffffffLL - sminl);

    for (unsigned __int64 i = 0; i < headers.Used(); ++i) {
        const SHeader &h = headers[i];
        WriteVal("message id", h.id, idmin, idmax);
        if (WriteBit("?", h.newid ? 1 : 0)) {
            WriteVal("type", h.typ, (unsigned __int64)-1);
            if (h.dst != -1)
                WriteVal("mailbox", h.dst, (unsigned __int64)-1);
        }
        WriteVal("frame", h.frame, frmin, frmax);
        WriteVal("size", h.size, szmin, szmax);
        WriteVal("bits", h.btcnt, btmin, btmax);
        WriteBit("relative", h.relative);
        WriteBit("partial", h.partmode);
        WriteBit("sub", h.smode || h.mmode);
        WriteBit("xor", h.xmode || h.mmode);
        if (h.smode || h.mmode) {
            WriteVal32("sub min", h.smin, sminl, sminh);
            WriteVal("sub offset", (unsigned int)((__int64)h.smax - h.smin), soffl, soffh);
        }
        const unsigned __int64 *bits = working.Get() + h.encidx;
        for (unsigned int bc = h.btcnt; bc <= h.btcnt; bc -= 64)
            WriteBits("msgraw", *bits++, CMath::Min(64, (int)bc));
    }
    FinalizeStats();
    return 1;
}
}

namespace NRadEngine {
unsigned int CMessageDecoder::ReadBit(const char *name)
{
    unsigned __int64 val = 0;
    if (cur < end) {
        val = *cur & (1ull << rembits);
        if (++rembits == 64) {
            rembits = 0;
            ++cur;
        }
    }
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [1 Bit]: %c", name, val ? '1' : '0'); } while (0);
    return val ? 1 : 0;
}
}
namespace NRadEngine {
unsigned __int64 CMessageDecoder::ReadBits(const char *name, unsigned int bitcount)
{
    RAD_ASSERT(bitcount <= 64);
    unsigned __int64 val = 0;
    if (bitcount && BitsRead() < endbits && cur < end) {
        const unsigned int shl = 64 - rembits;
        val = *cur >> rembits;
        if (shl != 64)
            val &= (1ull << shl) - 1;
        if (bitcount >= shl) {
            rembits -= 64;
            if (++cur != end && shl != 64)
                val |= *cur << shl;
        }
        if (bitcount != 64)
            val &= (1ull << bitcount) - 1;
        rembits += bitcount;
    }
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [%u Bit%s]: %llu", name, bitcount, bitcount != 1 ? "s" : "", val); } while (0);
    return val;
}
}

namespace NRadEngine {
unsigned __int64 CMessageDecoder::ReadVal64(const char * name, unsigned __int64 minval, unsigned __int64 maxval)
{
    RAD_ASSERT(minval <= maxval);
    unsigned int brq = (unsigned int)BitsRequired(minval, maxval);
    unsigned __int64 val = minval;
    if (brq < 6)
        val += ReadBits(".", brq);
    else
        val += ReadBits(".", (unsigned int)ReadBits(".", BitsRequired(brq)));
    if (logging && verbose)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s [%llu..%llu]: %llu", name, minval, maxval, val); } while (0);
    return val;
}
unsigned __int64 CMessageDecoder::ReadVal64(const char *name, unsigned __int64 maxval) { return ReadVal64(name, 0, maxval); }
unsigned int CMessageDecoder::ReadVal(const char *name, unsigned int minval, unsigned int maxval) { return (unsigned int)ReadVal64(name, minval, maxval); }
unsigned int CMessageDecoder::ReadVal(const char *name, unsigned int maxval) { return (unsigned int)ReadVal64(name, maxval); }
int CMessageDecoder::ReadVal32(const char *name, int minval, int maxval)
{
    return minval + (int)ReadVal64(name, (unsigned int)((__int64)maxval - minval));
}
}

namespace NRadEngine {
void CMessageDecoder::BeginFrame() {
    useenc = useenc_;
    cur = end = nullptr;
    input.RemoveAll();
}
}

namespace NRadEngine {
void CMessageDecoder::PrepareData(const char *buffer, unsigned __int64 size) {
    input.Grow((const char *)0, size);
    CMemory::Copy(input.Get() + input.Used() - size, buffer, size);
}
}

namespace NRadEngine {
static int Add32(int a, unsigned int b) { return a + b; }

extern const float kBroadcasterDecodeFailWeight;
extern const float kBroadcasterDecodeSuccessWeight;

__int64 CMessageDecoder::Decode(unsigned int reliable, SMessage &msgout)
{
    endbits = (unsigned int)-1;
    if (!cur) {
        const unsigned __int64 mod = input.Used() % sizeof(unsigned __int64);
        if (mod)
            input.Grow('\0', sizeof(unsigned __int64) - mod);
        cur = (const unsigned __int64 *)input.Get();
        end = cur + input.Used() / sizeof(unsigned __int64);
        rembits = 0;
        msgindex = 0;
        if (useenc) {
            if (logging && verbose)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "DECODE PACKET"); } while (0);
            msgcount = ReadVal("messages", 1, 256);
            idmin = ReadVal64("id min", (unsigned __int64)-1);
            idmax = ReadVal64("id max", idmin, (unsigned __int64)-1);
            frmin = ReadVal("frame min", 63);
            frmax = ReadVal("frame max", frmin, 63);
            szmin = ReadVal("size min", 0xfffff);
            szmax = ReadVal("size max", szmin, 0xfffff);
            btmin = ReadVal("bits min", 0x7ffff8);
            btmax = ReadVal("bits max", btmin, 0x7ffff8);
            sminl = ReadVal32("sub min low", 0x80000000, 0x7fffffff);
            sminh = ReadVal32("sub min high", sminl, 0x7fffffff);
            soffl = ReadVal("sub offset low", (unsigned int)(0x7fffffffLL - sminl));
            soffh = ReadVal("sub offset high", soffl, (unsigned int)(0x7fffffffLL - sminl));
        }
    }
    if (Done())
        return 0;

    unsigned int success = 1;
    ++msgindex;
    if (!useenc) {
        if ((unsigned __int64)(end - cur) < (reliable ? 2 : 3)) {
            cur = end;
            return -1;
        }
        msgout.type = *cur++;
        msgout.dst = reliable ? (unsigned __int64)-1 : *cur++;
        msgout.size = *cur++;
        if ((unsigned __int64)(end - cur) * 8 < msgout.size) {
            cur = end;
            return -1;
        }
        msgout.data = (const char *)cur;
        cur += (msgout.size + 7) / 8;
        return 1;
    }

    SHeader h;
    h.id = ReadVal64("message id", idmin, idmax);
    if (ReadBit("?")) {
        h.typ = ReadVal64("type", (unsigned __int64)-1);
        h.dst = reliable ? (unsigned __int64)-1 : ReadVal64("mailbox", (unsigned __int64)-1);
        keydb.SetID(h.id, h.typ, h.dst);
    } else
        success = keydb.Lookup(h.id, h.typ, h.dst);
    RAD_ASSERT(success || reliable == false);
    const unsigned int trackfailure = !recovering && (!success || h.id >= recovid);

    h.frame = ReadVal("frame", frmin, frmax);
    h.size = ReadVal("size", szmin, szmax);
    h.btcnt = ReadVal("bits", btmin, btmax);
    h.relative = ReadBit("relative");
    h.partmode = ReadBit("partial");
    h.smode = ReadBit("sub");
    h.xmode = ReadBit("xor");
    RAD_ASSERT(h.smode || h.xmode);
    h.smin = h.smode ? ReadVal32("sub min", sminl, sminh) : 0;
    h.smax = h.smode ? Add32(h.smin, ReadVal("sub offset", soffl, soffh)) : 0;
    RAD_ASSERT(h.smax >= h.smin);
    h.mmode = h.smode & h.xmode;
    h.smode ^= h.mmode;
    h.xmode ^= h.mmode;

    const unsigned __int64 startbits = BitsRead();
    endbits = (unsigned int)(startbits + h.btcnt);
    const unsigned int previdx = h.relative ? MsgIdx(h.id) : (unsigned int)-1;
    if (success && h.relative) {
        if (previdx == -1 || ((MsgAt(previdx).frame + 1) & ((1LL << 6) - 1)) != h.frame) {
            success = 0;
            if (previdx != -1)
                msgdb.Destroy(h.id);
        }
    }
    RAD_ASSERT(success || reliable == false);

    if (success) {
        if (logging)
            LogMsgOp(h, "DECODE");
        SMessageData &msg = Alloc(h.typ, h.dst, h.size, h.frame);
        const SMessageData *prv = previdx == -1 ? 0 : &MsgAt(previdx);
        const unsigned __int64 prvcount = prv ? prv->BlocksUsed() : 0;
        unsigned __int64 blockidx = 0;
        unsigned __int64 skipcnt = 0;
        while (blockidx < msg.BlocksUsed() && (BitsRead() <= endbits || skipcnt)) {
            int &curval = msg.Blocks()[blockidx];
            const int prvval = h.relative && blockidx < prvcount ? prv->Blocks()[blockidx] : 0;
            curval = prvval;
            if (logging && verbose)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "BLOCK %llu PREV: 0x%x", blockidx, prvval); } while (0);
            if (skipcnt)
                --skipcnt;
            else if (h.partmode && !ReadBit("?"))
                skipcnt = ReadBits("#", (unsigned int)ReadBits("*", (unsigned int)BitsRequired(BitsRequired(msg.BlocksUsed() - blockidx - 1))));
            else if (h.smode || (h.mmode && ReadBit("mode")))
                curval += ReadVal32("sub", h.smin, h.smax);
            else {
                unsigned int bitreq = 5;
                unsigned int b = 0;
                unsigned int readone = 0;
                do {
                    b += (unsigned int)ReadBits("xor index", bitreq);
                    curval ^= 1 << b;
                    if (b == 31 && readone) {
                        ReadBits("!", 0);
                        break;
                    }
                    if (b != 31) {
                        ++b;
                        readone = 1;
                    }
                    bitreq = BitsRequired(b, 31u);
                } while (ReadBit("?"));
            }
            if (logging && verbose)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "BLOCK %llu CUR: 0x%x", blockidx, curval); } while (0);
            ++blockidx;
        }
        RAD_ASSERT(blockidx == msg.BlocksUsed());
        msgout.data = (const char *)msg.Blocks();
        msgout.size = h.size;
        msgout.type = h.typ;
        msgout.dst = h.dst;
    } else {
        missing.FindOrCreate(h.id);
        for (unsigned int bc = h.btcnt; bc <= h.btcnt; bc -= 64)
            ReadBits("skip", CMath::Min(64, (int)bc));
    }
    RAD_ASSERT(BitsRead() == endbits);

    const float failadjust = success ? -kBroadcasterDecodeSuccessWeight : trackfailure ? kBroadcasterDecodeFailWeight : 0.0f;
    CMath::AccumSaturate(failpct, failadjust);
    return success ? 1 : -1;
}
}

void NRadEngine::CMessageDecoder::EndFrame() { FinalizeStats(); }

namespace NRadEngine {
extern const float kBroadcasterDecodeFailSpring;
extern const float kBroadcasterDecodeHealthThreshold;
void CMessageDecoder::UpdateHealth()
{
    const float dt = healthtimer.DeltaSecondsF();
    healthtimer.RememberSecondsF();
    if (recovering) {
        recovtm += dt;
    } else {
        float k = kBroadcasterDecodeFailSpring;
        health = CMathUtil::smoothcd_(health, 1.0f - failpct, health_, k, dt);
        if (health < kBroadcasterDecodeHealthThreshold)
            failed = 1;
    }
}
}
