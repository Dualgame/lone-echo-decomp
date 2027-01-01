#include "engine/libs/physics/phevents.h"
#include "physics/cphbody.h"
#include "physics/cphcompound.h"
#include "events/ceventdb_impl.h"
#include "physics/cphsystem.h"
#include "containers/cfixedstring.h"
#include "physics/cphcontact.h"
#include "physics/cphregionevent.h"
#include "events/cevent.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
void SPhCustomConstraintEventRecord::MakeFilter(CFixedStringT<128> &filter, EType type, const CPhZone &zone) {
    const char *typestr = "invalid";
    switch (type) {
    case eBeforeSolver:
        typestr = "presol";
        break;
    case eBeforeInternalConstraints:
        typestr = "preint";
        break;
    case eBeforeExternalConstraints:
        typestr = "preext";
        break;
    case eBeforeCollision:
        typestr = "precol";
        break;
    case eAfterSecondaryCollisionResolution:
        typestr = "afterseccol";
        break;
    case eBeforeProcessContacts:
        typestr = "preproccont";
        break;
    }
    filter.SPrintF("solver|custom|%s|%u", typestr, (unsigned int)zone.Id());
}
CSymbol64 SPhCustomConstraintEventRecord::MakeFilter(EType type, const CPhZone &zone) {
    CFixedStringT<128> filter;
    MakeFilter(filter, type, zone);
    return CSymbol64(CSymbol64::CalculateSymbolValue(filter.Ascii(), kEmptySymbol, 0, -1, 1));
}
void SPhCustomConstraintEventRecord::Send(EType type, CPhId zone, float iv) {
    const char *typestr = "invalid";
    switch (type) {
    case eBeforeSolver:
        typestr = "presol";
        break;
    case eBeforeInternalConstraints:
        typestr = "preint";
        break;
    case eBeforeExternalConstraints:
        typestr = "preext";
        break;
    case eBeforeCollision:
        typestr = "precol";
        break;
    case eAfterSecondaryCollisionResolution:
        typestr = "afterseccol";
        break;
    case eBeforeProcessContacts:
        typestr = "preproccont";
        break;
    }
    CFixedStringT<128> filter;
    filter.SPrintF("solver|custom|%s|%u", typestr, (unsigned int)zone);
    inviter = iv;
    CGlobal<CPhSystem>(0)->EventDB().FireEvent(filter.Ascii(), *this, 0);
}
void SPhExternalSolverEventRecord::Send(CPhId zone) {
    CFixedStringT<128> filter;
    filter.SPrintF("solver|external|%u", (unsigned int)zone);
    CGlobal<CPhSystem>(0)->EventDB().FireEvent(filter.Ascii(), *this, 0);
}
}
namespace NRadEngine {
void SPhCollisionEventRecord::MakeFilter(CFixedStringT<128> &filter, EEvent evt, const CPhBody &body) {
    static const char *names[] = {"contact", "collision"};
    filter.SPrintF("%s|%llx|%u|%u|%u", names[evt], (__int64)body.Name(), (unsigned int)body.Id(), body.Tag(), (unsigned int)body.Zone());
}
}

namespace NRadEngine {
CSymbol64 SPhCollisionEventRecord::MakeFilter(EEvent evt, const CPhBody &body) {
    CFixedStringT<128> filter;
    MakeFilter(filter, evt, body);
    return CSymbol64(CSymbol64::CalculateSymbolValue(filter.Ascii(), kEmptySymbol, 0, -1, 1));
}
}

namespace NRadEngine {
void SPhCollisionEventRecord::Send(EEvent event) {
    CPhContact *cont = contact.ResolveContact();
    if (!cont)
        return;
    CPhBody *body = cont->Body(bodyidx).ResolveBody();
    if (!body)
        return;
    CGlobal<CPhSystem> physys(0);
    CFixedStringT<128> filter;
    MakeFilter(filter, event, *body);
    physys->EventDB().FireEvent<SPhCollisionEventRecord>(filter.Ascii(), *this, 1);
}
}

namespace NRadEngine {
void SPhSeparatedEventRecord::MakeFilter(CFixedStringT<128> &filter, EEvent evt, const CPhTarget &targ) {
    static const char *names[] = {"separated", "collisionfailure", "emergency1"};
    filter.SPrintF("%s|%u|%u|%u", names[evt], (unsigned int)targ.Id(), targ.Tag(), (unsigned int)targ.Zone());
}
CSymbol64 SPhSeparatedEventRecord::MakeFilter(EEvent evt, const CPhTarget &targ) {
    CFixedStringT<128> filter;
    MakeFilter(filter, evt, targ);
    return CSymbol64(CSymbol64::CalculateSymbolValue(filter.Ascii(), kEmptySymbol, 0, -1, 1));
}
}

