// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "hknpSolverInfo.h"
#include "shared/hkBlockStreamBase.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x14191cca0  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1390
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH_hknpMxContactSolverSetup(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}

// @f4 0x14191cdd0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.cpp:20
namespace ns_hknpMxContactSolverSetup_initConstants {
// src: PC_PDB_2019 0x14191cdd0
// hknpMxContactSolverSetup::initConstants


extern "C" hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern "C" hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;

class hknpMxContactSolverSetup
{
public:
    static void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
};

void hknpMxContactSolverSetup::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity)
{
    hknpContactJacobianSetupLinearErrorRecoveryVelocity.m_quad = _mm_set1_ps(linearErrorRecoveryVelocity);
    hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg.m_quad = _mm_set1_ps(-exponentialErrorRecoveryVelocity);
}
}   // namespace ns_hknpMxContactSolverSetup_initConstants

// @f4 0x14191ce00  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.cpp:26
namespace ns_hknpMxContactSolverSetup_getConstants {
extern float hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern float hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;


class hknpMxContactSolverSetup {
public:
    static void getConstants(hkSimdFloat32& linearErrorRecoveryVelocity, hkSimdFloat32& exponentialErrorRecoveryVelocity);
};

// src: PC_PDB_2019 0x14191ce00
void hknpMxContactSolverSetup::getConstants(hkSimdFloat32& linearErrorRecoveryVelocity, hkSimdFloat32& exponentialErrorRecoveryVelocity) {
    linearErrorRecoveryVelocity = hkSimdFloat32::fromFloat(hknpContactJacobianSetupLinearErrorRecoveryVelocity);
    exponentialErrorRecoveryVelocity = hkSimdFloat32::fromFloat(-hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
}
}   // namespace ns_hknpMxContactSolverSetup_getConstants

// @f4 0x14191ce40  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.cpp:67
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMxContactSolverSetup_BuildConfig_init_2 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMxContactSolverSetup::BuildConfig::_init (0x1417b7800, 305 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?_init@BuildConfig@hknpMxContactSolverSetup@@QEAAXPEBVhknpMotion@@0@Z
// signature:  public: void __cdecl hknpMxContactSolverSetup::BuildConfig::_init(class hknpMotion const *,class hknpMotion const *)
// params:     hknpMotion const * motionA, hknpMotion const * motionB
// locals:     g_vectorfConstants  (names only: the PDB facts carry no local types)
// inlined:    _resetAvgPoint, convertQuaternionToRotation
// object:     hknpMxContactSolver.obj  (module hknpMxContactSolver.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45
// types:      5 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpBodyId;
class hknpMotion;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMxContactSolverSetup;
struct hknpSolverIdDiscriminant;
// Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:20  (size 0x1)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig;
    // Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45  (size 0xa0)
    struct BuildConfig
    {
        void _init(hknpMotion const * motionA, hknpMotion const * motionB);
    void init(hknpMotion const * motionA, hknpMotion const * motionB);   // the target: a second copy of _init (0x1417b7800)
        hkRotationf m_wRmotionA;   // 0x0
        hkRotationf m_wRmotionB;   // 0x30
        unsigned int m_mergeFriction;   // 0x60
        int m_numPoints;   // 0x64
        float m_previousImpulses;   // 0x68
        hkVector4f m_contactAvgPosition;   // 0x70
        hkVector4f m_contactAvgNormal;   // 0x80
        hkVector4f m_M2;   // 0x90
    };
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h:18  (size 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotion.h:39  (size 0x80)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};


extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];

inline void convertQuaternionToRotation(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))));
    tmp2 = _mm_mul_ps(tmp2, tmp3);
    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))));
    tmp4 = _mm_mul_ps(tmp4, tmp5);
    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);
    tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);
    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);
    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

void hknpMxContactSolverSetup::BuildConfig::init(hknpMotion const * motionA, hknpMotion const * motionB)
{
    m_mergeFriction = 0;
    convertQuaternionToRotation(motionA->m_orientation, m_wRmotionA);
    convertQuaternionToRotation(motionB->m_orientation, m_wRmotionB);
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
}   // namespace ns_hknpMxContactSolverSetup_BuildConfig_init_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14191f7e0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:291
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
// src: PC_PDB_2019 0x14191f7e0
extern __declspec(align(16)) const hkUint32 hknpContactJacobianSetupLinearErrorRecoveryVelocity[4];
extern __declspec(align(16)) const hkUint32 hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg[4];


