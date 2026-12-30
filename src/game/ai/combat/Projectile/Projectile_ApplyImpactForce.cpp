#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "TESObjectREFR.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/BGSProjectileData.h"

class CFilter {
  public:
    explicit CFilter(unsigned bits) : uiFilter(bits) {}
    unsigned uiFilter;
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};


class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    char materialAndMotionData[0x20];

    bool isDynamic() const { return (m_flags & 2) && !(m_flags & 4); }
    bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }
};

struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char integrationAndVelocityData[0x80 - 0x28];

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f v;
        v.load<4>(m_inverseInertia);
        return v.getComponent<3>();
    }
    __forceinline hkSimdFloat32 getMass() const {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

class hknpWorld;
class hknpMotionManager;
struct hknpBodyManager {
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyAllocationState[0xc8 - 0x20];
};
class hknpMotionManager {
  public:
    hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char motionAllocationState[0x48 - 0x18];
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char simulationState[0x690 - 0x120];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadAccess {
        hknpThreadSafetyCheck *check;
        __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() { check->releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aId) const {
        ReadAccess access(&m_threadSafetyCheck);
        const hknpBody &body = m_bodyManager.m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
    __forceinline const hknpMotion &getMotion(hknpMotionId aId) const {
        ReadAccess access(&m_threadSafetyCheck);
        const hknpMotion &motion = m_motionManager.m_motions[(int)aId.value()];
        access.Release();
        return motion;
    }
};

class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};
class TESBoundObject : public TESForm {};
class BGSProjectile : public TESBoundObject {
  public:
    char components[0xc0 - sizeof(TESBoundObject)];
    BGSProjectileData Data;
};
class Projectile : public TESObjectREFR {
  protected:
    void ApplyImpactForce(const NiPoint3 &arContactPoint, const NiPoint3 &arDirection,
                          hknpBodyId aBodyId);
};

extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);
extern float TESHavokUtilities_ScaleGameplayImpulseForce(float afBaseForce, CFilter filter, float afBodyMass, bool abUseMinMass);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *self);
extern void hknpBSWorld_applyBodyImpulseAt(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &impulse,
                          const hkVector4f &position);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern float fBS2HkScaleSC_Projectile;

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(bhkWorld *apWorld) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = apWorld->spWorldNP;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    void Unlock() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

static __forceinline void WorldToHavok(hkVector4f &arOut, const NiPoint3 &arPoint) {
    arOut(3) = 0.0f;
    arOut(0) = arPoint.x * fBS2HkScaleSC_Projectile;
    arOut(1) = arPoint.y * fBS2HkScaleSC_Projectile;
    arOut(2) = arPoint.z * fBS2HkScaleSC_Projectile;
}

// src: PC_PDB_2019 0x140fd6170
void Projectile::ApplyImpactForce(const NiPoint3 &arContactPoint, const NiPoint3 &arDirection,
                                  hknpBodyId aBodyId) {
    if (!pParentCell)
        return;
    bhkWorld *world = TESObjectCELL_GetbhkWorld(pParentCell);
    if (!world || !aBodyId.isValid())
        return;
    const hknpBody &body = world->spWorldNP->getBody(aBodyId);
    if (!body.isAddedToWorld() || !body.isDynamic())
        return;
    const float baseForce = static_cast<BGSProjectile *>(data.pObjectReference)->Data.fForce;
    const hknpMotion &motion = world->spWorldNP->getMotion(body.m_motionId);
    // Q14: Construct the filter where the scaled force is evaluated.
    const float force =
        TESHavokUtilities_ScaleGameplayImpulseForce(baseForce, CFilter(body.m_collisionFilterInfo), motion.getMass().getReal(), true);
    if (force != 0.0f) {
        hkVector4f impulse, location;
        WorldToHavok(impulse, arDirection);
        WorldToHavok(location, arContactPoint);
        if (impulse.length<3>().getReal() > 0.0f)
            impulse.normalize<3>();
        impulse.mul(hkSimdFloat32(force));
        WorldLock lock(world);
        hknpBSWorld_applyBodyImpulseAt(world->spWorldNP, aBodyId, impulse, location);
        lock.Unlock();
    }
}
