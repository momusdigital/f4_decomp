// Functions of Havok/physics/internal/dynamics/motion/hknpMotionUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>
#include "hknpCollisionTypes.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "havok_base.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpDeactivationStepInfo.h"

// @f4 0x141750d10  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:278
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionUtil_calcSweepExpansion {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpMotionIdDiscriminant;
struct hknpBodyQualityIdDiscriminant;
struct hknpMotionPropertiesIdDiscriminant;

// src: PC_PDB_2019 0x141750d10
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> hknpMotionId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> hknpBodyQualityId;
typedef hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdDiscriminant> hknpMotionPropertiesId;



extern const float real_3f8147ae; // src: Rounding factor for approximate speeds.

class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
        const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
        hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
        hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);
};

// src: PC_PDB_2019 0x141750d10
void hknpMotionUtil::calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
    const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
    hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
    hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut)
{
    const hkSimdFloat32 halfTolerance = collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkSimdFloat32 extraExpansion;
    extraExpansion.setFromFloat(body->m_transform.getTranslation()(3));
    extraExpansion.setMax(extraExpansion, halfTolerance);

    hkVector4f linearExpansion;
    linearExpansion.load<3>(motion.m_linearVelocityCage);

    hkSimdFloat32 linearSpeed = motion.m_linearVelocity.lengthSquared<3>();

    hkSimdFloat32 angularSpeed = motion.m_angularVelocity.lengthSquared<3>();
    hkSimdFloat32 cageLen = linearExpansion.lengthSquared<3>();

    // Q14: Compute the angular zero mask before the linear length.
    const hkVector4fComparison noAngularSpeed = angularSpeed.lessEqualZero();
    linearSpeed = linearSpeed.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    angularSpeed = angularSpeed.sqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    angularSpeed.zeroIfTrue(noAngularSpeed);
    cageLen = cageLen.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    const float roundUpFactor = real_3f8147ae;
    hkSimdFloat32 roundUp;
    roundUp.setFromFloat(roundUpFactor);

    const hkSimdFloat32 deltaTime = solverInfo.m_deltaTime;
    float radius;
    body->m_radiusOfComCenteredBoundingSphere.store(&radius);

    linExpansion0Out->setMul(deltaTime, motion.m_linearVelocity);
    hkVector4f cageExpansion;
    cageExpansion.setMul(deltaTime, linearExpansion);

    angularSpeed.mul(roundUp);
    linearSpeed.setMax(roundUp * linearSpeed, cageLen);

    hkSimdFloat32 deltaAngle = deltaTime * angularSpeed;
    deltaAngle.setMin(deltaAngle, hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    // Q14: Broadcast the radius when applying the angular expansion.
    hkSimdFloat32 objectRadius;
    objectRadius.setFromFloat(radius);

    *linExpansion1Out = cageExpansion;
    *anyDirectionExpansionOut = deltaAngle * objectRadius + extraExpansion;
    *linearDirectionExpansionOut = deltaTime * linearSpeed;
}
}   // namespace ns_hknpMotionUtil_calcSweepExpansion
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141751150  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:60
namespace ns_hknpMotionUtil_calcSweptBodyAabb {
extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;    // hkIntSpaceUtil::s_aabb16Max: 32767.0f in every lane
extern const hkQuadFloat32 hkIntVector_setConvertF32toS32_two31;    // two31, the overflow guard of hkIntVector::setConvertF32toS32


// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb(const hkTransformf& transform, hkAabb* aabbOut) const;
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;                                  // 0x00
    unsigned int m_flags;                                      // 0x40
    unsigned int m_collisionFilterInfo;                        // 0x44
    const hknpShape* m_shape;                                  // 0x48
    hkAabb16 m_aabb;                                           // 0x50
    unsigned int m_id;                                         // 0x60
    unsigned int m_nextAttachedBodyId;                         // 0x64
    unsigned int m_motionId;                                   // 0x68
    unsigned int m_broadPhaseId;                               // 0x6c
    unsigned short m_materialId;                               // 0x70
    unsigned char m_qualityId;                                 // 0x72
    unsigned char m_timAngle;                                  // 0x73
    unsigned short m_maxTimDistance;                           // 0x74
    unsigned short m_maxContactDistance;                       // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 0x7c
    unsigned char m_spuFlags;                                  // 0x7e
    unsigned char m_shapeSizeDiv16;                            // 0x7f
    unsigned long long m_motionToBodyRotation;                 // 0x80
    unsigned long long m_userData;                             // 0x88
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                    // 0x00
    unsigned int m_supportedFlags;                     // 0x04
    unsigned int m_requestedFlags;                     // 0x08
    float m_contactCachingRelativeMovementThreshold;   // 0x0c
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;    // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;        // 0x20
    hkVector4f m_bitScaleInv;     // 0x30
    hkAabb m_aabb;                // 0x40
};

// hknpMotionUtil::calcSweepExpansion  // src: PC_PDB_2019 0x141750d10
void hknpMotionUtil_calcSweepExpansion(const hknpBody* body, const hknpMotion& motion, const hkSimdFloat32& collisionTolerance,
                   const hknpSolverInfo& solverInfo, hkVector4f* linExpansion0Out, hkVector4f* const linExpansion1Out,
                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

// hknpMotionUtil::calcFutureAabb  // src: PC_PDB_2019 0x141750ea0
void hknpMotionUtil_calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                   const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);

class hknpMotionUtil
{
public:
    static void calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                  const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                  hkIntSpaceUtil& intSpaceUtil);
};

// src: PC_PDB_2019 0x141751150
void hknpMotionUtil::calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                      const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                      hkIntSpaceUtil& intSpaceUtil)
{
    hkSimdFloat32 anyDirectionExpansionOut;
    hkSimdFloat32 linearDirectionExpansionOut;
    hkVector4f linExpansion0Out;
    hkAabb linExpansion1Out;
    hkAabb shapeAabb;

    body->m_shape->calcAabb(body->m_transform, &shapeAabb);

    const hknpShape* shape = body->m_shape;

    hknpMotionUtil_calcSweepExpansion(body, motion, collisionTolerance, solverInfo, &linExpansion0Out, &linExpansion1Out.m_min,
                  &anyDirectionExpansionOut, &linearDirectionExpansionOut);

    hkSimdFloat32 maxContactDistance;
    maxContactDistance.setAdd(anyDirectionExpansionOut, linearDirectionExpansionOut);
    maxContactDistance.mul(solverInfo.m_distanceToLinearTim);
    maxContactDistance.storeSaturateUint16(&body->m_maxContactDistance);

    hkAabb sweptAabb;

    if ((quality.m_requestedFlags & 0x80) == 0 && (quality.m_requestedFlags & 0x20000) != 0 && body->m_timAngle > 0x12)
    {
        // Time of impact: sweep the shape's aabb along the motion.
        hkSimdFloat32 minSweepDistance;
        minSweepDistance.setFromFloat(body->m_transform.getTranslation()(3));

        hkSimdFloat32 halfTolerance;
        halfTolerance.setMul(collisionTolerance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        minSweepDistance.setMax(minSweepDistance, halfTolerance);

        hknpMotionUtil_calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &linExpansion1Out);

        sweptAabb.m_min.setMin(shapeAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_max.setMax(shapeAabb.m_max, linExpansion1Out.m_max);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, minSweepDistance);
        sweptAabb.m_min.setSub(sweptAabb.m_min, minSweepDistance);
    }
    else
    {
        // No sweep: the aabb grows with the linear expansion of the step.
        sweptAabb.m_max.setZero();
        sweptAabb.m_min.setZero();
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0Out);
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansionOut);
        sweptAabb.m_min.add(shapeAabb.m_min);

        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion0Out);
        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion1Out.m_min);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, anyDirectionExpansionOut);
        sweptAabb.m_max.add(shapeAabb.m_max);
    }

    hkVector4f mi;
    mi.setAdd(intSpaceUtil.m_bitOffsetLow, sweptAabb.m_min);

    hkVector4f ma;
    ma.setAdd(intSpaceUtil.m_bitOffsetHigh, sweptAabb.m_max);

    mi.mul(intSpaceUtil.m_bitScale);
    ma.mul(intSpaceUtil.m_bitScale);

    hkVector4f minVal;
    minVal.setZero();

    hkVector4f maxVal;
    maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;

    mi.setMax(minVal, mi);
    ma.setMax(minVal, ma);

    mi.setMin(maxVal, mi);
    ma.setMin(maxVal, ma);

    hkIntVector imi;
    imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, mi.m_quad)));

    hkIntVector ima;
    ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, ma.m_quad)));

    ((hkIntVector&)body->m_aabb).setConvertU32ToU16(imi, ima);
}
}   // namespace ns_hknpMotionUtil_calcSweptBodyAabb

// @f4 0x141751480  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:85
namespace ns_hknpMotionUtil_gatherSolverVelocities {

class hknpMotion
{
  public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char m_bodyAndSolverState[16];
    unsigned short m_motionPropertiesId, m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};

struct hknpMotionProperties
{
    enum Flag
    {
    };
    typedef hkFlags<Flag, unsigned> Flags;
    unsigned m_isExclusive;
    Flags m_flags;
    float m_gravityFactor;
    char m_dampingAndDeactivation[52];
};

struct hknpMotionPropertiesLibrary
{
    char m_libraryState[40];
    hknpMotionProperties* m_buffer;
};

class hknpBodyManager;
class hknpMotionManager
{
  public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_motionAllocationState[48];
};

class hknpWorld
{
  public:
    char m_worldBaseAndBodyManager[216];
    hknpMotionManager m_motionManager;
    char m_constraintAndCollisionState[528];
    hknpSolverInfo m_solverInfo;
    char m_worldState[352];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
};

class hknpSimulationThreadContext;
class hknpModifier
{
  public:
    struct VTable
    {
        void* precedingCallbacks[11];
        void (*modifyMotionGravity)(hknpModifier*, const hknpSimulationThreadContext&, hknpMotionId,
                                    hkVector4f&);
    };
    const VTable* vtable;
};

struct ModifierEntry
{
    unsigned m_flags;
    hknpModifier* m_modifier;
};

struct ModifierEntries
{
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
};

struct hknpModifierManager
{
    ModifierEntries m_modifiersPerFunction[10];
};

class hknpSimulationThreadContext
{
  public:
    hknpWorld* m_world;
    char m_shapeData[40];
    hknpModifierManager* m_modifierManager;
};

class hknpSolverVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hkHalf m_invInertiaTensor[3], m_invMass;
        };
        __m128 m_packed[2];
    };
};

class hknpSolverSumVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hknpMotionId m_originalMotionId;
            unsigned short m_motionPropertiesId;
            hkHalf m_angularSpeedLimit;
        };
        __m128 m_packed[2];
    };
};

class hknpMotionUtil
{
  public:
    static void gatherSolverVelocities(hknpSimulationThreadContext*, hknpWorld*, const hknpMotionId*, int,
                                       hknpSolverVelocity* __restrict, hknpSolverSumVelocity* __restrict);
};
// src: PC_PDB_2019 0x141751480
void hknpMotionUtil::gatherSolverVelocities(hknpSimulationThreadContext* tl, hknpWorld* world,
                                            const hknpMotionId* motionIds, int numIds,
                                            hknpSolverVelocity* __restrict solverVelsOut,
                                            hknpSolverSumVelocity* __restrict solverSumVelsOut)
{
    hknpMotion* motions = world->m_motionManager.m_motions.begin();
    const hknpMotionProperties* motionPropertiesBuffer = world->m_motionPropertiesLibrary->m_buffer;
    hknpSolverVelocity* velIt = solverVelsOut;
    hknpSolverSumVelocity* sumIt = solverSumVelsOut;
    for (int i = 0; i < numIds; ++i, ++velIt, ++sumIt)
    {
        int motionIndex = motionIds[i].value();
        if (i < numIds - 4)
            _mm_prefetch(reinterpret_cast<const char*>(&motions[motionIds[i + 8].value()]), _MM_HINT_NTA);
        const hknpMotion& motion = motions[motionIndex];
        hkVector4f linVel = motion.m_linearVelocity;
        const hknpMotionProperties& props = motionPropertiesBuffer[motion.m_motionPropertiesId];
        hkVector4f gravityVel;
        gravityVel.setMul(hkSimdFloat32::fromFloat(props.m_gravityFactor),
                          world->m_solverInfo.m_globalAccelerationPerSubStep);

        const ModifierEntries* manager = &tl->m_modifierManager->m_modifiersPerFunction[8];
        const hknpMotionProperties::Flags flags = props.m_flags;
        if (flags.anyIsSet(manager->m_allEnablingFlags))
        {
            hkVector4f gravity;
            gravity.setMul(tl->m_world->m_solverInfo.m_subStepInvDeltaTime, gravityVel);
            int uniqueIterator = 0;
            do
            {
                const ModifierEntry& entry = manager->m_entries[uniqueIterator];
                if (flags.anyIsSet(entry.m_flags))
                    entry.m_modifier->vtable->modifyMotionGravity(entry.m_modifier, *tl,
                                                                  hknpMotionId(motionIndex), gravity);
            } while (++uniqueIterator < manager->m_numModifiers);
            gravityVel.setMul(tl->m_world->m_solverInfo.m_subStepDeltaTime, gravity);
        }
        linVel.add(gravityVel);

        hknpSolverVelocity& vel = *velIt;
        hknpSolverSumVelocity& sum = *sumIt;
        __m128* packedSum = sum.m_packed;
        packedSum[0] = _mm_setzero_ps();
        packedSum[1] = _mm_setzero_ps();

        __m128 angular = _mm_shuffle_ps(motion.m_angularVelocity.m_quad, motion.m_angularVelocity.m_quad, 9);
        hkVector4f packed;
        hkVector4f rotated;
        rotated.m_quad = angular;
        packed.setXYZ_W(linVel, rotated);
        vel.m_packed[0] = packed.m_quad;
        rotated.store<2>(vel.m_angularVelocity + 1);
        for (int c = 0; c < 3; ++c)
            vel.m_invInertiaTensor[c] = motion.m_inverseInertia[c];
        vel.m_invMass = motion.m_inverseInertia[3];

        sum.m_motionPropertiesId = motion.m_motionPropertiesId;
        sum.m_originalMotionId = hknpMotionId(motionIndex);
        hkSimdFloat32 maxRotation = hkSimdFloat32::fromHalf(motion.m_maxRotationToPreventTunneling) *
                                    world->m_solverInfo.m_invDeltaTime;
        maxRotation.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(&sum.m_angularSpeedLimit);
    }
}
}   // namespace ns_hknpMotionUtil_gatherSolverVelocities

// @f4 0x141751730  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:149
namespace ns_hknpMotionUtil_integrateMotionTransform {

class hknpInternalMotionUtil
{
public:
	template <int M>
	static __forceinline void _integrateMotionTransform(hkMxVectorf<M>& linVel, hkMxVectorf<M>& angVelLocal, hkSimdFloat32Parameter deltaTime, hkMxVectorf<M>& massCenterOut, hknpMotion* __restrict * motionsInOut)
	{
		hkMxSinglef<M> halfDt(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		angVelLocal.mul(halfDt);
		hkMxSinglef<M> one;
		one.setConstant<HK_QUADREAL_1>();
		angVelLocal.setW(one);

		hkMxQuaternionf<M> orientation;
		orientation.template gather<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		orientation.setMulQ(orientation, static_cast<const hkMxQuaternionf<M>&>(angVelLocal));
		// Q14: per-lane normalize keeps the /GS- register schedule matching the game.
		for (int i = 0; i < M; ++i)
		{
			orientation.m_vec.v[i].normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
		}

		massCenterOut.load<4>(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
		hkMxSinglef<M> dt(deltaTime);
		massCenterOut.addMul(linVel, dt);

		orientation.template scatter<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		massCenterOut.store(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
	}
};

class hknpMotionUtil
{
public:
	static void integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut);
};

// src: PC_PDB_2019 0x141751730
void hknpMotionUtil::integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut)
{
	hkMxVectorf<1> linVelMx;
	linVelMx.load<4>(linVel.getComponentAddress<0>());
	hkMxVectorf<1> angVelLocalMx;
	angVelLocalMx.load<4>(angVelLocal.getComponentAddress<0>());
	hkMxVectorf<1> massCenter;
	hknpInternalMotionUtil::_integrateMotionTransform<1>(linVelMx, angVelLocalMx, deltaTime, massCenter, &motionsInOut);
}
}   // namespace ns_hknpMotionUtil_integrateMotionTransform

// @f4 0x141751830  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:197
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpMotionUtil_updateBodyAfterMotionIntegration {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h and hkAabb16.inl
struct hkAabb16
{
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;

	__forceinline void set(const hkAabb16& other)
	{
		hkIntVector packedCopy;
		packedCopy.m_quad = ((const hkIntVector&)other).m_quad;
		((hkIntVector*)this)->m_quad = packedCopy.m_quad;
	}

	__forceinline bool isValid() const
	{
		return (m_max[0] > m_min[0]) && (m_max[1] > m_min[1]) && (m_max[2] > m_min[2]);
	}

	__forceinline bool isEqual(const hkAabb16& testAabb) const
	{
		hkUint16 maxDiffX = m_max[0] - testAabb.m_max[0];
		hkUint16 maxDiffY = m_max[1] - testAabb.m_max[1];
		hkUint16 maxDiffZ = m_max[2] - testAabb.m_max[2];
		hkUint16 minDiffX = testAabb.m_min[0] - m_min[0];
		hkUint16 minDiffY = testAabb.m_min[1] - m_min[1];
		hkUint16 minDiffZ = testAabb.m_min[2] - m_min[2];
		maxDiffX |= maxDiffY;
		minDiffX |= minDiffY;
		maxDiffX |= maxDiffZ;
		minDiffX |= minDiffZ;
		maxDiffX |= minDiffX;
		return maxDiffX == 0;
	}

	__forceinline hkUint32 contains(const hkAabb16& testAabb) const
	{
		hkUint16 maxDiffX = m_max[0] - testAabb.m_max[0];
		hkUint16 maxDiffY = m_max[1] - testAabb.m_max[1];
		hkUint16 maxDiffZ = m_max[2] - testAabb.m_max[2];
		hkUint16 minDiffX = testAabb.m_min[0] - m_min[0];
		hkUint16 minDiffY = testAabb.m_min[1] - m_min[1];
		hkUint16 minDiffZ = testAabb.m_min[2] - m_min[2];
		maxDiffX |= maxDiffY;
		minDiffX |= minDiffY;
		maxDiffX |= maxDiffZ;
		minDiffX |= minDiffZ;
		maxDiffX |= minDiffX;
		hkUint32 ovl = (~maxDiffX) & 0x8000;
		return ovl;
	}
};

// hknpMotionUtil.cpp's file-scope constants for this unit: piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f hknpMotionUtil_piTo512;	// hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne;	// hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255;	// hknpMotionUtil_max255
extern const hkVector4f hkIntSpaceUtil_s_aabb16Max;	// hkIntSpaceUtil::s_aabb16Max
extern const hkIntVector g_intVectorConstants_8_0;	// 65535 in each component
extern const hkUint32 hkPackedUnitVector_m_offset_2[4];	// hkPackedUnitVector's offset

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager;
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;






// src: PDB 1.10.155 (class, members, methods, the size, 0x90)
class hknpBody
{
public:
	enum SpuFlagsEnum
	{
	};

	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<enum hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;

	hkSimdFloat32 getCollisionLookAheadDistance() const
	{
		hkSimdFloat32 d;
		d.load<1>(&m_transform.getTranslation()(3));
		return d;
	}

	void setTransform(const hkTransformf& t)
	{
		m_transform.setTranslation(t.getTranslation());
		m_transform.getRotation().setCols(t.getRotation().getColumn(0), t.getRotation().getColumn(1), t.getRotation().getColumn(2));
	}
};



// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h and hkIntSpaceUtil.inl
// src: PDB 1.10.155 (class, members, methods, the size, 0x60)
class hkIntSpaceUtil
{
public:
	static const hkVector4f s_aabb16Max;

	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;

	void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl
__forceinline void hkIntSpaceUtil::convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
{
	hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
	hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);

	mi.mul(m_bitScale);
	ma.mul(m_bitScale);

	hkVector4f minVal; minVal.setZero();
	hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max.m_quad;

	mi.setMax(minVal, mi);
	ma.setMax(minVal, ma);
	mi.setMin(maxVal, mi);
	ma.setMin(maxVal, ma);

	hkIntVector imi; imi.setConvertF32toS32(mi);
	hkIntVector ima; ima.setConvertF32toS32(ma);

	((hkIntVector&)aabbOut).setConvertU32ToU16(imi, ima);
}


// src: PDB 1.10.155 (class, members, methods)
class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
	unsigned char unknown0010[0x20 - 0x10];
	hknpBodyQuality m_qualities[32];

	const hknpBodyQuality& getEntry(hknpBodyQualityId id) const
	{
		return m_qualities[id.m_value];
	}
};

// src: PDB 1.10.155 (class, members, methods, the size, 0xc8)
class hknpBodyManager
{
public:
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
	unsigned char unknown0020[0xc8 - 0x20];

