// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "hknpCollisionTypes.h"

// @f4 0x1414db9e0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:76
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpPhysicsSystemData_addBodies {
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

// src: PC_PDB_2019 0x1414db9e0

// Partial PDB layouts. Dynamic flag and preset names inferred.

class hknpThreadSafetyCheck
{
public:
    hkUint8 m_stateAndLock[56];
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    __forceinline explicit hknpMotionId(int i) { m_value = (hkUint32)i; }
};

struct hknpMaterialIdBaseDiscriminant;

struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : public hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant>
{
    enum Preset
    {
        FREE,
        DYNAMIC
    };

    __forceinline hknpMotionPropertiesId() {}
};

class hknpShape : public hkReferencedObject {};
class hkpConstraintData : public hkReferencedObject {};

struct hknpBody
{
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[16];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_pad72[0x1e];
};

struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_pad20[24];
    hknpMotionPropertiesId m_motionPropertiesId;
    hkUint8 m_pad3a[0x46];
};


class __declspec(align(16)) hknpMotionProperties
{
public:
    __forceinline hknpMotionProperties() : m_isExclusive(0) {
        setPreset(hknpMotionPropertiesId::DYNAMIC, 9.81f, 1.f);
    }
    void setPreset(hknpMotionPropertiesId::Preset preset, float a, float b);

    hkUint32 m_isExclusive, m_flags;
    float m_gravityFactor, m_timeFactor, m_maxLinearSpeed, m_maxAngularSpeed;
    float m_linearDamping, m_angularDamping;
    hkUint8 m_deactivation[32];
};

struct hknpBodyCinfo
{
public:
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint8 m_pad08[4];
    hknpMotionId m_motionId;
    hkUint8 m_pad10[2];
    hknpMaterialId m_materialId;
    hkUint8 m_pad14[0x4c];
};

struct hknpMotionCinfo
{
public:
    hknpMotionCinfo();

    hknpMotionPropertiesId m_motionPropertiesId;
    hkUint8 m_data[0x6e];
};

class hknpConstraintCinfo
{
public:
    __forceinline hknpConstraintCinfo() : m_constraintData(0), m_flags(0) {}

    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    hkUint8 m_flags;
};

class hknpBodyManager
{
public:
    hkUint8 m_pad00[16];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_pad20[168];
    void getBodyCinfo(hknpBodyId id, hknpBodyCinfo& cinfo) const;
};

class hknpMotionManager
{
public:
    hkUint8 m_pad00[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_pad18[48];
    void getMotionCinfo(hknpMotionId id, hknpMotionCinfo& cinfo) const;
};

struct hknpConstraint
{
    hknpBodyId m_bodyIdA, m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hkUint8 m_pad10[0x28];
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);

        __forceinline bool isValid() const { return m_index != 0x7fffffff; }
        __forceinline const hknpConstraint& getConstraint() const { return m_constraints[m_index]; }
        __forceinline void next()
        {
            while (++m_index < m_numConstraints)
                if (m_constraints[m_index].m_bodyIdA.isValid()) return;
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_constraints;
        const unsigned m_numConstraints;
        unsigned m_index;
    };

    hkUint8 m_pad00[48];
};

class hknpMaterialLibrary
{
public:
    hkUint8 m_pad00[0x28];
    hknpMaterial* m_entries;
};

class hknpMotionPropertiesLibrary
{
public:
    hkUint8 m_pad00[0x28];
    hknpMotionProperties* m_entries;
};