namespace NRadEngine {
void SPhSeparatedEventRecord::Send(EEvent event) {
    CGlobal<CPhSystem> physys(0);
    CFixedStringT<128> filter;
    MakeFilter(filter, event, collider);
    physys->EventDB().FireEvent(filter.Ascii(), *this, 1);
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::MakeFilter(CFixedStringT<128> &filter, EEvent evt, const CPhTarget &att, const CPhCompound &par) {
    static const char *names[] = {"strain", "detached", "fractured", "connectionbroken", "alldetached"};
    if (att.Type() == CPhBody::Type_()) {
        CPhBody *body = att.ResolveBody();
        if (!body)
            return;
    } else if (att.Type() == CPhCompound::Type_()) {
        CPhCompound *comp = att.ResolveCompound();
        if (!comp)
            return;
    } else {
        return;
    }
    const unsigned int attfirst = evt == eStrain || evt == eDetached;
    const unsigned int id0 = attfirst ? att.Id() : par.Id();
    const unsigned int id1 = attfirst ? par.Id() : att.Id();
    const unsigned int tag0 = attfirst ? att.Tag() : par.Tag();
    const unsigned int tag1 = attfirst ? par.Tag() : att.Tag();
    RAD_ASSERT(att.Zone() == par.Zone());
    filter.SPrintF("%s|%u|%u|%u|%u|%u", names[evt], id0, tag0, id1, tag1, (unsigned int)att.Zone());
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::MakeFilter(CFixedStringT<128> &filter, EEvent evt, const CPhTarget &targ) {
    static const char *names[] = {"strain", "detached", "fractured", "connectionbroken", "alldetached"};
    if (targ.Type() == CPhBody::Type_()) {
        CPhBody *body = targ.ResolveBody();
        if (!body)
            return;
    } else if (targ.Type() == CPhCompound::Type_()) {
        CPhCompound *comp = targ.ResolveCompound();
        if (!comp)
            return;
    } else {
        return;
    }
    filter.SPrintF("%s|%u|%u|%u", names[evt], (unsigned int)targ.Id(), targ.Tag(), (unsigned int)targ.Zone());
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::Send(EEvent event) {
    const CPhCompound *c = compound.ResolveCompound();
    if (!c)
        return;
    const void *resolved = 0;
    if (attachment.type == CPhBody::Type_())
        resolved = attachment.ResolveBody();
    else if (attachment.type == CPhCompound::Type_())
        resolved = attachment.ResolveCompound();
    if (!resolved)
        return;
    CFixedStringT<128> filter;
    MakeFilter(filter, event, attachment, *c);
    CGlobal<CPhSystem> physys(0);
    physys->events.FireEvent<SPhCompoundEventRecord>(filter.Ascii(), *this, 1);
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::Send(EEvent event, const CPhTarget &comp, const CPhTarget &atta, float delta, float total, float limit) {
    SPhCompoundEventRecord rec;
    rec.compound = comp;
    rec.attachment = atta;
    rec.straindelta = delta;
    rec.straintotal = total;
    rec.strainlimit = limit;
    rec.Send(event);
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::SendConnectionBroken(const CPhTarget &compound, const CPhTarget &attachment, const CPhTarget &attachment2, const C3Vector &separateat) {
    CPhCompound *c = compound.ResolveCompound();
    if (!c)
        return;
    SPhCompoundEventRecord record;
    record.compound = compound;
    record.attachment = attachment;
    record.attachment2 = attachment2;
    record.separateat = separateat;
    CGlobal<CPhSystem> physys(0);
    CFixedStringT<128> filter;
    MakeFilter(filter, eConnectionBroken, compound);
    physys->EventDB().FireEvent<SPhCompoundEventRecord>(filter.Ascii(), record, 1);
}
}

namespace NRadEngine {
void SPhCompoundEventRecord::SendAllDetached(const CPhTarget &compound, const C3Vector &separateat, const C3Vector &lastimpulse) {
    CPhCompound *c = compound.ResolveCompound();
    if (!c)
        return;
    SPhCompoundEventRecord record;
    record.compound = compound;
    record.separateat = separateat;
    record.lastimpulse = lastimpulse;
    CGlobal<CPhSystem> physys(0);
    CFixedStringT<128> filter;
    MakeFilter(filter, eAllDetached, compound);
    physys->EventDB().FireEvent<SPhCompoundEventRecord>(filter.Ascii(), record, 0);
}
}

namespace NRadEngine {
void SPhRegionEventRecord::MakeFilter(CFixedStringT<128> &filter, CPhRegionEvent &event, EEvent evt) {
    static const char *names[] = {"enter", "exit"};
    filter.SPrintF("region|%llx|%u|%u|%u|%s", (__int64)event.EventSymbol(), (unsigned int)event.Id(), event.Tag(), (unsigned int)event.Zone(), names[evt]);
}
void SPhRegionEventRecord::MakeFilter(CFixedStringT<128> &filter, CPhRegionEvent &event) {
    filter.SPrintF("region|%llx|%u|%u|%u", (__int64)event.EventSymbol(), (unsigned int)event.Id(), event.Tag(), (unsigned int)event.Zone());
}
CSymbol64 SPhRegionEventRecord::MakeFilter(CPhRegionEvent &event) {
    CFixedStringT<128> filter;
    MakeFilter(filter, event);
    return CSymbol64(CSymbol64::CalculateSymbolValue(filter.Ascii(), kEmptySymbol, 0, -1, 1));
}
}

namespace NRadEngine {
void SPhRegionEventRecord::Send(EEvent event, unsigned int defer) {
    CPhRegionEvent *revt = region.ResolveRegionEvent();
    if (!revt)
        return;
    type = event;
    CGlobal<CPhSystem> physys(0);
    CFixedStringT<128> filter;
    MakeFilter(filter, *revt, event);
    physys->EventDB().FireEvent<SPhRegionEventRecord>(filter.Ascii(), *this, defer);
}
}

NRadEngine::SPhCompoundEventRecord::SPhCompoundEventRecord() : straindelta(0.0f), straintotal(0.0f), strainlimit(0.0f), separateat(0.0f), lastimpulse(0.0f), pad0(0) {}