	hknpBody& accessBody(hknpBodyId id)
	{
		return m_bodies[id.m_value];
	}
};

// src: PDB 1.10.155 (class, members, methods, the size, 0x48)
class hknpMotionManager
{
public:
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
	unsigned char unknown0018[0x48 - 0x18];
};

// src: PDB 1.10.155 (class, bases, members, methods, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	unsigned char unknown0180[0x180 - 0x120];
	hkIntSpaceUtil m_intSpaceUtil;
	unsigned char unknown0330[0x330 - 0x1e0];
	hknpSolverInfo m_solverInfo;
	unsigned char unknown05d8[0x5d8 - 0x470];
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	unsigned char unknown06e0[0x6d0 - 0x5e0];

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		return m_motionManager.m_motions[motionId.m_value];
	}
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h and hkAabbUtil.inl
namespace hkAabbUtil
{
	__forceinline void expandAabbByMotion(const hkAabb& aabbIn, hkVector4fParameter motionA, hkVector4fParameter motionB, hkSimdFloat32Parameter anyDirectionExpansion, hkAabb& aabbOut)
	{
		hkVector4f zero; zero.setZero();
		hkVector4f expandLinMin;
		hkVector4f expandLinMax;

		expandLinMin.setMin(zero, motionA);
		expandLinMax.setMax(zero, motionA);

		expandLinMin.setMin(expandLinMin, motionB);
		expandLinMax.setMax(expandLinMax, motionB);

		expandLinMin.setSub(expandLinMin, anyDirectionExpansion);
		expandLinMax.setAdd(expandLinMax, anyDirectionExpansion);

		hkVector4f ma; ma.setAdd(aabbIn.m_max, expandLinMax);
		aabbOut.m_min.setAdd(aabbIn.m_min, expandLinMin);
		aabbOut.m_max = ma;
	}

}

// src: PDB 1.10.155 0x141752d00
inline void hknpMotionUtil_calcMxLinDeltaU16(const hknpSolverInfo* solverInfo, const hkVector4f& deltaDist, hkIntVector& deltaDistOut)
{
	hkVector4f deltaDistTimSpace; deltaDistTimSpace.setMul(deltaDist, solverInfo->m_distanceToLinearTim);
	deltaDistTimSpace.add(hknpMotionUtil_nearlyOne);

	hkIntVector iDeltaDist; iDeltaDist.setConvertF32toS32(deltaDistTimSpace);
	hkIntVector zero; zero.setZero();
	iDeltaDist.setMaxS32(zero, iDeltaDist);
	iDeltaDist.setMinS32(g_intVectorConstants_8_0, iDeltaDist);

	deltaDistOut.m_quad = iDeltaDist.m_quad;
}

namespace hknpInternalMotionUtilFunctions
{
	template <int M>
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<M>& deltaAngle, const hknpBody* const* bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut);

	// src: PC_PDB_2019 0x141752db0
	// @f4-second-body 0x141752db0
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	template <>
	void calcMxAngDeltaU8<1>(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody* const* bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComCenteredBoundingSphere);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->m_quad = _mm_mul_ps(angVel.m_quad, radius.m_quad);

		angVel.m_quad = _mm_mul_ps(angVel.m_quad, hknpMotionUtil_piTo512.m_quad);
		angVel.add(hknpMotionUtil_nearlyOne);
		angVel.setMin(angVel, hknpMotionUtil_max255);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}

__forceinline void unpackPackedUnitVector(const hkPackedUnitVector<4>* packed, hkVector4f* vOut)
{
	hkIntVector zero; zero.setZero();
	hkIntVector iv16; iv16.loadNotAligned<2>((const hkUint32*)packed);
	hkIntVector iv32; iv32.setCombineHead16To32(iv16, zero);
	hkIntVector packedOffset; packedOffset.load<4>(hkPackedUnitVector_m_offset_2);
	iv32.setAddU32(iv32, packedOffset);
	hkVector4f v; iv32.convertS32ToF32(v);
	vOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
}

class hknpMotionUtil
{
public:
	static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion, const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo, hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out, hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);
	static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion, const hkSimdFloat32& deltaTime, hkAabb* aabbOut);

	static void updateBodyAfterMotionIntegration(hknpWorld* world, hknpBodyId bodyId);
};

static __forceinline void updateBodyAabbHelper(hknpBody* __restrict body, const hknpShape* __restrict shape, const hknpMotion* __restrict motion, const hknpBodyQuality* __restrict quality, const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
	if (!shape)
		return;

	hkAabb shapeAabb;
	shape->calcAabb(body->m_transform, shapeAabb);

	hkAabb newAabb;
	bool useFutureAabb;
	{
		hkVector4f expandLin1;
		hkVector4f expandLin0;
		hkSimdFloat32 anyDirectionExpansion;
		hkSimdFloat32 linearDirectionExpansion;
		hknpMotionUtil::calcSweepExpansion(body, *motion, solverInfo.m_collisionTolerance, solverInfo, &expandLin0, &expandLin1, &anyDirectionExpansion, &linearDirectionExpansion);

		hkSimdFloat32 anyDir = anyDirectionExpansion;
		((anyDir + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim).storeSaturateUint16(&body->m_maxContactDistance);

		useFutureAabb = !quality->m_requestedFlags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING) && quality->m_requestedFlags.anyIsSet(hknpBodyQuality::USE_DISCRETE_AABB_EXPANSION) && body->m_timAngle > 0x12;
		if (!useFutureAabb)
		{
			hkAabbUtil::expandAabbByMotion(shapeAabb, expandLin0, expandLin1, anyDir, newAabb);
		}
	}
	if (useFutureAabb)
	{
		hkSimdFloat32 maxContactDistance;
		maxContactDistance.setMax(body->getCollisionLookAheadDistance(), solverInfo.m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		hkAabb futureAabb;
		hknpMotionUtil::calcFutureAabb(*body, shape, *motion, solverInfo.m_deltaTime, &futureAabb);
		newAabb.setUnion(shapeAabb, futureAabb);
		newAabb.expandBy(maxContactDistance);
	}

	hkAabb16 newAabb16;
	intSpaceUtil.convertAabb(newAabb, newAabb16);
	if (body->m_aabb.isEqual(newAabb16))
		return;

	body->m_flags.orWith(0x1000);
	body->m_aabb.set(newAabb16);
}

class hknpInternalMotionUtil
{
public:
	template <int M>
	static __forceinline void _updateBodies(const hknpSimulationThreadContext* context, const int* bodyIds,
	hknpBody* __restrict* const bodies, const hknpShape* __restrict* const shapes,
	const hknpMotion* __restrict* const motions, const hknpBodyQuality* __restrict* const qualities,
	const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
	hkMxVector<1> linVel;
	linVel.gatherWithOffset<96>((const void**)motions);
	hkMxVector<1> angVel;
	angVel.gatherWithOffset<112>((const void**)motions);

	hkMxVector<1> angularTravel;
	angularTravel.m_vec.v[0].m_quad = _mm_mul_ps(solverInfo.m_deltaTime.m_real, angVel.m_vec.v[0].m_quad);
	hkIntVector angDeltaU8;
	hkTransformf transforms[1];
	hkIntVector deltaDistInt;
	hkVector4f deltaDist;
	hkMxReal<1> velSqrdMx;
	hkVector4f velInv;
	hkVector4f vel;
	hkVector4f velSqrd;
	hkMxVector<1> massCenterInBodySpace;
	hkMxQuaternion<1> worldQmotion;
	hkMxVector<1> centerShift;

	hknpInternalMotionUtilFunctions::calcMxAngDeltaU8<1>(solverInfo, angularTravel, (const hknpBody* const*)&bodies[0], &angDeltaU8, &deltaDist);

	velSqrdMx.setDot<3>(linVel, linVel);
	velSqrd.setZero(); velSqrdMx.storePacked(velSqrd);
	velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
	velInv.setSqrtInverse(velSqrd);
	vel.setMul(velInv, velSqrd);
	hkMxQuaternion<1> motionToBody;
	hkMxVector<1> centerOfMass;
	vel.mul(solverInfo.m_deltaTime);
	deltaDist.setAdd(vel, deltaDist);

	hknpMotionUtil_calcMxLinDeltaU16(&solverInfo, deltaDist, deltaDistInt);

	worldQmotion.gatherWithOffset<16>((const void**)motions);
	unpackPackedUnitVector(&bodies[0]->m_motionToBodyRotation, &motionToBody.m_vec.v[0]);
	motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

	hkMxQuaternion<1> worldQbody;
	worldQbody.setMulInverseQ(worldQmotion, motionToBody);
	centerOfMass.gatherWithOffset<0>((const void**)motions);
	hkMxVectorUtil::gather3WComponents<1, 0>((const void**)bodies, massCenterInBodySpace);
	worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());

	hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
	centerOfMass.sub(centerShift);

	if (bodies[0]->m_shape != nullptr)
	{
		hknpBody* body = bodies[0];
		hkVector4f w0;
		w0.setXYZ_W(transforms[0].getColumn<0>(), body->m_transform.getColumn<0>());
		hkVector4f w1;
		w1.setXYZ_W(transforms[0].getColumn<1>(), body->m_transform.getColumn<1>());
		hkVector4f w2;
		w2.setXYZ_W(transforms[0].getColumn<2>(), body->m_transform.getColumn<2>());
		hkVector4f w3;
		w3.setXYZ_W(centerOfMass.getVector<0>(), body->m_transform.getTranslation());
		body->m_timAngle = angDeltaU8.getU8<0>();
		body->m_maxTimDistance = deltaDistInt.m_quad.m128i_u16[0];
		body->m_transform.getRotation().setCols(w0, w1, w2);
		body->m_transform.setTranslation(w3);
	}

	for (int i = 0; i < M; ++i)
		updateBodyAabbHelper(bodies[i], shapes[i], motions[i], qualities[i], solverInfo, intSpaceUtil);
}
};


