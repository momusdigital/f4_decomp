#include "hkAabb16.h"
// Q14: Use the constructor switches for direct vector and quaternion member copies.
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hknpCollisionTypes.h"
#include "shared/hknpDeactivationState.h"
#include "types/hkBlockStreamCommandWriter.h"

struct hknpSimulationContext;
struct hknpSolverData;
struct hknpSolverStep;
extern const hkIntVector g_intVectorConstants_8_0;
extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;

extern const hkUint32 hkPackedUnitVector_m_offset_2[4];

// Our names for the aligned local and the four bounds helpers.
struct __declspec(align(16)) AlignedAabb16 : public hkAabb16
{
};

static inline void aabb16Copy(hkAabb16& dst, const hkAabb16& src)
{
    hkIntVector v; v.load<4>((const hkUint32*)&src);
    v.store<4>((hkUint32*)&dst);
}
static inline hkBool32 isValid(const hkAabb16& a)
{
    return a.m_max[0] > a.m_min[0] && a.m_max[1] > a.m_min[1] && a.m_max[2] > a.m_min[2];
}
static inline hkBool32 isEqual(const hkAabb16& a, const hkAabb16& other)
{
    hkUint16 diff = hkUint16((other.m_min[0] - a.m_min[0]) | (other.m_min[1] - a.m_min[1]) | (other.m_min[2] - a.m_min[2]) |
                             (a.m_max[0] - other.m_max[0]) | (a.m_max[1] - other.m_max[1]) | (a.m_max[2] - other.m_max[2]));
    return diff == 0;
}
static inline hkBool32 aabb16Contains(const hkAabb16& a, const hkAabb16& other)
{
    hkUint32 diff = hkUint16(other.m_min[0] - a.m_min[0]) | hkUint16(other.m_min[1] - a.m_min[1]) | hkUint16(other.m_min[2] - a.m_min[2]) |
                    hkUint16(a.m_max[0] - other.m_max[0]) | hkUint16(a.m_max[1] - other.m_max[1]) | hkUint16(a.m_max[2] - other.m_max[2]);
    return ~diff & 0x8000;
}

// Havok 2014.1 layout: (class, members and size)
class hkIntSpaceUtil
{
public:
    void transformPositionIntoIntSpace(hkVector4fParameter position, hkIntVector& result) const
    {
        // Q14: Copy the low offset before adding the position.
        hkVector4f scaled = m_bitOffsetLow; scaled.add(position);
        scaled.mul(m_bitScale);
        scaled.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
        result.setConvertF32toS32(scaled);
    }

    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        // Q14: Set zero and the 32767 quad before scale.load<4>. Apply both lower clamps first.
        hkVector4f zero; zero.setZero();
        hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;
        hkVector4f scale; scale.load<4>(m_bitScale.m_quad.m128_f32);
        hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(scale);
        ma.mul(scale);

        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi; imi.setConvertF32toS32(mi);
        hkIntVector ima; ima.setConvertF32toS32(ma);
        // Q14: Pack directly into the aligned output.
        reinterpret_cast<hkIntVector&>(aabbOut).setConvertU32ToU16(imi, ima);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 hknpSolverVelocity
class hknpSolverVelocity
{
public:
    void getLinearVelocity(hkVector4f& out) const
    {
        out.load<4>(m_linearVelocity);
    }
    void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};

// src: PC_PDB_2019 hknpSolverSumVelocity
class hknpSolverSumVelocity
{
public:
    void getLinearVelocity(hkVector4f& out) const
    {
        out.load<4>(m_linearVelocity);
    }
    void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;
};


// src: PC_PDB_2019 hknpSpaceSplitter
class hknpSpaceSplitter : public hkBaseObject
{
public:
    // Our labels for the three dispatch cases.
    enum SpaceSplitterType
    {
        TYPE_SINGLE = 0,
        TYPE_DYNAMIC = 1,
        TYPE_GRID = 2
    };

    void getCellIdx(const hkVector4f& pos, int* cellIdxOut) const;
    // Q14: Our overload returns the index by value.
    int getCellIdx(const hkVector4f& pos) const
    {
        int cellIdx;
        getCellIdx(pos, &cellIdx);
        return cellIdx;
    }

