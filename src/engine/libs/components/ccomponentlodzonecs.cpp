#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "components/ccomponentlodzonecs.h"
#include "containers/ccompactpool.h"
#include "game/cncagamespace.h"
#include "numerics/ctransf.h"
#include "numerics/csphere.h"
#include "numerics/cobb.h"
#include "runtime/data/sshapelist.h"
#include "runtime/data/cncaconnection.h"
#include "runtime/data/connectiontypes.h"
#include "logging/writelog.h"
#include "error/errormacros.h"

namespace NRadEngine {
int CComponentLODZoneCS::InitComponentLODZoneCI(SComponentLODZoneCI &ci, const SComponentLODZoneCD::SProperties &, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    return 0;
}
}

namespace NRadEngine {
CComponentLODZoneCS::CComponentLODZoneCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

namespace NRadEngine {
CComponentLODZoneCS::~CComponentLODZoneCS() {}
}

namespace NRadEngine {
int CComponentLODZoneCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CComponentLODZoneCS::InitComponentLODZoneCI, nullptr));
    return 0;
}
}
namespace NRadEngine {
int CComponentLODZoneCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
SCompactPoolHandle CComponentLODZoneCS::FindZone(C3Vector worldpos)
{
    CTransfQ wtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(wtolevel);
    const C3Vector levelpos = worldpos * wtolevel;
    const SShapeLists &shapes = gamespace->ShapeLists();
    SCompactPoolHandle result;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SComponentLODZoneCI &comp = components.entries[i];
        const SComponentLODZoneCD::SProperties &cd = (*datatable)[comp.dataidx];
        SCompactPoolHandle handle = components.HandleFromCompactIndex(i);
        unsigned int within = 0;
        for (const SComponentLODZoneCD::SShape &shape : cd.shapes) {
            CSymbol64 shapename = shape.shape.NodeID();
            const unsigned int shapetype = shape.shape.type;
            switch (shapetype) {
            case eConnectionSphere: {
                const CSphere *sphere = shapes.Sphere(shapename);
                if (!sphere) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find sphere '%s'", ActorDisplayName(handle), cd.lookup.name.String(), shapename.String());
                    } while (0);
                    continue;
                }
                if (sphere->Intersects(levelpos))
                    within = 1;
                break;
            }
            case eConnectionBox: {
                const COBB *box = shapes.Box(shapename);
                if (!box) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find OBB '%s'", ActorDisplayName(handle), cd.lookup.name.String(), shapename.String());
                    } while (0);
                    continue;
                }
                if (box->Intersects(levelpos))
                    within = 1;
                break;
            }
            default:
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "Unsupported shape type for ComponentLODZone on '%s' / '%s': %s", ActorDisplayName(handle), cd.lookup.name.String(), CncaConnection::PropertyType((EConnectionType)shapetype).String());
                } while (0);
                break;
            }
            if (within)
                break;
        }
        if (within) {
            result = handle;
            break;
        }
    }
    return result;
}
}

namespace NRadEngine {
unsigned int CComponentLODZoneCS::IsWithinZone(SCompactPoolHandle comp, C3Vector worldpos)
{
    CTransfQ wtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeWorldToLevel(wtolevel);
    const C3Vector levelpos = worldpos * wtolevel;
    unsigned int within = 0;
    const SShapeLists &shapes = gamespace->ShapeLists();
    const SComponentLODZoneCI &ci = components.Get(comp);
    const SComponentLODZoneCD::SProperties &cd = (*datatable)[ci.dataidx];
    for (const SComponentLODZoneCD::SShape &shape : cd.shapes) {
        CSymbol64 shapename = shape.shape.NodeID();
        const unsigned int shapetype = shape.shape.type;
        switch (shapetype) {
        case eConnectionSphere: {
            const CSphere *sphere = shapes.Sphere(shapename);
            if (!sphere) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find sphere '%s'", ActorDisplayName(comp), cd.lookup.name.String(), shapename.String());
                } while (0);
                continue;
            }
            if (sphere->Intersects(levelpos))
                within = 1;
            break;
        }
        case eConnectionBox: {
            const COBB *box = shapes.Box(shapename);
            if (!box) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find OBB '%s'", ActorDisplayName(comp), cd.lookup.name.String(), shapename.String());
                } while (0);
                continue;
            }
            if (box->Intersects(levelpos))
                within = 1;
            break;
        }
        default:
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Unsupported shape type for ComponentLODZone on '%s' / '%s': %s", ActorDisplayName(comp), cd.lookup.name.String(), CncaConnection::PropertyType((EConnectionType)shapetype).String());
            } while (0);
            break;
        }
        if (within)
            break;
    }
    return within;
}
}

namespace NRadEngine {
unsigned int CComponentLODZoneCS::ZoneAffectsComponentType(SCompactPoolHandle comp, CSymbol64 type) {
    const SComponentLODZoneCD::SProperties &cd = (*datatable)[components.Get(comp).dataidx];
    unsigned int affects = 0;
    if (cd.flags.True(2)) {
        affects = 1;
    } else {
        for (const SComponentLODZoneCD::SAffectedComponentType &affected : cd.affectedcomponenttypes) {
            if (type == affected.componenttype) {
                affects = 1;
                break;
            }
        }
    }
    return affects;
}
}
