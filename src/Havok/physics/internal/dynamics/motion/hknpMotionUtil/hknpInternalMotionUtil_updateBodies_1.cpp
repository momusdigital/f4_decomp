#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hknpSolverInfo.h"
#include "types/hkRefCountedProperties.h"

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpWorld;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpModifierManager;
struct hknpShapeTagCodec;

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PC_PDB_2019
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    __forceinline void operator=(const hkAabb16& other)
    {
        hkIntVector v;
        v.load<4>((const hkUint32*)&other);
        v.store<4>((hkUint32*)this);
    }

    __forceinline hkBool32 isValid() const
    {
        return m_max[0] > m_min[0] && m_max[1] > m_min[1] && m_max[2] > m_min[2];
    }

    __forceinline hkBool32 isEqual(const hkAabb16& other) const
    {
        hkUint16 diff = hkUint16((other.m_min[0] - m_min[0]) | (other.m_min[1] - m_min[1]) | (other.m_min[2] - m_min[2]) |
                                 (m_max[0] - other.m_max[0]) | (m_max[1] - other.m_max[1]) | (m_max[2] - other.m_max[2]));
        return !diff;
    }

    __forceinline hkBool32 contains(const hkAabb16& other) const
    {
        hkUint32 diff = hkUint16(other.m_min[0] - m_min[0]) | hkUint16(other.m_min[1] - m_min[1]) | hkUint16(other.m_min[2] - m_min[2]) |
                        hkUint16(m_max[0] - other.m_max[0]) | hkUint16(m_max[1] - other.m_max[1]) | hkUint16(m_max[2] - other.m_max[2]);
        return ~diff & 0x8000;
    }
};

// src: PC_PDB_2019
class hkIntSpaceUtil
{
public:
    __forceinline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;
        mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma;
        ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f zero;
        zero.setZero();
        static const __declspec(align(16)) hkFloat32 maxValF[4] = { 32767.0f, 32767.0f, 32767.0f, 32767.0f };
        hkVector4f maxVal;
        maxVal.load<4>(maxValF);
        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi;
        imi.setConvertF32toS32(mi);
        hkIntVector ima;
        ima.setConvertF32toS32(ma);
        hkIntVector result;
        result.setConvertU32ToU16(imi, ima);
        result.store<4>((hkUint32*)&aabbOut);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: PC_PDB_2019
class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019
enum hknpCollisionFlagsEnum
{
    HKNP_COLLISION_FLAG_DIRTY_AABB = 0x1000
};

// src: PC_PDB_2019
class hknpBody
{
public:
    hkTransformf m_transform;
    hkFlags<hknpCollisionFlagsEnum, unsigned int> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    __forceinline const hkAabb16& getAabb() const { return m_aabb; }
    __forceinline void setAabb(const hkAabb16& aabb) { m_aabb = aabb; }
    __forceinline void markAabbDirty() { m_flags.orWith(HKNP_COLLISION_FLAG_DIRTY_AABB); }
};

// src: PC_PDB_2019
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019
class hknpBodyQuality
{
public:
    enum FlagsEnum
    {
        FLAG_0x80 = 0x80,
        FLAG_0x20000 = 0x20000
    };

