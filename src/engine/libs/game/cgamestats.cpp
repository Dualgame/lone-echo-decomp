#include "engine/libs/game/cgamestats.h"
#include "engine/libs/json/json.h"
#include "containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/os/csysstring.h"
#include "essentials/utils.h"
#include "engine/libs/logging/writelog.h"
namespace NRadEngine {
CGameStats::SRec::SRec(CGameStats &stats, const char *name_, EType type_, EOp op_)
    : next(nullptr), name(name_), key(CSymbol64(CSymbol64::CalculateSymbolValue(name_, -1, 0, (unsigned __int64)-1, 1))), type(type_), op(op_) {
    intval = 0;
    cnt = 0;
    stats.tail->next = this;
    stats.tail = this;
    stats.db.FindOrCreate(key) = this;
}
}

namespace NRadEngine {
CGameStats::CGameStats(const CGameStats &other) : head(), tail(&head), db(CMemParmsT<unsigned __int64>(0, 256))
{
    for (const SRec *otherrec = other.head.next; otherrec; otherrec = otherrec->next) {
        SRec *rec = Resolve(TmpSym(otherrec->name));
        if (rec)
            rec->intval = otherrec->intval;
    }
}
}

namespace NRadEngine {
CGameStats &CGameStats::operator=(const CGameStats &other)
{
    if (this != &other) {
        for (const SRec *otherrec = other.head.next; otherrec; otherrec = otherrec->next) {
            SRec *rec = Resolve(TmpSym(otherrec->name));
            if (rec)
                rec->intval = otherrec->intval;
        }
    }
    return *this;
}
}
namespace NRadEngine {
void CGameStats::Reset()
{
    for (SRec *rec = head.next; rec; rec = rec->next)
        rec->Reset();
}
}

namespace NRadEngine {

void CGameStats::Accumulate(const CGameStats &delta)
{
    for (const SRec *deltarec = delta.head.next; deltarec; deltarec = deltarec->next) {
        SRec *rec = Resolve(TmpSym(deltarec->name));
        if (rec) {
            switch (deltarec->type) {
            case eInt:
                rec->Accumulate(deltarec->intval);
                break;
            case eReal:
                rec->Accumulate(deltarec->realval);
                break;
            default:
                break;
            }
        }
    }
}
}

namespace NRadEngine {
void CGameStats::From(const CJson &json, const char *path)
{
    Reset();
    for (void *it = json.Next(path, 0); it; it = json.Next(path, it)) {
        const char *statname = json.NameAt(it);
        SRec *rec = Resolve(TmpSym(statname));
        if (!rec) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::From (JSON): Encountered unregistered stat %s", statname);
            } while (0);
            continue;
        }
        const char *fromop = json.TString(MakeTStrPrintF<512>("%s|%s|op", path, statname).Ascii(), "", 0);
        if (!CSysString::Equal(SRec::kOpNames[rec->op], fromop, 0, (unsigned __int64)-1)) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::From (JSON): Stat %s was previously recorded using a different operation (recorded: %s, current: %s)", statname, fromop, SRec::kOpNames[rec->op]);
            } while (0);
            continue;
        }
        const CJson::EJsonType type = json.TypeOf(MakeTStrPrintF<512>("%s|%s|val", path, statname).Ascii());
        switch (type) {
        case CJson::eInt:
            rec->Set(int32_(json.Int(MakeTStrPrintF<512>("%s|%s|val", path, statname).Ascii(), 0, 0)));
            break;
        case CJson::eReal:
            rec->Set(json.Real(MakeTStrPrintF<512>("%s|%s|val", path, statname).Ascii(), 0.0f, 0));
            break;
        }
        rec->cnt = uint32_(json.Int(MakeTStrPrintF<512>("%s|%s|cnt", path, statname).Ascii(), 0, 0));
    }
}
}

