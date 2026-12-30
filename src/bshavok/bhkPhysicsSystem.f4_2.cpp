// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkLocalFrame.h"

// @f4 0x141d85e50  bshavok/bhkPhysicsSystem.cpp:44
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_ScaleSystem {
#define HKVOLATILE_SPECIAL_MEMBERS

// Q14: Stack-backed array with Havok heap fallback, following hkLocalArray.h.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};




class hknpSurfaceVelocity;


// The library declares this class 16-byte aligned (its arrays are copied with aligned vector moves).
class __declspec(align(16)) hknpMotionProperties
{
public:
    hkUint32 m_isExclusive;                                                // 0x00
    enum FlagsEnum : int;
    hkFlags<FlagsEnum, hkUint32> m_flags;                                  // 0x04
    float m_gravityFactor;                                                 // 0x08
    float m_timeFactor;                                                    // 0x0c
    float m_maxLinearSpeed;                                                // 0x10
    float m_maxAngularSpeed;                                               // 0x14
    float m_linearDamping;                                                 // 0x18
    float m_angularDamping;                                                // 0x1c
    float m_solverStabilizationSpeedThreshold;                             // 0x20
    float m_solverStabilizationSpeedReduction;                             // 0x24
    float m_maxDistSqrd;                                                   // 0x28
    float m_maxRotSqrd;                                                    // 0x2c
    float m_invBlockSize;                                                  // 0x30
    hkInt16 m_pathingUpperThreshold;                                       // 0x34
    hkInt16 m_pathingLowerThreshold;                                       // 0x36
    hkUint8 m_numDeactivationFrequencyPasses;                              // 0x38
    hkUint8 m_deactivationVelocityScaleSquare;                             // 0x39
    hkUint8 m_minimumPathingVelocityScaleSquare;                           // 0x3a
    hkUint8 m_spikingVelocityScaleThresholdSquared;                        // 0x3b
    hkUint8 m_minimumSpikingVelocityScaleSquared;                          // 0x3c
};

struct hknpMotionPropertiesIdBaseDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant> hknpMotionPropertiesId;

class hknpMotionCinfo
{
public:
    hknpMotionPropertiesId m_motionPropertiesId;                           // 0x00
    hkBool m_enableDeactivation;                                           // 0x02
    float m_inverseMass;                                                   // 0x04
    float m_massFactor;                                                    // 0x08
    float m_maxLinearAccelerationDistancePerStep;                          // 0x0c
    float m_maxRotationToPreventTunneling;                                 // 0x10
    hkVector4f m_inverseInertiaLocal;                                      // 0x20
    hkVector4f m_centerOfMassWorld;                                        // 0x30
    hkQuaternionf m_orientation;                                           // 0x40
    hkVector4f m_linearVelocity;                                           // 0x50
    hkVector4f m_angularVelocity;                                          // 0x60
};

struct hknpMotionIdBaseDiscriminant {};



struct hknpBodyCinfo
{
    hknpBodyCinfo(const hknpBodyCinfo&);
    hknpBodyCinfo& operator=(const hknpBodyCinfo&);

    const hknpShape* m_shape;                                              // 0x00
    hknpBodyId m_reservedBodyId;                                           // 0x08
    hknpMotionId m_motionId;                                               // 0x0c
    hknpBodyQualityId m_qualityId;                                         // 0x10
    hknpMaterialId m_materialId;                                           // 0x12
    hkUint32 m_collisionFilterInfo;                                        // 0x14
    hknpCollisionFlags m_flags;                                            // 0x18
    float m_collisionLookAheadDistance;                                    // 0x1c
    hkStringPtr m_name;                                                    // 0x20
    hkUint64 m_userData;                                                   // 0x28
    hkVector4f m_position;                                                 // 0x30
    hkQuaternionf m_orientation;                                           // 0x40
    hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;                   // 0x50
    hkRefPtr<hkLocalFrame> m_localFrame;                                   // 0x58
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25
    };

    virtual int getType() const;                                           // 0x20
    virtual void getConstraintInfo();                                             // 0x28
    virtual void isValid();                                             // 0x30
    virtual void setMaximumLinearImpulse();                                             // 0x38
    virtual void setMaximumAngularImpulse();                                             // 0x40
    virtual void setBreachImpulse();                                             // 0x48
    virtual void getMaximumLinearImpulse();                                             // 0x50
    virtual void getMaximumAngularImpulse();                                             // 0x58
    virtual void getBreachImpulse();                                             // 0x60
    virtual void setBodyToNotify();                                             // 0x68
    virtual void getNotifiedBodyIndex();                                             // 0x70
    virtual void setSolvingMethod();                                             // 0x78
    virtual void setInertiaStabilizationFactor();                                             // 0x80
    virtual void getInertiaStabilizationFactor();                                             // 0x88
    virtual void getRuntimeInfo();                                             // 0x90
    virtual void getSolverResults();                                             // 0x98
    virtual void addInstance();                                             // 0xa0
    virtual void buildJacobian();                                             // 0xa8
    virtual void isBuildJacobianCallbackRequired();                                             // 0xb0
    virtual void buildJacobianCallback();                                             // 0xb8
    virtual void unknown0c0();                                             // 0xc0

    hkUint64 m_userData;                                                   // 0x10
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* accessWrappedConstraintData();              // 0xc8

    hkRefPtr<hkpConstraintData> m_constraintData;                          // 0x18
};

