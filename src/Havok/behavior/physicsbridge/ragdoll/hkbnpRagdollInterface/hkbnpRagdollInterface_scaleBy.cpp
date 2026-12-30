#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkbRagdollInterface.h"


// Holds read access to a world for the scope.
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;   // 00

    hkUint32 value() const { return m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpShape;
struct hknpBody
{
    hkTransformf m_transform;          // 00
    hkUint32 m_flags;                  // 40
    hkUint32 m_collisionFilterInfo;    // 44
    const hknpShape* m_shape;               // 48
    hkUint32 m_aabb[4];                // 50
    hknpBodyId m_id;                   // 60
    hknpBodyId m_nextAttachedBodyId;   // 64
    hkUint32 m_motionId;               // 68
    hkUint32 m_broadPhaseId;           // 6c
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 70
    hkUint32 m_qualityAndMaterial;     // 74
    hkUint32 m_maxTimDistanceAndSize;  // 78
    hkUint32 m_maxContactDistance;     // 7c
    hkUint64 m_userData;               // 80
    hkUint64 m_spuFlags;               // 88

    hkBool32 isValid() const { return m_flags & 3; }
};

class hknpWorld;

class hknpMotionManager;
class hknpBodyManager
{
public:
    hknpWorld* m_world;                                     // 00
    hknpMotionManager* m_motionManager;                                  // 08
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 10

    hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid() && bodyId.value() < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[bodyId.value()].isValid();
    }
};

class hknpWorld : public hkReferencedObject
{
public:
    enum AdditionMode { ADD_BODY_NOW = 0, ADD_BODY_IN_NEXT_STEP = 1 };
    enum AdditionFlagsEnum { NO_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    hknpBodyManager m_bodyManager;                 // 10
    hkUint8 m_otherMembers[0x660];                 // 30: members this function does not use
    hknpThreadSafetyCheck m_threadSafetyCheck;     // 690

    hkBool32 isBodyValid(hknpBodyId bodyId)
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED = 0, ACTIVATE = 1 };
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    enum Flags { };

    void addToWorld(hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags,
                    hknpActivationMode::Enum activationMode);

    hkRefPtr<const hknpPhysicsSystemData> m_data;                // 10
    hknpWorld* m_world;                                          // 18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 20
    hkArray<hkUint32, hkContainerHeapAllocator> m_constraintIds; // 30
};

class hknpRagdollData;

class hkaSkeleton;
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags,
                hknpPhysicsSystem::Flags flags);

    const hkaSkeleton* m_skeleton;                                        // 40
    hkArray<int, hkContainerHeapAllocator> m_boneToBodyMap;        // 48
};

struct hkBitField
{
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;   // 00
    int m_numBits;                                          // 10
};

// The game calls this instantiation out of line.
extern template void hkArray<hkReferencedObject*, hkContainerHeapAllocator>::swap(
    hkArray<hkReferencedObject*, hkContainerHeapAllocator>& a);

class hkbnpPhysicsInterface : public hkReferencedObject
{
public:
    void* m_unk10;          // 10
    hknpWorld* m_world;     // 18

    hknpWorld* getWorld() const { return m_world; }
};


class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void scaleBy(float scale);

protected:
    void scalePhysicsData(hknpPhysicsSystemData* physicsData, float scale);
    void cacheRigidBodyHandles();

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;                             // 10
    hkRefPtr<hknpRagdoll> m_ragdoll;                                                // 18
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;         // 20
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;   // 30
    hkBitField m_disabledRigidBodies;                                               // 40
    hkBool m_addedToWorld;                                                          // 58
};

// src: PC_PDB_2019 0x141736660
void hkbnpRagdollInterface::scaleBy(float scale)
{
    hkArray<hknpBodyId, hkContainerHeapAllocator> validBodies;
    for (int i = 0; i < m_ragdoll->m_bodyIds.getSize(); i++) {
        hknpBodyId bodyId = m_ragdoll->m_bodyIds[i];
        if (m_physicsInterface->getWorld()->isBodyValid(bodyId)) {
            validBodies.pushBack(bodyId);
            hknpThreadSafetyCheck& check = m_physicsInterface->getWorld()->m_threadSafetyCheck;
            check.acquireReadAccess();
            check.acquireReadAccess();
            check.releaseReadAccess();
            check.releaseReadAccess();
        }
    }

    hkRefPtr<hknpPhysicsSystemData> physicsData = const_cast<hknpPhysicsSystemData*>(m_ragdoll->m_data.val());
    m_ragdoll = nullptr;

    hkArray<hkReferencedObject*, hkContainerHeapAllocator> oldScaledObjects;
    oldScaledObjects.reserveExactly(m_scaledObjects.getSize());
    oldScaledObjects.swap(m_scaledObjects);
    scalePhysicsData(physicsData, scale);
    hkReferencedObject::removeReferences(oldScaledObjects.begin(), oldScaledObjects.getSize());

    m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(
        reinterpret_cast<const hknpRagdollData*>(physicsData.val()), m_physicsInterface->getWorld(),
        hkTransformf::getIdentity(), hknpWorld::ADD_BODY_NOW, hknpWorld::NO_FLAGS,
        static_cast<hknpPhysicsSystem::Flags>(5)));
    cacheRigidBodyHandles();
    if (m_addedToWorld) {
        m_ragdoll->addToWorld(hknpWorld::ADD_BODY_IN_NEXT_STEP, hknpWorld::NO_FLAGS, hknpActivationMode::ACTIVATE);
    }
}