// src: PDB facts (Mathisto), local names; function name from the PDB line table (hknpmxcontactsolversetup.inl)
void hknpCalculateCorrectedDistances(const hkVector4f& velocities, const hkVector4f& distance, hkVector4f& distanceOffset,
                                     hkVector4f& prevFrameRhs, const hknpSolverInfo* solverInfo, int addToPrevFrameRhs)
{
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    const hkVector4f unitScale = (const hkVector4f&)solverInfo->m_unitScale;
    const hkVector4f comp = (const hkVector4f&)solverInfo->m_deltaTime;
    hkVector4f secondOrderThreshold;
    secondOrderThreshold.setMul(unitScale, *(const hkVector4f*)&hknpContactJacobianSetupLinearErrorRecoveryVelocity);
    secondOrderThreshold.setMul(secondOrderThreshold, comp);
    hkVector4f RHS;
    hkVector4f linearRecoveryDist;
    if (addToPrevFrameRhs)
    {
        linearRecoveryDist.setMul(distanceOffset, *(const hkVector4f*)&hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        RHS.setMul(velocities, comp);
        RHS.setAdd(RHS, prevFrameRhs);
        linearRecoveryDist.setMin(linearRecoveryDist, secondOrderThreshold);
    }
    else
    {
        hkVector4f t;
        t.setMul(distance, *(const hkVector4f*)&hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        RHS.setZero();
        t.setMin(t, secondOrderThreshold);
        linearRecoveryDist.setMax(zero, t);
    }
    RHS.setMin(RHS, zero);
    hkVector4f dist;
    dist.setSub(distance, distanceOffset);
    hkVector4f cur = distanceOffset;
    distanceOffset.setAdd(cur, linearRecoveryDist);
    hkVector4f thr;
    thr.setMul(linearRecoveryDist, hkVector4f::getConstant<HK_QUADREAL_2>());
    RHS.setSub(RHS, dist);
    dist.setSub(dist, linearRecoveryDist);
    thr.setAdd(thr, secondOrderThreshold);
    hkVector4f sel;
    sel.setSelect(thr.less(RHS), RHS, zero);
    distanceOffset.setSub(distanceOffset, sel);
    dist.setAdd(dist, sel);
    hkVector4f dm;
    dm.setSub(distance, linearRecoveryDist);
    distanceOffset.setMax(distanceOffset, dm);
    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    distanceOffset.setMin(distanceOffset, negEps);
    prevFrameRhs = dist;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14191f8f0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:370
// src: PC_PDB_2019 0x14191f8f0

template <int M, int N>
void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<M>& angular0,
    const hkMxVectorf<M>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<M> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<M> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<M> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<M> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<M> v;
    v.setVector(vel);

    hkMxSinglef<M> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}

template void hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs);

// @f4 0x14191f9e0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:61
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactSolverSetup_buildFrictionJacobian_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterial;

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, members, the method and its parameter name, and size)
class hknpMotion
{
public:
    void getInverseInertiaLocal(hkVector4f& invInertiaOut) const { invInertiaOut.load<4>(m_inverseInertia); }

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
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class, members, the method and size)
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    unsigned int unk08;
    unsigned int unk0c;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifoldCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
    unsigned char m_propertyKeysUsed;
    unsigned short m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    unsigned int m_separatingNormal_m_packed;
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_solverInfoFlags;
    int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    unsigned int m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifold : public hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    unsigned __int64 unkb8;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

// src: PDB 1.10.155 (class, the nested class, members and size)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        unsigned int unk6c;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
};