struct hknpConstraint { enum FlagsEnum : int; };

class hknpConstraintCinfo
{
public:
    hknpConstraintCinfo& operator=(const hknpConstraintCinfo&);

    hkRefPtr<hkpConstraintData> m_constraintData;                          // 0x00
    hknpBodyId m_bodyA;                                                    // 0x08
    hknpBodyId m_bodyB;                                                    // 0x0c
    hkFlags<hknpConstraint::FlagsEnum, hkUint8> m_flags;                   // 0x10
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;           // 0x10
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;// 0x20
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;     // 0x30
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;         // 0x40
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;// 0x50
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;// 0x60
    hkStringPtr m_name;                                                    // 0x70
};

namespace bhkUtilFunctions
{
    hknpShape* ScaleShape(const hknpShape&, const hkVector4f&);
}

namespace hkpConstraintDataUtils
{
    hkpConstraintData* cloneIfCanHaveMotors(const hkpConstraintData*);
    hkpConstraintData* deepClone(const hkpConstraintData*);
}

struct hkpConstraintAtom
{
    hkUint16 m_type;                                                       // 0x00
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;                                             // 0x10
    hkVector4f m_translationB;                                             // 0x20
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;                                             // 0x10
    hkTransformf m_transformB;                                             // 0x50
};

struct hkpBallAndSocketConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpStiffSpringConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpPulleyConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpHingeConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpLimitedHingeConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpPrismaticConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpRagdollConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpWheelConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpPointToPlaneConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpRackAndPinionConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpCogWheelConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpFixedConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpDeformableFixedConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hkpLinearSlackConstraintData : public hkpConstraintData
{
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;                                                         // 0x20
};

struct hknpShapeScalingUtil
{
    struct ShapePair
    {
        hkRefPtr<const hknpShape> m_originalShape;
        hkRefPtr<const hknpShape> m_scaledShape;
    };
};

