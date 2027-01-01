#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14ragdollcs.h"
#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/cphysicsevaluator.h"
#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

namespace NRadEngine {
inline CFlagsT<unsigned int, 1> &CPhBody::BodySetColType() { return data.bsettype; }
inline CFlagsT<unsigned int, 1> &CPhBody::BodySetColExclude() { return data.bsetmask; }
inline void CPhBody::SetPositionalMotionConstraints(unsigned int on) { data.flags2.SetTo(0x2000, on); }

namespace NRadGame {
CPhBody *RagdollBody(SR14RagdollCI &ci, unsigned __int64 i) {
    CPhysicsCS *physcs = ci.physics.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle physcomp = ci.physics.Component();

    const CTable<CPhTarget> *bodies = physcs->Bodies_(physcomp);
    CPhBody *b = (*bodies)[i].ResolveBody();

    CPhSkeleton *skel = physcs->Skeleton(physcomp, 0);

    if (b && b->Skeleton() == skel->Target() && b->BodyType().True(CR14Utils::eCollRagdoll))
        return b;
    return 0;
}

CPhBody *RagdollBody(SR14RagdollCI &ci, CSymbol64 name) {
    for (unsigned __int64 idx : ci.ragdollbodyindices) {
        CPhBody *b = RagdollBody(ci, idx);
        if (b && b->Name() == name)
            return b;
    }
    return 0;
}

void AddBodyPartsExclusion(SR14RagdollCI &ci, CSymbol64 aname, CSymbol64 bname) {
    CPhBody *a = RagdollBody(ci, aname);
    CPhBody *b = RagdollBody(ci, bname);

    if (a && b)
        a->ItemZone().AddUniqueExclusionRecord(a->Target(), b->Target());
}

int CR14RagdollCS::InitRagdollCI(SR14RagdollCI &ci, const SR14RagdollCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;

    ci.playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    ci.playerphysics.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);

    ci.physics.Find(gamespace, compid.actor, kEmptySymbol);
    ci.animation.Find(gamespace, compid.actor, kEmptySymbol);

    CAnimationCS *animcs = prcast_<CAnimationCS>(ci.animation.ComponentSystem<CAnimationCS>());
    SCompactPoolHandle animcomp = ci.animation.Component();

    const CSkeletonData &skel = animcs->Skeleton(animcomp);

    ci.pelvisboneidx = skel.JointLookup(RAD_SYM("EXP_C1_Pelvis1"));
    RAD_ASSERT(ci.pelvisboneidx != (unsigned int)-1);

    ci.jointweights.InitWeights(skel);

    unsigned __int64 numbodies = prcast_<CPhysicsCS>(ci.physics.ComponentSystem<CPhysicsCS>())->Bodies_(ci.physics.Component())->Used();

    CTable<unsigned __int64> idxtable;
    idxtable.Setup(CMemParmsT<unsigned __int64>(numbodies, 0));
    idxtable.Grow((unsigned __int64)-1, numbodies);
    idxtable.RemoveAll();

    CTable<unsigned __int64> idxtable2;
    idxtable2.Setup(CMemParmsT<unsigned __int64>(numbodies, 0));
    idxtable2.Grow((unsigned __int64)-1, numbodies);
    idxtable2.RemoveAll();

    CTable<unsigned __int64> idxtable3;
    idxtable3.Setup(CMemParmsT<unsigned __int64>(numbodies, 0));
    idxtable3.Grow((unsigned __int64)-1, numbodies);
    idxtable3.RemoveAll();

    for (unsigned __int64 i = 0; i < numbodies; ++i) {
        CPhBody *b = RagdollBody(ci, i);
        if (b) {
            idxtable.Grow(i);

            if (b->Name() == RAD_SYM("Rag_C1_Chest") || b->Name() == RAD_SYM("Rag_C1_Head") || b->Name() == RAD_SYM("Rag_C1_Neck") || b->Name() == RAD_SYM("Rag_C1_Abdomen") || b->Name() == RAD_SYM("Rag_C1_Pelvis") || b->Name() == RAD_SYM("Rag_L1_Arm1") || b->Name() == RAD_SYM("Rag_R1_Arm1"))
                idxtable2.Grow(i);

            if (b->Name() == RAD_SYM("Rag_C1_Head") || b->Name() == RAD_SYM("Rag_C1_Neck"))
                idxtable3.Grow(i);
        }
    }