namespace hknpContactJacobianTypes
{

// src: PDB 1.10.155 (class, members and size)
struct HeaderData
{
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_manifoldType;
    unsigned char m_isLinkFlipped;
    unsigned char m_numContactPoints;
    unsigned char m_frictionEnabled;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_padding;
    int m_enabledModifiers;
    float m_contactPointMinusComA_DotNormal;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

// src: PDB 1.10.155 (class, members and size)
struct ContactPointData
{
    hkHalf m_angular[1][8];
    float m_effectiveMass[1];
    float m_rhs[1];
    unsigned __int64 unk18;
};

} // namespace hknpContactJacobianTypes

// src: PDB 1.10.155 (class, members and size)
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned __int64 unk28;
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// src: PDB 1.10.155 (class, members and size)
struct hknpMxContactJacobian
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    unsigned __int64 unk38;
    float m_massChangerData[1];
    unsigned int unk44;
    unsigned __int64 unk48;
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

template <int N>
void hknpContactSolverSetup_buildFrictionJacobian(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse);

// src: PC_PDB_2019 0x14191f9e0
template <>
void hknpContactSolverSetup_buildFrictionJacobian<1>(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse)
{
    hknpContactFrictionJacobian* frictionJac = &mxJacobian->m_friction[0];

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            friction.setZero();
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    hkMxVectorf<3> angA;
    hkMxVectorf<3> angB;
    {
        hkVector4f v;
        v.setCross(massCenterRelative0, friction0Lin0); angA.setVector<0>(v);
        v.setCross(massCenterRelative0, friction1Lin0); angA.setVector<1>(v);
        angA.setVector<2>(avgNormalInWorld);
        v.setCross(friction0Lin0, massCenterRelative1); angB.setVector<0>(v);
        v.setCross(friction1Lin0, massCenterRelative1); angB.setVector<1>(v);
        v.setNeg<4>(avgNormalInWorld); angB.setVector<2>(v);
    }
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), angA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), angB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    {
        hkMxHalf8<3> frictionAng;
        frictionAng.pack(angA, angB);
        frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
    }

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

    {
        hkMxVectorf<1> lin0;
        lin0.setVector<0>(friction0Lin0);
        hkMxVectorf<1> lin1;
        lin1.setVector<0>(friction1Lin0);
        // Q14: the linear pair is packed straight into the jacobian's half storage
        reinterpret_cast<hkMxHalf8<1>*>(frictionJac->m_friction01Lin0)->pack(lin0, lin1);
    }

    // Q14: squared torque directions formed in place
    angA.mul(angA);
    angA.mul(hkMxSinglef<3>(invInertia));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    angB.mul(angB);
    angB.mul(hkMxSinglef<3>(invInertiaB));
    angA.add(angB);
    hkMxVectorf<3> jac;
    {
        hkVector4f d;
        d.setXYZ_W(angA.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(angA.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = angA.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkVector4f angularRhs; angularRhs.setBroadcast<3>(frictionRhs);
    hkVector4f t;
    t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    frictionRhs.sub(t);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    hkVector4f frictionRhsForSolver2; frictionRhsForSolver2.setMul(angularRhs, solverInfo.m_frictionRhsFactor);
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
}

}   // namespace ns_hknpContactSolverSetup_buildFrictionJacobian_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141920850  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:61
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactSolverSetup_buildFrictionJacobian_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterial;

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, members, the method and its parameter name, and size)
class hknpMotion
{
public:
    void getInverseInertiaLocal(hkVector4f& invInertiaOut) const { invInertiaOut.load<4>(m_inverseInertia); }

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
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class, members, the method and size)
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    unsigned int unk08;
    unsigned int unk0c;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifoldCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
    unsigned char m_propertyKeysUsed;
    unsigned short m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    unsigned int m_separatingNormal_m_packed;
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_solverInfoFlags;
    int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    unsigned int m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifold : public hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    unsigned __int64 unkb8;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

// src: PDB 1.10.155 (class, the nested class, members and size)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        unsigned int unk6c;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
};

namespace hknpContactJacobianTypes
{

// src: PDB 1.10.155 (class, members and size)
struct HeaderData
{
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_manifoldType;
    unsigned char m_isLinkFlipped;
    unsigned char m_numContactPoints;
    unsigned char m_frictionEnabled;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_padding;
    int m_enabledModifiers;
    float m_contactPointMinusComA_DotNormal;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

// src: PDB 1.10.155 (class, members and size)
struct ContactPointData
{
    hkHalf m_angular[1][8];
    float m_effectiveMass[1];
    float m_rhs[1];
    unsigned __int64 unk18;
};

} // namespace hknpContactJacobianTypes

// src: PDB 1.10.155 (class, members and size)
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned __int64 unk28;
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// src: PDB 1.10.155 (class, members and size)
struct hknpMxContactJacobian
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    unsigned __int64 unk38;
    float m_massChangerData[1];
    unsigned int unk44;
    unsigned __int64 unk48;
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

template <int N>
void hknpContactSolverSetup_buildFrictionJacobian(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse);

// src: PC_PDB_2019 0x141920850
template <>
void hknpContactSolverSetup_buildFrictionJacobian<2>(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse)
{
    hknpContactFrictionJacobian* frictionJac = &mxJacobian->m_friction[0];

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            friction.setZero();
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    hkMxVectorf<3> angA;
    hkMxVectorf<3> angB;
    {
        hkVector4f v;
        v.setCross(massCenterRelative0, friction0Lin0); angA.setVector<0>(v);
        v.setCross(massCenterRelative0, friction1Lin0); angA.setVector<1>(v);
        angA.setVector<2>(avgNormalInWorld);
        v.setCross(friction0Lin0, massCenterRelative1); angB.setVector<0>(v);
        v.setCross(friction1Lin0, massCenterRelative1); angB.setVector<1>(v);
        v.setNeg<4>(avgNormalInWorld); angB.setVector<2>(v);
    }
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), angA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), angB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    {
        hkMxHalf8<3> frictionAng;
        frictionAng.pack(angA, angB);
        frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
    }

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

    {
        hkMxVectorf<1> lin0;
        lin0.setVector<0>(friction0Lin0);
        hkMxVectorf<1> lin1;
        lin1.setVector<0>(friction1Lin0);
        // Q14: the linear pair is packed straight into the jacobian's half storage
        reinterpret_cast<hkMxHalf8<1>*>(frictionJac->m_friction01Lin0)->pack(lin0, lin1);
    }

    // Q14: squared torque directions formed in place
    angA.mul(angA);
    angA.mul(hkMxSinglef<3>(invInertia));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    angB.mul(angB);
    angB.mul(hkMxSinglef<3>(invInertiaB));
    angA.add(angB);
    hkMxVectorf<3> jac;
    {
        hkVector4f d;
        d.setXYZ_W(angA.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(angA.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = angA.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkVector4f angularRhs; angularRhs.setBroadcast<3>(frictionRhs);
    hkVector4f t;
    t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    frictionRhs.sub(t);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    hkVector4f frictionRhsForSolver2; frictionRhsForSolver2.setMul(angularRhs, solverInfo.m_frictionRhsFactor);
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
}

}   // namespace ns_hknpContactSolverSetup_buildFrictionJacobian_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141920eb0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:61
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactSolverSetup_buildFrictionJacobian_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterial;

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, members, the method and its parameter name, and size)
class hknpMotion
{
public:
    void getInverseInertiaLocal(hkVector4f& invInertiaOut) const { invInertiaOut.load<4>(m_inverseInertia); }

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
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class, members, the method and size)
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    unsigned int unk08;
    unsigned int unk0c;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifoldCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
    unsigned char m_propertyKeysUsed;
    unsigned short m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    unsigned int m_separatingNormal_m_packed;
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_solverInfoFlags;
    int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    unsigned int m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifold : public hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    unsigned __int64 unkb8;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