    int m_priority;
    hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

// src: PC_PDB_2019
struct hknpBodyCommand
{
    __forceinline hknpBodyCommand(hknpBodyId bodyId, hkUint16 secondaryType)
    {
        m_sizePaddedTo16 = 16;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = secondaryType;
        m_bodyId = bodyId;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
    hkUint16 m_padding;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hknpBodyCommand& command);
};

// src: PC_PDB_2019
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    hkUint8 m_storage[240];
};

// src: PC_PDB_2019
class hknpSimulationThreadContext
{
public:
    __forceinline void execCommand(const hknpBodyCommand& command) const { m_commandWriter->exec(command); }

    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
    int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<void*> m_triangleShapePrototypes[2];
    hkPadSpu<void*> m_deactivationData;
    hkPadSpu<void*> m_solverStepInfo;
    hkPadSpu<void*> m_deactivationStepInfo;
    hkPadSpu<void*> m_cellIdxToGlobalSolverId;
    hkPadSpu<void*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<void*> m_tempAllocator;
    hkPadSpu<void*> m_heapAllocator;
    hkPadSpu<void*> m_jacobianAllocator;
    void* m_jacInjectors[3];
    hkUint8 m_commandBlockStream[256];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
};

// src: PC_PDB_2019
class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);

    static __forceinline void _sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape,
                                                    const hknpMotion& motion, const hknpBodyQuality& quality,
                                                    const hkSimdFloat32& collisionTolerance,
                                                    const hknpSolverInfo& solverInfo,
                                                    const hkAabb& shapeAabb, hkAabb* sweptAabbOut)
    {
        hkVector4f linExpansion0;
        hkVector4f linExpansion1;
        hkSimdFloat32 anyDirectionExpansion;
        hkSimdFloat32 linearDirectionExpansion;
        // Q14: scoped outputs let futureAabb reuse the linExpansion stack slot
        {
            hkVector4f le0;
            hkVector4f le1;
            calcSweepExpansion(body, motion, collisionTolerance, solverInfo,
                               &le0, &le1, &anyDirectionExpansion, &linearDirectionExpansion);
            linExpansion0 = le0;
            linExpansion1 = le1;
        }
        ((anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim)
            .storeSaturateUint16(&body->m_maxContactDistance);

        if (quality.m_requestedFlags.anyIsSet(hknpBodyQuality::FLAG_0x80))
        {
            hkSimdFloat32 halfLen = linExpansion0.length<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkVector4f halfLin;
            halfLin.setMul(linExpansion0, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f eMax;
            eMax.setAdd(halfLin, halfLen);
            hkVector4f eMin;
            eMin.setSub(halfLin, halfLen);
            eMax.setMax(eMax, linExpansion1);
            eMin.setMin(eMin, linExpansion1);
            eMax.setAdd(eMax, anyDirectionExpansion);
            eMin.setSub(eMin, anyDirectionExpansion);
            sweptAabbOut->m_max.setAdd(eMax, shapeAabb.m_max);
            sweptAabbOut->m_min.setAdd(eMin, shapeAabb.m_min);
        }
        else if (quality.m_requestedFlags.anyIsSet(hknpBodyQuality::FLAG_0x20000) &&
                 body->m_timAngle > 18)
        {
            hkSimdFloat32 lookAhead = hkSimdFloat32::fromFloat(body->m_transform.getTranslation()(3));
            hkSimdFloat32 halfTolerance = collisionTolerance;
            halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            lookAhead.setMax(lookAhead, halfTolerance);

            hkAabb futureAabb;
            calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
            sweptAabbOut->m_min.setMin(shapeAabb.m_min, futureAabb.m_min);
            sweptAabbOut->m_max.setMax(shapeAabb.m_max, futureAabb.m_max);
            sweptAabbOut->m_max.setAdd(sweptAabbOut->m_max, lookAhead);
            sweptAabbOut->m_min.setSub(sweptAabbOut->m_min, lookAhead);
            return;
        }

        sweptAabbOut->m_max.setZero();
        sweptAabbOut->m_min = sweptAabbOut->m_max;
        sweptAabbOut->m_max.setMax(sweptAabbOut->m_max, linExpansion0);
        sweptAabbOut->m_max.setMax(sweptAabbOut->m_max, linExpansion1);
        sweptAabbOut->m_min.setMin(sweptAabbOut->m_min, linExpansion0);
        sweptAabbOut->m_min.setMin(sweptAabbOut->m_min, linExpansion1);
        sweptAabbOut->m_max.setAdd(sweptAabbOut->m_max, anyDirectionExpansion);
        sweptAabbOut->m_min.setSub(sweptAabbOut->m_min, anyDirectionExpansion);
        sweptAabbOut->m_min.add(shapeAabb.m_min);
        sweptAabbOut->m_max.add(shapeAabb.m_max);
    }
};

static const __declspec(align(16)) hkFloat32 hknpMotionUtil_piTo512[4] = { 162.33804321289062f, 162.33804321289062f, 162.33804321289062f, 162.33804321289062f };
static const __declspec(align(16)) hkFloat32 hknpMotionUtil_nearlyOne[4] = { 0.999f, 0.999f, 0.999f, 0.999f };
static const __declspec(align(16)) hkFloat32 hknpMotionUtil_max255[4] = { 255.0f, 255.0f, 255.0f, 255.0f };

namespace hknpInternalMotionUtilFunctions
{
    template <int NUM_BODIES>
    static __forceinline void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo,
                                               const hkMxVectorf<NUM_BODIES>& deltaAngle,
                                               const hknpBody** bodies,
                                               hkIntVector* timAnglesOut,
                                               hkVector4f* angDistOut)
    {
        hkVector4f radii;
        radii.setZero();
        radii.load<1>(&bodies[0]->m_radiusOfComCenteredBoundingSphere);

        hkMxRealf<NUM_BODIES> angLenSqMx;
        deltaAngle.template lengthSquared<3>(angLenSqMx);

        hkVector4f angLenSq;
        angLenSq.setZero();
        angLenSqMx.storePacked(angLenSq);
        angLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f angLen;
        angLen.setSqrtInverse(angLenSq);
        angLen.mul(angLenSq);

        angDistOut->setMul(angLen, radii);

        hkVector4f timAngleF;
        timAngleF.setMul(angLen, *(const hkVector4f*)hknpMotionUtil_piTo512);
        timAngleF.add(*(const hkVector4f*)hknpMotionUtil_nearlyOne);
        timAngleF.setMin(timAngleF, *(const hkVector4f*)hknpMotionUtil_max255);
        timAnglesOut->setConvertF32toU32(timAngleF);
    }
}

