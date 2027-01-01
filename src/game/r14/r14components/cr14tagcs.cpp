#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "nodes/ccameranode.h"

#include "game/r14/r14components/cr14tagcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphid.h"
namespace NRadEngine {
namespace NRadGame {
int SR14TagCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(tags);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14TagCS::InitTagCI(SR14TagCI &ci, const SR14TagCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.tags = (*datatable)[dataidx].tags;
    return 0;
}
}}

namespace NRadEngine {
NRadGame::CR14TagCS::CR14TagCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
{
}
}

namespace NRadEngine { namespace NRadGame {
CR14TagCS::~CR14TagCS() {}
}}

namespace NRadEngine {
int NRadGame::CR14TagCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0)
        erval = InitializeComponentsFromData<CR14TagCS, SR14TagCD::SProperties, SR14TagCI>(
            datatable, components, &CR14TagCS::InitTagCI, 0);
    return erval;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14TagCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14TagCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14TagCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TagCS::AddTag(SCompactPoolHandle hcomp, CSymbol64 tag)
{
    SR14TagCI &ci = components.Get(hcomp);
    if (HasTag(hcomp, tag))
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s already has tag %s.", gamespace->ActorName(ComponentOwner(hcomp)).String(), tag.String()); } while (0);
    else if (ci.tags.Used() < 10)
        ci.tags.Grow(tag);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not add tag %s to %s, tag table is full.", tag.String(), gamespace->ActorName(ComponentOwner(hcomp)).String()); } while (0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14TagCS::RemoveTag(SCompactPoolHandle hcomp, CSymbol64 tag)
{
    SR14TagCI &ci = components.Get(hcomp);
    unsigned __int64 idx = TagIndex(hcomp, tag);
    if (idx != 0xffffffffffffffffull) {
        if (idx != 10)
            ci.tags.Remove(idx);
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Cannot remove tag %s from %s because it is a physics mask.", tag.String(), gamespace->ActorName(ComponentOwner(hcomp)).String()); } while (0);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Cannot remove tag %s from %s because it could not be found on the actor.", tag.String(), gamespace->ActorName(ComponentOwner(hcomp)).String()); } while (0);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned __int64 CR14TagCS::TagIndex(SCompactPoolHandle hcomp, CSymbol64 tag) const
{
    const SR14TagCI &ci = components.Get(hcomp);
    for (unsigned __int64 i = 0, iused = ci.tags.Used(); i < iused; ++i) {
        if (ci.tags[i] == tag)
            return i;
    }
    const CPhysicsCS::MT *pcs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    if (pcs) {
        SCompactPoolHandle hphysics = pcs->Component(ComponentOwner(hcomp), kEmptySymbol);
        if (hphysics.Valid()) {
            CFlagsT<unsigned int, 1> bodytype = pcs->PrimaryBody(hphysics).ResolveBody()->BodyType();
            if ((tag == RAD_SYM("Physics:CharacterDriver") && bodytype.True(0x1)) ||
                (tag == RAD_SYM("Physics:Prop") && bodytype.True(0x2)) ||
                (tag == RAD_SYM("Physics:Player") && bodytype.True(0x4)) ||
                (tag == RAD_SYM("Physics:NPC") && bodytype.True(0x8)) ||
                (tag == RAD_SYM("Physics:Container") && bodytype.True(0x10)) ||
                (tag == RAD_SYM("Physics:SocketableItem") && bodytype.True(0x20)) ||
                (tag == RAD_SYM("Physics:Animated") && bodytype.True(0x40)) ||
                (tag == RAD_SYM("Physics:Scannable") && bodytype.True(0x80)) ||
                (tag == RAD_SYM("Physics:TriggerEvents") && bodytype.True(0x10000000)) ||
                (tag == RAD_SYM("Physics:ScanningTool") && bodytype.True(0x100)) ||
                (tag == RAD_SYM("Physics:Spore") && bodytype.True(0x200)) ||
                (tag == RAD_SYM("Physics:Fury") && bodytype.True(0x400)) ||
                (tag == RAD_SYM("Physics:TeamRed") && bodytype.True(0x800)) ||
                (tag == RAD_SYM("Physics:TeamBlue") && bodytype.True(0x1000)))
                return 10;
        }
    }
    return 0xffffffffffffffffull;
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14TagCS::HasTag(SCompactPoolHandle hcomp, CSymbol64 tag) const
{
    return TagIndex(hcomp, tag) != 0xffffffffffffffffull;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14TagCS::SendTaggedEvent(CSymbol64 event, CSymbol64 tag) const
{
    for (unsigned short i = 0; i < components.numenabled; i++)
    {
        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        if (TagIndex(hcomp, tag) != ~0ull)
        {
            gamespace->SendComponentEventGlobal(event, ComponentOwner(hcomp), ::NRadEngine::kEmptySymbol);
        }
    }
}
}}