// src: PDB 1.10.155 (class, the nested class, members and size)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        unsigned int unk6c;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
};

namespace hknpContactJacobianTypes
{

// src: PDB 1.10.155 (class, members and size)
struct HeaderData
{
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_manifoldType;
    unsigned char m_isLinkFlipped;
    unsigned char m_numContactPoints;
    unsigned char m_frictionEnabled;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_padding;
    int m_enabledModifiers;
    float m_contactPointMinusComA_DotNormal;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

// src: PDB 1.10.155 (class, members and size)
struct ContactPointData
{
    hkHalf m_angular[1][8];
    float m_effectiveMass[1];
    float m_rhs[1];
    unsigned __int64 unk18;
};

} // namespace hknpContactJacobianTypes

// src: PDB 1.10.155 (class, members and size)
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned __int64 unk28;
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// src: PDB 1.10.155 (class, members and size)
struct hknpMxContactJacobian
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    unsigned __int64 unk38;
    float m_massChangerData[1];
    unsigned int unk44;
    unsigned __int64 unk48;
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

template <int N>
void hknpContactSolverSetup_buildFrictionJacobian(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse);

// src: PC_PDB_2019 0x141920eb0
template <>
void hknpContactSolverSetup_buildFrictionJacobian<3>(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse)
{
    hknpContactFrictionJacobian* frictionJac = &mxJacobian->m_friction[0];

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            friction.setZero();
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    hkMxVectorf<3> angA;
    hkMxVectorf<3> angB;
    {
        hkVector4f v;
        v.setCross(massCenterRelative0, friction0Lin0); angA.setVector<0>(v);
        v.setCross(massCenterRelative0, friction1Lin0); angA.setVector<1>(v);
        angA.setVector<2>(avgNormalInWorld);
        v.setCross(friction0Lin0, massCenterRelative1); angB.setVector<0>(v);
        v.setCross(friction1Lin0, massCenterRelative1); angB.setVector<1>(v);
        v.setNeg<4>(avgNormalInWorld); angB.setVector<2>(v);
    }
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), angA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), angB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    {
        hkMxHalf8<3> frictionAng;
        frictionAng.pack(angA, angB);
        frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
    }

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

    {
        hkMxVectorf<1> lin0;
        lin0.setVector<0>(friction0Lin0);
        hkMxVectorf<1> lin1;
        lin1.setVector<0>(friction1Lin0);
        // Q14: the linear pair is packed straight into the jacobian's half storage
        reinterpret_cast<hkMxHalf8<1>*>(frictionJac->m_friction01Lin0)->pack(lin0, lin1);
    }

    // Q14: squared torque directions formed in place
    angA.mul(angA);
    angA.mul(hkMxSinglef<3>(invInertia));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    angB.mul(angB);
    angB.mul(hkMxSinglef<3>(invInertiaB));
    angA.add(angB);
    hkMxVectorf<3> jac;
    {
        hkVector4f d;
        d.setXYZ_W(angA.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(angA.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = angA.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkVector4f angularRhs; angularRhs.setBroadcast<3>(frictionRhs);
    hkVector4f t;
    t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    frictionRhs.sub(t);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    hkVector4f frictionRhsForSolver2; frictionRhsForSolver2.setMul(angularRhs, solverInfo.m_frictionRhsFactor);
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
}

}   // namespace ns_hknpContactSolverSetup_buildFrictionJacobian_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
