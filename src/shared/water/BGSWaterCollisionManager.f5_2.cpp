// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1407d8e80  shared/water/BGSWaterCollisionManager.cpp:273
#pragma push_macro("g_vectorfConstants")
namespace ns_BGSWaterCollisionManager_SetWaterGravityFactor {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step

struct hknpMotionPropertiesId : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {};
class hknpShape;
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    char m_motionState[0x80 - 0x3a];
};
class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned m_isExclusive, m_flags;
    float m_gravityFactor;
    char m_propertiesState[0x40 - 12];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct WriteAccess {
    hknpThreadSafetyCheck& m_owner;
    WriteAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~WriteAccess() { m_owner.releaseWriteAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    __forceinline hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const {
        ReadAccess read(m_threadSafetyCheck);
        hknpMotionPropertiesLibrary* library = m_motionPropertiesLibrary;
        return library;
    }
    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary() {
        WriteAccess write(m_threadSafetyCheck);
        getMotionPropertiesLibrary();
        return m_motionPropertiesLibrary;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void activateBody(hknpBodyId id);
    hknpMotion& accessMotion(hknpMotionId id);
};
extern void hknpBSWorld_markForWrite(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(hknpBSWorld* w) : world(w), mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

struct WaterManagerState {
    char m_state[0x148];
    hknpBodyId m_ignoredBodyId;
};
extern WaterManagerState* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PC_PDB_2019 0x1407d8e80
void BGSWaterCollisionManager_SetWaterGravityFactor(hknpBSWorld* apPhysicsWorld, hknpBodyId aBodyId, float aGravityFactor)
{
    const hknpBody& body = apPhysicsWorld->getBody(aBodyId);
    if ((body.m_flags & 3) && (body.m_flags & 8) && (body.m_collisionFilterInfo & 0x7f) != 0x1e
        && BSTSingletonSDMBase_pinstanceS_PlayerCamera->m_ignoredBodyId.m_value != aBodyId.m_value) {
        const hknpMotion& motion = apPhysicsWorld->getMotion(body.m_motionId);
        const hknpMotionPropertiesLibrary* library = apPhysicsWorld->getMotionPropertiesLibrary();
        hknpMotionProperties motionProperties = library->m_entries[motion.m_motionPropertiesId.value()];
        if (motionProperties.m_gravityFactor != aGravityFactor) {
            WorldLock lock(apPhysicsWorld);
            apPhysicsWorld->activateBody(aBodyId);
            hknpMotion& accessed = apPhysicsWorld->accessMotion(body.m_motionId);
            motionProperties.m_gravityFactor = aGravityFactor;
            accessed.m_motionPropertiesId = apPhysicsWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_SetWaterGravityFactor
#pragma pop_macro("g_vectorfConstants")