    struct Link;
    hkArray<Link> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned> m_type;
    hkPadSpu<int> m_numGridCells;
    hkPadSpu<int> m_numLinks;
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

inline void hknpSpaceSplitter::getCellIdx(const hkVector4f& pos, int* cellIdxOut) const
{
    int t = m_type;
    *cellIdxOut = 0;
    if (t == TYPE_SINGLE)
    {
        *cellIdxOut = 0;
    }
    else if (t == TYPE_DYNAMIC)
    {
        static_cast<const hknpDynamicSpaceSplitter*>(this)->getCellIdxImpl(pos, cellIdxOut);
    }
    else if (t == TYPE_GRID)
    {
        static_cast<const hknpGridSpaceSplitter*>(this)->getCellIdxImpl(pos, cellIdxOut);
    }
}

// src: PC_PDB_2019 hknpSpaceSplitterData
struct hknpSpaceSplitterData
{
    struct Int64Vector4
    {
        hkInt64 m_values[4];
    };

    Int64Vector4 m_cellCenter[16];
};

// src: PC_PDB_2019 hknpSolverStepInfo (prefix through m_qualities)
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkBlockStreamAllocator*> m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
    hkPadSpu<const hknpSpaceSplitter*> m_spaceSplitter;
    hkPadSpu<const hkIntSpaceUtil*> m_intSpaceUtil;
    hkPadSpu<hknpIdxRange*> m_motionGridEntriesStart;
    hkPadSpu<hknpBody*> m_bodies;
    hkPadSpu<hknpMotion*> m_motions;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
};

// The command payloads follow the stores. The three derived class names are ours.
// The header gives the padded stream size, even for the smaller stack records.
class hkCommand
{
public:
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits, m_primaryType;
    hkUint16 m_secondaryType;
    hkCommand(hkUint16 size, hkUint8 primary, hkUint16 secondary)
        : m_sizePaddedTo16(size), m_filterBits(0), m_primaryType(primary),
          m_secondaryType(secondary) {}
};

struct hknpBodyCommand : hkCommand
{
    hknpBodyId m_bodyId;
    hknpBodyCommand(hknpBodyId id, hkUint16 type, hkUint16 size = 16)
        : hkCommand(size, 3, type), m_bodyId(id) {}
};

struct hknpLinearVelocityClippedCommand : hknpBodyCommand
{
    hkVector4f m_stolenVelocity;
    hknpLinearVelocityClippedCommand(hknpBodyId id, hkVector4fParameter velocity)
        : hknpBodyCommand(id, 0xd, sizeof(*this)), m_stolenVelocity(velocity) {}
};

struct hknpCellIndexModifiedCommand : hkCommand
{
    hknpBodyId m_bodyId;
    hkUint8 m_oldCellIndex;
    hkUint8 m_newCellIndex;
    hknpCellIndexModifiedCommand(hknpBodyId id, hkUint8 prev, hkUint8 next)
        : hkCommand(sizeof(*this), 2, 0), m_bodyId(id), m_oldCellIndex(prev), m_newCellIndex(next) {}
};


class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);
};

extern const hkVector4f hknpMotionUtil_piTo512_hknpSolverIntegrator;
extern const hkVector4f hknpMotionUtil_nearlyOne_hknpSolverIntegrator;
extern const hkVector4f hknpMotionUtil_max255_hknpSolverIntegrator;

inline void hknpSolverIntegrator_stabilize(hkVector4f& linVel, hkSimdFloat32Parameter linVelSqrd,
                                           const hknpMotionProperties& mp, const hknpSolverInfo& solverInfo)
{
    hkSimdFloat32 invLen = linVelSqrd.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 reduction = hkSimdFloat32::fromFloat(mp.m_solverStabilizationSpeedReduction) * solverInfo.m_subStepDeltaTime;
    hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(mp.m_solverStabilizationSpeedThreshold);
    hkSimdFloat32 len = invLen * linVelSqrd;
    hkSimdFloat32 reduced; reduced.setMin(reduction, len);
    hkVector4f direction; direction.setMul(invLen, linVel);
    hkVector4f slowVel; slowVel.setMul(len - reduced, direction);
    linVel.setSelect(threshold.less(len), linVel, slowVel);
}

