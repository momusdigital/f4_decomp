// Functions of Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbRagdollInterface.h"

// @f4 0x141735f50  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:30
namespace ns_hkbnpRagdollInterface_ctor_hknpRagdollData {
// Private types: not yet in the shared headers.
class hknpRagdollData;

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        DO_NOT_ADD_BODY,
        ADD_BODY_NOW,
        ADD_BODY_IN_NEXT_STEP
    };

    enum AdditionFlagsEnum {
        DEFAULT_ADDITION_FLAGS = 0
    };

    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;
};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags {
        FLAG_NONE = 0
    };

protected:
    hkUint8 m_storage[0x40];
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    hknpRagdoll(const hknpRagdollData* ragdollData, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags,
                hknpPhysicsSystem::Flags flags);

protected:
    hkUint8 m_ragdollStorage[8];
};


class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
};


class hkBitField {
public:
    hkBitField() : m_numBits(0) {}

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData);

protected:
    void cacheRigidBodyHandles();

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141735f50
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData)
    : m_physicsInterface(physicsInterface), m_addedToWorld(false)
{
    m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(ragdollData, m_physicsInterface->m_world,
                                                          hkTransformf::getIdentity(), hknpWorld::DO_NOT_ADD_BODY,
                                                          hknpWorld::DEFAULT_ADDITION_FLAGS,
                                                          (hknpPhysicsSystem::Flags)5));
    cacheRigidBodyHandles();
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hknpRagdollData

// @f4 0x1417361c0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:67
namespace ns_hkbnpRagdollInterface_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbnpRagdollInterface : public hkReferencedObject {
public:
    virtual ~hkbnpRagdollInterface();

    hkRefPtr<hkReferencedObject> m_world;
    hkRefPtr<hkReferencedObject> m_ragdoll;
    hkPodArray<const hkReferencedObject*> m_bodies;
    hkObjArray<hkRefPtr<hkReferencedObject> > m_constraints;
    hkPodArray<int32_t> m_bodyIds;
};

// src: PC_PDB_2019 0x1417361c0
hkbnpRagdollInterface::~hkbnpRagdollInterface() {
    m_ragdoll.setNull();
    hkReferencedObject::removeReferences(m_bodies.m_data, m_bodies.m_size, static_cast<int>(sizeof(hkReferencedObject*)));
}
}   // namespace ns_hkbnpRagdollInterface_dtor

// @f4 0x141736400  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:81
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbnpRagdollInterface_clone {
#define g_vectorfConstants g_vectorfConstants_2
class hknpPhysicsSystemData : public hkReferencedObject {};
class hknpRagdollData : public hknpPhysicsSystemData {};
class hknpWorld {
public:
    enum AdditionMode : int;
    enum AdditionFlagsEnum : int;
};
class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags : int;
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    char m_bodyIdsAndConstraints[32];
};
class hkaSkeleton;
class hknpRagdoll : public hknpPhysicsSystem {
    hkaSkeleton* m_skeleton;
    hkArray<int> m_boneToBodyMap;
public:
    hknpRagdoll(const hknpRagdollData*, hknpWorld*, const hkTransformf&,
                hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, Flags);
};
class hkbnpRagdollInterface : public hkbRagdollInterface {
    hkRefPtr<hkReferencedObject> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;
    char m_disabledRigidBodies[24];
    hkBool m_addedToWorld;
protected:
    hkbnpRagdollInterface();
    void cacheRigidBodyHandles();
public:
    virtual hkbRagdollInterface* clone() const;
};
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
// src: PC_PDB_2019 0x141736400
hkbRagdollInterface* hkbnpRagdollInterface::clone() const {
    hkbnpRagdollInterface* result = new hkbnpRagdollInterface();
    result->m_physicsInterface = m_physicsInterface;
    result->m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(
        static_cast<const hknpRagdollData*>(m_ragdoll->m_data.val()), m_ragdoll->m_world.val(), g_vectorfConstants_29_m128_f32_0,
        hknpWorld::AdditionMode(0), 0, hknpPhysicsSystem::Flags(5)));
    result->m_scaledObjects = m_scaledObjects;
    for (int i = 0; i < m_scaledObjects.getSize(); ++i)
        result->m_scaledObjects[i]->addReference();
    result->cacheRigidBodyHandles();
    return result;
}
}   // namespace ns_hkbnpRagdollInterface_clone
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141736aa0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:464
namespace ns_hkbnpRagdollInterface_updateConstraints {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;



template <typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename ID>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_elements.getSize(); }
    T& operator[](ID id) { return m_elements.m_data[id.value()]; }
    const T& operator[](ID id) const { return m_elements.m_data[id.value()]; }

    hkArray<T, hkContainerHeapAllocator> m_elements;
};


typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    int value() const { return (int)m_serialAndIndex; }
};


struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};


struct hknpReadScope
{
    hknpReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    ~hknpReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1, IS_KEYFRAMED = 1 << 2 };

    bool isStaticOrKeyframed() const { return (m_flags & (IS_STATIC | IS_KEYFRAMED)) != 0; }

    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x24];
    hknpMotionId m_motionId;
    char m_pad6c[0x24];
};

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    char m_pad8[0x30];
};

class hknpWorld
{
public:
    void disableConstraint(hknpConstraintId constraintId);
    void enableConstraint(hknpConstraintId constraintId, hknpActivationMode::Enum activationMode);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }
    const hknpConstraint& getConstraint(hknpConstraintId constraintId) const
    {
        hknpReadScope rs(m_threadSafetyCheck);
        { hknpReadScope rs2(m_threadSafetyCheck); }
        return m_constraints[constraintId];
    }
    bool isConstraintAdded(hknpConstraintId constraintId) const
    {
        return constraintId.isValid() && constraintId.value() < (hkUint32)m_constraints.getCapacity() &&
               m_constraints[constraintId].m_bodyIdA.m_serialAndIndex != 0x7fffffff;
    }

    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0x100];
    hkFreeListArray<hknpConstraint, hknpConstraintId> m_constraints;
    char m_pad138[0x558];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};



class hknpRagdoll : public hkReferencedObject
{
public:
    char m_pad10[0x20];
    hkArray<hknpConstraintId, hkContainerHeapAllocator> m_constraintIds;
};

class hkbnpPhysicsInterface : public hkReferencedObject
{
public:
    char m_pad10[0x8];
    hknpWorld* m_world;
    hknpWorld* getWorld() const { return m_world; }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};


// src: PC_PDB_2019 0x141736aa0
class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void updateConstraints();
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

void hkbnpRagdollInterface::updateConstraints()
{
    hknpRagdoll* ragdoll = m_ragdoll.val();
    hknpWorld* world = m_physicsInterface->getWorld();

    for (int i = 0; i < ragdoll->m_constraintIds.getSize(); i++)
    {
        const hknpConstraint& constraint = world->getConstraint(ragdoll->m_constraintIds[i]);

        if (world->getBody(constraint.m_bodyIdA).isStaticOrKeyframed() &&
            world->getBody(constraint.m_bodyIdB).isStaticOrKeyframed())
        {
            if (world->isConstraintAdded(ragdoll->m_constraintIds[i]))
            {
                world->disableConstraint(ragdoll->m_constraintIds[i]);
            }
        }
        else if (world->isConstraintAdded(ragdoll->m_constraintIds[i]) &&
                 !isRigidBodyDisabled(constraint.m_bodyIdA) && !isRigidBodyDisabled(constraint.m_bodyIdB))
        {
            const hknpBody& bodyB = world->getBody(constraint.m_bodyIdB);
            const hknpBody& bodyA = world->getBody(constraint.m_bodyIdA);
            if (bodyA.m_motionId.m_value != bodyB.m_motionId.m_value)
            {
                world->enableConstraint(ragdoll->m_constraintIds[i], hknpActivationMode::ACTIVATE);
            }
        }
    }
}
}   // namespace ns_hkbnpRagdollInterface_updateConstraints