// src: PC_PDB_2019 0x141751830
void hknpMotionUtil::updateBodyAfterMotionIntegration(hknpWorld* world, hknpBodyId bodyId)
{
	hknpBody& body = world->m_bodyManager.accessBody(bodyId);
	const hknpMotion& motion = world->getMotion(body.m_motionId);
	const hknpBodyQuality& quality = world->m_qualityLibrary->getEntry(body.m_qualityId);
	hknpBody* bodies[1] = { &body };
	const hknpShape* shapes[1] = { body.m_shape };
	const hknpMotion* motions[1] = { &motion };
	const hknpBodyQuality* qualities[1] = { &quality };
	hknpInternalMotionUtil::_updateBodies<1>(0, 0, bodies, shapes, motions, qualities, world->m_solverInfo, world->m_intSpaceUtil);
}
}   // namespace ns_hknpMotionUtil_updateBodyAfterMotionIntegration
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141751e70  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:162
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionUtil_updateAllBodies {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpWorld;
struct hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpSpaceSplitterData;
class hknpCsContactJacInjector;
class hknpCommandGrid;
class hknpIdxRange;
template <typename T> class hknpGrid;



extern const hkVector4f hkIntSpaceUtil_s_aabb16Max; // Maximum quantized coordinate

// src: PC_PDB_2019 0x141751e70
class hkIntSpaceUtil
{
public:
    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f zero; zero.setZero();
        const hkVector4f maxVal = hkIntSpaceUtil_s_aabb16Max;
        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi; imi.setConvertF32toS32(mi);
        hkIntVector ima; ima.setConvertF32toS32(ma);
        hkIntVector result; result.setConvertU32ToU16(imi, ima);
        result.store<4>((hkUint32*)&aabbOut);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};


// src: PC_PDB_2019 0x141751e70
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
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

    // The rotation W lanes hold the center of mass in body space.
    // The translation W lane carries look-ahead distance.
    // Q14: Keep the high pairs separate from the final shuffles in the
    // SDK setXYZ_W operation. Each old W lane holds body metadata.
    __forceinline void setTransform(hkTransformf transform, hkUint16 distance)
    {
        hkQuadFloat32 zw[4];
        zw[1] = _mm_unpackhi_ps(transform.getColumn<1>().m_quad, m_transform.getColumn<1>().m_quad);
        zw[2] = _mm_unpackhi_ps(transform.getColumn<2>().m_quad, m_transform.getColumn<2>().m_quad);
        zw[3] = _mm_unpackhi_ps(transform.getTranslation().m_quad, m_transform.getColumn<3>().m_quad);
        m_maxTimDistance = distance;
        zw[0] = _mm_unpackhi_ps(transform.getColumn<0>().m_quad, m_transform.getColumn<0>().m_quad);

        hkQuadFloat32 cols[4];
        cols[0] = _mm_shuffle_ps(transform.getColumn<0>().m_quad, zw[0], _MM_SHUFFLE(3, 0, 1, 0));
        cols[1] = _mm_shuffle_ps(transform.getColumn<1>().m_quad, zw[1], _MM_SHUFFLE(3, 0, 1, 0));
        cols[2] = _mm_shuffle_ps(transform.getColumn<2>().m_quad, zw[2], _MM_SHUFFLE(3, 0, 1, 0));
        cols[3] = _mm_shuffle_ps(transform.getTranslation().m_quad, zw[3], _MM_SHUFFLE(3, 0, 1, 0));

        m_transform.getRotation().getColumn<1>() = cols[1];
        m_transform.getRotation().getColumn<0>() = cols[0];
        m_transform.getRotation().getColumn<2>() = cols[2];
        m_transform.getColumn(3) = cols[3];
    }
};


// src: PC_PDB_2019 0x141751e70
class hknpBodyQuality
{
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

// src: reasoned from the command stores (size, primary type, secondary type, body id)
struct hknpBodyCommand
{
    hknpBodyCommand(hknpBodyId bodyId, hkUint16 secondaryType)
    {
        m_sizePaddedTo16 = (sizeof(hknpBodyCommand) + 15) & ~15;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = secondaryType;
        m_bodyId = bodyId;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019 0x141751e70
class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hknpBodyCommand& command);
};


// src: PC_PDB_2019 0x141751e70
class hknpSimulationThreadContext
{
public:
    void execCommand(const hknpBodyCommand& command) const { m_commandWriter->exec(command); }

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
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange>*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkUint8 m_commandBlockStream[256]; // hkBlockStream<hkCommand>
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    hkUint8 m_currentGridEntryRange[32]; // hkBlockStreamBase::LinkedRange
    int m_currentGridEntryDebug;
};

static_assert(sizeof(hknpBody) == 144, "Body layout");
static_assert(sizeof(hknpMotion) == 128, "Motion layout");
static_assert(sizeof(hknpShape) == 48, "Shape layout");
static_assert(sizeof(hknpBodyQuality) == 16, "Quality layout");
static_assert(sizeof(hknpSimulationThreadContext) == 992, "Thread context layout");

class hknpMotionUtil
{
public:
    static void updateAllBodies(const hknpSimulationThreadContext* tl, const hknpBodyId* dynamicBodyIds,
                                int numDynamicBodyIds, hknpBody* __restrict allBodies, hknpMotion* __restrict allMotions,
                                const hknpBodyQuality* __restrict allQualities, const hknpSolverInfo& solverInfo,
                                const hkIntSpaceUtil& intSpaceUtil);

    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);
};

extern const hkVector4f hknpMotionUtil_piTo512; // hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne; // hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255; // hknpMotionUtil_max255
extern const hkIntVector g_intVectorConstants_8_0; // Maximum linear TIM distance