namespace NRadEngine {
void CGameStats::To(CJson &json, const char *prefix) const {
    for (const SRec *rec = head.next; rec; rec = rec->next) {
        {
            STempString<512> path;
            path = MakeTStrPrintF<512>("%s|%s|op", prefix, rec->name);
            json.SetString(path.s, SRec::kOpNames[rec->op]);
        }
        switch (rec->type) {
        case eInt:
            {
                STempString<512> path;
                path = MakeTStrPrintF<512>("%s|%s|val", prefix, rec->name);
                json.SetInt(path.s, rec->intval);
            }
            break;
        case eReal:
            {
                STempString<512> path;
                path = MakeTStrPrintF<512>("%s|%s|val", prefix, rec->name);
                json.SetReal(path.s, rec->realval);
            }
            break;
        }
        {
            STempString<512> path;
            path = MakeTStrPrintF<512>("%s|%s|cnt", prefix, rec->name);
            json.SetInt(path.s, rec->cnt);
        }
    }
}
}

namespace NRadEngine {
void CGameStats::To(CJson &json, const CTable<CSymbol64> &stats, const char *prefix) const {
    for (unsigned __int64 i = 0; i < stats.Used(); ++i) {
        const SRec *rec = Resolve(stats[i]);
        if (rec) {
            {
                STempString<512> path;
                path = MakeTStrPrintF<512>("%s|%s|op", prefix, rec->name);
                json.SetString(path.s, SRec::kOpNames[rec->op]);
            }
            switch (rec->type) {
            case eInt:
                {
                    STempString<512> path;
                    path = MakeTStrPrintF<512>("%s|%s|val", prefix, rec->name);
                    json.SetInt(path.s, rec->intval);
                }
                break;
            case eReal:
                {
                    STempString<512> path;
                    path = MakeTStrPrintF<512>("%s|%s|val", prefix, rec->name);
                    json.SetReal(path.s, rec->realval);
                }
                break;
            }
            {
                STempString<512> path;
                path = MakeTStrPrintF<512>("%s|%s|cnt", prefix, rec->name);
                json.SetInt(path.s, rec->cnt);
            }
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::To (JSON) Missing stat %s", stats[i].String()); } while (0);
        }
    }
}
}

namespace NRadEngine {
void CGameStats::From(const void *buf, unsigned __int64 size)
{
    Reset();
    RAD_ASSERT(size % sizeof(SBin) == 0);
    for (const SBin *bin = static_cast<const SBin *>(buf), *end = bin + size / sizeof(SBin); bin < end; ++bin) {
        SRec *rec = Resolve(bin->name);
        if (!rec) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::From (raw): Encountered unregistered stat %llx", (__int64)bin->name);
            } while (0);
            continue;
        }
        const float scale = bin->shift >= 0 ? (float)(1 << bin->shift) : 1.0f / (float)(1 << -bin->shift);
        rec->realval = (float)bin->val * scale;
        if (rec->type != eReal && rec->type != eInt) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::From (raw): Cannot set non-numeric stat %s to %.3f", rec->name, rec->realval);
            } while (0);
            continue;
        }
        if (rec->type == eInt) {
            if (bin->shift < 0) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::From (raw): Stat %s truncated from %.3f", rec->name, rec->realval);
                } while (0);
                rec->intval = bin->val >> bin->shift;
            } else {
                rec->intval = bin->val << bin->shift;
            }
        }
        rec->cnt = bin->cnt;
    }
}
}

namespace NRadEngine {
unsigned int CGameStats::To(const CTable<CSymbol64> &include, void *buf, unsigned __int64 &size) const
{
    SBin *bin = static_cast<SBin *>(buf);
    unsigned __int64 count = size / sizeof(SBin);
    size = 0;
    for (unsigned __int64 i = 0; i < include.Used(); ++i) {
        const SRec *rec = Resolve(include[i]);
        if (!rec || (rec->type != eReal && rec->type != eInt))
            continue;
        if (count == 0)
            return 0;
        bin->name = TmpSym(rec->name);
        bin->cnt = rec->cnt;
        if (rec->type == eReal) {
            const float fval = rec->realval;
            const int ival = (int)fval;
            bin->shift = (float)ival == rec->realval ? (ival == 0 ? 0 : LeastSignificantBit((unsigned int)ival)) : -6;
            bin->val = bin->shift >= 0 ? ival >> bin->shift : (int)(fval * 64.0f);
        } else {
            bin->shift = 0;
            bin->val = rec->intval;
        }
        ++bin;
        --count;
        size += sizeof(SBin);
    }
    return 1;
}
}

namespace NRadEngine {
const char * const CGameStats::SRec::kOpNames[6] = {"", "add", "rep", "min", "max", "avg"};
}