// src: PC_PDB_2019
class hknpInternalMotionUtilFunctions2
{
public:
    template <int NUM_BODIES>
    static __forceinline void updateBodyTransforms(const hknpSolverInfo* __restrict solverInfo,
                                                   hknpBody* __restrict const bodies[NUM_BODIES],
                                                   const hknpShape* __restrict const shapes[NUM_BODIES],
                                                   const hknpMotion* __restrict const motions[NUM_BODIES],
                                                   const hkMxVectorf<NUM_BODIES>& linVel,
                                                   const hkMxVectorf<NUM_BODIES>& angVel)
    {
        hkMxSinglef<NUM_BODIES> dt;
        dt.setSimdReal(solverInfo->m_deltaTime);

        hkMxVectorf<NUM_BODIES> deltaAngle;
        deltaAngle.setMul(angVel, dt);

        hkIntVector timAnglesV;
        hkVector4f angDist;
        hknpInternalMotionUtilFunctions::calcMxAngDeltaU8<NUM_BODIES>(*solverInfo, deltaAngle, (const hknpBody**)bodies, &timAnglesV, &angDist);
        __declspec(align(16)) hkUint32 timAngles[4];
        timAnglesV.store<4>(timAngles);

        hkMxRealf<NUM_BODIES> linVelSqMx;
        linVel.template lengthSquared<3>(linVelSqMx);
        hkVector4f linLenSq;
        linLenSq.setZero();
        linVelSqMx.storePacked(linLenSq);
        linLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f linLen;
        linLen.setSqrtInverse(linLenSq);
        linLen.mul(linLenSq);

        hkVector4f dist;
        dist.setMul(linLen, solverInfo->m_deltaTime);
        dist.add(angDist);
        dist.mul(solverInfo->m_distanceToLinearTim);
        dist.add(*(const hkVector4f*)hknpMotionUtil_nearlyOne);
        hkIntVector distI;
        distI.setConvertF32toS32(dist);
        hkIntVector zero;
        zero.setZero();
        distI.setMaxS32(zero, distI);
        hkIntVector maxLinearTim = hkIntVector::getConstant<HK_QUADINT_FFFF>();
        distI.setMinS32(maxLinearTim, distI);
        __declspec(align(16)) hkUint32 linearTims[4];
        distI.store<4>(linearTims);

        hkSimdFloat32 comX = bodies[0]->m_transform.getColumn<0>().getW();
        const hkUint32 comOff = offsetof(hknpMotion, m_centerOfMassAndMassFactor);
        hkMxVectorf<NUM_BODIES> coms;
        coms.template gatherWithOffset<comOff>((const void**)motions);
        const hkUint32 orientOff = offsetof(hknpMotion, m_orientation);
        hkMxQuaternionf<NUM_BODIES> motionOrientations;
        motionOrientations.template gatherWithOffset<orientOff>((const void**)motions);
        const hkUint32 mtbOff = offsetof(hknpBody, m_motionToBodyRotation);
        hkMxQuaternionf<NUM_BODIES> motionToBody;
        hkMxVectorUtil::gatherUnpackPackedUnitVectorWithOffset<NUM_BODIES, mtbOff>((const void**)bodies, motionToBody);
        motionToBody.template normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

        hkMxQuaternionf<NUM_BODIES> bodyOrientations;
        bodyOrientations.setMulInverseQ(motionOrientations, motionToBody);

        hkSimdFloat32 comY = bodies[0]->m_transform.getColumn<1>().getW();
        hkSimdFloat32 comZ = bodies[0]->m_transform.getColumn<2>().getW();
        hkMxVectorf<NUM_BODIES> comLocal;
        hkVector4f cl;
        cl.set(comX, comY, comZ, comZ);
        comLocal.template setVector<0>(cl);

        hkTransformf newTransforms[NUM_BODIES];
        bodyOrientations.template convertAndScatter<sizeof(hkTransformf)>(&newTransforms[0].getRotation());

        hkMxVectorf<NUM_BODIES> rotatedCom;
        hkMxVectorUtil::rotateDirection(newTransforms, comLocal, rotatedCom);
        hkMxVectorf<NUM_BODIES> translations;
        translations.setSub(coms, rotatedCom);

        if (shapes[0])
        {
            hknpBody* b = bodies[0];
            hkVector4f c0;
            c0.setXYZ_W(newTransforms[0].getColumn<0>(), b->m_transform.getColumn<0>());
            hkVector4f c1;
            c1.setXYZ_W(newTransforms[0].getColumn<1>(), b->m_transform.getColumn<1>());
            hkVector4f c2;
            c2.setXYZ_W(newTransforms[0].getColumn<2>(), b->m_transform.getColumn<2>());
            hkVector4f c3;
            c3.setXYZ_W(translations.template getVector<0>(), b->m_transform.getColumn<3>());
            b->m_transform.getRotation().setCols(c0, c1, c2);
            b->m_transform.setTranslation(c3);
            b->m_timAngle = hkUint8(timAngles[0]);
            b->m_maxTimDistance = hkUint16(linearTims[0]);
        }
    }
};