// src: PC_PDB_2019 0x141751e70
void hknpMotionUtil::updateAllBodies(const hknpSimulationThreadContext* tl, const hknpBodyId* dynamicBodyIds,
                                     int numDynamicBodyIds, hknpBody* __restrict allBodies, hknpMotion* __restrict allMotions,
                                     const hknpBodyQuality* __restrict allQualities, const hknpSolverInfo& solverInfo,
                                     const hkIntSpaceUtil& intSpaceUtil)
{
    const hknpBody* prefetchBody = allBodies;
    for (int i = 0; i < numDynamicBodyIds; i++)
    {
        hknpBody* bodies[1];
        const hknpMotion* motions[1];
        const hknpBodyQuality* qualities[1];
        const hknpShape* shapes[1];
        hkMath::prefetch128(&allMotions[prefetchBody->m_motionId]);
        // Prefetch the next body and keep its motion id available for the following iteration.
        const int nextIndex = i + 1;
        if (nextIndex < numDynamicBodyIds)
        {
            hkMath::prefetch128(&allBodies[int(dynamicBodyIds[nextIndex].value())]);
            prefetchBody = &allBodies[int(dynamicBodyIds[nextIndex].value())];
        }

        for (int lane = 0; lane < 1; ++lane)
        {
            // Q14: Keep the single-element arrays of the inlined _updateBodies<1>.
            bodies[lane] = &allBodies[int(dynamicBodyIds[i].value())];
            motions[lane] = &allMotions[int(bodies[lane]->m_motionId)];
            qualities[lane] = &allQualities[bodies[lane]->m_qualityId];
        }
        shapes[0] = bodies[0]->m_shape;
        if (shapes[0])
        {
            bodies[0]->m_flags &= ~0x3c00;
        }

        hknpBody& body = *bodies[0];
        const hknpMotion& motion = *motions[0];
        const hknpBodyQuality& quality = *qualities[0];
        const hknpMotion* const initialMotion = motions[0];
        hkMxVectorf<1> linVel, angVel;
        linVel.m_vec.v[0] = motions[0]->m_previousStepLinearVelocity;
        angVel.m_vec.v[0] = initialMotion->m_previousStepAngularVelocity;
        {
            hkVector4f angularDisplacement;
            angularDisplacement.setMul(angVel.getVector<0>(), solverInfo.m_deltaTime);
            hknpBody* const b = bodies[0];
            hkVector4f radius;
            radius.m_quad = _mm_castsi128_ps(
                _mm_cvtsi32_si128(b->m_radiusOfComCenteredBoundingSphere.getStorage() * 65536));

            hkMxRealf<1> velSqrdMx;
            velSqrdMx.m_real.r[0] = angularDisplacement.lengthSquared<3>();
            hkVector4f velSqrd;
            velSqrd.setZero();
            velSqrdMx.storePacked(velSqrd);
            velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
            hkVector4f inverseLength;
            inverseLength.setSqrtInverse(velSqrd);
            hkVector4f vel;
            vel.setMul(velSqrd, inverseLength);

            hkVector4f deltaDist;
            deltaDist.setMul(vel, radius);
            // Q14: Reuse the angular displacement for the encoded angle.
            hkVector4f& angle = angularDisplacement;
            angle.setMul(vel, hknpMotionUtil_piTo512);
            angle.add(hknpMotionUtil_nearlyOne);
            angle.setMin(angle, hknpMotionUtil_max255);
            hkIntVector angDeltaU8;
            angDeltaU8.setConvertF32toU32(angle);

            velSqrdMx.setDot<3>(linVel, linVel);
            velSqrd.setZero();
            velSqrdMx.storePacked(velSqrd);
            velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
            inverseLength.setSqrtInverse(velSqrd);
            vel.setMul(velSqrd, inverseLength);

            deltaDist.addMul(vel, solverInfo.m_deltaTime);
            deltaDist.mul(solverInfo.m_distanceToLinearTim);
            deltaDist.add(hknpMotionUtil_nearlyOne);
            hkIntVector deltaDistInt;
            deltaDistInt.setConvertF32toS32(deltaDist);
            // Clamp the encoded distance to the linear TIM range.
            hkIntVector minimum;
            minimum.setZero();
            deltaDistInt.setMaxS32(minimum, deltaDistInt);
            deltaDistInt.setMinS32(g_intVectorConstants_8_0, deltaDistInt);

            hkTransformf transforms[1];
            hkMxVectorf<1> massCenterInBodySpace;
            hkMxVectorf<1> centerShift;
            hkMxQuaternionf<1> motionToBody;
            hkMxQuaternionf<1> worldQmotion;

            hkMxVectorf<1> centerOfMass;
            worldQmotion.m_vec.v[0] = motions[0]->m_orientation.m_vec;
            centerOfMass.m_vec.v[0] = initialMotion->m_centerOfMassAndMassFactor;
            hkVector4f rotation;
            b->m_motionToBodyRotation.unpack(&rotation);
            motionToBody.m_vec.v[0] = rotation;
            const hkSimdFloat32 mcX = b->m_transform.getColumn<0>().getComponent<3>();
            motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            const hkSimdFloat32 mcY = b->m_transform.getColumn<1>().getComponent<3>();
            hkMxQuaternionf<1> worldQbody;
            worldQbody.setMulInverseQ(worldQmotion, motionToBody);
            const __m128 mcZ = _mm_shuffle_ps(b->m_transform.getColumn<2>().m_quad, b->m_transform.getColumn<2>().m_quad, 0xff);
            massCenterInBodySpace.m_vec.v[0].m_quad = _mm_movelh_ps(_mm_unpacklo_ps(mcX.m_real, mcY.m_real), _mm_unpacklo_ps(mcZ, mcZ));
            worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());
            hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
            transforms[0].getTranslation().setSub(centerOfMass.getVector<0>(), centerShift.getVector<0>());

            if (shapes[0])
            {
                // Q14: Write to the same batch lane as the active shape.
                bodies[0]->m_timAngle = angDeltaU8.getU8<0>();
                bodies[0]->setTransform(transforms[0], deltaDistInt.m_quad.m128i_u16[0]);
            }
        }
        const hknpShape* shape = shapes[0];
        if (shape)
        {
            hkAabb shapeAabb;
            shape->calcAabb(body.m_transform, shapeAabb);

            hkAabb sweptAabb;
            {
                hkVector4f linExpansion0;
                hkVector4f linExpansion1;
                hkSimdFloat32 anyDirectionExpansion;
                hkSimdFloat32 linearDirectionExpansion;
                hknpMotionUtil::calcSweepExpansion(&body, motion, solverInfo.m_collisionTolerance, solverInfo,
                                                   &linExpansion0, &linExpansion1, &anyDirectionExpansion,
                                                   &linearDirectionExpansion);

                hkSimdFloat32 maxContactDistance = (anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim;
                maxContactDistance.storeSaturateUint16(&body.m_maxContactDistance);

                if (!(quality.m_requestedFlags & 0x80) && (quality.m_requestedFlags & 0x20000) && body.m_timAngle > 18)
                {
                    hkSimdFloat32 lookAhead = hkSimdFloat32::fromFloat(body.m_transform.getTranslation()(3));
                    hkSimdFloat32 halfTolerance = solverInfo.m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                    lookAhead.setMax(lookAhead, halfTolerance);
                    // Replace the radial expansion with the look-ahead used for the predicted bounds.
                    anyDirectionExpansion = lookAhead;

                    hkAabb futureAabb;
                    hknpMotionUtil::calcFutureAabb(body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
                    sweptAabb.m_min.setMin(shapeAabb.m_min, futureAabb.m_min);
                    sweptAabb.m_max.setMax(shapeAabb.m_max, futureAabb.m_max);
                    sweptAabb.m_max.setAdd(sweptAabb.m_max, lookAhead);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, lookAhead);
                }
                else
                {
                    // Build a displacement box from zero and the two sweep endpoints.
                    hkVector4f upper;
                    upper.setZero();
                    sweptAabb.m_min = upper;
                    upper.setMax(upper, linExpansion0);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0);
                    upper.setMax(upper, linExpansion1);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1);
                    upper.setAdd(upper, anyDirectionExpansion);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansion);
                    sweptAabb.m_min.add(shapeAabb.m_min);
                    sweptAabb.m_max.setAdd(upper, shapeAabb.m_max);
                }
            }

            __declspec(align(16)) hkAabb16 newAabb16;
            intSpaceUtil.convertAabb(sweptAabb, newAabb16);
            // Q14: Reuse the X extent in the validity check and quantized comparison.
            const hkUint16& updatedMaxX = newAabb16.m_max[0];
            if (!(updatedMaxX > newAabb16.m_min[0] && newAabb16.m_max[1] > newAabb16.m_min[1] && newAabb16.m_max[2] > newAabb16.m_min[2]) && tl)
            {
                tl->execCommand(hknpBodyCommand(body.m_id, 0xc));
            }

            // Only flag a body if one of the six quantized extents has changed.
            const hkUint16& previousMinX = bodies[0]->m_aabb.m_min[0];
            if (hkUint16((body.m_aabb.m_max[0] - updatedMaxX) |
                         (body.m_aabb.m_max[1] - newAabb16.m_max[1]) |
                         (body.m_aabb.m_max[2] - newAabb16.m_max[2]) |
                         (newAabb16.m_min[0] - previousMinX) |
                         (newAabb16.m_min[1] - body.m_aabb.m_min[1]) |
                         (newAabb16.m_min[2] - body.m_aabb.m_min[2])))
            {
                __declspec(align(16)) hkAabb16 shapeAabb16;
                intSpaceUtil.convertAabb(shapeAabb, shapeAabb16);
                // Each high bit signals that the current shape crossed an old bound.
                hkUint32 diff = hkUint16(body.m_aabb.m_max[0] - shapeAabb16.m_max[0]) |
                      hkUint16(body.m_aabb.m_max[1] - shapeAabb16.m_max[1]) |
                      hkUint16(body.m_aabb.m_max[2] - shapeAabb16.m_max[2]) |
                      hkUint16(shapeAabb16.m_min[0] - body.m_aabb.m_min[0]) |
                      hkUint16(shapeAabb16.m_min[1] - body.m_aabb.m_min[1]) |
                      hkUint16(shapeAabb16.m_min[2] - body.m_aabb.m_min[2]);
                if (!(~diff & 0x8000) && tl)
                {
                    tl->execCommand(hknpBodyCommand(body.m_id, 0xe));
                }
                body.m_flags |= 0x1000;
                hkIntVector packedBounds;
                packedBounds.load<4>(reinterpret_cast<const hkUint32*>(&newAabb16));
                packedBounds.store<4>(reinterpret_cast<hkUint32*>(&body.m_aabb));
            }
        }
    }
}
}   // namespace ns_hknpMotionUtil_updateAllBodies
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141752740  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:74
namespace ns_hknpMotionUtil_updateCellIdx {
// src: PC_PDB_2019 0x141752740
// Havok/Physics/Internal/Dynamics/Motion/hknpMotionUtil.cpp: moves a motion to the space-splitter cell its
// center of mass is now in, re-registering it as active in the new cell and updating all attached bodies.




typedef unsigned char hknpCellIndex;



// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    enum FlagsEnum
    {
        IS_ACTIVE = 0x8,
        TEMP_REBUILD_COLLISION_CACHES = 0x1000
    };

    char m_pad[0x40];
    hknpCollisionFlags m_flags;                        // 0x40
    char m_pad2[0x20];
    hknpBodyId m_nextAttachedBodyId;        // 0x64
    char m_pad3[0x28];
};

// src: PC_PDB_2019 (hknpMotion, reduced)
class hknpMotion
{
public:
    const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    bool isActive() const { return m_solverId != 0 && m_solverId != 0x7fffffff; }

    hkVector4f m_centerOfMassAndMassFactor;     // 0x00
    char m_pad[0x18];
    hknpBodyId m_firstAttachedBodyId;           // 0x28
    unsigned int m_solverId;                    // 0x2c
    char m_pad2[0xe];
    hknpCellIndex m_cellIndex;                  // 0x3e
    unsigned char m_spaceSplitterWeight;        // 0x3f
    hkVector4f m_linearVelocity;                // 0x40
    hkVector4f m_angularVelocity;               // 0x50
    hkVector4f m_previousStepLinearVelocity;    // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};

// src: PC_PDB_2019 (hknpBodyManager, reduced)
class hknpBodyManager
{
public:
    char m_pad[0x10];
    hkArray<hknpBody> m_bodies;                         // 0x10
    char m_pad2[0x58];
    hkArray<hknpCellIndex> m_bodyIdToCellIndexMap;      // 0x78
};

// src: PC_PDB_2019 (hknpMotionManager, reduced)
class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    __forceinline void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hknpCellIndex newCellIndex)
    {
        if (newCellIndex != motion.m_cellIndex)
        {
            if (motion.isActive())
            {
                removeActiveMotion(motion, motionId);
                motion.m_cellIndex = newCellIndex;
                addActiveMotion(motion, motionId);
            }
            else
            {
                motion.m_cellIndex = newCellIndex;
            }

            const hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
            hknpBodyId bodyId = firstBodyId;
            hknpBodyManager* bodyManager = m_bodyManager;
            do
            {
                hknpBody& body = bodyManager->m_bodies[bodyId.value()];
                if (body.m_flags.get(hknpBody::IS_ACTIVE))
                {
                    bodyManager->m_bodyIdToCellIndexMap[bodyId.value()] = newCellIndex;
                }
                body.m_flags.orWith(hknpBody::TEMP_REBUILD_COLLISION_CACHES);
                bodyId = body.m_nextAttachedBodyId;
            } while (bodyId != firstBodyId);
        }
    }

    hknpBodyManager* m_bodyManager;     // 0x00
};

// src: PC_PDB_2019 (hknpDynamicSpaceSplitter)
class hknpDynamicSpaceSplitter;
// src: PC_PDB_2019 (hknpGridSpaceSplitter)
class hknpGridSpaceSplitter;

// src: PC_PDB_2019 (hknpSpaceSplitter, reduced)
class hknpSpaceSplitter
{
public:
    enum SpaceSplitterType
    {
        TYPE_SINGLE = 0,
        TYPE_DYNAMIC = 1,
        TYPE_GRID = 2
    };

    int getCellIdx(const hkVector4f& pos) const;

    char m_pad[0x18];
    SpaceSplitterType m_type;           // 0x18
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(const hkVector4f& pos, int* cellIdxOut) const;
};

__forceinline int hknpSpaceSplitter::getCellIdx(const hkVector4f& pos) const
{
    int cellIdx = 0;
    if (m_type != TYPE_SINGLE)
    {
        if (m_type == TYPE_DYNAMIC)
        {
            static_cast<const hknpDynamicSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
        else if (m_type == TYPE_GRID)
        {
            static_cast<const hknpGridSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
        }
    }
    return cellIdx;
}

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    char m_pad[0xd8];
    hknpMotionManager m_motionManager;      // 0x0d8
    char m_pad2[0x90];
    hknpSpaceSplitter* m_spaceSplitter;     // 0x170
};

// src: PC_PDB_2019 (hknpMotionUtil)
class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
};

void hknpMotionUtil::updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId)
{
    int cellIdx = world->m_spaceSplitter->getCellIdx(motion->getCenterOfMassInWorld());
    if (cellIdx != motion->m_cellIndex)
    {
        world->m_motionManager.updateCellIdx(*motion, motionId, hknpCellIndex(cellIdx));
    }
}
}   // namespace ns_hknpMotionUtil_updateCellIdx