// Free version of the inlined execCommand.
static inline void execCommand(const hknpSimulationThreadContext* tl, const hkCommand& command)
{
    tl->m_commandWriter->exec(command);
}

// Our name for the sweep helper. The two motion utility calls have separate output buffers.
static __forceinline void _sweepBodyAndCalcAabb(hknpBody *__restrict body, const hknpShape *shape,
                                                const hknpMotion *motion, const hknpBodyQuality &quality,
                                                const hknpSolverInfo *info, const hkSimdFloat32 &tolerance,
                                                const hkAabb &shapeAabb, hkAabb &newAabb) {
    const hkSimdFloat32 &dt = info->m_deltaTime;
    hkVector4f lo, hi, zero, lin0, lin1;
    hkSimdFloat32 anyDirectionExpansion;
    {
        // Q14: Copy both linear expansions out of this scope before testing quality.
        hkVector4f expandLin0, expandLin1;
        hkSimdFloat32 linearDirectionExpansion;
        hknpMotionUtil::calcSweepExpansion(body, *motion, tolerance, *info, &expandLin0, &expandLin1,
                                           &anyDirectionExpansion, &linearDirectionExpansion);
        const hkSimdFloat32 maxContactDistance =
            (anyDirectionExpansion + linearDirectionExpansion) * info->m_distanceToLinearTim;
        maxContactDistance.storeSaturateUint16(&body->m_maxContactDistance);
        lin0 = expandLin0;
        lin1 = expandLin1;
    }
    if (!(quality.m_requestedFlags.get() & 0x80) && (quality.m_requestedFlags.get() & (1u << 17)) && body->m_timAngle > 18) {
        // Q14: Load one margin lane and reuse the expansion scalar for the maximum.
        hkSimdFloat32 margin; margin.load<1>(&body->m_transform.getTranslation()(3));
        anyDirectionExpansion.setMax(margin,
                      tolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        hkAabb future;
        hknpMotionUtil::calcFutureAabb(*body, shape, *motion, dt, &future);
        lo.setMin(shapeAabb.m_min, future.m_min);
        hi.setMax(shapeAabb.m_max, future.m_max);
        // Q14: Expand the low bound before the high bound in both paths.
        lo.setSub(lo, anyDirectionExpansion);
        hi.setAdd(hi, anyDirectionExpansion);
    } else {
        zero.setZero();
        lo.setMin(zero, lin0);
        hi.setMax(zero, lin0);
        lo.setMin(lo, lin1);
        hi.setMax(hi, lin1);
        lo.setSub(lo, anyDirectionExpansion);
        hi.setAdd(hi, anyDirectionExpansion);
        lo.add(shapeAabb.m_min);
        hi.add(shapeAabb.m_max);
    }
    newAabb.m_min = lo;
    newAabb.m_max = hi;
}

// Q14: Keep the single-body update in its own inline function.
static __forceinline void _updateBodies(const hknpSimulationThreadContext* tl,
    hknpBody& body, const hknpShape* const* shapes, const hknpMotion& motion, const hknpBodyQuality& quality,
    const hknpSolverInfo& bodySolverInfo, const hkIntSpaceUtil& intSpaceUtil)
{
    const hkVector4f& nearlyOne = hknpMotionUtil_nearlyOne_hknpSolverIntegrator;
    const hkVector4f& piTo512 = hknpMotionUtil_piTo512_hknpSolverIntegrator;
    const hkVector4f& max255 = hknpMotionUtil_max255_hknpSolverIntegrator;

    hkIntVector timAngleI;
    hkIntVector distI;
    {
        // Q14: Copy angular velocity first and share one time step across both lengths.
        const hkVector4f angularVelocity = motion.m_previousStepAngularVelocity;
        const hkSimdFloat32 timeStep = bodySolverInfo.m_deltaTime;
        hkVector4f linLenSq; linLenSq.setZero();
        hkVector4f radius; radius.load<1>(&body.m_radiusOfComCenteredBoundingSphere);
        hkVector4f deltaAngle; deltaAngle.setMul(angularVelocity, timeStep);
        linLenSq.setComponent<0>(motion.m_previousStepLinearVelocity.lengthSquared<3>());
        hkVector4f angLenSq; angLenSq.setZero();
        angLenSq.setComponent<0>(deltaAngle.lengthSquared<3>());
        angLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f angLen;
        // Q14: Split the angular reciprocal square root from its zero mask.
        angLen.getQuad() = hkMath::quadReciprocalSquareRoot(angLenSq.getQuad());
        angLen.zeroIfTrue(angLenSq.lessEqualZero());
        angLen.setMul(angLenSq, angLen);

        hkVector4f timAngleF; timAngleF.setMul(angLen, piTo512);
        timAngleF.add(nearlyOne);
        // Q14: Multiply the angle and radius as packed floats.
        hkVector4f angDist; angDist.m_quad = _mm_mul_ps(angLen.m_quad, radius.m_quad);
        timAngleF.setMin(timAngleF, max255);
        timAngleI.setConvertF32toU32(timAngleF);
        linLenSq.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f linLen; linLen.setSqrtInverse(linLenSq);
        linLen.mul(linLenSq);

        hkVector4f dist; dist.setMul(linLen, timeStep);
        dist.setAdd(angDist, dist);
        dist.mul(bodySolverInfo.m_distanceToLinearTim);
        dist.add(nearlyOne);

        distI.setConvertF32toS32(dist);
        hkIntVector zero; zero.setZero();
        distI.setMaxS32(zero, distI);
        // Q14: Copy the 65535 quad by value for the distance clamp.
        const hkIntVector maxU16 = g_intVectorConstants_8_0;
        distI.setMinS32(maxU16, distI);
    }

    // Q14: Copy the orientation vector and reuse the local Z component in W.
    hkQuaternionf motOrient; motOrient.m_vec = motion.m_orientation.m_vec;
    hkVector4f com = motion.m_centerOfMassAndMassFactor;
    hkQuaternionf motionToBody; body.m_motionToBodyRotation.unpack(&motionToBody.m_vec);
    motionToBody.m_vec.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkQuaternionf orientation; orientation.setMulInverse(motOrient, motionToBody);

    const hkSimdFloat32 localZ = body.m_transform.getColumn<2>().getW();
    hkVector4f comLocal;
    comLocal.set(body.m_transform.getColumn<0>().getW(), body.m_transform.getColumn<1>().getW(),
                 localZ, localZ);
    hkRotationf rotation; hkVector4fUtil::convertQuaternionToRotation(orientation, rotation);
    hkVector4f rotatedCom; rotatedCom._setRotatedDir(rotation, comLocal);
    hkVector4f position; position.setSub(com, rotatedCom);

    // Q14: Retain both descending one-lane loops and their indexed shape checks.
    for (int lane = 0; lane >= 0; --lane)
    {
        if (!shapes[lane]) continue;
        // Q14: Read the low byte and low word by lane and store both TIM fields before the transform.
        body.m_timAngle = timAngleI.m_quad.m128i_u8[lane * 4];
        body.m_maxTimDistance = distI.m_quad.m128i_u16[lane * 2];
        // Q14: Preserve W in Y, Z, translation, X order and commit in column order. The old columns are read by
        // byte offset, as the hkMx gathers do, which keeps them independent of the two TIM stores.
        hkVector4f y = rotation.getColumn<1>();
        y.setW(*reinterpret_cast<const hkVector4f*>(hkAddByteOffsetConst(&body, offsetof(hknpBody, m_transform) + 1 * sizeof(hkVector4f))));
        hkVector4f z = rotation.getColumn<2>();
        z.setW(*reinterpret_cast<const hkVector4f*>(hkAddByteOffsetConst(&body, offsetof(hknpBody, m_transform) + 2 * sizeof(hkVector4f))));
        hkVector4f translation = position;
        translation.setW(*reinterpret_cast<const hkVector4f*>(hkAddByteOffsetConst(&body, offsetof(hknpBody, m_transform) + 3 * sizeof(hkVector4f))));
        hkVector4f x = rotation.getColumn<0>();
        x.setW(*reinterpret_cast<const hkVector4f*>(hkAddByteOffsetConst(&body, offsetof(hknpBody, m_transform) + 0 * sizeof(hkVector4f))));
        body.m_transform.getColumn(0) = x;
        body.m_transform.getColumn(1) = y;
        body.m_transform.getColumn(2) = z;
        body.m_transform.getColumn(3) = translation;
    }
    for (int lane = 0; lane >= 0; --lane)
    {
        if (!shapes[lane]) continue;
        hkAabb shapeAabb;
        shapes[lane]->calcAabb(body.m_transform, shapeAabb);

        hkAabb sweptAabb;
        _sweepBodyAndCalcAabb(&body, shapes[lane], &motion, quality, &bodySolverInfo,
                              bodySolverInfo.m_collisionTolerance, shapeAabb, sweptAabb);

        AlignedAabb16 newAabb16;
        intSpaceUtil.convertAabb(sweptAabb, newAabb16);
        if (!isValid(newAabb16) && tl)
        {
            execCommand(tl, hknpBodyCommand(body.m_id, 0xc));
        }

        if (!isEqual(body.m_aabb, newAabb16))
        {
            AlignedAabb16 shapeAabb16;
            intSpaceUtil.convertAabb(shapeAabb, shapeAabb16);
            if (!aabb16Contains(body.m_aabb, shapeAabb16) && tl)
            {
                execCommand(tl, hknpBodyCommand(body.m_id, 0xe));
            }
            body.m_flags.orWith(0x1000);
            aabb16Copy(body.m_aabb, newAabb16);
        }
    }
}

// Locals inside the inlined transform and body updates have our names.
// Q14: Retain the restricted motions array from the starting declaration.
// src: PC_PDB_2019 0x14199bb80
void hknpSolverIntegrator_subIntegrateLastStepBatch(const hknpSolverStep& solverStep, hknpSolverVelocity* solverVels,
    hknpSolverSumVelocity* sumVels, int numSolverVel, hknpMotion* __restrict motions, hknpDeactivationState* deactivationState,
    const hknpMotionProperties* motionProperties, hknpSolverStepInfo* solverStepInfo, const hknpSimulationThreadContext& tl,
    hknpSpaceSplitterData* spaceSplitterData, hkUint32* solverVelOkToDeactivateBits, int solverVelOkToDeactivateBitOffset,
    int bitCapacity)
{
    const hknpSolverInfo& solverInfo = *solverStepInfo->m_solverInfo;

    if (sumVels[0].m_originalMotionId.value() == 0)
    {
        solverVels++;
        numSolverVel--;
        sumVels++;
        solverVelOkToDeactivateBitOffset++;
    }

    while (numSolverVel > 0 && sumVels[numSolverVel - 1].m_originalMotionId.value() == 0)
    {
        numSolverVel--;
    }

    for (int i = 0; i < numSolverVel; i++, solverVels++, sumVels++)
    {
        const hknpSolverVelocity& solverVel = *solverVels;
        const hknpSolverSumVelocity& sumVel = *sumVels;

        hkVector4f linVel; solverVel.getLinearVelocity(linVel);
        hkVector4f sumAngVel; sumVel.getAngularVelocity(sumAngVel);
        hkVector4f angVel; solverVel.getAngularVelocity(angVel);
        hkVector4f sumLinVel; sumVel.getLinearVelocity(sumLinVel);
        linVel.sub(sumLinVel);
        const hknpMotionProperties& mp = motionProperties[sumVel.m_motionPropertiesId.value()];
        angVel.sub(sumAngVel);
        hkSimdFloat32 angSpeedLimit; angSpeedLimit.setFromHalf(sumVel.m_angularSpeedLimit);

        hkSimdFloat32 maxAngularVel; maxAngularVel.setMin(hkSimdFloat32::fromFloat(mp.m_maxAngularSpeed), angSpeedLimit);

        // Q14: Fetch one separately for clipping, damping and the cage test.
        hkSimdFloat32 angularVelocityClipRatio = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        hkSimdFloat32 angVelSqrd = angVel.lengthSquared<3>();
        if (!angVelSqrd.isLessEqual(maxAngularVel * maxAngularVel))
        {
            hkSimdFloat32 invAngVel = angVelSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            angularVelocityClipRatio.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), invAngVel * angSpeedLimit);
            angVel.zeroIfTrue(angVel.notEqual(angVel));
            hkSimdFloat32 factor = invAngVel * maxAngularVel;
            angVel.mul(factor);
        }

        hkSimdFloat32 linVelSqrd = linVel.lengthSquared<3>();
        hknpSolverIntegrator_stabilize(linVel, linVelSqrd, mp, solverInfo);

        hkSimdFloat32 maxLinearVel = hkSimdFloat32::fromFloat(mp.m_maxLinearSpeed);
        if (!linVelSqrd.isLessEqual(maxLinearVel * maxLinearVel))
        {
            linVel.zeroIfTrue(linVel.notEqual(linVel));
            hkSimdFloat32 invLinVel = linVelSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            linVel.mul(maxLinearVel * invLinVel);
        }

        // Q14: Use a single-lane load for the inverse step count.
        hkSimdFloat32 invNumSteps; invNumSteps.load<1>(&solverInfo.m_invNumSteps);
        hkSimdFloat32 sumVelFactor = solverInfo.m_invIntegrateVelocityFactor.getComponent<0>();
        sumVelFactor.mul(invNumSteps);
        hkUint32 motionId = sumVel.m_originalMotionId.value();
        hknpMotion& motion = motions[motionId];
        // Q14: Our restricted output pointer for the previous-step velocities, factor and cage. __restrict decides
        // whether the linear step is computed before the cage reset.
        hknpMotion* __restrict motionOut = &motion;

        hkSimdFloat32 linDamping; linDamping.setMin(hkSimdFloat32::fromFloat(mp.m_linearDamping) * solverInfo.m_deltaTime, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        sumLinVel.addMul(solverInfo.m_integrateVelocityFactor, linVel);
        sumAngVel.addMul(solverInfo.m_integrateVelocityFactor, angVel);
        sumLinVel.mul(sumVelFactor);
        sumAngVel.mul(sumVelFactor);
        hkSimdFloat32 angDamping; angDamping.setMin(hkSimdFloat32::fromFloat(mp.m_angularDamping) * solverInfo.m_deltaTime, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 maxLinearAccelerationDistancePerStep; maxLinearAccelerationDistancePerStep.load<1>(&motion.m_maxLinearAccelerationDistancePerStep);
        angVel.mul(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - angDamping);
        linVel.mul(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - linDamping);

        if (maxLinearAccelerationDistancePerStep < hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>() || angularVelocityClipRatio < hkSimdFloat32::getConstant<HK_QUADREAL_1>())
        {
            hkVector4f linearVelocityCage; linearVelocityCage.load<4>(motion.m_linearVelocityCage);
            hkVector4f clippedSumVel; clippedSumVel.setMul(angularVelocityClipRatio, sumLinVel);
            // Q14: Copy the old velocity immediately before computing the cage limits.
            const hkVector4f oldVelocity = motion.m_linearVelocity;
            hkVector4f zero; zero.setZero();
            hkVector4f lowerLimit; lowerLimit.setMin(oldVelocity, zero);
            lowerLimit.setMin(lowerLimit, linearVelocityCage);
            hkSimdFloat32 maxDeltaVel = solverInfo.m_invDeltaTime * maxLinearAccelerationDistancePerStep;
            hkVector4f maxDeltaVel4; maxDeltaVel4.setAll(maxDeltaVel);
            lowerLimit.sub(maxDeltaVel4);
            hkVector4f upperLimit; upperLimit.setMax(oldVelocity, zero);
            upperLimit.setMax(upperLimit, linearVelocityCage);
            upperLimit.add(maxDeltaVel4);
            clippedSumVel.setMin(clippedSumVel, upperLimit);
            clippedSumVel.setMax(clippedSumVel, lowerLimit);

            hkVector4f stolenVelocity; stolenVelocity.setSub(sumLinVel, clippedSumVel);
            hkSimdFloat32 stolenVelocityEps; stolenVelocityEps.setFromFloat(1e-6);
            if (!stolenVelocity.allEqualZero<3>(stolenVelocityEps))
            {
                execCommand(&tl, hknpLinearVelocityClippedCommand(motion.m_firstAttachedBodyId, stolenVelocity));
            }
            sumLinVel = clippedSumVel;
        }

        // Q14: Write angular velocity before taking the previous linear velocity snapshot.
        motion.m_angularVelocity = angVel;
        hkVector4f linearVelocitiesFromLastFrame = motion.m_previousStepLinearVelocity;
        sumLinVel.zeroComponent<3>();
        motion.m_linearVelocity = linVel;
        motionOut->m_previousStepLinearVelocity = sumLinVel;
        motionOut->m_previousStepAngularVelocity = sumAngVel;
        const hkSimdFloat32& dt = solverInfo.m_deltaTime;
        hkVector4f linStep; linStep.setMul(dt, sumLinVel);
        hkQuaternionf rotationStep; rotationStep.m_vec = sumAngVel;
        hkSimdFloat32 halfTime; halfTime.setMul(dt, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        rotationStep.m_vec.mul(halfTime);
        // Q14: Supply W from a vector of ones and copy the old quaternion by its vector member.
        const hkVector4f one = hkVector4f::getConstant<HK_QUADREAL_1>();
        rotationStep.m_vec.setW(one);
        hkQuaternionf oldOrientation; oldOrientation.m_vec = motion.m_orientation.m_vec;
        hkQuaternionf orientation; orientation.setMul(oldOrientation, rotationStep);
        // Q14: Reset the motion after the quaternion product, clearing the cage from Z to X.
        motionOut->m_integrationFactor.setOne();
        motionOut->m_linearVelocityCage[2].setZero();
        motionOut->m_linearVelocityCage[1].setZero();
        motionOut->m_linearVelocityCage[0].setZero();
        orientation.normalize<HK_ACC_FULL, HK_SQRT_IGNORE>();
        // Q14: Copy the center before adding the linear step.
        hkVector4f massCenter = motion.m_centerOfMassAndMassFactor; massCenter.add(linStep);
        motion.m_orientation = orientation;
        motion.m_centerOfMassAndMassFactor = massCenter;

        int deactivate4Bits = deactivationState[motionId].checkMotionForDeactivation(motion, motionProperties, linearVelocitiesFromLastFrame);
        if (solverVelOkToDeactivateBits)
        {
            int bitOff = solverVelOkToDeactivateBitOffset + i;
            int arrayIndex = bitOff >> 5;
            hkUint32 mask = 1 << (bitOff & 0x1f);
            solverVelOkToDeactivateBits[arrayIndex] |= mask & deactivate4Bits;
        }

        int lastCellIndex = solverStepInfo->m_spaceSplitter->getCellIdx(massCenter);
        if (motion.m_cellIndex != lastCellIndex && motion.m_cellIndex != 0xff)
        {
            execCommand(&tl, hknpCellIndexModifiedCommand(motion.m_firstAttachedBodyId, motion.m_cellIndex, hkUint8(lastCellIndex)));
        }

        if (spaceSplitterData)
        {
            const hkIntSpaceUtil* intSpaceUtil = solverStepInfo->m_intSpaceUtil;
            // Q14: Read the cell weight from the indexed motion.
            const int weight = motions[motionId].m_spaceSplitterWeight;
            hknpSpaceSplitterData::Int64Vector4& cell = spaceSplitterData->m_cellCenter[lastCellIndex];
            hkIntVector comIntSpace;
            intSpaceUtil->transformPositionIntoIntSpace(massCenter, comIntSpace);
            cell.m_values[0] += comIntSpace.getComponent<0>() * weight;
            cell.m_values[1] += comIntSpace.getComponent<1>() * weight;
            cell.m_values[2] += comIntSpace.getComponent<2>() * weight;
            cell.m_values[3] += comIntSpace.getComponent<3>() * weight;
        }

        if (static_cast<hkBool>(solverStepInfo->m_updateBodiesOnLastSubIntegrationStep))
        {
            int bodyId = int(motion.m_firstAttachedBodyId.value());
            do
            {
                hknpBody& body = solverStepInfo->m_bodies[bodyId];
                const hknpBodyQuality& quality = solverStepInfo->m_qualities[body.m_qualityId.value()];
                const hknpShape* shape = body.m_shape;
                if (shape)
                {
                    body.m_flags.andWith(~0x3c00);
                }
                _updateBodies(&tl, body, &shape, motion, quality, *solverStepInfo->m_solverInfo, *solverStepInfo->m_intSpaceUtil);
                bodyId = int(body.m_nextAttachedBodyId.value());
            } while (bodyId != int(motion.m_firstAttachedBodyId.value()));
        }
    }
}