    ci.ragdollbodyindices.InitConstruct(idxtable.Used(), 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < idxtable.Used(); ++i)
        ci.ragdollbodyindices[i] = idxtable[i];

    AddBodyPartsExclusion(ci, RAD_SYM("Rag_C1_Head"), RAD_SYM("Rag_C1_Neck"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_C1_Chest"), RAD_SYM("Rag_C1_Neck"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_C1_Chest"), RAD_SYM("Rag_C1_Abdomen"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_C1_Pelvis"), RAD_SYM("Rag_C1_Abdomen"));

    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Arm1"), RAD_SYM("Rag_C1_Chest"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Arm1"), RAD_SYM("Rag_L1_Arm2"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Arm2"), RAD_SYM("Rag_L1_Hand"));

    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Arm1"), RAD_SYM("Rag_C1_Chest"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Arm1"), RAD_SYM("Rag_R1_Arm2"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Arm2"), RAD_SYM("Rag_R1_Hand"));

    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Leg1"), RAD_SYM("Rag_C1_Pelvis"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Leg1"), RAD_SYM("Rag_L1_Leg2"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_L1_Leg2"), RAD_SYM("Rag_L1_Foot"));

    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Leg1"), RAD_SYM("Rag_C1_Pelvis"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Leg1"), RAD_SYM("Rag_R1_Leg2"));
    AddBodyPartsExclusion(ci, RAD_SYM("Rag_R1_Leg2"), RAD_SYM("Rag_R1_Foot"));

    ci.anyawakelastframe = 0;

    return 0;
}

void CR14RagdollCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    SR14RagdollCI &ci = components.Get(hcomp);
    const SR14RagdollCD::SProperties &cd = (*datatable)[ci.dataidx];

    CPhSkeleton *phskel = ci.physics.ComponentSystem<CPhysicsCS>()->Skeleton(ci.physics.Component(), 0);

    SPlayAnimSpec spec;
    cd.ragdollanim.FillSpec(spec);

    CAnimTree *animtree = ci.animation.ComponentSystem<CAnimationCS>()->PlayAnimation(ci.animation.Component(), spec, gamespace->LevelName(), 0);

    CEvaluator *eval = animtree->Root()->GetEvaluatorByName(RAD_SYM("physics"), eEvalTypePhysics, 0);

    static_cast<CPhysicsEvaluator *>(eval)->AttachPhysics(phskel->Target());

    ci.animtree = animtree;

    for (CPhJoint &joint : phskel->Joints()) {
        if (joint.Data().name == RAD_SYM("exp_c1_pelvis1"))
            joint.SetDriver(ci.physics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.physics.Component()));
    }

    ci.hackframecount = 5;
}

CR14RagdollCS::CR14RagdollCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {
}

CR14RagdollCS::~CR14RagdollCS() {
}

int CR14RagdollCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14RagdollCS::InitRagdollCI, 0));

    return 0;
}

int CR14RagdollCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();

    datatable = 0;

    return CComponentSystem::Shutdown();
}