// @f4 0x141752840  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:234
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpInternalMotionUtil_integrateBodyAndMotionfterSolverAfterSubStep {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x141752840
// hknpInternalMotionUtil::integrateBodyAndMotionfterSolverAfterSubStep: integrates a motion's position and orientation
// from the solver's summed velocities for one sub-step and rebuilds its body's transform and look-ahead (TIM) values.

extern const hkQuadReal hknpMotionUtil_piTo512;
extern const hkQuadReal hknpMotionUtil_nearlyOne;
extern const hkQuadReal hknpMotionUtil_max255;
extern const hkQuadUint g_intVectorConstants_8_0;   // largest TIM distance in every lane
extern const hkQuadReal hkIntVector_setConvertF32toS32_two31;   // 2^31 in every lane: hkIntVector::setConvertF32toS32's overflow limit
extern const hkQuadReal hkIntVector_setConvertF32toU32_two31;   // 2^31 in every lane: hkIntVector::setConvertF32toU32's overflow limit
extern const hkUint32 hkPackedUnitVector_m_offset_2[4];  // hkPackedUnitVector's offset
extern const hkQuadReal hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0;   // sign mask of y, z and w
extern const hkQuadReal hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1;   // sign mask of x, z and w

// Q14: hkIntVector::setConvertF32toS32, using the game's copy of its limit constant
__forceinline void setConvertF32toS32(hkIntVector& out, const hkVector4f& v)
{
    const __m128 overflow = _mm_cmpge_ps(v.m_quad, hkIntVector_setConvertF32toS32_two31);
    out.m_quad = _mm_xor_si128(_mm_cvttps_epi32(v.m_quad), _mm_castps_si128(overflow));
}

// Q14: hkIntVector::setConvertF32toU32, using the game's copy of its limit constant
__forceinline void setConvertF32toU32(hkIntVector& out, const hkVector4f& vIn)
{
    __m128 two32 = _mm_add_ps(hkIntVector_setConvertF32toU32_two31, hkIntVector_setConvertF32toU32_two31);
    const __m128 v = vIn.m_quad;
    __m128 overflow = _mm_cmpge_ps(v, hkIntVector_setConvertF32toU32_two31);
    __m128 overflow2 = _mm_cmpge_ps(v, two32);
    __m128 subval = _mm_and_ps(overflow, hkIntVector_setConvertF32toU32_two31);
    hkQuadUint addval = _mm_slli_epi32(_mm_castps_si128(overflow), 31);
    __m128 f = _mm_sub_ps(v, subval);
    f = _mm_max_ps(f, _mm_setzero_ps());
    hkQuadUint result = _mm_cvttps_epi32(f);
    result = _mm_add_epi32(result, addval);
    out.m_quad = _mm_or_si128(result, _mm_castps_si128(overflow2));
}

// Q14: hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation, using the game's copies of its sign masks
__forceinline void convertQuaternionToRotation(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);

    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1));
    tmp2 = _mm_mul_ps(tmp2, tmp3);

    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2));
    tmp4 = _mm_mul_ps(tmp4, tmp5);

    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);

    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);

    tmp2 = _mm_xor_ps(tmp2, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_xor_ps(tmp4, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);

    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2, 3, 0, 1));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);

    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2, 0, 3, 1));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

// Q14: hkPackedUnitVector<4>::unpack, using the game's copy of its offset constant
__forceinline void unpackUnitVector(const hkPackedUnitVector<4>& packed, hkVector4f* __restrict vecOut)
{
    hkIntVector zero; zero.setZero();
    hkIntVector iv16; iv16.loadNotAligned<2>((const hkUint32*)&packed);
    hkIntVector iv32; iv32.setCombineHead16To32(iv16, zero);
    hkIntVector packedOffset; packedOffset.load<4>(hkPackedUnitVector_m_offset_2);
    iv32.setAddU32(iv32, packedOffset);
    hkVector4f v; iv32.convertS32ToF32(v);
    vecOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
}

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;






class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    __forceinline void getVelocities(hkMxVector<1>& linVel, hkMxVector<1>& angVel) const
    {
        linVel.m_vec.v[0].load<4>(m_linearVelocity);
        angVel.m_vec.v[0].load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        angVel.m_vec.v[0].zeroComponent<3>();
    }

    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
};

class hknpInternalMotionUtil
{
public:
    static void integrateBodyAndMotionfterSolverAfterSubStep(hknpBody* body, const hknpShape* __restrict shape,
        hknpMotion* motion, const hknpSolverInfo* __restrict solverInfo, const hkSimdFloat32& sumVelFactor,
        const hknpSolverSumVelocity* solverSumVel);
};

// Q14: body and motion are plain pointers here (the PDB declares them __restrict): with __restrict the compiler moves the
// body reads above the motion stores, which the original does not do
void hknpInternalMotionUtil::integrateBodyAndMotionfterSolverAfterSubStep(hknpBody* body, const hknpShape* __restrict shape,
    hknpMotion* motion, const hknpSolverInfo* __restrict solverInfo, const hkSimdFloat32& sumVelFactor,
    const hknpSolverSumVelocity* solverSumVel)
{
    hkMxVector<1> linVel, angVel;
    const hknpSolverSumVelocity* const* pSumVel = &solverSumVel;
    (*pSumVel)->getVelocities(linVel, angVel);
    hkMxSinglef<1> factor; factor.setSimdReal(sumVelFactor);
    linVel.mul(factor);
    angVel.mul(factor);

    const hkSimdFloat32 deltaTime = solverInfo->m_deltaTime;
    hknpMotion* motions[1] = { motion };
    hkVector4f com = motion->m_centerOfMassAndMassFactor;

    // integrate the orientation and the position
    {
        hkQuaternionf dq; dq.m_vec = angVel.getVector<0>();
        hkMxSinglef<1> halfDt; halfDt.setSimdReal(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        dq.m_vec.mul(halfDt.getVector());
        dq.m_vec.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkMxQuaternionf<1> qIn; qIn.gatherWithOffset<16>((const void**)motions);
        hkQuaternionf q; q.m_vec = qIn.m_vec.v[0];
        q.setMul(q, dq);
        q.m_vec.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
        hkMxQuaternionf<1> qMx; qMx.m_vec.v[0] = q.m_vec;
        qMx.scatterWithOffset<16>((void**)motions);
        com.addMul(linVel.getVector<0>(), solverInfo->m_deltaTime);
        motion->m_centerOfMassAndMassFactor = com;
    }

    // angle and distance the body may travel in one step
    hkVector4f radius; radius.m_quad = _mm_castsi128_ps(_mm_cvtsi32_si128(body->m_radiusOfComCenteredBoundingSphere.getStorage() << 16));
    hkVector4f angVelDt; angVelDt.setMul(deltaTime, angVel.getVector<0>());
    hkMxVectorf<1> angVelDtMx; angVelDtMx.m_vec.v[0] = angVelDt;
    hkMxRealf<1> angLenSq; angVelDtMx.lengthSquared<3>(angLenSq);

    hkVector4f angle;
    {
        hkVector4f z; z.m_quad = _mm_move_ss(_mm_setzero_ps(), angLenSq.getReal<0>().m_real);
        z.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f inv; inv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(z);
        angle.setMul(z, inv);
    }

    hkVector4f angularDistance; angularDistance.setMul(angle, radius);

    const hkSimdFloat32 linLenSq = linVel.getVector<0>().lengthSquared<3>();
    hkVector4f timAngleF; timAngleF.setMul(angle, (const hkVector4f&)hknpMotionUtil_piTo512);
    timAngleF.add((const hkVector4f&)hknpMotionUtil_nearlyOne);
    timAngleF.setMin(timAngleF, (const hkVector4f&)hknpMotionUtil_max255);
    hkIntVector timAngle; setConvertF32toU32(timAngle, timAngleF);

    hkVector4f linLen; linLen.m_quad = _mm_move_ss(_mm_setzero_ps(), linLenSq.m_real);
    linLen.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f linLenInv; linLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(linLen);
    linLen.mul(linLenInv);

    hkVector4f timDistanceF; timDistanceF.setMul(linLen, deltaTime);
    timDistanceF.add(angularDistance);
    timDistanceF.mul(solverInfo->m_distanceToLinearTim);
    timDistanceF.add((const hkVector4f&)hknpMotionUtil_nearlyOne);
    hkIntVector timDistance; setConvertF32toS32(timDistance, timDistanceF);
    hkIntVector zero; zero.m_quad = _mm_setzero_si128();
    timDistance.setMaxS32(zero, timDistance);
    timDistance.setMinS32((const hkIntVector&)g_intVectorConstants_8_0, timDistance);

    // body transform from the motion
    hkMxQuaternionf<1> motionOrientMx; motionOrientMx.gatherWithOffset<16>((const void**)motions);
    hkQuaternionf motionOrient; motionOrient.m_vec = motionOrientMx.m_vec.v[0];
    hkQuaternionf motionToBody; unpackUnitVector(body->m_motionToBodyRotation, &motionToBody.m_vec);
    motionToBody.m_vec.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkQuaternionf orientation;
    {
        hkVector4f q1Real; q1Real.setBroadcast<3>(motionToBody.m_vec);
        hkVector4f q0Real; q0Real.setBroadcast<3>(motionOrient.m_vec);
        hkVector4f v;
        v.setCross(motionToBody.m_vec, motionOrient.m_vec);
        v.subMul(q0Real, motionToBody.m_vec);
        v.addMul(q1Real, motionOrient.m_vec);
        hkSimdFloat32 w = motionToBody.m_vec.dot<4>(motionOrient.m_vec);
        v.setComponent<3>(w);
        orientation.m_vec = v;
    }
    const void* bodyBases[1] = { body };
    hkMxVectorf<1> massCenterInBodySpace;
    enum { transformOffset = offsetof(hknpBody, m_transform) };
    hkMxVectorUtil::gather3WComponents<1, transformOffset>(bodyBases, massCenterInBodySpace);
    hkRotationf rotation; convertQuaternionToRotation(orientation, rotation);
    hkVector4f comOffset; comOffset._setRotatedDir(rotation, massCenterInBodySpace.getVector<0>());
    hkVector4f translation; translation.setSub(com, comOffset);

    if (body->m_shape)
    {
        body->m_timAngle = hkUint8(timAngle.getU32(0));
        hkVector4f c1 = rotation.getColumn<1>(); c1.setW(body->m_transform.getRotation().getColumn<1>());
        hkVector4f c2 = rotation.getColumn<2>(); c2.setW(body->m_transform.getRotation().getColumn<2>());
        body->m_maxTimDistance = hkUint16(timDistance.getU32(0));
        hkVector4f c3 = translation; c3.setW(body->m_transform.getTranslation());
        hkVector4f c0 = rotation.getColumn(0); c0.setW(body->m_transform.getRotation().getColumn<0>());
        body->m_transform.setColumn<0>(c0);
        body->m_transform.setColumn<1>(c1);
        body->m_transform.setColumn<2>(c2);
        body->m_transform.setColumn<3>(c3);
    }
}
}   // namespace ns_hknpInternalMotionUtil_integrateBodyAndMotionfterSolverAfterSubStep
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141752d60  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:43
struct SolverVelocity
{
    __m128 unk00;
    __m128 unk10;
};