// src: PC_PDB_2019
class hknpInternalMotionUtil
{
public:
    template <unsigned int NUM_BODIES>
    static void _updateBodies(const hknpSimulationThreadContext* tl, const int* bodyIndices,
                              hknpBody* __restrict* const bodies,
                              const hknpShape* __restrict* const shapes,
                              const hknpMotion* __restrict* const motions,
                              const hknpBodyQuality* __restrict* const qualities,
                              const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil);
};

// src: PC_PDB_2019 0x141752fb0
template <>
void hknpInternalMotionUtil::_updateBodies<1>(const hknpSimulationThreadContext* tl, const int* bodyIndices,
                                              hknpBody* __restrict* const bodies,
                                              const hknpShape* __restrict* const shapes,
                                              const hknpMotion* __restrict* const motions,
                                              const hknpBodyQuality* __restrict* const qualities,
                                              const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
    hkMxVectorf<1> linVel;
    const hkUint32 prevLinOff = offsetof(hknpMotion, m_previousStepLinearVelocity);
    linVel.gatherWithOffset<prevLinOff>((const void**)motions);
    hkMxVectorf<1> angVel;
    const hkUint32 prevAngOff = offsetof(hknpMotion, m_previousStepAngularVelocity);
    angVel.gatherWithOffset<prevAngOff>((const void**)motions);

    hknpInternalMotionUtilFunctions2::updateBodyTransforms<1>(&solverInfo, bodies, shapes, motions, linVel, angVel);

    hkAabb shapeAabbs[1];
    for (int i = 0; i < 1; ++i)
    {
        const hknpShape* shape = shapes[i];
        if (shape)
        {
            shape->calcAabb(bodies[i]->m_transform, shapeAabbs[i]);
            hkAabb newAabb;
            hknpMotionUtil::_sweepBodyAndCalcAabb(bodies[i], shape, *motions[i], *qualities[i],
                                                  solverInfo.m_collisionTolerance, solverInfo,
                                                  shapeAabbs[i], &newAabb);
            hknpBody* b = bodies[i];
            hkAabb16 newAabb16;
            intSpaceUtil.convertAabb(newAabb, newAabb16);
            if (!newAabb16.isValid() && tl)
            {
                tl->execCommand(hknpBodyCommand(b->m_id, 0xc));
            }
            if (!b->getAabb().isEqual(newAabb16))
            {
                hkAabb16 shapeAabb16;
                intSpaceUtil.convertAabb(shapeAabbs[i], shapeAabb16);
                if (!b->getAabb().contains(shapeAabb16) && tl)
                {
                    tl->execCommand(hknpBodyCommand(b->m_id, 0xe));
                }
                b->markAabbDirty();
                b->setAabb(newAabb16);
            }
        }
    }
}