void SR14RagdollCI::SJointWeights::InitWeights(const CSkeletonData &skel) {
    indices[0] = skel.JointLookup(RAD_SYM("EXP_R1_Arm1Twist1"));
    parents[0] = skel.JointLookup(RAD_SYM("EXP_R1_Arm1"));
    weights[0] = 1.0f;
    indices[1] = skel.JointLookup(RAD_SYM("EXP_R1_Arm1Twist2"));
    parents[1] = skel.JointLookup(RAD_SYM("EXP_R1_Arm1"));
    weights[1] = 0.5f;
    indices[2] = skel.JointLookup(RAD_SYM("EXP_R1_Arm2Twist1"));
    parents[2] = skel.JointLookup(RAD_SYM("EXP_R1_Hand1"));
    weights[2] = -0.5f;
    indices[3] = skel.JointLookup(RAD_SYM("EXP_R1_Arm2Twist2"));
    parents[3] = skel.JointLookup(RAD_SYM("EXP_R1_Hand1"));
    weights[3] = -1.0f;
    indices[4] = skel.JointLookup(RAD_SYM("EXP_L1_Arm1Twist1"));
    parents[4] = skel.JointLookup(RAD_SYM("EXP_L1_Arm1"));
    weights[4] = 1.0f;
    indices[5] = skel.JointLookup(RAD_SYM("EXP_L1_Arm1Twist2"));
    parents[5] = skel.JointLookup(RAD_SYM("EXP_L1_Arm1"));
    weights[5] = 0.5f;
    indices[6] = skel.JointLookup(RAD_SYM("EXP_L1_Arm2Twist1"));
    parents[6] = skel.JointLookup(RAD_SYM("EXP_L1_Hand1"));
    weights[6] = -0.5f;
    indices[7] = skel.JointLookup(RAD_SYM("EXP_L1_Arm2Twist2"));
    parents[7] = skel.JointLookup(RAD_SYM("EXP_L1_Hand1"));
    weights[7] = -1.0f;
    indices[8] = skel.JointLookup(RAD_SYM("EXP_L1_Leg1Twist1"));
    parents[8] = skel.JointLookup(RAD_SYM("EXP_L1_Leg1"));
    weights[8] = 1.0f;
    indices[9] = skel.JointLookup(RAD_SYM("EXP_R1_Leg1Twist1"));
    parents[9] = skel.JointLookup(RAD_SYM("EXP_R1_Leg1"));
    weights[9] = 1.0f;
}

static unsigned int HackSkeletonAnyAwake(CPhSkeleton *skel) {
    if (skel->Active()) {
        for (CPhTarget btgt : static_cast<const CPhSkeleton *>(skel)->Bodies()) {
            CPhBody *b = btgt.ResolveBody();
            if (b && b->Active() && !b->Asleep())
                return 1;
        }
    }
    return 0;
}

static void HackSkeletonForceWakeUp(CPhSkeleton *skel) {
    for (CPhTarget btgt : static_cast<const CPhSkeleton *>(skel)->Bodies()) {
        CPhBody *b = btgt.ResolveBody();
        if (b && b->Active()) {
            b->WakeUpDeferred();
        }
    }
}