// src: PC_PDB_2019 0x141752d60
void zeroSolverVelocities(SolverVelocity* solverVelsOut, SolverVelocity* solverSumVelsOut, int numPadding)
{
    SolverVelocity* vel = solverVelsOut;
    SolverVelocity* sum = solverSumVelsOut;
    for (int i = 0; i < numPadding; ++i)
    {
        (&vel->unk10)[-1] = _mm_setzero_ps();
        (&vel->unk10)[0] = _mm_setzero_ps();
        (&sum->unk10)[-1] = _mm_setzero_ps();
        (&sum->unk10)[0] = _mm_setzero_ps();
        ++vel;
        ++sum;
    }
}

// @f4 0x141752db0  Havok/physics/internal/dynamics/motion/hknpInternalMotionUtil.inl:66
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpInternalMotionUtilFunctions_calcMxAngDeltaU8_1_hknpMotionUtil {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, so the prelude's declarations are named by placeholder.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

// hknpMotionUtil.cpp's file-scope constants for this unit: piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f hknpMotionUtil_piTo512;	// hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne;	// hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255;	// hknpMotionUtil_max255


class hknpBody
{
public:
	hkUint8 m_pad00[0x7c];
	hkHalf m_radiusOfComPositionChange;
};

namespace hknpInternalMotionUtilFunctions
{
	template <int M>
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<M>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut);

	// src: PC_PDB_2019 0x141752db0
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	template <>
	void calcMxAngDeltaU8<1>(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComPositionChange);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->setMul(angVel, hkSimdFloat32::convert(radius.m_quad));

		angVel.mul(hknpMotionUtil_piTo512);
		angVel.add(hknpMotionUtil_nearlyOne);
		angVel.setMin(angVel, hknpMotionUtil_max255);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}
}   // namespace ns_hknpInternalMotionUtilFunctions_calcMxAngDeltaU8_1_hknpMotionUtil
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141752eb0  Havok/physics/internal/dynamics/motion/hknpInternalMotionUtil.inl:17
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpInternalMotionUtil_integrateMotionTransform_1 {
extern "C" {
extern const __m128 g_vectorfConstants_2[];
}
#define g_vectorfConstants g_vectorfConstants_2


class hknpInternalMotionUtil {
public:
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linVel,
        hkMxVector<N>& angVel,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& massCenterOut,
        hknpMotion* __restrict* motionsInOut);
};

// src: PC_PDB_2019 0x141752eb0
template <>
void hknpInternalMotionUtil::_integrateMotionTransform<1>(
    hkMxVector<1>& linVel,
    hkMxVector<1>& angVel,
    const hkSimdFloat32& deltaTime,
    hkMxVector<1>& massCenterOut,
    hknpMotion* __restrict* motionsInOut) {
    enum {
        kMassCenterOffset = 0,
        kOrientationOffset = 16
    };

    hkSimdFloat32 halfDeltaTime = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkMxQuaternion<1> dq;
    dq.setMul(angVel, hkMxSinglef<1>(halfDeltaTime));

    hkMxSinglef<1> h;
    h.setConstant<HK_QUADREAL_1>();
    dq.setW(h);

    hkMxQuaternion<1> orientation;
    orientation.gatherWithOffset<kOrientationOffset>((const void**)motionsInOut);
    orientation.setMulQ(orientation, dq);
    orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    massCenterOut.gatherWithOffset<kMassCenterOffset>((const void**)motionsInOut);
    massCenterOut.addMul(linVel, hkMxSinglef<1>(deltaTime));

    orientation.scatterWithOffset<kOrientationOffset>((void**)motionsInOut);
    massCenterOut.scatterWithOffset<kMassCenterOffset>((void**)motionsInOut);
}
}   // namespace ns_hknpInternalMotionUtil_integrateMotionTransform_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141753b90  Havok/common/base/math/vector/mx/hkmxquaternionf.inl:67
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


// src: PC_PDB_2019 0x141753b90
void hkMxQuaternionf_Implementation_setMulQH_1(hkMxQuaternionf<1>* self, const hkMxQuaternionf<1>& p, const hkMxQuaternionf<1>& q)
{
    self->setMulQ(p, q);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141753d10  Havok/physics/internal/dynamics/motion/hknpInternalMotionUtil.inl:113
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpInternalMotionUtilFunctions2_updateBodyTransforms_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 0x141753d10
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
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

    // Preserve the packed center of mass when updating the world transform.
    __forceinline void setTransform(const hkTransformf& transform, hkUint16 distance)
    {
        const hkTransformf previous = m_transform;
        __m128 zw[4];
        // Q14: Statement order, mixed previous/m_transform reads, and getTranslation/getColumn(3) preserve the scheduler's exact instruction order and alias sets.
        zw[1] = _mm_unpackhi_ps(transform.getColumn<1>().m_quad, previous.getColumn(1).m_quad);
        zw[2] = _mm_unpackhi_ps(transform.getColumn<2>().m_quad, previous.getColumn(2).m_quad);
        m_maxTimDistance = distance;
        zw[3] = _mm_unpackhi_ps(transform.getTranslation().m_quad, m_transform.getTranslation().m_quad);
        zw[0] = _mm_unpackhi_ps(transform.getColumn<0>().m_quad, m_transform.getColumn(0).m_quad);
        __m128 cols[4];
        cols[0] = _mm_shuffle_ps(transform.getColumn<0>().m_quad, zw[0], _MM_SHUFFLE(3, 0, 1, 0));
        cols[2] = _mm_shuffle_ps(transform.getColumn<2>().m_quad, zw[2], _MM_SHUFFLE(3, 0, 1, 0));
        cols[3] = _mm_shuffle_ps(transform.getTranslation().m_quad, zw[3], _MM_SHUFFLE(3, 0, 1, 0));
        cols[1] = _mm_shuffle_ps(transform.getColumn<1>().m_quad, zw[1], _MM_SHUFFLE(3, 0, 1, 0));
        // Q14: Store column 1 through a local pointer so the scheduler orders the column 1 write before columns 0, 2, and 3.
        __m128* pC1 = &m_transform.getColumn(1).m_quad;
        *pC1 = cols[1];
        m_transform.getColumn(0).m_quad = cols[0];
        m_transform.getColumn(2).m_quad = cols[2];
        m_transform.getColumn(3).m_quad = cols[3];
    }
};


struct hknpInternalMotionUtilFunctions2
{
    template <int M>
    static void updateBodyTransforms(const hknpSolverInfo* __restrict solverInfo, hknpBody* __restrict* const body,
                                     const hknpShape* __restrict* const shapes, const hknpMotion* __restrict* const motions,
                                     const hkMxVector<M>& linVel, const hkMxVector<M>& angVel);
};

// src: PC_PDB_2019 0x141753d10
extern const hkUint32 hkPackedUnitVector_m_offset_2[4]; // Packed unit vector bias.
extern const hkVector4f hknpMotionUtil_piTo512; // hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne; // hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255; // hknpMotionUtil_max255
extern const hkIntVector g_intVectorConstants_8_0; // Maximum encoded linear distance.

// src: PC_PDB_2019 0x141753d10
template <>
void hknpInternalMotionUtilFunctions2::updateBodyTransforms<1>(
    const hknpSolverInfo* __restrict solverInfo, hknpBody* __restrict* const body,
    const hknpShape* __restrict* const shapes, const hknpMotion* __restrict* const motions,
    const hkMxVector<1>& linVel, const hkMxVector<1>& angVel)
{
    hkVector4f angularDisplacement;
    angularDisplacement.setMul(angVel.getVector<0>(), solverInfo->m_deltaTime);
    hknpBody* const b = body[0];
    hkVector4f radius;
    radius.m_quad = _mm_castsi128_ps(
        _mm_cvtsi32_si128(b->m_radiusOfComCenteredBoundingSphere.getStorage() * 65536));

    hkMxRealf<1> velSqrdMx;
    velSqrdMx.m_real.r[0] = angularDisplacement.lengthSquared<3>();
    hkVector4f velSqrd;
    velSqrd.setZero();
    velSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f velInv;
    velInv.setSqrtInverse(velSqrd);
    hkVector4f vel;
    vel.setMul(velSqrd, velInv);

    hkVector4f deltaDist;
    deltaDist.setMul(vel, radius);
    hkVector4f angle;
    angle.setMul(vel, hknpMotionUtil_piTo512);
    angle.add(hknpMotionUtil_nearlyOne);
    angle.setMin(angle, hknpMotionUtil_max255);
    hkIntVector angDeltaU8;
    angDeltaU8.setConvertF32toU32(angle);

    velSqrdMx.m_real.r[0] = linVel.getVector<0>().lengthSquared<3>();
    velSqrd.setZero();
    velSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    velInv.setSqrtInverse(velSqrd);
    vel.setMul(velSqrd, velInv);

    deltaDist.addMul(vel, solverInfo->m_deltaTime);
    deltaDist.mul(solverInfo->m_distanceToLinearTim);
    deltaDist.add(hknpMotionUtil_nearlyOne);
    hkIntVector distanceInt;
    distanceInt.setConvertF32toS32(deltaDist);
    __m128i negative = _mm_cmpgt_epi32(_mm_setzero_si128(), distanceInt.m_quad);
    __m128i nonnegative = _mm_or_si128(_mm_and_si128(negative, _mm_setzero_si128()), _mm_andnot_si128(negative, distanceInt.m_quad));
    __m128i overflow = _mm_cmpgt_epi32(nonnegative, g_intVectorConstants_8_0.m_quad);
    hkIntVector deltaDistInt;
    deltaDistInt.m_quad = _mm_or_si128(_mm_andnot_si128(overflow, nonnegative), _mm_and_si128(overflow, g_intVectorConstants_8_0.m_quad));

    hkTransformf transforms[1];
    hkMxVectorf<1> massCenterInBodySpace;
    hkMxVectorf<1> centerShift;
    hkMxQuaternionf<1> motionToBody;
    hkMxQuaternionf<1> worldQmotion;

    hkMxVectorf<1> centerOfMass;
    worldQmotion.m_vec.v[0] = motions[0]->m_orientation.m_vec;
    centerOfMass.m_vec.v[0] = motions[0]->m_centerOfMassAndMassFactor;
    // Decode four biased 16-bit components using the motion unit's packed-vector bias.
    hkIntVector zero, packed, components, bias;
    zero.setZero();
    packed.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(&b->m_motionToBodyRotation));
    components.setCombineHead16To32(packed, zero);
    bias.load<4>(hkPackedUnitVector_m_offset_2);
    components.setAddU32(components, bias);
    hkVector4f unpacked;
    components.convertS32ToF32(unpacked);
    motionToBody.m_vec.v[0].setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), unpacked);
    const hkSimdFloat32 mcX = b->m_transform.getColumn<0>().getComponent<3>();
    motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 mcY = b->m_transform.getColumn<1>().getComponent<3>();
    hkMxQuaternionf<1> worldQbody;
    worldQbody.setMulInverseQ(worldQmotion, motionToBody);
    const __m128 mcZ = _mm_shuffle_ps(b->m_transform.getColumn<2>().m_quad, b->m_transform.getColumn<2>().m_quad, 0xff);
    massCenterInBodySpace.m_vec.v[0].m_quad = _mm_movelh_ps(_mm_unpacklo_ps(mcX.m_real, mcY.m_real), _mm_unpacklo_ps(mcZ, mcZ));
    worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());
    hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
    transforms[0].getTranslation().setSub(centerOfMass.getVector<0>(), centerShift.getVector<0>());

    if (shapes[0])
    {
        b->m_timAngle = angDeltaU8.getU8<0>();
        b->setTransform(transforms[0], deltaDistInt.m_quad.m128i_u16[0]);
    }
}
}   // namespace ns_hknpInternalMotionUtilFunctions2_updateBodyTransforms_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141754140  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpSolverSumVelocity_setSize {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x141754140 (void hkArrayBase<class hknpSolverSumVelocity>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hknpSolverSumVelocity
{
    uint8_t unknown000[0x20];
};




struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpSolverSumVelocity>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpSolverSumVelocity_setSize

// @f4 0x1417541a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpSolverVelocity_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417541a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpSolverVelocity_setSize

// @f4 0x141754200  Havok/physics/physics/dynamics/motion/hknpMotionUtil.inl:68
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionUtil_sweepBodyAndCalcAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS



class hknpBodyQuality
{
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
};

class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
        const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
        hkVector4f* expandLin0, hkVector4f* __restrict expandLin1,
        hkSimdFloat32* anyDirectionExpansion, hkSimdFloat32* linearDirectionExpansion);
    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
        const hkSimdFloat32& deltaTime, hkAabb* aabbOut);
    static void _sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape, const hknpMotion& motion,
        const hknpBodyQuality& quality, const hkSimdFloat32& collisionTolerance,
        const hknpSolverInfo& solverInfo, const hkAabb& shapeAabb, hkAabb* aabbOut);
};

// src: PC_PDB_2019 0x141754200
void hknpMotionUtil::_sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape, const hknpMotion& motion,
    const hknpBodyQuality& quality, const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
    const hkAabb& shapeAabb, hkAabb* aabbOut)
{
    hkVector4f expandLin1;
    hkSimdFloat32 linearDirectionExpansion;
    hkSimdFloat32 anyDirectionExpansion;
    // Q14: expandLin0 lives in its own block and is copied out (the game's frame gives its slot to futureAabb below);
    // without the block the frame grows by 0x10 and the circle branch is scheduled differently.
    hkVector4f motionStart;
    {
        hkVector4f expandLin0;
        calcSweepExpansion(body, motion, collisionTolerance, solverInfo, &expandLin0, &expandLin1,
            &anyDirectionExpansion, &linearDirectionExpansion);

        motionStart = expandLin0;
    }
    const hkUint32 flags = quality.m_requestedFlags;
    ((anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim).storeSaturateUint16(&body->m_maxContactDistance);

    // The sphere bound (flag 0x80) is written and then replaced by the swept bound below, as the game does.
    hkVector4f lower;
    if (flags & 0x80)
    {
        const hkSimdFloat32 radius = motionStart.length<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkVector4f center;
        center.setMul(motionStart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        hkVector4f upper;
        hkVector4f minimum;
        minimum.setSub(center, radius);
        upper.setAdd(center, radius);
        upper.setMax(upper, expandLin1);
        minimum.setMin(minimum, expandLin1);
        hkVector4f expansion;
        expansion.setAll(anyDirectionExpansion);
        upper.add(expansion);
        minimum.sub(expansion);
        upper.add(shapeAabb.m_max);
        minimum.add(shapeAabb.m_min);
        aabbOut->m_max = upper;
        aabbOut->m_min = minimum;
    }
    else if ((flags & 0x20000) && body->m_timAngle > 0x12)
    {
        hkSimdFloat32 maxContactDistance;
        maxContactDistance.load<1>(&body->m_transform.getTranslation()(3));
        maxContactDistance.setMax(maxContactDistance,
            collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        hkAabb futureAabb;
        calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
        hkVector4f upper;
        upper.setMax(shapeAabb.m_max, futureAabb.m_max);
        hkVector4f expansion;
        expansion.setAll(maxContactDistance);
        upper.add(expansion);
        aabbOut->m_max = upper;
        hkVector4f minimum;
        minimum.setMin(shapeAabb.m_min, futureAabb.m_min);
        minimum.setSub(minimum, maxContactDistance);
        aabbOut->m_min = minimum;
        return;
    }
    {
        hkVector4f upper;
        upper.setZero();
        lower = upper;
        lower.setMin(lower, motionStart);
        upper.setMax(upper, motionStart);
        lower.setMin(lower, expandLin1);
        upper.setMax(upper, expandLin1);
        hkVector4f expansion;
        expansion.setAll(anyDirectionExpansion);
        upper.add(expansion);
        upper.add(shapeAabb.m_max);
        lower.sub(expansion);
        aabbOut->m_max = upper;
        lower.add(shapeAabb.m_min);
    }

    aabbOut->m_min = lower;
}
}   // namespace ns_hknpMotionUtil_sweepBodyAndCalcAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417548c0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.inl:22
// src: PC_PDB_2019 0x1417548c0
class hkVector4f;

// src: RTTI
class hknpSpaceSplitter
{
public:
    int getCellIdx(hkVector4f const& pos) const;

    char pad00[0x18];
    unsigned int m_type;
};

// src: PC_PDB_2019 0x1417779c0
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x1417779c0
};

// src: PC_PDB_2019 0x141777810
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x141777810
};

// src: PC_PDB_2019 0x1417548c0
int hknpSpaceSplitter::getCellIdx(hkVector4f const& pos) const
{
    int res = 0;
    if (m_type == 0)
    {
        // A single cell: every position maps to cell zero.
        res = 0;
    }
    else if (m_type == 1)
    {
        static_cast<hknpDynamicSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    else if (m_type == 2)
    {
        static_cast<hknpGridSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    return res;
}

// @f4 0x141754b10  Havok/common/base/math/vector/mx/hkmxquaternionf.inl:73
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


// src: PC_PDB_2019 0x141754b10
void hkMxQuaternionf_1_setMulQ(hkMxQuaternionf<1>* self, const hkMxQuaternionf<1>& p, const hkMxQuaternionf<1>& q)
{
    self->setMulQ(p, q);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141754bc0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141754bc0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_setSize

// @f4 0x141754c20  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hknpSolverVelocity { float v[8]; };

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void reserve(int n)
	{
		const int capacity = getCapacity();
		if (capacity < n) {
			const int cap2 = 2 * capacity;
			const int newSize = (n < cap2) ? cap2 : n;
			hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
		}
	}
	void setSize(int size);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141754c20
template <>
void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::setSize(int size)
{
	reserve(size);
	m_size = size;
}
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_setSize

// @f4 0x141754d50  Havok/physics/physics/dynamics/motion/hknpMotionManager.inl:88
namespace ns_hknpMotionManager_updateCellIdx {
// Havok: moves a motion to another grid cell, re-registering it if it is active and marking its attached bodies.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

// src: Havok (class name)



// src: Havok (class name)
class hknpBody {
public:
    enum FlagsEnum {
        IS_ACTIVE = 1 << 3  // src: Havok
    };

    hkBool32 isActive() const { return m_flags & IS_ACTIVE; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    hkUint32 m_flags;  // src: Havok
    uint32_t m_collisionFilterInfo;
    uint64_t m_shape;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t m_id_m_value;
    hknpBodyId m_nextAttachedBodyId;  // src: reasoned name
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation_m_vec;
    uint64_t m_userData;
};

// src: Havok (class name)
class hknpBodyManager {
public:
    uint64_t m_world;
    uint64_t m_motionManager;
    hkArray<hknpBody> m_bodies;  // src: reasoned name
    uint64_t unk20;
    uint64_t m_previousAabbs_m_data;
    uint64_t unk30;
    uint64_t m_bodyNames_m_data;
    uint64_t unk40;
    uint64_t m_propertyMap_m_elem;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t m_activeBodyIds_m_data;
    uint64_t unk70;
    hkArray<hkUint8> m_bodyCellIndices;  // src: reasoned name
};


// src: PC_PDB_2019 (class name)
class hknpMotion {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_inverseInertia;
    hknpBodyId m_firstAttachedBodyId;  // src: reasoned name
    hkUint32 m_solverId;               // src: reasoned name
    uint64_t unk30;
    uint32_t unk38;
    uint16_t m_maxRotationToPreventTunneling_m_value;
    hkUint8 m_cellIndex;  // src: reasoned name
    hkUint8 unk3F;
};

// src: PC_PDB_2019 (class name)
class hknpMotionManager {
public:
    // src: PC_PDB_2019 0x14175fd10
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    // src: PC_PDB_2019 0x14175fd80
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex);

    hknpBodyManager* m_bodyManager;  // src: reasoned name
};

// src: PC_PDB_2019 0x141754d50
void hknpMotionManager::updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex)
{
    if (newCellIndex != motion.m_cellIndex) {
        if (motion.m_solverId != 0 && motion.m_solverId != 0x7fffffff) {
            removeActiveMotion(motion, motionId);
            motion.m_cellIndex = newCellIndex;
            addActiveMotion(motion, motionId);
        } else {
            motion.m_cellIndex = newCellIndex;
        }

        hknpBodyManager* bodyManager = m_bodyManager;
        hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
        hknpBodyId bodyId = firstBodyId;
        do {
            hknpBody& body = bodyManager->m_bodies[bodyId.value()];
            if (body.isActive()) {
                bodyManager->m_bodyCellIndices[bodyId.value()] = newCellIndex;
            }
            body.m_flags |= 0x1000;
            bodyId = body.m_nextAttachedBodyId;
        } while (bodyId.value() != firstBodyId.value());
    }
}
}   // namespace ns_hknpMotionManager_updateCellIdx