class hknpWorld
{
public:
    hkUint8 m_pad00[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hkUint8 m_pad150[1144];
    hknpMaterialLibrary* m_materialLibrary;
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    hkUint8 m_pad5d8[0xb8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    hkUint8 m_tail[8];
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    void addBodies(const hknpWorld* world, const hknpBodyId* bodyIds, int numBodyIds);
    virtual void checkConsistency();

    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
    hkStringPtr m_name;
};

namespace
{
    __forceinline const hknpBody& getBody(const hknpWorld* world, hknpBodyId id)
    {
        hknpReadAccess lock(world->m_threadSafetyCheck);
        return world->m_bodyManager.m_bodies[(int)id.m_value];
    }

    __forceinline const hknpMotion& getMotion(const hknpWorld* world, hknpMotionId id)
    {
        hknpReadAccess lock(world->m_threadSafetyCheck);
        return world->m_motionManager.m_motions[(int)id.m_value];
    }
}

static_assert(sizeof(hknpWorld)==1744 && sizeof(hknpPhysicsSystemData)==120, "owners");
static_assert(sizeof(hknpBody)==144 && sizeof(hknpMotion)==128 && sizeof(hknpConstraint)==56, "entries");
static_assert(sizeof(hknpBodyCinfo)==96 && sizeof(hknpMotionCinfo)==112 && sizeof(hknpConstraintCinfo)==24, "info");

void hknpPhysicsSystemData::addBodies(const hknpWorld* world, const hknpBodyId* bodyIds, int numBodyIds)
{
    hkArray<hkUint16, hkContainerTempAllocator> materialIdMap;
    hkArray<hknpMotionPropertiesId, hkContainerTempAllocator> motionPropertiesIdMap;
    hkArray<hknpMotionId, hkContainerTempAllocator> motionIdMap;
    hkArray<hknpBodyId, hkContainerTempAllocator> bodyIdMap;

    for (int i = 0; i < numBodyIds; i++)
    {
        const hknpBody& body = getBody(world, bodyIds[i]);

        hknpBodyCinfo& bodyCinfo = m_bodyCinfos.expandOne();
        {
            hknpBodyId id = body.m_id;
            hknpReadAccess lock(world->m_threadSafetyCheck);
            world->m_bodyManager.getBodyCinfo(id, bodyCinfo);
        }

        m_referencedObjects.pushBack(hkRefPtr<const hkReferencedObject>(bodyCinfo.m_shape));
        bodyIdMap.pushBack(body.m_id);

        int materialIndex = materialIdMap.indexOf(body.m_materialId.m_value);
        if (materialIndex == -1)
        {
            materialIndex = m_materials.getSize();
            const hknpMaterialLibrary* materialLibrary;
            {
                hknpReadAccess lock(world->m_threadSafetyCheck);
                materialLibrary = world->m_materialLibrary;
            }
            const hknpMaterial* material = materialLibrary->m_entries + (int)body.m_materialId.m_value;
            m_materials.pushBack(*material);
            materialIdMap.pushBack(body.m_materialId.m_value);
        }
        bodyCinfo.m_materialId.m_value = (hkUint16)materialIndex;

        if (body.m_flags & 2)
        {
            int motionIndex = motionIdMap.indexOf(body.m_motionId);
            if (motionIndex == -1)
            {
                motionIndex = m_motionCinfos.getSize();
                const hknpMotion& motion = getMotion(world, body.m_motionId);
                hknpMotionCinfo& motionCinfo = m_motionCinfos.expandOne();
                {
                    hknpMotionId id = body.m_motionId;
                    hknpReadAccess lock(world->m_threadSafetyCheck);
                    world->m_motionManager.getMotionCinfo(id, motionCinfo);
                }
                motionIdMap.pushBack(body.m_motionId);

                int propertiesIndex = motionPropertiesIdMap.indexOf(motion.m_motionPropertiesId);
                if (propertiesIndex == -1)
                {
                    propertiesIndex = m_motionProperties.getSize();
                    const hknpMotionPropertiesLibrary* propertiesLibrary;
                    {
                        hknpReadAccess lock(world->m_threadSafetyCheck);
                        propertiesLibrary = world->m_motionPropertiesLibrary;
                    }
                    const hknpMotionProperties* properties = propertiesLibrary->m_entries + motion.m_motionPropertiesId.m_value;
                    m_motionProperties.expandOne() = *properties;
                    motionPropertiesIdMap.pushBack(motion.m_motionPropertiesId);
                }
                m_motionCinfos.back().m_motionPropertiesId.m_value = (hkUint16)propertiesIndex;
            }
            bodyCinfo.m_motionId.m_value = motionIndex;
        }
        else
        {
            bodyCinfo.m_motionId.m_value = 0x7fffffff;
        }
    }

    world->m_threadSafetyCheck.acquireReadAccess();
    hknpConstraintManager::Iterator it(world->m_constraintManager);
    world->m_threadSafetyCheck.releaseReadAccess();
    for (; it.isValid(); it.next())
    {
        const hknpConstraint& constraint = it.getConstraint();
        int bodyA = bodyIdMap.indexOf(constraint.m_bodyIdA);
        int bodyB = bodyIdMap.indexOf(constraint.m_bodyIdB);
        if (bodyA >= 0 && bodyB >= 0)
        {
            hknpConstraintCinfo& cinfo = m_constraintCinfos.expandOne();
            cinfo.m_constraintData = constraint.m_data;
            cinfo.m_bodyA = hknpBodyId(bodyA);
            cinfo.m_bodyB = hknpBodyId(bodyB);
        }
    }
    checkConsistency();
}
}   // namespace ns_hknpPhysicsSystemData_addBodies
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