namespace
{
// src: PC_PDB_2019 0x141d85e50
hknpPhysicsSystemData* ScaleSystem(hknpPhysicsSystemData& arNewSystemData, const hknpPhysicsSystemData& arSystem, const hkSimdFloat32& afScale)
{
    arNewSystemData.m_materials = arSystem.m_materials;
    arNewSystemData.m_motionProperties = arSystem.m_motionProperties;
    arNewSystemData.m_motionCinfos = arSystem.m_motionCinfos;
    arNewSystemData.m_bodyCinfos = arSystem.m_bodyCinfos;
    arNewSystemData.m_constraintCinfos = arSystem.m_constraintCinfos;
    arNewSystemData.m_referencedObjects = arSystem.m_referencedObjects;

    for (int i = 0; i < arNewSystemData.m_constraintCinfos.getSize(); ++i)
    {
        hkRefPtr<hkpConstraintData> clonedData;
        clonedData.setAndDontIncrementRefCount(hkpConstraintDataUtils::cloneIfCanHaveMotors(arNewSystemData.m_constraintCinfos[i].m_constraintData));
        if (!clonedData)
        {
            clonedData.setAndDontIncrementRefCount(hkpConstraintDataUtils::deepClone(arNewSystemData.m_constraintCinfos[i].m_constraintData));
        }
        if (clonedData)
        {
            hkpSetLocalTranslationsConstraintAtom* translations = 0;
            hkpSetLocalTransformsConstraintAtom* transforms = 0;
            hkpConstraintData* data = clonedData;
            hkBool done = false;
            while (done == false && data)
            {
                switch (data->getType())
                {
                case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
                case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
                    data = static_cast<hkpWrappedConstraintData*>(data)->accessWrappedConstraintData();
                    break;
                case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
                    {
                        hkpBallAndSocketConstraintData* ballAndSocket = static_cast<hkpBallAndSocketConstraintData*>(data);
                        translations = &ballAndSocket->m_atoms.m_pivots;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
                    {
                        hkpStiffSpringConstraintData* stiffSpring = static_cast<hkpStiffSpringConstraintData*>(data);
                        translations = &stiffSpring->m_atoms.m_pivots;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
                    {
                        hkpPulleyConstraintData* pulley = static_cast<hkpPulleyConstraintData*>(data);
                        translations = &pulley->m_atoms.m_translations;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
                    {
                        hkpHingeConstraintData* hinge = static_cast<hkpHingeConstraintData*>(data);
                        transforms = &hinge->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
                    {
                        hkpLimitedHingeConstraintData* limitedHinge = static_cast<hkpLimitedHingeConstraintData*>(data);
                        transforms = &limitedHinge->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
                    {
                        hkpPrismaticConstraintData* prismatic = static_cast<hkpPrismaticConstraintData*>(data);
                        transforms = &prismatic->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
                    {
                        hkpRagdollConstraintData* ragdoll = static_cast<hkpRagdollConstraintData*>(data);
                        transforms = &ragdoll->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
                    {
                        hkpWheelConstraintData* wheel = static_cast<hkpWheelConstraintData*>(data);
                        transforms = &wheel->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
                    {
                        hkpPointToPlaneConstraintData* pointToPlane = static_cast<hkpPointToPlaneConstraintData*>(data);
                        transforms = &pointToPlane->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_RACK_AND_PINION:
                    {
                        hkpRackAndPinionConstraintData* rackAndPinion = static_cast<hkpRackAndPinionConstraintData*>(data);
                        transforms = &rackAndPinion->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_COG_WHEEL:
                    {
                        hkpCogWheelConstraintData* cogWheel = static_cast<hkpCogWheelConstraintData*>(data);
                        transforms = &cogWheel->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
                    {
                        hkpFixedConstraintData* fixed = static_cast<hkpFixedConstraintData*>(data);
                        transforms = &fixed->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
                    {
                        hkpDeformableFixedConstraintData* deformableFixed = static_cast<hkpDeformableFixedConstraintData*>(data);
                        transforms = &deformableFixed->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                case hkpConstraintData::CONSTRAINT_TYPE_LINEAR_SLACK:
                    {
                        hkpLinearSlackConstraintData* linearSlack = static_cast<hkpLinearSlackConstraintData*>(data);
                        transforms = &linearSlack->m_atoms.m_transforms;
                        done = true;
                        break;
                    }
                default:
                    done = true;
                    break;
                }
            }
            if (transforms)
            {
                hkVector4f& translationA = transforms->m_transformA.getTranslation();
                hkVector4f& translationB = transforms->m_transformB.getTranslation();
                translationA.mul(afScale);
                translationB.mul(afScale);
            }
            if (translations)
            {
                hkVector4f& pivotA = translations->m_translationA;
                hkVector4f& pivotB = translations->m_translationB;
                pivotA.mul(afScale);
                pivotB.mul(afScale);
            }
            arNewSystemData.m_constraintCinfos[i].m_constraintData = clonedData;
            clonedData->removeReference();
            clonedData.unsetAndDontDecrementRefCount();
        }
    }

    hkLocalArray<hknpShapeScalingUtil::ShapePair> convertedShapeA(arNewSystemData.m_bodyCinfos.getSize());
    hkVector4f scale;
    scale.setAll(afScale);

    // Q14: Reuse the body index across the shape and motion passes.
    int i;
    for (i = 0; i < arNewSystemData.m_bodyCinfos.getSize(); ++i)
    {
        const hknpShape* shape = arNewSystemData.m_bodyCinfos[i].m_shape;
        if (shape)
        {
            hknpShape* scaledShape = bhkUtilFunctions::ScaleShape(*shape, scale);
            scaledShape->m_userData = shape->m_userData;
            hknpShapeScalingUtil::ShapePair pair;
            pair.m_originalShape = shape;
            pair.m_scaledShape.setAndDontIncrementRefCount(scaledShape);
            convertedShapeA.pushBack(pair);
            arNewSystemData.m_bodyCinfos[i].m_shape = pair.m_scaledShape;
            int referencedIndex = arNewSystemData.m_referencedObjects.indexOf(shape);
            if (referencedIndex != -1)
            {
                arNewSystemData.m_referencedObjects[referencedIndex] = pair.m_scaledShape.val();
            }
        }
    }

    hkSimdFloat32 s_5;
    hkSimdFloat32 s_3;
    s_3.setMul(afScale, afScale);
    s_3.mul(afScale);
    s_5 = s_3 * (afScale * afScale);
    s_3.setReciprocal(s_3);
    s_5.setReciprocal(s_5);

    for (i = 0; i < arNewSystemData.m_bodyCinfos.getSize(); ++i)
    {
        if (arNewSystemData.m_bodyCinfos[i].m_flags.noneIsSet(5) && arNewSystemData.m_bodyCinfos[i].m_motionId.isValid())
        {
            hknpMotionCinfo& motionCinfo = arNewSystemData.m_motionCinfos[arNewSystemData.m_bodyCinfos[i].m_motionId.value()];
            motionCinfo.m_inverseMass *= s_3.getReal();
            motionCinfo.m_inverseInertiaLocal.mul(s_5);
            motionCinfo.m_centerOfMassWorld.mul(afScale);
        }
        hknpBodyCinfo& bodyCinfo = arNewSystemData.m_bodyCinfos[i];
        bodyCinfo.m_position.mul(afScale);
    }

    return &arNewSystemData;
}
}
}   // namespace ns_ScaleSystem
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