void CR14RagdollCS::Update() {
    for (unsigned short ciidx = 0; ciidx < components.numenabled; ++ciidx) {
        SR14RagdollCI &ci = components.entries[ciidx];

        CPhysicsCS *phcs = ci.physics.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle phcomp = ci.physics.Component();

        CPhSkeleton *skel = phcs->Skeleton(phcomp, 0);

        unsigned int anyawake = HackSkeletonAnyAwake(skel);
        if (anyawake && !ci.anyawakelastframe)
            HackSkeletonForceWakeUp(skel);
        ci.anyawakelastframe = anyawake;

        if (!ci.initialized) {
            CPhZone &z = skel->ItemZone();

            skel->SetSimulates(1);
            skel->SetMasked(1);
            skel->SetDetachDrivers(1);

            CPhBody *primbody = phcs->PrimaryBody_(phcomp).ResolveBody();
            if (primbody) {
                primbody->SetDynamicCollision(0);
                primbody->SetQueryCollision(0);
                primbody->SetStaticCollision(0);
                primbody->SetIntegrates(0);
                primbody->SetCollides(0);
            }

            const CTable<CPhTarget> &bodies = *phcs->Bodies_(phcomp);

            const unsigned __int64 numragdollbodies = ci.ragdollbodyindices.Used();

            z.MTLock();
            C3Vector pelvispos(0.0f);
            for (unsigned __int64 i = 0; i < numragdollbodies; ++i) {
                CPhBody *b = bodies[ci.ragdollbodyindices[i]].ResolveBody();
                if (b) {
                    b->SetLocallyActive(1, 1);
                    b->SetCollides(1);
                    b->SetIntegrates(1);
                    b->SetDynamicCollision(1);
                    b->SetEffectCollision(0);
                    b->SetStaticCollision(1);
                    b->SetWarped(0, 0);
                    b->RecoverSkinning();
                    b->SetPositionalMotionConstraints(1);

                    if (b->Name() == RAD_SYM("Rag_C1_Pelvis"))
                        pelvispos = b->COMImmediate();

                    for (unsigned __int64 k = i + 1; k < numragdollbodies; ++k) {
                        CPhBody *against = bodies[ci.ragdollbodyindices[k]].ResolveBody();
                        if (against && CGeoMath::Interferes(b->BodySetColType(), against->BodySetColType(), b->BodySetColExclude(), against->BodySetColExclude())) {
                            z.AddUniqueRecoverableExclusionRecord(b->Target(), against->Target(), 0.0f, 0xffff);
                        }
                    }
                }
            }
            z.MTUnlock();

            for (unsigned __int64 i = 0; i < numragdollbodies; ++i) {
                CPhBody *b = bodies[ci.ragdollbodyindices[i]].ResolveBody();
                if (b) {
                    for (CPhParticleQ &particleq : b->ParticleQs())
                        particleq.q = pelvispos;
                }
            }
        }
        ci.initialized = 1;

        if (!skel->Joints()[ci.pelvisboneidx].Sleeping()) {
            CTransfQ pelvistrans = skel->Joints()[ci.pelvisboneidx].World();
            C3Vector pelvisposition = pelvistrans.T();
            CQuaternion pelvisrotation = pelvistrans.R();

            CComponentHandle<CTransformCS> transform;
            transform.Find(ci.physics, kEmptySymbol);
            if (transform.Valid()) {
                CTransformCS::MT *tfcs = transform.ComponentSystem<CTransformCS>();
                SCompactPoolHandle tfcomp = transform.Component();

                CTransfQ worldtoparent = tfcs->ComputeWorldToParentTransfQ(tfcomp);

                phcs->WarpPosition(phcomp, pelvisposition * worldtoparent, 1);
                phcs->SetWorldVelocity(phcomp, C3Vector::zero);
                tfcs->SetLocalRotation(tfcomp, worldtoparent.R() * pelvisrotation);
            }
        }

        if (ci.playernav.Valid() && ci.playerphysics.Valid()) {
            CPhTarget playerbody = ci.playerphysics.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.playerphysics.Component());

            CR14PlayerNavCS::MT *playernavcs = ci.playernav.ComponentSystem<CR14PlayerNavCS>();
            SCompactPoolHandle playernavcomp = ci.playernav.Component();

            const CTable<CPhTarget> &bodies = *phcs->Bodies_(phcomp);

            for (CPhTarget bodytgt : bodies) {
                if (playernavcs->IsHoldingBody(playernavcomp, bodytgt.Id()) != eInvalidArm) {
                    for (CPhTarget bodytgt : bodies) {
                        CPhBody *body = bodytgt.ResolveBody();
                        if (body) {
                            body->ItemZone().AddUniqueRecoverableExclusionRecord(bodytgt, playernavcs->PalmBody(eLeftArm), 0.0f, 0xffff);
                            body->ItemZone().AddUniqueRecoverableExclusionRecord(bodytgt, playernavcs->PalmBody(eRightArm), 0.0f, 0xffff);
                            body->ItemZone().AddUniqueRecoverableExclusionRecord(bodytgt, playerbody, 0.0f, 0xffff);
                        }
                    }
                    break;
                }
            }
        }

        if (ci.hackframecount > 0) {
            --ci.hackframecount;
        } else if (ci.hackframecount == 0) {
            CPhBody *pelvis = 0;

            const CTable<CPhTarget> &bodies = *phcs->Bodies_(phcomp);
            for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
                CPhBody *body = RagdollBody(ci, i);
                if (body) {
                    if (body->Name() == RAD_SYM("Rag_C1_Pelvis")) {
                        pelvis = body;
                        break;
                    }
                }
            }

            for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
                CPhBody *body = RagdollBody(ci, i);
                if (body && body != pelvis) {
                    CRandom &random = CThreadData<CRandom, 0>::Instance_();
                    C3Vector axis(random.real_(), random.real_(), random.real_());
                    axis.Normalize();

                    body->SetAngularVelocity(1.5f * axis);
                }
            }

            --ci.hackframecount;
        }
    }
}

void CR14RagdollCS::UpdateAfterPhysics() {
}
}
}
